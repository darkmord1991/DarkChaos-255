// Part 4 of the bots' impact report (~/perf-data/impact/impact.sh on the server): what the pets of hunters and
// warlocks did in their fights. It reads the same saved fights as the other parts (dc_bench_fight).
//
// build: g++ -O2 -std=c++20 -Wall -Wextra -o pets impact_pets.cpp
// usage: zcat fights*.tsv.gz | pets REF_FROM REF_TO FROM TO [HALF_TEST_MASK] [HALF_FROM]
//   times in unix seconds; HALF_TEST_MASK: value of DC.Perf.HalfTest; HALF_FROM: start of the program that ran with it
//
// A line has 26 fields (saved before the table had the pet columns: only its time is used) or 35. The pet columns are
// 0 as long as the server program does not fill them, which looks like "owns no pet". So a run of the server counts
// only from its first fight with a pet in it.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
    constexpr int OLD_COLUMNS = 26;
    constexpr int COLUMNS = 35;
    constexpr int64_t WARM_UP = 15 * 60;    // as in impact.cpp: the first minutes after a start are different
    constexpr int64_t RESTART_GAP = 40;     // as in impact.cpp: seconds without any fight = the server was down
    constexpr int64_t PERIOD = 3600;        // the halves are drawn again after so many seconds (HALF_TEST_PERIOD)
    constexpr int64_t SETTLE = 10 * 60;     // after a new draw a pet still has the state of the other half
    constexpr double MIN_FIGHTS = 50;       // fewer fights on one side: no difference is printed

    // Numbers of DarkChaos::PetState (src/server/game/DC/PetState.h)
    constexpr int STATES = 7;
    constexpr int STATE_OUT = 1, STATE_DEAD = 2, STATE_NO_WAY = 6;
    char const* const STATE[STATES] = { "owns none", "out", "dead", "not out", "put away", "passive or staying",
        "out, no way to the target" };

    enum Metric { DEATHS, WITHOUT, DEALT, TAKEN, PET_DEATHS, FIRST_HIT, LOST, HEALED, METRICS };
    char const* const METRIC[METRICS] = { "deaths of the owner per 1,000 fights", "fights without damage of the pet, %",
        "pet's share of damage dealt, % *", "pet's share of damage taken, % *", "pet deaths per 1,000 fights",
        "first hit of the pet, seconds", "pet health lost per fight, %", "pet health healed per fight, %" };

    constexpr int GROUPS = 4;
    char const* const GROUP[GROUPS] = { "Hunter 10-80", "Hunter 81+", "Warlock 10-80", "Warlock 81+" };

    struct Rule { uint32_t bit; char const* what; };
    constexpr Rule RULES[] = { { 0x100, "256 pet restore" }, { 0x200, "512 pet movement" }, { 0x400, "1024 pet food" } };

    struct Row
    {
        int64_t ts;
        uint32_t id, guid;
        uint8_t group, stateStart, stateEnd;
        bool withPet, died;
        float value[METRICS];               // NAN: this fight says nothing about it
    };

    // must be the same as DarkChaos::IsInHalfWithoutRule (src/server/game/Maps/HalfTest.h)
    bool InHalfWithoutRule(uint32_t rule, uint32_t id, uint32_t period)
    {
        uint32_t hash = (id + period * 0xC2B2AE3Du) ^ (rule * 0x9E3779B9u);
        hash ^= hash >> 16;
        hash *= 0x85EBCA6Bu;
        hash ^= hash >> 13;
        hash *= 0xC2B2AE35u;
        hash ^= hash >> 16;
        return (hash & 1) != 0;
    }

    // Number of fields of the line, 0 if it is broken
    int Read(char const* line, double* x)
    {
        for (int i = 0; i < COLUMNS; ++i)
        {
            if (!std::strncmp(line, "NULL", 4))
            {
                x[i] = 0;
                line += 4;
            }
            else
            {
                char* end;
                x[i] = std::strtod(line, &end);
                if (end == line)
                    return 0;

                line = end;
            }

            if (*line != '\t')
                return *line == '\n' || !*line ? i + 1 : 0;

            ++line;
        }
        return COLUMNS;     // fields that a later version adds behind the pets
    }

    std::string Time(int64_t t)
    {
        char text[32];
        time_t const value = t;
        std::strftime(text, sizeof text, "%d %b %H:%M", std::localtime(&value));
        return text;
    }

    struct Side
    {
        double sum[METRICS] = {}, fights[METRICS] = {};
        double Mean(int m) const { return sum[m] / fights[m]; }
    };

    // Mean of side 0 minus mean of side 1. The error comes from the units (one bot, or one bot in one hour): fights of
    // the same bot are alike, so they are no independent samples. A unit on both sides counts with its difference.
    template<class SideOf, class UnitOf> void Compare(std::vector<Row> const& rows, int group, SideOf const& sideOf,
        UnitOf const& unitOf, char const* first, char const* second)
    {
        Side side[2];
        for (Row const& r : rows)
            if (int const s = r.group == group ? sideOf(r) : -1; s >= 0)
                for (int m = 0; m < METRICS; ++m)
                    if (!std::isnan(r.value[m]))
                    {
                        side[s].sum[m] += r.value[m];
                        side[s].fights[m] += 1;
                    }

        std::unordered_map<uint64_t, double> unit[METRICS];
        for (Row const& r : rows)
            if (int const s = r.group == group ? sideOf(r) : -1; s >= 0)
                for (int m = 0; m < METRICS; ++m)
                    if (!std::isnan(r.value[m]))
                        unit[m][unitOf(r)] += (s ? -1 : 1) * (r.value[m] - side[s].Mean(m)) / side[s].fights[m];

        std::printf("  %-40s %10s %10s   difference\n", GROUP[group], first, second);
        for (int m = 0; m < METRICS; ++m)
        {
            std::printf("    %-38s", METRIC[m]);
            for (Side const& s : side)
            {
                if (s.fights[m])
                    std::printf(" %10.1f", s.Mean(m));
                else
                    std::printf(" %10s", "-");
            }

            if (side[0].fights[m] >= MIN_FIGHTS && side[1].fights[m] >= MIN_FIGHTS)
            {
                double var = 0;
                for (auto const& [key, d] : unit[m])
                    var += d * d;

                double const diff = side[0].Mean(m) - side[1].Mean(m), se = std::sqrt(var);
                std::printf("   %+8.2f +-%6.2f %s", diff, 2 * se,
                    std::fabs(diff) > 4 * se ? "!!" : std::fabs(diff) > 2.5 * se ? "!" : "");
            }
            std::printf("\n");
        }
    }

    struct Count
    {
        double fights = 0, deaths = 0;
        void Add(Row const& r) { fights += 1; deaths += r.died; }
    };

    void PrintCounts(char const* name, Count const (&count)[2], double const (&all)[2])
    {
        if (!count[0].fights && !count[1].fights)
            return;

        std::printf("    %-34s", name);
        for (int s = 0; s < 2; ++s)
        {
            if (count[s].fights)
                std::printf(" %9.0f %6.1f %% %8.1f  %s", count[s].fights, 100 * count[s].fights / all[s],
                    1000 * count[s].deaths / count[s].fights, s ? "" : "|");
            else
                std::printf(" %9s %6s   %8s  %s", "-", "-", "-", s ? "" : "|");
        }
        std::printf("\n");
    }
}

int main(int argc, char** argv)
{
    if (argc < 5)
    {
        std::fprintf(stderr, "usage: pets REF_FROM REF_TO FROM TO [HALF_TEST_MASK] [HALF_FROM]\n");
        return 2;
    }

    int64_t const refFrom = std::atoll(argv[1]), refTo = std::atoll(argv[2]);
    int64_t const from = std::atoll(argv[3]), to = std::atoll(argv[4]);
    uint32_t const mask = argc > 5 ? std::strtoul(argv[5], nullptr, 10) : 0;
    int64_t const halfFrom = argc > 6 ? std::atoll(argv[6]) : from;

    // one hour more in front, to find the start of the server
    int64_t const begin = std::min(refFrom, std::min(from, halfFrom)) - 3600, end = std::max(refTo, to) + 60;
    if (end <= begin || end - begin > 400 * 86400)
    {
        std::fprintf(stderr, "pets: wrong times\n");
        return 2;
    }

    std::vector<bool> fightAt(end - begin), petAt(end - begin);
    std::vector<Row> rows;
    char line[2048];
    size_t bad = 0;
    while (std::fgets(line, sizeof line, stdin))
    {
        double x[COLUMNS];
        int const columns = Read(line, x);
        if (columns != OLD_COLUMNS && columns != COLUMNS)
        {
            ++bad;
            continue;
        }

        int64_t const ts = int64_t(x[1]);
        if (ts < begin || ts >= end)
            continue;

        fightAt[ts - begin] = true;
        if (columns != COLUMNS)
            continue;

        double const damagePet = x[26], petEntry = x[27], petHealth = x[34];
        double const damageTaken = x[19], petDamageTaken = x[32];
        if (petEntry > 0 || x[28] > 0)
            petAt[ts - begin] = true;

        bool const hunter = x[5] == 3;
        // bots, alone, level 10 and up, not against players
        if (x[4] != 1 || x[16] <= 0 || (!hunter && x[5] != 9) || x[9] > 1 || x[7] < 10 || x[22] > 0)
            continue;

        Row r{};
        r.ts = ts;
        r.id = uint32_t(x[0]);
        r.guid = uint32_t(x[3]);
        r.group = uint8_t((hunter ? 0 : 2) + (x[7] > 80));
        r.stateStart = uint8_t(std::clamp(x[28], 0.0, double(STATES - 1)));
        r.stateEnd = uint8_t(std::clamp(x[29], 0.0, double(STATES - 1)));
        r.withPet = damagePet > 0;
        r.died = x[21] > 0;

        std::fill_n(r.value, METRICS, NAN);
        r.value[DEATHS] = r.died ? 1000 : 0;
        r.value[WITHOUT] = r.withPet ? 0 : 100;
        if (r.withPet && x[17] > 0)
            r.value[DEALT] = float(100 * damagePet / x[17]);
        if (r.withPet && damageTaken + petDamageTaken > 0)
            r.value[TAKEN] = float(100 * petDamageTaken / (damageTaken + petDamageTaken));
        if (petEntry > 0)
            r.value[PET_DEATHS] = float(1000 * x[30]);
        if (x[31] > 0)
            r.value[FIRST_HIT] = float(x[31] / 1000);
        if (petHealth > 0)
        {
            r.value[LOST] = float(100 * petDamageTaken / petHealth);
            r.value[HEALED] = float(100 * x[33] / petHealth);
        }
        rows.push_back(r);
    }

    // from which second on a run of the server counts; for every second the start of its run
    std::vector<bool> counts(end - begin);
    int64_t last = -RESTART_GAP - 1, started = 0, recorded = -1;
    for (int64_t t = 0; t < end - begin; ++t)
    {
        if (fightAt[t])
        {
            if (t - last > RESTART_GAP)
            {
                started = t;
                recorded = -1;
            }
            last = t;
        }

        if (petAt[t] && recorded < 0)
            recorded = t;

        counts[t] = recorded >= 0 && t >= started + WARM_UP;
    }

    std::sort(rows.begin(), rows.end(), [](Row const& a, Row const& b) { return a.id < b.id; });
    auto const sameId = [](Row const& a, Row const& b) { return a.id == b.id; };
    rows.erase(std::unique(rows.begin(), rows.end(), sameId), rows.end());
    std::erase_if(rows, [&](Row const& r) { return !counts[r.ts - begin]; });

    // side 0: the new time, side 1: the reference
    auto const sideOf = [&](Row const& r)
    {
        return r.ts >= from && r.ts < to ? 0 : r.ts >= refFrom && r.ts < refTo ? 1 : -1;
    };

    std::printf("4. PETS OF HUNTERS AND WARLOCKS (bots, alone, level 10 and up, not against players)\n");
    if (bad)
        std::printf("  %zu broken lines left out\n", bad);

    double all[GROUPS][2] = {}, both[2] = {};
    for (Row const& r : rows)
        if (int const s = sideOf(r); s >= 0)
        {
            all[r.group][s] += 1;
            both[s] += 1;
        }

    if (!both[0])
    {
        std::printf("  no pet numbers in this time: they need the pet columns of dc_bench_fight and a server that\n"
            "  fills them\n");
        return 0;
    }

    std::printf("  new:       %s - %s, %.0f fights\n", Time(from).c_str(), Time(to).c_str(), both[0]);
    std::printf("  reference: %s - %s, %.0f fights%s\n\n", Time(refFrom).c_str(), Time(refTo).c_str(), both[1],
        both[1] ? "" : " with pet numbers");

    std::printf("  %-36s %9s %8s %8s  | %9s %8s %8s\n", "Fights by what the pet did", "new", "share", "deaths",
        "reference", "share", "deaths");
    for (int g = 0; g < GROUPS; ++g)
    {
        Count with[2], without[STATES][2], endNoWay[2], endDead[2];
        for (Row const& r : rows)
        {
            int const s = r.group == g ? sideOf(r) : -1;
            if (s < 0)
                continue;

            if (r.withPet)
            {
                with[s].Add(r);
                continue;
            }

            without[r.stateStart][s].Add(r);
            if (r.stateStart == STATE_OUT && r.stateEnd == STATE_NO_WAY)
                endNoWay[s].Add(r);
            else if (r.stateStart == STATE_OUT && r.stateEnd == STATE_DEAD)
                endDead[s].Add(r);
        }

        std::printf("  %s\n", GROUP[g]);
        PrintCounts("pet dealt damage", with, all[g]);
        for (int state = 0; state < STATES; ++state)
        {
            PrintCounts((std::string("nothing: ") + STATE[state]).c_str(), without[state], all[g]);
            if (state == STATE_OUT)
            {
                PrintCounts("  of these at the end: no way", endNoWay, all[g]);
                PrintCounts("  of these at the end: dead", endDead, all[g]);
            }
        }
    }
    std::printf("  The state of a pet that dealt nothing is the one at the start of the fight.\n"
        "  deaths: of the owner, per 1,000 fights.\n\n");

    for (int g = 0; g < GROUPS; ++g)
        Compare(rows, g, sideOf, [](Row const& r) { return uint64_t(r.guid); }, "new", "reference");

    for (Rule const& rule : RULES)
    {
        if (!(mask & rule.bit))
            continue;

        std::printf("\n  HALF/HALF TEST, %s, since %s, without the first %d minutes of each hour\n", rule.what,
            Time(halfFrom).c_str(), int(SETTLE / 60));
        auto const halfOf = [&](Row const& r)
        {
            if (r.ts < halfFrom || r.ts >= to || r.ts % PERIOD < SETTLE)
                return -1;

            return int(InHalfWithoutRule(rule.bit, r.guid, uint32_t(r.ts / PERIOD)));
        };
        for (int g = 0; g < GROUPS; ++g)
            Compare(rows, g, halfOf, [](Row const& r) { return uint64_t(r.ts / PERIOD) << 32 | r.guid; }, "with rule",
                "without");
    }

    std::printf("  * mean over the fights in which the pet dealt damage, each fight counts the same.\n"
        "  +- is two standard errors, \"!\" = beyond 2.5, \"!!\" = beyond 4. One \"!\" per report is normal.\n"
        "  Levels and targets of the bots are not evened out here, other than in parts 1 and 2.\n");
    return 0;
}
