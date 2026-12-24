// World quests, unit test (see q_unit.py): the two staged scripts themselves, included here, against the rows of the stage.
#include "q_unit_core.h"
#include "BrokenIsles/WorldQuests/world_quests_broken_isles_dc.cpp"
#include "AddonExtension/dc_addon_world_quests.cpp"

namespace WQ = DarkChaos::WorldQuests;
namespace Op = DCAddon::Opcode::WorldQuests;
using DCAddon::JsonValue;

static int Checks = 0, Failed = 0, OldPopups = 0;
#define CHECK(what) do { ++Checks; if (!(what)) { ++Failed; std::cout << "  FAILED line " << __LINE__ << ": " #what "\n"; } } while (0)

void DCAddon::SendHeldQuestPopups(Player*) { ++OldPopups; }

// ---- the stage's rows -----------------------------------------------------------------------------------------------
static void AddQuest(uint32 id, uint32 flags, uint32 special, uint32 level, int32 sort, int32 money, int32 group, char const* title)
{
    auto q = std::make_unique<Quest>();
    q->id = id; q->flags = flags; q->special = special; q->minLevel = level; q->sort = sort; q->money = money; q->group = group; q->title = title;
    Objects.raw[id] = q.get();
    Objects.quests[id] = std::move(q);
}
static void AddGoal(uint32 id, int k, int32 target, uint32 n, char const* line)
{
    Objects.raw[id]->RequiredNpcOrGo[k] = target; Objects.raw[id]->RequiredNpcOrGoCount[k] = n; Objects.raw[id]->ObjectiveText[k] = line;
}
static void AddChoice(uint32 id, int k, uint32 item, uint32 n) { Objects.raw[id]->RewardChoiceItemId[k] = item; Objects.raw[id]->RewardChoiceItemCount[k] = n; }
static void AddReputation(uint32 id, int k, uint32 faction, int32 v) { Objects.raw[id]->RewardFactionId[k] = faction; Objects.raw[id]->RewardFactionValueId[k] = v; }
static void AddCondition(uint32 id, uint32 group, uint32 event, bool no) { Conditions.of[id].push_back({ CONDITION_ACTIVE_EVENT, event, no, group }); }
static void AddField(std::vector<Field> row) { WorldDatabase.fields.push_back(std::move(row)); }
static void AddCreature(uint32 id, char const* name) { Objects.creatures[id] = { name }; }
static void LoadRows()
{
#include "rows.inc"
}

// ---- the world of the test ------------------------------------------------------------------------------------------
constexpr int64 START = 1796101200;                                 // 2026-12-01 06:00 CET, the first event

static void Tick(int seconds = 1)
{
    for (int i = 0; i < seconds; ++i)
    {
        Now += 1s;
        for (uint16 e = WQ::FIRST_EVENT; e <= WQ::LAST_ASSAULT_EVENT; ++e)
            if (bool const on = EventMgr.events[e].isValid() && EventMgr.CheckOneGameEvent(e); on != EventMgr.active.contains(e))
            {
                if (on) EventMgr.active.insert(e); else EventMgr.active.erase(e);
                Hook<GameEventScript>(on ? GAMEEVENTHOOK_ON_START : GAMEEVENTHOOK_ON_STOP, [&](GameEventScript* s) { if (on) s->OnStart(e); else s->OnStop(e); });
            }
        Hook<WorldScript>(WORLDHOOK_ON_UPDATE, [](WorldScript* s) { s->OnUpdate(1000); });
    }
}
static void GoTo(int day, int seconds) { Now = Seconds(START + (15 + day) * 86400ll + seconds - 1); Tick(); }      // second time round

static Player* Join(uint64 guid)
{
    Player* p = new Player();
    p->guid.raw = guid; p->x = -9000; p->y = -9000;
    ObjectAccessor::All[p->guid] = p;
    Hook<PlayerScript>(PLAYERHOOK_ON_LOGIN, [&](PlayerScript* s) { s->OnPlayerLogin(p); });
    return p;
}
static void Logout(Player* p)
{
    Hook<PlayerScript>(PLAYERHOOK_ON_LOGOUT, [&](PlayerScript* s) { s->OnPlayerLogout(p); });
    ObjectAccessor::All.erase(p->guid);
}
static void Login(Player* p)
{
    ObjectAccessor::All[p->guid] = p;
    Hook<PlayerScript>(PLAYERHOOK_ON_LOGIN, [&](PlayerScript* s) { s->OnPlayerLogin(p); });
}
static void Client(Player* p, uint8 opcode, std::string const& json) { DCAddon::MessageRouter::Instance().handlers.at(opcode)(p, { json }); }
static std::vector<DCAddon::Sent> Take(Player* p, int opcode = -1)
{
    std::vector<DCAddon::Sent> out;
    for (auto const& m : DCAddon::Outbox)
    {
        CHECK(m.bytes <= DCAddon::MAX_SERVER_MSG_SIZE);
        if (m.to == p && (opcode < 0 || m.opcode == opcode))
            out.push_back(m);
    }
    DCAddon::Outbox.clear();
    return out;
}
static void Ask(Player* p) { Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":0}"); }
static void Stand(Player* p, WQ::WorldQuest const& q, float far = 0.0f, float up = 0.0f) { p->x = q.x + far; p->y = q.y; p->z = q.z + up; }
static bool Has(Player* p, uint32 id) { return WQ::IsInLog(p, id); }
static int Held(Player* p) { int n = 0; for (uint32 id : p->log) n += id && WQ::Find(id); return n; }
static void Finish(Player* p, uint32 id)
{
    Quest const* q = Objects.GetQuestTemplate(id);
    for (int k = 0; k < 4; ++k)
        for (uint32 n = 0; n < q->RequiredNpcOrGoCount[k]; ++n)
            p->Count(id, q->RequiredNpcOrGo[k]);
}
static void GiveUp(Player* p, uint32 id)
{
    p->status.erase(id);
    sScriptMgr->OnPlayerQuestAbandon(p, id);
    p->SetQuestSlot(p->FindQuestSlot(id), 0);
}
// a quest of the day (event), of the kind, whose field no other field of that day touches
static WQ::WorldQuest const& Pick(int day, int kind, int nth = 0)
{
    for (auto const& q : WQ::All())
        if (q.eventId == WQ::FIRST_EVENT + day && q.kind == kind)
        {
            bool alone = true;
            for (auto const& o : WQ::All())
                if (&o != &q && (o.eventId == q.eventId || o.eventId == q.nextEventId) && std::hypot(o.x - q.x, o.y - q.y) < 2.0f * (o.radius + q.radius) + 100.0f)
                    alone = false;
            if (alone && nth-- == 0)
                return q;
        }
    std::cout << "no such quest\n";
    std::exit(2);
}
static uint32 Num(JsonValue const& v) { CHECK(v.IsNumber()); return v.AsUInt32(); }

// ---- tests ----------------------------------------------------------------------------------------------------------
static void Loading()
{
    CHECK(WQ::All().size() == 150);
    CHECK(WQ::Weekly().size() == 3);
    CHECK(Errors == 0);
    CHECK(WorldDatabase.asked == 1);
    for (auto const& q : WQ::All())
    {
        CHECK(q.radius >= 90 && q.mapId == 1220 && q.players == (q.kind == 2 ? 3 : 1));
        CHECK(q.nextEventId == (q.eventId == WQ::LAST_EVENT ? WQ::FIRST_EVENT : q.eventId + 1));
        CHECK(WQ::Find(q.questId) == &q);
    }
    CHECK(!WQ::Find(0) && !WQ::Find(44175) && WQ::IsWeekly(44175) && !WQ::IsWeekly(0));
}

static std::size_t Lists()
{
    std::size_t biggest = 0, pages = 0;
    Player* p = Join(1);
    for (int day = 0; day < 15; ++day)
    {
        GoTo(day, 3600);
        DCAddon::Outbox.clear();
        std::set<uint32> seen;
        uint32 version = 0, off = 0, count = 0;
        for (bool last = false; !last;)
        {
            Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":" + std::to_string(off) + "}");
            auto const got = Take(p, Op::SMSG_LIST);
            CHECK(got.size() == 1);
            JsonValue const& m = got[0].body;
            biggest = std::max(biggest, got[0].bytes);
            ++count;
            CHECK(Num(m["off"]) == off && Num(m["total"]) == 10 && !m.HasKey("up") && !m.HasKey("lvl"));
            CHECK(!version || version == Num(m["v"]));
            version = Num(m["v"]);
            CHECK(version != 0 && Num(m["next"]) == 86400 - 3600);
            CHECK(m["q"].Size() > 0);
            for (JsonValue const& q : m["q"].AsArray())
            {
                uint32 const id = Num(q["q"]);
                CHECK(seen.insert(id).second);
                WQ::WorldQuest const* w = WQ::Find(id);
                CHECK(w && w->eventId == WQ::FIRST_EVENT + day);
                CHECK(Num(q["s"]) == 86400 - 3600 && Num(q["st"]) == 0 && Num(q["k"]) == w->kind && Num(q["m"]) == 1220);
                CHECK(q["o"].Size() >= 1 && q["o"].Size() == q["n"].Size() && !q["o"][std::size_t(0)].AsString().empty());
                CHECK(q["ch"].IsArray() && q["it"].IsArray() && q["rep"].Size() == 2 && Num(q["g"]) >= 388000);
                CHECK((w->kind == 0) == (q["ch"].Size() == 0));
                CHECK(std::fabs(q["x"].AsNumber() - w->x) <= 0.51 && std::fabs(q["r"].AsNumber() - w->radius) <= 0.51);
            }
            off += m["q"].Size();
            last = Num(m["done"]) == 1;
            CHECK(last == m.HasKey("wk") && !m.HasKey("as"));
            if (last)
                CHECK(Num(m["wk"]["need"]) == 15 && Num(m["wk"]["st"]) == 0 && m["wk"]["ch"].Size() == 6 && Num(m["wk"]["s"]) == 300000);
        }
        CHECK(seen.size() == 10);
        pages = std::max<std::size_t>(pages, count);

        Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":" + std::to_string(version) + ",\"off\":0}");
        auto const same = Take(p, Op::SMSG_LIST);
        CHECK(same.size() == 1 && Num(same[0].body["up"]) == 1 && same[0].body["st"].Size() == 10 && !same[0].body.HasKey("q") && same[0].body.HasKey("wk"));
        CHECK(Num(same[0].body["st"][std::size_t(0)][std::size_t(2)]) == 86400 - 3600);
    }
    // the longest: a whole day still in the log beside today's ten
    GoTo(3, 3600);
    for (auto const& q : WQ::All())
        if (q.eventId == WQ::FIRST_EVENT + 2)
            p->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(q.questId), nullptr);
    uint32 off = 0, count = 0;
    for (bool last = false; !last; ++count)
    {
        Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":" + std::to_string(off) + "}");
        auto const got = Take(p, Op::SMSG_LIST);
        CHECK(got.size() == 1 && Num(got[0].body["total"]) == 20);
        biggest = std::max(biggest, got[0].bytes);
        off += got[0].body["q"].Size();
        last = Num(got[0].body["done"]) == 1;
    }
    CHECK(off == 20);
    Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":4000000}");
    auto const beyond = Take(p, Op::SMSG_LIST);
    CHECK(beyond.size() == 1 && beyond[0].body["q"].Size() == 0 && Num(beyond[0].body["done"]) == 1);
    p->level = 240;
    Ask(p);
    CHECK(Num(Take(p, Op::SMSG_LIST).at(0).body["lvl"]) == 255);
    Logout(p);
    std::cout << "  lists of 15 days: at most " << pages << " pages, " << count << " with all of yesterday's in the log, biggest message " << biggest << " bytes\n";
    return biggest;
}

static void WhoCounts()
{
    GoTo(0, 3600);
    auto const& q = Pick(0, 0);
    Player* old = Join(10);                                         // a client without the window
    Stand(old, q);
    Player* bot = Join(11);
    bot->bot = true;
    Stand(bot, q);
    Ask(bot);
    Tick(3);
    CHECK(Held(old) == 0 && Held(bot) == 0 && DCAddon::Outbox.empty() && !WQ::HasWindow(bot) && !WQ::HasWindow(old));

    Player* p = Join(12);
    Ask(p);
    CHECK(WQ::HasWindow(p));
    auto const stays = [&](auto&& change, auto&& back) { change(); Tick(2); CHECK(Held(p) == 0); back(); };
    Stand(p, q);
    stays([&] { p->level = 254; }, [&] { p->level = 255; });
    stays([&] { p->alive = false; }, [&] { p->alive = true; });
    stays([&] { p->flight = true; }, [&] { p->flight = false; });
    stays([&] { p->map = 870; }, [&] { p->map = 1220; });
    stays([&] { p->daily.insert(q.questId); }, [&] { p->daily.clear(); });
    stays([&] { Stand(p, q, q.radius + 1); }, [&] { Stand(p, q); });
    stays([&] { Stand(p, q, 0, 81); }, [&] { });
    Take(p);
    Stand(p, q, q.radius - 1, 79);
    Tick();
    auto const got = Take(p);
    CHECK(Has(p, q.questId) && got.size() == 1 && got[0].opcode == Op::SMSG_ENTER && Num(got[0].body["q"]) == q.questId && !got[0].body.HasKey("full"));
    CHECK(Num(got[0].body["s"]) == 172800 - (Now.count() - START) % 86400);
    CHECK(std::ranges::count_if(p->log, [](uint32 id) { return WQ::IsWeekly(id); }) == 1);             // the weekly quest came along
    Tick(5);
    CHECK(Take(p).empty() && Held(p) == 1);
    for (Player* x : { old, bot, p })
        Logout(x);
}

static void Leaving()
{
    GoTo(0, 3600);
    auto const& q = Pick(0, 0);
    float const far = q.radius * 1.3f + 41.0f;
    Player* p = Join(20);
    Ask(p);
    Stand(p, q);
    Tick();
    CHECK(Has(p, q.questId));
    Take(p);
    Stand(p, q, far - 3);                                           // outside, but near
    Tick(300);
    CHECK(Has(p, q.questId));
    Stand(p, q, far);
    Tick(58);
    CHECK(Has(p, q.questId));
    Stand(p, q);                                                    // back in time: the clock starts anew
    Tick();
    Stand(p, q, far);
    Tick(60);
    CHECK(Has(p, q.questId));
    p->combat = true;
    Tick(30);
    CHECK(Has(p, q.questId) && Take(p).empty());
    p->combat = false;
    Tick();
    auto const got = Take(p);
    CHECK(!Has(p, q.questId) && !p->status.contains(q.questId) && got.size() == 1 && got[0].opcode == Op::SMSG_LEAVE && got[0].body["why"].AsString() == "left");
    Stand(p, q);
    Tick();
    CHECK(Has(p, q.questId));                                       // and again
    p->Count(q.questId, Objects.GetQuestTemplate(q.questId)->RequiredNpcOrGo[0]);
    Stand(p, q, far);
    p->map = 571;
    Tick(300);
    CHECK(Has(p, q.questId));                                       // something was done: it stays
    p->map = 1220;

    auto const& w = Pick(0, 1);                                     // one from a scout stays as well
    p->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(w.questId), nullptr);
    Stand(p, w);
    Tick();
    Stand(p, w, 3000);
    Tick(300);
    CHECK(Has(p, w.questId));
    Logout(p);

    Player* r = Join(21);                                           // given by its field, then a logout far away from it
    Ask(r);
    Stand(r, q);
    Tick();
    Stand(r, q, far);
    Tick(5);
    Logout(r);
    Tick(30);
    Login(r);
    Tick(100);
    CHECK(Has(r, q.questId));                                       // no window yet: nothing happens
    Ask(r);
    Tick();
    CHECK(!Has(r, q.questId));
    Logout(r);
}

static void GivenUpAndFull()
{
    GoTo(0, 3600);
    auto const& q = Pick(0, 0);
    Player* p = Join(30);
    Ask(p);
    Stand(p, q);
    Tick();
    uint32 const week = *std::ranges::find_if(p->log, [](uint32 id) { return WQ::IsWeekly(id); });
    GiveUp(p, q.questId);
    GiveUp(p, week);
    Tick(120);
    CHECK(!Has(p, q.questId));
    Stand(p, q, q.radius + 5);
    Tick();
    Stand(p, q);
    Tick();
    CHECK(Has(p, q.questId) && !Has(p, week));                      // the weekly one not again in this session
    Logout(p);

    Player* f = Join(31);
    for (uint32& slot : f->log)
        slot = 1000 + uint32(&slot - f->log.data());
    Ask(f);
    Take(f);
    Stand(f, q);
    Tick(10);
    auto got = Take(f);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_ENTER && Num(got[0].body["full"]) == 1 && Num(got[0].body["q"]) == q.questId);
    Stand(f, q, q.radius + 5);
    Tick();
    Stand(f, q);
    Tick(3);
    CHECK(Take(f).size() == 1);                                     // once per visit
    f->log[7] = 0;
    Tick();
    CHECK(Has(f, q.questId) && Take(f).size() == 1);
    Logout(f);
}

static void Rewards()
{
    GoTo(0, 3600);
    auto const& q = Pick(0, 0);
    auto const& w = Pick(0, 1);
    Quest const* wanted = Objects.GetQuestTemplate(w.questId);
    Player* p = Join(40);
    Ask(p);
    Stand(p, q);
    Tick();
    Take(p);
    Finish(p, q.questId);
    CHECK(p->money == 0);
    Tick();
    auto got = Take(p);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_DONE && Num(got[0].body["g"]) == 388000 && p->money == 388000 && got[0].body["it"].Size() == 0);
    CHECK(got[0].body["rep"].Size() == 2 && Num(got[0].body["rep"][std::size_t(0)][std::size_t(1)]) == 275 && Num(got[0].body["wk"]["have"]) == 1);
    CHECK(!Has(p, q.questId) && p->daily.contains(q.questId));
    Tick(5);
    CHECK(!Has(p, q.questId) && Take(p).empty());                   // done today, still standing there

    Stand(p, w);
    Tick();
    CHECK(Num(Take(p).at(0).body["q"]) == w.questId);
    auto const complete = [&](std::string const& json) { Client(p, Op::CMSG_COMPLETE, json); };
    std::string const id = "{\"q\":" + std::to_string(w.questId);
    complete(id + ",\"c\":0}");                                     // not finished yet
    CHECK(Take(p).empty() && Has(p, w.questId));
    Finish(p, w.questId);
    Tick(10);
    got = Take(p);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_CHOOSE && got[0].body["ch"].Size() == 6);
    CHECK(Num(got[0].body["ch"][std::size_t(2)][std::size_t(0)]) == wanted->RewardChoiceItemId[2]);
    for (char const* bad : { ",\"c\":6}", ",\"c\":-1}", ",\"c\":1.5}", ",\"c\":\"1\"}", ",\"c\":1e300}", ",\"c\":4294967296}", ",\"c\":[1]}" })
        complete(id + bad);
    for (char const* bad : { "", "[]", "7", "{}", "{\"q\":0,\"c\":0}", "{\"q\":44175,\"c\":0}", "{\"q\":99999999,\"c\":0}", "{\"q\":-5}", "{\"c\":1}", "{\"q\":null}" })
        complete(bad);
    CHECK(Take(p).empty() && Has(p, w.questId) && p->items.empty());
    Ask(p);                                                         // after a /reload the client has to hear it again
    Tick(3);
    CHECK(Take(p, Op::SMSG_CHOOSE).size() == 1);
    p->bagsFull = true;
    complete(id + ",\"c\":2}");
    got = Take(p);
    CHECK(got.size() == 2 && got[0].opcode == Op::SMSG_ERROR && !got[0].body["e"].AsString().empty() && got[1].opcode == Op::SMSG_CHOOSE && Has(p, w.questId));
    p->bagsFull = false;
    complete(id + ",\"c\":2}");
    got = Take(p);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_DONE && p->items == std::vector<uint32>{ wanted->RewardChoiceItemId[2] });
    CHECK(got[0].body["it"].Size() == 1 && Num(got[0].body["it"][std::size_t(0)][std::size_t(0)]) == p->items[0] && Num(got[0].body["wk"]["have"]) == 2);
    complete(id + ",\"c\":2}");                                     // a second click
    CHECK(Take(p).empty() && p->items.size() == 1);

    Player* limit = Join(41);                                       // 25 dailies today: said once a minute, not every second
    limit->refuses = true;
    Ask(limit);
    Stand(limit, q);
    Tick();
    Finish(limit, q.questId);
    Take(limit);
    Tick(59);
    CHECK(Take(limit).size() == 1 && Has(limit, q.questId));
    limit->refuses = false;
    Tick(10);
    CHECK(Take(limit, Op::SMSG_DONE).size() == 1);

    Player* nobody = Join(42);                                      // never asked for the list: the request is not for it
    nobody->AddQuestAndCheckCompletion(wanted, nullptr);
    Finish(nobody, w.questId);
    Client(nobody, Op::CMSG_COMPLETE, id + ",\"c\":0}");
    CHECK(Take(nobody).empty() && nobody->items.empty());
    for (Player* x : { p, limit, nobody })
        Logout(x);
}

static void WeeklyQuest()
{
    GoTo(0, 3600);
    Player* p = Join(50);
    Ask(p);
    auto const& q = Pick(0, 0);
    Stand(p, q);
    Tick();
    uint32 const week = *std::ranges::find_if(p->log, [](uint32 id) { return WQ::IsWeekly(id); });
    Stand(p, q, 5000);
    for (int i = 0; i < 15; ++i)
        p->KilledMonsterCredit(WQ::NPC_WORLD_QUEST_FINISHED);
    Take(p);
    Tick(5);
    auto got = Take(p);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_CHOOSE && Num(got[0].body["q"]) == week);
    Client(p, Op::CMSG_COMPLETE, "{\"q\":" + std::to_string(week) + ",\"c\":5}");
    got = Take(p);
    CHECK(got.size() == 1 && got[0].opcode == Op::SMSG_DONE && Num(got[0].body["wk"]["st"]) == 3 && Num(got[0].body["wk"]["have"]) == 15 && p->weekly.contains(week));
    Tick(120);
    GoTo(6, 3600);                                                  // another of the three is offered: not a second one in the same week
    auto const& later = Pick(6, 0);
    Stand(p, later);
    Tick();
    CHECK(Has(p, later.questId) && std::ranges::count_if(p->log, [](uint32 id) { return WQ::IsWeekly(id); }) == 0);
    Logout(p);
}

static void RoundChange()
{
    GoTo(0, 86400 - 100);                                           // 5:58
    auto const& q = Pick(0, 0);
    auto const& w = Pick(0, 1);
    Player* p = Join(60);
    Player* old = Join(61);
    Ask(p);
    uint32 const before = Num(Take(p).at(0).body["v"]);
    for (Player* x : { p, old })
    {
        x->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(q.questId), nullptr);
        x->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(w.questId), nullptr);
        Finish(x, w.questId);
    }
    Tick(99);
    CHECK(Take(p, Op::SMSG_CHANGED).empty());
    Tick(4);
    CHECK(Take(p, Op::SMSG_CHANGED).empty());
    Tick(20);
    CHECK(Take(p).size() == 1);                                     // once, a few seconds after the change
    Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":" + std::to_string(before) + ",\"off\":0}");
    auto got = Take(p, Op::SMSG_LIST);
    CHECK(got.size() == 1 && Num(got[0].body["total"]) == 12 && Num(got[0].body["v"]) != before && !got[0].body.HasKey("up"));
    JsonValue const& first = got[0].body["q"][std::size_t(0)];      // yesterday's come first, a day left
    CHECK((Num(first["q"]) == q.questId || Num(first["q"]) == w.questId) && Num(first["s"]) > 86300 && Num(first["s"]) <= 86400);
    ChatLines.clear();
    GoTo(1, 86400 - 2);
    Take(p);
    Tick(3);
    got = Take(p, Op::SMSG_LEAVE);
    CHECK(got.size() == 1 && got[0].body["why"].AsString() == "over" && Num(got[0].body["q"]) == q.questId);
    CHECK(!Has(p, q.questId) && !Has(old, q.questId) && Has(p, w.questId) && Has(old, w.questId));
    CHECK(ChatLines.size() == 1);                                   // the player without the window reads it in the chat
    Ask(p);
    got = Take(p, Op::SMSG_LIST);
    CHECK(Num(got[0].body["total"]) == 11);                         // the finished one still waits for its choice
    CHECK(Num(got[0].body["q"][std::size_t(0)]["st"]) == 2 && Num(got[0].body["q"][std::size_t(0)]["s"]) == 0);

    Player* away = Join(62);                                        // logged out over the change
    away->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(q.questId), nullptr);
    Logout(away);
    ChatLines.clear();
    Login(away);
    CHECK(!Has(away, q.questId) && ChatLines.size() == 1);
    for (Player* x : { p, old, away })
        Logout(x);
}

static void OldPopup()
{
    GoTo(0, 3600);
    auto const& w = Pick(0, 1);
    Player* old = Join(70);
    Player* p = Join(71);
    OldPopups = 0;
    CHECK(WQ::HoldPopup(old, w.questId) && WQ::HoldPopup(p, w.questId));
    CHECK(!WQ::HoldPopup(old, 12345));                              // no world quest: at once, as before
    Tick(3);
    Ask(p);
    Tick(5);
    CHECK(OldPopups == 0);
    Tick(5);
    CHECK(OldPopups == 1);                                          // only the client that has no window
    Tick(30);
    CHECK(OldPopups == 1 && WQ::HoldPopup(p, w.questId));
    Tick(30);
    CHECK(OldPopups == 1);
    Logout(old);
    Logout(p);
}

static void Switches()
{
    GoTo(0, 3600);
    auto const reload = [] { Hook<WorldScript>(WORLDHOOK_ON_AFTER_CONFIG_LOAD, [](WorldScript* s) { s->OnAfterConfigLoad(true); }); };
    auto const& q = Pick(0, 0);
    CHECK(DCAddon::MessageRouter::Instance().enabled);
    Settings.set["DC.WorldQuests.AutoTake"] = false;
    reload();
    Player* p = Join(80);
    Ask(p);
    Stand(p, q);
    Take(p);
    Tick(5);
    CHECK(Held(p) == 0 && Take(p).empty());
    p->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(q.questId), nullptr);
    Finish(p, q.questId);
    Tick();
    CHECK(Take(p, Op::SMSG_DONE).size() == 1);                      // the rest works without it
    Settings.set["DC.WorldQuests.Enable"] = false;
    reload();
    CHECK(!DCAddon::MessageRouter::Instance().enabled && !WQ::HasWindow(p) && !WQ::HoldPopup(p, q.questId));
    p->daily.clear();
    Ask(p);
    Tick(20);
    CHECK(Take(p).empty() && Held(p) == 0);
    Settings.set.clear();
    reload();
    Ask(p);
    Tick();
    CHECK(Held(p) == 1);
    Logout(p);
}

// 25 other dailies done today: the world quests are not on that list
static void TwentyFive()
{
    GoTo(0, 3600);
    auto const& q = Pick(0, 0);
    Player* p = Join(90);
    for (uint32 id = 1; id <= MAX_DAILY; ++id)
        p->slots.insert(id);
    Ask(p);
    Stand(p, q);
    Tick();
    CHECK(Has(p, q.questId));
    Finish(p, q.questId);
    Take(p);
    Tick();
    CHECK(Take(p, Op::SMSG_DONE).size() == 1 && p->slots.size() == MAX_DAILY && p->daily.contains(q.questId));
    Logout(p);
}

// ---- a made-up Legion Assault ---------------------------------------------------------------------------------------
enum { RAID = 900001, ELITE = 900002, BATTLE = 900003, WRAPPER = 900004, OTHER = 900005, COUNTED = 8650001 };
struct AssaultScript : PlayerScript                                 // as the assault's own scripts will do it
{
    AssaultScript() : PlayerScript("assault", { PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST }) { }
    void OnPlayerCompleteQuest(Player* p, Quest const* q) override
    {
        if (q->id != RAID && q->id != ELITE)
            return;
        if (Quest const* wrapper = Objects.GetQuestTemplate(WRAPPER); p->CanTakeQuest(wrapper, false))
            p->AddQuestAndCheckCompletion(wrapper, nullptr);
        p->KilledMonsterCredit(COUNTED);
    }
};

static void Assaults()
{
    int64 const first = START + 40 * 86400ll + 4 * 3600;            // 10:00 of a day whose quests are those of day 10
    for (auto [id, event, kind, title] : { std::tuple(RAID, 247, 3, "Raiders"), std::tuple(ELITE, 247, 4, "A Commander"), std::tuple(BATTLE, 247, 5, "The Battle"),
                                           std::tuple(WRAPPER, 247, 6, "Assault on Azsuna"), std::tuple(OTHER, 248, 6, "Assault on Val'sharah") })
    {
        AddQuest(id, 8, 0, 255, event == 247 ? 7334 : 7558, 100000 * kind, 0, title);
        AddCondition(id, 0, event, false);
        AddGoal(id, 0, kind == 6 ? COUNTED : 8650000 + id, kind == 6 ? 2 : 1, "Things done");
        AddReputation(id, 0, 1828, 5);
        if (kind == 4 || kind == 6)
            for (int k = 0; k < 6; ++k)
                AddChoice(id, k, 7000 + k, 1);
        float const at = -5000.0f - 1000.0f * kind;
        AddField({ { double(id) }, { double(kind) }, { 1220 }, { at }, { at }, { 10 }, { kind == 6 ? 0.0 : 100.0 }, { kind == 3 ? 1.0 : 3.0 } });
    }
    Objects.raw[BATTLE]->after = WRAPPER;
    EventMgr.events[247] = { first, START + 4000 * 86400ll, 74 * 60, 360 };
    EventMgr.events[248] = { first + 18 * 3600 + 1800, START + 4000 * 86400ll, 74 * 60, 360 };
    new AssaultScript();
    Errors = 0;
    Hook<WorldScript>(WORLDHOOK_ON_STARTUP, [](WorldScript* s) { s->OnStartup(); });
    CHECK(Errors == 0 && WQ::All().size() == 155 && WQ::Find(RAID)->kind == WQ::KIND_ASSAULT_FIELD && WQ::IsAssault(*WQ::Find(OTHER)));

    Now = Seconds(first - 601);
    Tick();                                                         // ten minutes before
    Player* p = Join(100);
    Player* plain = Join(101);                                      // no window
    Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":0}");
    auto const page = [&](Player* who) { JsonValue out; uint32 off = 0; std::map<uint32, JsonValue> seen;
        for (bool last = false; !last;)
        {
            Take(who);
            Client(who, Op::CMSG_REQUEST_LIST, "{\"v\":0,\"off\":" + std::to_string(off) + "}");
            out = Take(who, Op::SMSG_LIST).at(0).body;
            for (JsonValue const& q : out["q"].AsArray())
                seen[Num(q["q"])] = q;
            off += out["q"].Size();
            last = Num(out["done"]) == 1;
            CHECK(last == out.HasKey("as") && Num(out["next"]) > 0 && Num(out["next"]) <= 86400);
        }
        return std::pair(out, seen); };
    auto [list, seen] = page(p);
    CHECK(Num(list["as"]["a"]) == 0 && Num(list["as"]["s"]) == 0 && !list["as"].HasKey("q") && seen.size() == 10);
    CHECK(Num(list["as"]["nx"][std::size_t(0)]) == 7334 && Num(list["as"]["nx"][std::size_t(1)]) == 600);

    Tick(610);                                                      // it has begun, five seconds later everybody hears it
    CHECK(Take(p, Op::SMSG_CHANGED).size() == 1);
    std::tie(list, seen) = page(p);
    CHECK(seen.size() == 12 && seen.contains(RAID) && seen.contains(ELITE));    // neither the battle nor the assault itself
    int64 const left = first + 6 * 3600 - Now.count();
    CHECK(Num(seen[RAID]["s"]) == left && Num(seen[RAID]["k"]) == 3 && Num(seen[RAID]["st"]) == 0 && Num(seen[ELITE]["p"]) == 3);
    JsonValue as = list["as"];
    CHECK(Num(as["a"]) == 7334 && Num(as["s"]) == left && Num(as["q"]) == WRAPPER && Num(as["have"]) == 0 && Num(as["need"]) == 2 && Num(as["st"]) == 0);
    CHECK(as["ch"].Size() == 6 && Num(as["g"]) == 600000 && as["t"].AsString() == "Assault on Azsuna");
    CHECK(Num(as["nx"][std::size_t(0)]) == 7558 && Num(as["nx"][std::size_t(1)]) == first + 18 * 3600 + 1800 - Now.count());

    Stand(p, *WQ::Find(RAID));
    Tick();
    auto got = Take(p, Op::SMSG_ENTER);
    CHECK(got.size() == 1 && Num(got[0].body["q"]) == RAID && Num(got[0].body["s"]) == left - 1);
    Finish(p, RAID);
    Tick();
    got = Take(p, Op::SMSG_DONE);
    CHECK(got.size() == 1 && Num(got[0].body["as"]["have"]) == 1 && Num(got[0].body["as"]["st"]) == 1 && Num(got[0].body["wk"]["have"]) == 1);
    CHECK(Num(got[0].body["rep"][std::size_t(0)][std::size_t(1)]) == 275);
    Tick(3);
    CHECK(!Has(p, RAID) && Has(p, WRAPPER) && p->slots.empty() && p->daily.empty() && p->IsQuestRewarded(RAID));

    Stand(p, *WQ::Find(BATTLE));                                    // too early for it
    Tick(3);
    CHECK(!Has(p, BATTLE));
    Stand(p, *WQ::Find(ELITE));
    Tick();
    Finish(p, ELITE);
    Take(p);
    Tick();
    got = Take(p, Op::SMSG_CHOOSE);
    CHECK(got.size() == 1 && Num(got[0].body["q"]) == ELITE);
    Client(p, Op::CMSG_COMPLETE, "{\"q\":" + std::to_string(ELITE) + ",\"c\":2}");
    got = Take(p, Op::SMSG_DONE);
    CHECK(got.size() == 1 && Num(got[0].body["as"]["have"]) == 2 && Num(got[0].body["as"]["st"]) == 2 && Num(got[0].body["wk"]["have"]) == 2);
    Tick();
    got = Take(p, Op::SMSG_CHOOSE);
    CHECK(got.size() == 1 && Num(got[0].body["q"]) == WRAPPER);
    Client(p, Op::CMSG_COMPLETE, "{\"q\":" + std::to_string(WRAPPER) + ",\"c\":0}");
    got = Take(p, Op::SMSG_DONE);
    CHECK(got.size() == 1 && Num(got[0].body["as"]["st"]) == 3 && Num(got[0].body["as"]["have"]) == 2 && Num(got[0].body["wk"]["have"]) == 2);    // not a world quest
    std::tie(list, seen) = page(p);
    CHECK(seen.size() == 13 && Num(seen[BATTLE]["st"]) == 0 && Num(seen[RAID]["st"]) == 3 && !seen.contains(WRAPPER));
    Stand(p, *WQ::Find(BATTLE));
    Tick();
    CHECK(Has(p, BATTLE));
    Finish(p, BATTLE);
    Tick();
    CHECK(Num(Take(p, Op::SMSG_DONE).at(0).body["wk"]["have"]) == 3);
    std::tie(list, seen) = page(p);
    CHECK(Num(seen[BATTLE]["st"]) == 3);
    Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":" + std::to_string(Num(list["v"])) + ",\"off\":0}");
    got = Take(p, Op::SMSG_LIST);
    CHECK(Num(got.at(0).body["up"]) == 1 && got[0].body["st"].Size() == 13 && Num(got[0].body["as"]["st"]) == 3);

    Player* late = Join(102);                                       // the assault ends over an unfinished quest
    Ask(late);
    Stand(late, *WQ::Find(RAID));
    Tick();
    CHECK(Has(late, RAID));
    plain->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(ELITE), nullptr);
    plain->AddQuestAndCheckCompletion(Objects.GetQuestTemplate(WRAPPER), nullptr);
    Now = Seconds(first + 6 * 3600 - 3);
    Take(late);
    ChatLines.clear();
    Tick(10);
    auto const said = Take(late);
    CHECK(!Has(late, RAID) && std::ranges::any_of(said, [](auto const& m) { return m.opcode == Op::SMSG_LEAVE && m.body["why"].AsString() == "over"; }));
    CHECK(std::ranges::any_of(said, [](auto const& m) { return m.opcode == Op::SMSG_CHANGED; }));
    CHECK(!Has(plain, ELITE) && !Has(plain, WRAPPER) && ChatLines.size() == 2 && ChatLines[0].starts_with("The Legion Assault is over"));
    std::tie(list, seen) = page(p);
    CHECK(seen.size() == 10 && Num(list["as"]["a"]) == 0 && Num(list["as"]["nx"][std::size_t(0)]) == 7558);
    for (Player* x : { p, plain, late })
        Logout(x);
}

int main()
{
    LoadRows();
    EventMgr.events.resize(WQ::LAST_ASSAULT_EVENT + 1);
    for (int d = 0; d < 15; ++d)
        EventMgr.events[WQ::FIRST_EVENT + d] = { START + d * 86400ll, START + 4000 * 86400ll, 15 * 1440, 2880 };
    AddSC_world_quests_broken_isles_dc();
    AddSC_dc_addon_world_quests();
    Hook<WorldScript>(WORLDHOOK_ON_STARTUP, [](WorldScript* s) { s->OnStartup(); });

    Loading();
    Lists();
    WhoCounts();
    Leaving();
    GivenUpAndFull();
    Rewards();
    WeeklyQuest();
    RoundChange();
    OldPopup();
    Switches();
    TwentyFive();
    Assaults();
    std::cout << "  " << Checks << " checks, " << Failed << " failed\n";
    return Failed ? 1 : 0;
}
