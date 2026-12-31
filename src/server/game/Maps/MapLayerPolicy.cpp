/*
 * Dark Chaos - the rules for the layers of a continent as functions without a world (MapLayerPolicy.h)
 */

#include "MapLayerPolicy.h"
#include "Errors.h"
#include "MapLayer.h"
#include "Optional.h"
#include "StringConvert.h"
#include "Tokenize.h"
#include <algorithm>
#include <array>
#include <numeric>

namespace
{
    void AddError(std::string& errors, std::string_view part)
    {
        errors.append(errors.empty() ? "" : ", ").append(part);
    }

    uint32 CountAll(std::vector<DarkChaos::MapLayer::Population> const& layers)
    {
        return std::accumulate(layers.begin(), layers.end(), 0u,
            [](uint32 sum, DarkChaos::MapLayer::Population const& layer) { return sum + layer.All(); });
    }
}

void DarkChaos::MapLayer::SlowWatch::AddMinute(float tick, float slowest, float others, float limit)
{
    // Every map is slow during a backup or a build, and one more layer would only add work then.
    constexpr float GENERAL_SLOWNESS = 1.5f;
    constexpr float USUAL_MINUTES = 30.0f;
    bool const isGeneral = _usualOthers > 0.0f && others > _usualOthers * GENERAL_SLOWNESS;
    _usualOthers = _usualOthers > 0.0f ? _usualOthers + (others - _usualOthers) / USUAL_MINUTES : others;

    // While another map is slower, the server does not get faster by this one.
    constexpr float NEARLY = 0.9f;
    bool const isSlow = limit > 0.0f && tick >= limit && tick >= slowest * NEARLY && !isGeneral;
    _minutes = isSlow ? _minutes + 1 : 0;
}

DarkChaos::MapLayer::Change DarkChaos::MapLayer::GetWantedChange(std::vector<Population> const& layers,
    uint32 maxLayers, Limits const& limits)
{
    uint32 const active = layers.size();
    uint32 const all = CountAll(layers);
    uint32 const realPlayers = std::accumulate(layers.begin(), layers.end(), 0u,
        [](uint32 sum, Population const& layer) { return sum + layer.realPlayers; });

    if (active < maxLayers)
    {
        if (all >= active * limits.hardMax || realPlayers > active * limits.realPlayers)
            return Change::OpenNow;

        if (all > active * limits.openAt)
            return Change::Open;
    }

    if (active > 1 && all <= (active - 1) * limits.target)
        return Change::Close;

    return Change::None;
}

uint32 DarkChaos::MapLayer::ChooseForBot(std::vector<uint32> const& players, uint32 except)
{
    uint32 best = except == 0 && players.size() > 1 ? 1 : 0;
    for (uint32 layer = best + 1; layer < players.size(); ++layer)
        if (layer != except && players[layer] < players[best])
            best = layer;

    return best;
}

uint32 DarkChaos::MapLayer::ChooseForRealPlayer(std::vector<Population> const& layers, Limits const& limits)
{
    // Few players who do not need all the layers stay together.
    uint32 const all = CountAll(layers);
    uint32 limit = limits.realPlayers;
    if (all > (layers.size() - 1) * limits.target)
        limit = std::min(limit, GetGoal(all, layers.size()));

    auto const itr = std::ranges::find_if(layers,
        [limit](Population const& layer) { return layer.realPlayers < limit; });
    if (itr != layers.end())
        return std::distance(layers.begin(), itr);

    return std::distance(layers.begin(), std::ranges::min_element(layers, {}, &Population::realPlayers));
}

uint32 DarkChaos::MapLayer::GetGoal(uint32 allPlayers, uint32 activeLayers)
{
    return (allPlayers + activeLayers - 1) / activeLayers;
}

uint32 DarkChaos::MapLayer::ChooseGroupLayer(std::vector<Member> const& members)
{
    ASSERT(!members.empty());

    std::array<uint32, MAX_LAYERS> realPlayers{};
    Optional<uint32> leaderLayer;
    bool isLeaderReal = false;
    for (Member const& member : members)
    {
        if (member.isRealPlayer)
            ++realPlayers[member.layer];

        if (member.isLeader)
        {
            leaderLayer = member.layer;
            isLeaderReal = member.isRealPlayer;
        }
    }

    auto const most = std::ranges::max_element(realPlayers); // the lowest one of equals
    if (!*most)
        return leaderLayer.value_or(members.front().layer);

    // A bot that leads decides nothing for people.
    if (isLeaderReal && realPlayers[*leaderLayer] == *most)
        return *leaderLayer;

    return std::distance(realPlayers.begin(), most);
}

Minutes DarkChaos::MapLayer::GetHopWait(std::vector<uint32> const& steps, uint32 hops)
{
    if (!hops || steps.empty())
        return 0min;

    return Minutes(steps[std::min<std::size_t>(hops, steps.size()) - 1]);
}

std::vector<std::size_t> DarkChaos::MapLayer::PickEvenly(std::size_t candidates, std::size_t count)
{
    count = std::min(count, candidates);
    std::vector<std::size_t> picked(count);
    for (std::size_t i = 0; i < count; ++i)
        picked[i] = i * candidates / count;

    return picked;
}

std::map<uint32, DarkChaos::MapLayer::Limits> DarkChaos::MapLayer::ParseLimits(std::string_view text,
    Limits const& defaults, std::string& errors)
{
    std::map<uint32, Limits> maps;
    for (std::string_view part : Acore::Tokenize(text, ',', false))
    {
        std::vector<Optional<uint32>> numbers;
        for (std::string_view number : Acore::Tokenize(part, ':', true))
            numbers.push_back(Acore::StringTo<uint32>(number.substr(std::min(number.find_first_not_of(' '),
                number.size()))));

        // A layer that is emptied down to more than it opens at, or takes, would open and close for ever.
        if (numbers.size() != 3 || !numbers[0] || !numbers[1] || !numbers[2] || !*numbers[2] ||
            *numbers[2] > *numbers[1] || *numbers[2] > defaults.realPlayers)
        {
            AddError(errors, part);
            continue;
        }

        Limits limits = defaults;
        limits.openAt = *numbers[1];
        limits.target = *numbers[2];
        limits.hardMax = uint64(limits.openAt) * defaults.hardMax / std::max<uint32>(defaults.openAt, 1);
        if (!maps.emplace(*numbers[0], limits).second)
            AddError(errors, part);
    }

    return maps;
}

std::vector<uint32> DarkChaos::MapLayer::ParseNumbers(std::string_view text, std::string& errors)
{
    std::vector<uint32> numbers;
    for (std::string_view part : Acore::Tokenize(text, ',', false))
    {
        std::string_view const number = part.substr(std::min(part.find_first_not_of(' '), part.size()));
        if (Optional<uint32> const value = Acore::StringTo<uint32>(number))
            numbers.push_back(*value);
        else
            AddError(errors, part);
    }

    return numbers;
}
