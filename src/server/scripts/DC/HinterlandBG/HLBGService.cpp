#include "HLBGService.h"

#include "DC/CrossSystem/CrossSystemSeasonHelper.h"
#include "BattlegroundHLBG.h"
#include "Battlegrounds/BattlegroundMgr.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "hlbg_constants.h"
#include "hlbg_rating.h"
#include "Log.h"
#include "Player.h"

#include <array>

namespace
{
    constexpr std::size_t HLBGRecentWinnerLimit = 10;
}

HLBGService& HLBGService::Instance()
{
    static HLBGService instance;
    return instance;
}

HLBGService::HLBGService()
{
    ReloadConfig();
    LoadRecentWinners();
}

BattlegroundHLBG* HLBGService::GetActiveBattleground(Player* preferredPlayer) const
{
    if (preferredPlayer)
    {
        if (Battleground* battleground = preferredPlayer->GetBattleground())
        {
            if (battleground->GetBgTypeID(true) == BATTLEGROUND_HLBG)
                return dynamic_cast<BattlegroundHLBG*>(battleground);
        }
    }

    BattlegroundHLBG* selected = nullptr;
    for (Battleground const* battleground : sBattlegroundMgr->GetActiveBattlegrounds())
    {
        if (!battleground || battleground->GetBgTypeID(true) != BATTLEGROUND_HLBG)
            continue;

        auto* hlbg = const_cast<BattlegroundHLBG*>(
            dynamic_cast<BattlegroundHLBG const*>(battleground));
        if (!hlbg)
            continue;

        if (!selected || hlbg->GetStatus() == STATUS_IN_PROGRESS)
            selected = hlbg;

        if (hlbg->GetStatus() == STATUS_IN_PROGRESS)
            break;
    }

    return selected;
}

void HLBGService::ReloadConfig()
{
    if (!sConfigMgr)
        return;

    std::lock_guard<std::mutex> lock(_mutex);
    _statsIncludeManualResets = sConfigMgr->GetOption<bool>(
        "HinterlandBG.Stats.IncludeManual", _statsIncludeManualResets);
}

uint32 HLBGService::GetSeason() const
{
    // Not kept here: the season can change while the server runs, and the shared helper caches it.
    return DarkChaos::GetActiveSeasonId();
}

bool HLBGService::GetStatsIncludeManualResets() const
{
    std::lock_guard<std::mutex> lock(_mutex);
    return _statsIncludeManualResets;
}

void HLBGService::SetStatsIncludeManualResets(bool include)
{
    std::lock_guard<std::mutex> lock(_mutex);
    _statsIncludeManualResets = include;
}

std::vector<TeamId> HLBGService::GetRecentWinners(std::size_t maxCount) const
{
    std::vector<TeamId> winners;
    std::lock_guard<std::mutex> lock(_mutex);
    maxCount = std::min(maxCount, _recentWinners.size());
    winners.reserve(maxCount);
    for (std::size_t index = 0; index < maxCount; ++index)
        winners.push_back(_recentWinners[index]);
    return winners;
}

TeamId HLBGService::GetLastWinnerTeamId() const
{
    std::lock_guard<std::mutex> lock(_mutex);
    return _recentWinners.empty() ? TEAM_NEUTRAL : _recentWinners.front();
}

void HLBGService::LoadRecentWinners()
{
    QueryResult result = CharacterDatabase.Query(
        "SELECT winner_tid FROM dc_hlbg_winner_history "
        "WHERE winner_tid IN ({}, {}) ORDER BY id DESC LIMIT {}",
        uint8(TEAM_ALLIANCE), uint8(TEAM_HORDE), HLBGRecentWinnerLimit);

    if (!result)
        return;

    std::lock_guard<std::mutex> lock(_mutex);
    _recentWinners.clear();
    do
    {
        TeamId winnerTeamId = static_cast<TeamId>(result->Fetch()[0].Get<uint8>());
        if (winnerTeamId == TEAM_ALLIANCE || winnerTeamId == TEAM_HORDE)
            _recentWinners.push_back(winnerTeamId);
    }
    while (result->NextRow());
}

void HLBGService::RecordWinner(TeamId winnerTeamId, uint32 mapId,
    uint32 allianceScore, uint32 hordeScore, char const* reason,
    uint8 affixCodePrimary, uint8 affixCodeSecondary,
    uint8 affixCodeTertiary, uint32 weatherType, float weatherIntensity,
    uint32 durationSeconds, std::vector<HLBGMatchParticipant> const& participants)
{
    RecordResult(winnerTeamId, mapId, allianceScore, hordeScore, reason,
        affixCodePrimary, affixCodeSecondary, affixCodeTertiary,
        weatherType, weatherIntensity, durationSeconds, participants);
}

void HLBGService::RecordManualReset(uint32 mapId, uint32 allianceScore,
    uint32 hordeScore, uint8 affixCodePrimary, uint8 affixCodeSecondary,
    uint8 affixCodeTertiary, uint32 weatherType,
    float weatherIntensity, uint32 durationSeconds)
{
    // A manual reset has no winner and no meaningful per-player result, so it
    // records the match row only.
    RecordResult(TEAM_NEUTRAL, mapId, allianceScore, hordeScore, "manual",
        affixCodePrimary, affixCodeSecondary, affixCodeTertiary,
        weatherType, weatherIntensity, durationSeconds, {});
}

void HLBGService::RecordResult(TeamId winnerTeamId, uint32 mapId,
    uint32 allianceScore, uint32 hordeScore, char const* reason,
    uint8 affixCodePrimary, uint8 affixCodeSecondary,
    uint8 affixCodeTertiary, uint32 weatherType, float weatherIntensity,
    uint32 durationSeconds, std::vector<HLBGMatchParticipant> const& participants)
{
    uint8 persistedWinner = winnerTeamId == TEAM_ALLIANCE
        ? uint8(TEAM_ALLIANCE)
        : (winnerTeamId == TEAM_HORDE ? uint8(TEAM_HORDE) : uint8(TEAM_NEUTRAL));

    {
        std::lock_guard<std::mutex> lock(_mutex);
        if (winnerTeamId == TEAM_ALLIANCE || winnerTeamId == TEAM_HORDE)
        {
            _recentWinners.push_front(winnerTeamId);
            while (_recentWinners.size() > HLBGRecentWinnerLimit)
                _recentWinners.pop_back();
        }
    }

    uint32 season = GetSeason();

    // The match row and its participants go in one transaction: the
    // participant statement resolves its match_id with MAX(id) over
    // dc_hlbg_winner_history, which only sees the row above while both run on
    // the same connection.
    CharacterDatabaseTransaction transaction = CharacterDatabase.BeginTransaction();

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(
        CHAR_INS_HLBG_WINNER_HISTORY);
    stmt->SetData(0, HinterlandBGConstants::HLBG_AREA_ID);
    stmt->SetData(1, mapId);
    stmt->SetData(2, season);
    stmt->SetData(3, persistedWinner);
    stmt->SetData(4, allianceScore);
    stmt->SetData(5, hordeScore);
    stmt->SetData(6, std::string(reason ? reason : "unknown"));
    stmt->SetData(7, affixCodePrimary);
    stmt->SetData(8, affixCodeSecondary);
    stmt->SetData(9, affixCodeTertiary);
    stmt->SetData(10, weatherType);
    stmt->SetData(11, weatherIntensity);
    stmt->SetData(12, durationSeconds);
    transaction->Append(stmt);

    std::vector<int32> const ratingChanges = ApplyRatingChanges(season, winnerTeamId, participants);

    for (std::size_t index = 0; index < participants.size(); ++index)
    {
        HLBGMatchParticipant const& participant = participants[index];
        if (!participant.guid)
            continue;

        CharacterDatabasePreparedStatement* participantStmt = CharacterDatabase.GetPreparedStatement(
            CHAR_INS_HLBG_MATCH_PARTICIPANT);
        participantStmt->SetData(0, participant.guid);
        participantStmt->SetData(1, participant.playerName);
        participantStmt->SetData(2, participant.accountId);
        participantStmt->SetData(3, participant.team);
        participantStmt->SetData(4, season);
        participantStmt->SetData(5, participant.kills);
        participantStmt->SetData(6, participant.deaths);
        participantStmt->SetData(7, participant.healingDone);
        participantStmt->SetData(8, participant.damageDone);
        participantStmt->SetData(9, participant.resourcesCaptured);
        participantStmt->SetData(10, ratingChanges[index]);
        transaction->Append(participantStmt);
    }

    CharacterDatabase.CommitTransaction(transaction);
}

std::vector<int32> HLBGService::ApplyRatingChanges(uint32 season, TeamId winnerTeamId,
    std::vector<HLBGMatchParticipant> const& participants)
{
    std::vector<int32> changes(participants.size(), 0);
    if (participants.empty())
        return changes;

    bool loaded;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        loaded = _ratingSeason == season;
    }

    std::unordered_map<uint32, int32> deltas;
    if (!loaded)
    {
        QueryResult result = CharacterDatabase.Query(
            "SELECT guid, CAST(SUM(rating_change) AS SIGNED) FROM dc_hlbg_match_participants "
            "WHERE season_id = {} GROUP BY guid", season);
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();
                deltas[fields[0].Get<uint32>()] = static_cast<int32>(fields[1].Get<int64>());
            }
            while (result->NextRow());
        }
    }

    std::lock_guard<std::mutex> lock(_mutex);

    // Another HLBG instance may have loaded the season meanwhile, and its match is already in the map.
    if (_ratingSeason != season)
    {
        _ratingDelta = std::move(deltas);
        _ratingSeason = season;
    }

    auto ratingOf = [this](uint32 guid)
    {
        auto const itr = _ratingDelta.find(guid);
        return HinterlandBGRating::BASE_RATING + (itr != _ratingDelta.end() ? itr->second : 0);
    };

    std::array<int64, 2> teamSum = {};
    std::array<uint32, 2> teamCount = {};
    for (HLBGMatchParticipant const& participant : participants)
    {
        if (!participant.guid || participant.team > TEAM_HORDE)
            continue;

        teamSum[participant.team] += ratingOf(participant.guid);
        ++teamCount[participant.team];
    }

    if (!teamCount[TEAM_ALLIANCE] || !teamCount[TEAM_HORDE])
        return changes;

    std::array<int32, 2> const teamAverage = {
        static_cast<int32>(teamSum[TEAM_ALLIANCE] / teamCount[TEAM_ALLIANCE]),
        static_cast<int32>(teamSum[TEAM_HORDE] / teamCount[TEAM_HORDE]) };

    bool const decided = winnerTeamId == TEAM_ALLIANCE || winnerTeamId == TEAM_HORDE;
    for (std::size_t index = 0; index < participants.size(); ++index)
    {
        HLBGMatchParticipant const& participant = participants[index];
        if (!participant.guid || participant.team > TEAM_HORDE)
            continue;

        float const result = decided ? (participant.team == winnerTeamId ? 1.0f : 0.0f) : 0.5f;
        uint8 const opponent = participant.team == TEAM_ALLIANCE ? TEAM_HORDE : TEAM_ALLIANCE;
        changes[index] = HinterlandBGRating::RatingChange(ratingOf(participant.guid), teamAverage[opponent], result);
    }

    // Applied after the loop, so every change is computed from the ratings before this match.
    for (std::size_t index = 0; index < participants.size(); ++index)
        if (changes[index])
            _ratingDelta[participants[index].guid] += changes[index];

    LOG_INFO("bg.battleground", "HLBG rating (season {}): Alliance {} players avg {}, Horde {} players avg {}, winner {}",
        season, teamCount[TEAM_ALLIANCE], teamAverage[TEAM_ALLIANCE], teamCount[TEAM_HORDE], teamAverage[TEAM_HORDE],
        decided ? (winnerTeamId == TEAM_ALLIANCE ? "Alliance" : "Horde") : "none");

    return changes;
}
