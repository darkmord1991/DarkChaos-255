/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): the list, the fight, the ranks and the people at the ring.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/World/BrawlersGuild/ at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_dc_brawl_doorman          creature 67267, takes the names and lets people out
 *   npc_dc_brawl_quartermaster    creature 68364, explains the prizes
 *   npc_dc_brawl_announcer        creature 67260, Boss Bazzelflange
 *
 * How it works:
 *   A name goes on the list with the opponent it is for. When the ring is free, the first one on the list who is in the
 *   hall is called: moved into the ring, announced, and left alone with the opponent for two minutes. Whoever is on the
 *   list and not in the hall is passed over and keeps the place for ten minutes. The fight ends when all opponents are
 *   down, when the brawler dies, leaves or logs out, or when the time is over; then the ring is swept and the brawler
 *   stands with the others again, alive. Losing costs nothing but the usual wear of the armor of whoever dies.
 *
 * DC deltas vs LoA:
 *   * The hall is a map of its own for both factions; there is no invitation.
 *   * The list lives here and not in a queue of the battlefield manager. It is not saved: a restart empties it.
 *   * Rank and record stand in `dc_pandaria_brawlers_guild` instead of a reputation. The opponents come in a fixed
 *     order. One who was beaten can be fought again, for nothing but the fun.
 *   * Whoever watches cannot be hurt by the fight, and cannot help or hinder: their blows do nothing to an opponent,
 *     their heals nothing to the brawler, and their blessings are taken off at the bell.
 *   * After two minutes the fight is lost. MoP lets the audience throw things until the brawler is dead.
 *   * No challenge cards and no ranks 8 and 9: there is no script to port.
 */

#include "brawlers_guild.h"
#include "../pandaria_script_helpers.h"
#include "Chat.h"
#include "CreatureScript.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "PlayerScript.h"
#include "QueryCallback.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SpellAuraDefines.h"
#include "SpellAuras.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include "WorldMapScript.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>

namespace DCPandaria::BrawlersGuild
{
namespace
{
enum Creatures
{
    NPC_BRUCE                   = 67262,
    NPC_VIAN                    = 67579,
    NPC_GOREDOME                = 68257,
    NPC_VISHAS                  = 67572,
    NPC_DIPPY                   = 68255,
    NPC_KIRRAWK                 = 67269,
    NPC_RIDDOH                  = 67524,
    NPC_FRAN                    = 67525,
    NPC_KING_KULAKA             = 68254,
    NPC_BLAT                    = 67594,
    NPC_SANORIAK                = 67268,
    NPC_IXX                     = 68253,
    NPC_MAZHAREEN               = 68251,
    NPC_CRUSH                   = 67540,
    NPC_LEONA_EARTHWIND         = 68377,
    NPC_DOMINIKA                = 67485,
    NPC_DEEKEN                  = 67451,
    NPC_MILLIE_WATT             = 67591,
    NPC_FJOLL                   = 67596,
    NPC_PROBOSKUS               = 68252,
    NPC_LEPER_GNOME_1           = 67511,
    NPC_LEPER_GNOME_2           = 67513,
    NPC_LEPER_GNOME_3           = 67514,
    NPC_LEPER_GNOME_4           = 67515,
    NPC_LEPER_GNOME_5           = 67516,
    NPC_YIKKAN_IZU              = 68256,
    NPC_AKAMA                   = 67588,
    NPC_SMASH_HOOFSTOMP         = 68305,
    NPC_UNGULOXX                = 68250,
    NPC_MAX_MEGABLAST           = 67488,
    NPC_BO_BOBBLE               = 67487,
    NPC_DARK_SUMMONER           = 67678,
    NPC_BATTLETRON              = 67424,
    NPC_MEATBALL                = 67573
};

enum AnnouncerTexts
{
    TEXT_RANK                   = 0,    // one group per rank
    TEXT_OPPONENT               = 9,    // one group per opponent
    TEXT_WON                    = 37,
    TEXT_LOST                   = 38
};

enum GossipTexts
{
    TEXT_ID_DOORMAN             = 871200,
    TEXT_ID_RULES               = 871201,
    TEXT_ID_NOT_READY           = 871202,
    TEXT_ID_AGAIN               = 871203,
    TEXT_ID_PRIZES              = 871204,
    TEXT_ID_TOO_YOUNG           = 871205,
    TEXT_ID_CHAMPION            = 871206
};

enum GossipSenders
{
    SENDER_MAIN                 = 1,
    SENDER_RANK,
    SENDER_OPPONENT
};

enum GossipActions
{
    ACTION_NEXT_OPPONENT        = 1,
    ACTION_RANKS,
    ACTION_SIGN_OFF,
    ACTION_RULES,
    ACTION_LEAVE,
    ACTION_BACK
};

constexpr uint32 MapPandaria = 870;
Position const Outside       = { 3595.4f, 541.9f, 616.1f, 6.15f };      // the Temple of the White Tiger
Position const Stands        = { 2001.32f, -4751.70f, 86.80f, 0.10f };

constexpr Milliseconds TimeLimit        = 2min;
constexpr Milliseconds IntroTime        = 7s;
constexpr Milliseconds OpponentComesAt  = 4s;       // left of the intro
constexpr Milliseconds AftermathTime    = 5s;
constexpr Milliseconds LookAroundEvery  = 1s;
constexpr Seconds AbsenceAllowed        = 10min;
constexpr float FenceMargin             = 3.0f;

std::array<Opponent, OpponentCount> const Opponents =
{{
    { "Bruce",                      { NPC_BRUCE } },
    { "Vian the Volatile",          { NPC_VIAN } },
    { "Goredome",                   { NPC_GOREDOME } },
    { "Dungeon Master Vishas",      { NPC_VISHAS } },

    { "Dippy",                      { NPC_DIPPY } },
    { "Kirrawk",                    { NPC_KIRRAWK } },
    { "Fran and Riddoh",            { NPC_RIDDOH, NPC_FRAN } },
    { "King Kulaka",                { NPC_KING_KULAKA } },

    { "Blat",                       { NPC_BLAT } },
    { "Sanoriak",                   { NPC_SANORIAK } },
    { "Ixx",                        { NPC_IXX } },
    { "Mazhareen",                  { NPC_MAZHAREEN } },

    { "Crush",                      { NPC_CRUSH } },
    { "Leona Earthwind",            { NPC_LEONA_EARTHWIND } },
    { "Dominika the Illusionist",   { NPC_DOMINIKA } },
    { "Deeken",                     { NPC_DEEKEN } },

    { "Millie Watt",                { NPC_MILLIE_WATT } },
    { "Fjoll",                      { NPC_FJOLL } },
    { "Proboskus",                  { NPC_PROBOSKUS } },
    { "the leper gnome quintet",    { NPC_LEPER_GNOME_1, NPC_LEPER_GNOME_2, NPC_LEPER_GNOME_3, NPC_LEPER_GNOME_4,
        NPC_LEPER_GNOME_5 } },

    { "Yikkan Izu",                 { NPC_YIKKAN_IZU } },
    { "Akama",                      { NPC_AKAMA } },
    { "Smash Hoofstomp",            { NPC_SMASH_HOOFSTOMP } },
    { "Unguloxx",                   { NPC_UNGULOXX } },

    { "GG Engineering",             { NPC_MAX_MEGABLAST, NPC_BO_BOBBLE } },
    { "the Dark Summoner",          { NPC_DARK_SUMMONER } },
    { "Battletron",                 { NPC_BATTLETRON } },
    { "Meatball",                   { NPC_MEATBALL } }
}};

// One shirt for every finished rank: no stats, everybody can wear them
std::array<uint32, RankCount> const Prizes =
{{
    98091,      // Last Season's Shirt
    98087,      // Paper Shirt
    98084,      // Ooze-Soaked Shirt
    98083,      // Sharkskin Tunic
    98081,      // The Boomshirt
    98086,      // Tuxedo-Like Shirt
    98082       // Undisputed Champion's Shirt
}};

constexpr char const* RecordKey = "dc-pandaria-brawlers-guild";
bool sRecordTableExists = false;

struct Record : public DataMap::Base
{
    bool loaded = false;
    uint8 progress = 0;     // opponents beaten, they come one after the other
    uint32 wins = 0;
    uint32 losses = 0;
};

Record* GetRecord(Player* player)
{
    Record* record = player->CustomData.Get<Record>(RecordKey);
    return record && record->loaded ? record : nullptr;
}

void LoadRecord(Player* player)
{
    if (!sRecordTableExists || player->GetSession()->IsBot() || player->CustomData.Get<Record>(RecordKey))
        return;

    // Not loaded yet, and marks that the query is on its way
    player->CustomData.GetDefault<Record>(RecordKey);

    ObjectGuid const guid = player->GetGUID();
    player->GetSession()->GetQueryProcessor().AddCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
        "SELECT r.progress, r.wins, r.losses FROM (SELECT 1) one LEFT JOIN dc_pandaria_brawlers_guild r ON r.guid = {}",
        guid.GetCounter()))
        .WithCallback([guid](QueryResult result)
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(guid);
        Record* record = player ? player->CustomData.Get<Record>(RecordKey) : nullptr;
        if (!record || record->loaded)
            return;

        // There is always a row, so this is an error of the database and not a new brawler: ask again later
        if (!result)
        {
            player->CustomData.Erase(RecordKey);
            return;
        }

        Field* fields = result->Fetch();
        if (!fields[0].IsNull())
        {
            record->progress = std::min(fields[0].Get<uint8>(), OpponentCount);
            record->wins = fields[1].Get<uint32>();
            record->losses = fields[2].Get<uint32>();
        }

        record->loaded = true;
    }));
}

// A prize is saved together with the progress, it is given only once
void SaveRecord(Player* player, Record const& record, bool hasPrize)
{
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    trans->Append(
        "REPLACE INTO dc_pandaria_brawlers_guild (guid, progress, wins, losses) VALUES ({}, {}, {}, {})",
        player->GetGUID().GetCounter(), record.progress, record.wins, record.losses);
    if (hasPrize)
        player->SaveInventoryAndGoldToDB(trans);

    CharacterDatabase.CommitTransaction(trans);
}

void GivePrize(Player* player, uint8 rankIndex)
{
    if (!player->AddItem(Prizes[rankIndex], 1))
        player->SendItemRetrievalMail(Prizes[rankIndex], 1);
}

void CountFight(Player* player, uint8 opponent, bool won)
{
    Record* record = GetRecord(player);
    if (!record)
        return;

    bool hasPrize = false;
    if (!won)
        ++record->losses;
    else
    {
        ++record->wins;
        if (opponent == record->progress)
        {
            ++record->progress;
            if (record->progress % FightsPerRank == 0)
            {
                uint8 const rank = record->progress / FightsPerRank;
                GivePrize(player, rank - 1);
                hasPrize = true;
                if (rank < RankCount)
                    ChatHandler(player->GetSession()).PSendSysMessage(
                        "Brawler's Guild: you have finished rank {} and are a rank {} brawler now.", rank, rank + 1);
                else
                    ChatHandler(player->GetSession()).PSendSysMessage(
                        "Brawler's Guild: you have beaten everybody there is to beat.");
            }
        }
    }

    SaveRecord(player, *record, hasPrize);
}

// Somebody else's blow, heal or blessing
bool IsFromOutside(Unit const* helper, Player const* fighter)
{
    Player const* player = helper ? helper->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    return player && player != fighter;
}

// Nothing of a fight reaches whoever watches, and they cannot strike an opponent
void SetWatching(Player* player, bool watching)
{
    if (player->IsImmuneToNPC() != watching)
        player->SetImmuneToNPC(watching);

    for (Unit* controlled : player->m_Controlled)
        if (controlled->IsImmuneToNPC() != watching)
            controlled->SetImmuneToNPC(watching);
}

void RemoveForeignBlessings(Player* fighter)
{
    auto const isForeignBlessing = [fighter](AuraApplication const* application)
    {
        Aura const* aura = application->GetBase();
        if (!application->IsPositive() || aura->GetCasterGUID() == fighter->GetGUID())
            return false;

        return aura->GetCasterGUID().IsPlayer() || IsFromOutside(aura->GetCaster(), fighter);
    };

    fighter->RemoveAppliedAuras(isForeignBlessing);

    // A copy: the end of an aura may take a pet away
    std::vector<Unit*> const controlled(fighter->m_Controlled.begin(), fighter->m_Controlled.end());
    for (Unit* unit : controlled)
        if (unit->IsInWorld())
            unit->RemoveAppliedAuras(isForeignBlessing);
}

void Refresh(Player* player)
{
    player->SetFullHealth();
    if (player->GetMaxPower(POWER_MANA))
        player->SetPower(POWER_MANA, player->GetMaxPower(POWER_MANA));
}

void MoveToStands(Player* player)
{
    if (!player->IsAlive())
    {
        player->ResurrectPlayer(1.0f);
        player->SpawnCorpseBones();
    }

    player->CombatStopWithPets(true);
    Refresh(player);
    player->NearTeleportTo(Stands.GetPositionX(), Stands.GetPositionY(), Stands.GetPositionZ(),
        Stands.GetOrientation());
}

bool CanFightNow(Player const* player)
{
    return player && player->IsInWorld() && player->IsAlive() && !player->IsGameMaster()
        && !player->GetMovementMgr().IsBeingTeleported() && !player->duel && player->GetLevel() >= MinimumLevel;
}
}

BrawlArena& BrawlArena::Instance()
{
    static BrawlArena instance;
    return instance;
}

void BrawlArena::Update(Map* map, uint32 diff)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    switch (_phase)
    {
        case Phase::Intro:
            UpdateIntro(map, diff);
            break;
        case Phase::Fight:
            UpdateFight(map, diff);
            break;
        case Phase::Aftermath:
            _timer -= Milliseconds(diff);
            if (_timer <= 0ms)
                CleanUp(map);
            break;
        default:
            break;
    }

    _lookAround -= Milliseconds(diff);
    if (_lookAround > 0ms)
        return;

    _lookAround = LookAroundEvery;
    LookAround(map);
    if (_phase == Phase::Idle)
        CallNext(map);
}

void BrawlArena::PlayerEnters(Player* player)
{
    LoadRecord(player);
}

void BrawlArena::PlayerLeaves(Player* player)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    // The next update finds no fighter and ends the fight
    if (player->GetGUID() == _fighter)
        RemoveFightAuras(player);

    // Game masters too: the mode may have been off when they came in
    SetWatching(player, false);
}

bool BrawlArena::SignUp(Player const* player, uint8 opponent)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    if (opponent >= OpponentCount || IsFighter(player->GetGUID()) || GetPlace(player->GetGUID()))
        return false;

    _list.push_back({ player->GetGUID(), opponent, GameTime::GetGameTime() });
    return true;
}

void BrawlArena::SignOff(ObjectGuid player)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    std::erase_if(_list, [player](Waiting const& waiting) { return waiting.player == player; });
}

uint32 BrawlArena::GetPlace(ObjectGuid player) const
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    auto const itr = std::find_if(_list.begin(), _list.end(),
        [player](Waiting const& waiting) { return waiting.player == player; });
    return itr == _list.end() ? 0 : uint32(std::distance(_list.begin(), itr)) + 1;
}

bool BrawlArena::IsFighter(ObjectGuid player) const
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    return _phase != Phase::Idle && _fighter == player;
}

Player* BrawlArena::GetFighter(WorldObject const* source) const
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    return _phase == Phase::Fight ? ObjectAccessor::GetPlayer(*source, _fighter) : nullptr;
}

Creature* BrawlArena::Summon(Creature* summoner, uint32 entry, Position const& position, Milliseconds duration)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    if (_phase != Phase::Fight)
        return nullptr;

    Creature* creature = summoner->SummonCreature(entry, position,
        duration > 0ms ? TEMPSUMMON_TIMED_DESPAWN : TEMPSUMMON_MANUAL_DESPAWN, uint32(duration.count()));
    if (creature)
        _creatures.insert(creature->GetGUID());

    return creature;
}

void BrawlArena::CreatureDied(Creature* creature)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    auto const beaten = std::find_if(_bosses.begin(), _bosses.end(),
        [creature](Boss const& boss) { return boss.guid == creature->GetGUID(); });
    if (beaten == _bosses.end())
        return;

    beaten->beaten = true;
    for (Boss const& boss : _bosses)
        if (!boss.beaten)
            if (Creature* partner = creature->GetMap()->GetCreature(boss.guid))
                if (partner->IsAlive() && partner->IsAIEnabled)
                    partner->AI()->DoAction(ACTION_PARTNER_DOWN);
}

void BrawlArena::SetAnnouncer(ObjectGuid announcer)
{
    std::lock_guard<std::recursive_mutex> guard(_lock);

    _announcer = announcer;
}

// The first one on the list who is here and can fight. Who is somewhere else keeps the place for a while.
void BrawlArena::CallNext(Map* map)
{
    Seconds const now = GameTime::GetGameTime();
    for (auto itr = _list.begin(); itr != _list.end();)
    {
        Player* player = ObjectAccessor::GetPlayer(map, itr->player);
        if (player)
            LoadRecord(player);

        if (CanFightNow(player) && GetRecord(player))
        {
            uint8 const opponent = itr->opponent;
            _list.erase(itr);
            Begin(player, opponent);
            return;
        }

        if (now - itr->lastSeen > AbsenceAllowed)
            itr = _list.erase(itr);
        else
            ++itr;
    }
}

void BrawlArena::Begin(Player* fighter, uint8 opponent)
{
    _phase = Phase::Intro;
    _timer = IntroTime;
    _fighter = fighter->GetGUID();
    _opponent = opponent;
    _opponentAnnounced = false;
    _bosses.clear();
    _creatures.clear();

    fighter->Dismount();
    fighter->RemoveAurasByType(SPELL_AURA_MOUNTED);
    fighter->NearTeleportTo(FighterPosition.GetPositionX(), FighterPosition.GetPositionY(),
        FighterPosition.GetPositionZ(), FighterPosition.GetOrientation());

    Announce(fighter->GetMap(), TEXT_RANK + opponent / FightsPerRank, fighter);
}

void BrawlArena::UpdateIntro(Map* map, uint32 diff)
{
    Player* fighter = ObjectAccessor::GetPlayer(map, _fighter);
    if (!fighter || !fighter->IsAlive())
    {
        Finish(map, fighter, Outcome::Aborted);
        return;
    }

    _timer -= Milliseconds(diff);
    if (!_opponentAnnounced && _timer <= OpponentComesAt)
    {
        _opponentAnnounced = true;
        SpawnOpponent(map);
        Announce(map, TEXT_OPPONENT + _opponent, fighter);
    }

    if (_timer > 0ms)
        return;

    _phase = Phase::Fight;
    _timer = TimeLimit;
    SetWatching(fighter, false);
    RemoveForeignBlessings(fighter);
    Refresh(fighter);
    TellFighter(map, fighter, "Fight! You have two minutes.");

    // A copy: an opponent may bring in more
    std::vector<Boss> const bosses = _bosses;
    for (Boss const& boss : bosses)
        if (Creature* creature = map->GetCreature(boss.guid))
            if (creature->IsAIEnabled)
                creature->AI()->DoAction(ACTION_START_FIGHT);
}

void BrawlArena::SpawnOpponent(Map* map)
{
    std::array<uint32, MaxCreaturesPerOpponent> const& entries = Opponents[_opponent].creatures;
    uint32 const count = uint32(std::count_if(entries.begin(), entries.end(),
        [](uint32 entry) { return entry != 0; }));
    float const gap = count > 2 ? 4.0f : 8.0f;

    Creature* first = nullptr;
    for (uint32 i = 0; i < count; ++i)
    {
        Position position = BossPosition;
        position.m_positionX += (float(i) - float(count - 1) / 2.0f) * gap;
        Creature* creature = map->SummonCreature(entries[i], position);
        if (!creature)
        {
            LOG_ERROR("scripts.dc", "Brawler's Guild: creature {} could not be summoned.", entries[i]);
            continue;
        }

        _bosses.push_back({ creature->GetGUID() });
        _creatures.insert(creature->GetGUID());

        // Fran comes on Riddoh's back
        if (!first)
            first = creature;
        else if (creature->GetEntry() == NPC_FRAN)
            creature->EnterVehicle(first, 0);
    }
}

void BrawlArena::UpdateFight(Map* map, uint32 diff)
{
    Player* fighter = ObjectAccessor::GetPlayer(map, _fighter);
    if (!fighter || _bosses.empty())
    {
        Finish(map, fighter, Outcome::Aborted);
        return;
    }

    if (std::all_of(_bosses.begin(), _bosses.end(), [](Boss const& boss) { return boss.beaten; }))
    {
        Finish(map, fighter, Outcome::Won);
        return;
    }

    if (!fighter->IsAlive())
    {
        Finish(map, fighter, Outcome::Lost);
        return;
    }

    // An opponent who is gone and not beaten: something went wrong, that is nobody's loss
    for (Boss const& boss : _bosses)
        if (!boss.beaten && !map->GetCreature(boss.guid))
        {
            LOG_ERROR("scripts.dc", "Brawler's Guild: {} has vanished from the ring.", boss.guid.ToString());
            Finish(map, fighter, Outcome::Aborted);
            return;
        }

    // At every update: the owner of an area aura puts it back twice a second
    RemoveForeignBlessings(fighter);

    Milliseconds const before = _timer;
    _timer -= Milliseconds(diff);
    if (before > 30s && _timer <= 30s)
        TellFighter(map, fighter, "Half a minute left!");
    else if (before > 10s && _timer <= 10s)
        TellFighter(map, fighter, "Ten seconds left!");

    if (_timer <= 0ms)
        Finish(map, fighter, Outcome::OutOfTime);
}

void BrawlArena::Finish(Map* map, Player* fighter, Outcome outcome)
{
    _phase = Phase::Aftermath;
    _timer = AftermathTime;

    // Whoever still stands there stops, everybody else goes
    for (ObjectGuid const& guid : _creatures)
    {
        Creature* creature = map->GetCreature(guid);
        if (!creature)
            continue;

        bool const isBoss = std::any_of(_bosses.begin(), _bosses.end(),
            [guid](Boss const& boss) { return boss.guid == guid; });
        if (!isBoss)
            creature->DespawnOrUnsummon();
        else if (creature->IsAlive() && creature->IsAIEnabled)
        {
            creature->AI()->DoAction(ACTION_STOP_FIGHT);
            creature->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        }
    }

    if (!fighter)
        return;

    RemoveFightAuras(fighter);
    if (fighter->IsAlive())
    {
        fighter->CombatStopWithPets(true);
        Refresh(fighter);
    }

    switch (outcome)
    {
        case Outcome::Won:
            CountFight(fighter, _opponent, true);
            Announce(map, TEXT_WON, fighter);
            break;
        case Outcome::OutOfTime:
            TellFighter(map, fighter, "The time is over.");
            [[fallthrough]];
        case Outcome::Lost:
            CountFight(fighter, _opponent, false);
            Announce(map, TEXT_LOST, fighter);
            break;
        default:
            ChatHandler(fighter->GetSession()).PSendSysMessage("Brawler's Guild: this fight does not count.");
            break;
    }
}

// The ring is empty again
void BrawlArena::CleanUp(Map* map)
{
    for (ObjectGuid const& guid : _creatures)
        if (Creature* creature = map->GetCreature(guid))
            creature->DespawnOrUnsummon();

    if (Player* fighter = ObjectAccessor::GetPlayer(map, _fighter))
        MoveToStands(fighter);

    _creatures.clear();
    _bosses.clear();
    _fighter.Clear();
    _phase = Phase::Idle;
}

// Once a second: who watches stands outside the fence, who fights inside, and nobody stays dead
void BrawlArena::LookAround(Map* map)
{
    for (Waiting& waiting : _list)
        if (ObjectAccessor::GetPlayer(map, waiting.player))
            waiting.lastSeen = GameTime::GetGameTime();

    std::vector<ObjectGuid> players;
    for (auto const& ref : map->GetPlayers())
        if (Player const* player = ref.GetSource())
            players.push_back(player->GetGUID());

    for (ObjectGuid const& guid : players)
    {
        Player* player = ObjectAccessor::GetPlayer(map, guid);
        if (!player || !player->IsInWorld() || player->IsGameMaster() || player->GetMovementMgr().IsBeingTeleported())
            continue;

        if (_phase != Phase::Idle && guid == _fighter)
        {
            SetWatching(player, _phase != Phase::Fight);
            if (_phase == Phase::Fight && player->IsAlive()
                && (!IsOnFloor(*player, FenceMargin) || IsInDitch(*player)))
                player->NearTeleportTo(ArenaCenter.GetPositionX(), ArenaCenter.GetPositionY(),
                    ArenaCenter.GetPositionZ(), player->GetOrientation());

            continue;
        }

        SetWatching(player, true);
        if (!player->IsAlive() || IsInDitch(*player) || (_phase != Phase::Idle && IsOnFloor(*player)))
            MoveToStands(player);
    }
}

void BrawlArena::RemoveFightAuras(Player* player) const
{
    player->RemoveAppliedAuras([this](AuraApplication const* application)
    {
        return _creatures.contains(application->GetBase()->GetCasterGUID());
    });
    player->RemoveAurasDueToSpell(SPELL_STRANGE_FEELING);
}

void BrawlArena::Announce(Map* map, uint8 textGroup, Player const* fighter) const
{
    if (Creature* announcer = map->GetCreature(_announcer))
        SayIfText(announcer, textGroup, fighter);
}

void BrawlArena::TellFighter(Map* map, Player* fighter, std::string_view text) const
{
    if (Creature* announcer = map->GetCreature(_announcer))
        announcer->Whisper(text, LANG_UNIVERSAL, fighter, true);
}

class npc_dc_brawl_doorman : public CreatureScript
{
public:
    npc_dc_brawl_doorman() : CreatureScript("npc_dc_brawl_doorman") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ShowMain(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        ClearGossipMenuFor(player);
        if (sender == SENDER_RANK)
            ShowOpponents(player, creature, uint8(action));
        else if (sender == SENDER_OPPONENT)
            SignUpAgainst(player, creature, action);
        else
            HandleMain(player, creature, action);

        return true;
    }

private:
    static std::string DescribeOpponent(uint8 opponent)
    {
        return Acore::StringFormat("{} (rank {})", Opponents[opponent].name, opponent / FightsPerRank + 1);
    }

    static void ShowMain(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);

        BrawlArena& arena = BrawlArena::Instance();
        Record const* record = GetRecord(player);
        uint32 const place = arena.GetPlace(player->GetGUID());
        bool const isFighter = arena.IsFighter(player->GetGUID());
        uint32 textId = TEXT_ID_DOORMAN;
        if (player->GetLevel() < MinimumLevel)
            textId = TEXT_ID_TOO_YOUNG;
        else if (!record)
        {
            LoadRecord(player);
            textId = TEXT_ID_NOT_READY;
        }
        else if (place)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                Acore::StringFormat("I am number {} on the list. Take my name off it.", place), SENDER_MAIN,
                ACTION_SIGN_OFF);
        else if (!isFighter)
        {
            if (record->progress < OpponentCount)
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, Acore::StringFormat("I want to fight against {}.",
                    DescribeOpponent(record->progress)), SENDER_MAIN, ACTION_NEXT_OPPONENT);
            else
                textId = TEXT_ID_CHAMPION;

            if (record->progress)
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "I want to fight somebody again whom I have beaten.",
                    SENDER_MAIN, ACTION_RANKS);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "How does this work?", SENDER_MAIN, ACTION_RULES);
        if (!isFighter)
            AddGossipItemFor(player, GOSSIP_ICON_TAXI, "Show me the way back to Pandaria.", SENDER_MAIN,
                ACTION_LEAVE);

        SendGossipMenuFor(player, textId, creature->GetGUID());
    }

    static void HandleMain(Player* player, Creature* creature, uint32 action)
    {
        switch (action)
        {
            case ACTION_NEXT_OPPONENT:
                if (Record const* record = GetRecord(player))
                    SignUpAgainst(player, creature, record->progress);
                break;
            case ACTION_RANKS:
                ShowRanks(player, creature);
                break;
            case ACTION_SIGN_OFF:
                BrawlArena::Instance().SignOff(player->GetGUID());
                ShowMain(player, creature);
                break;
            case ACTION_RULES:
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back.", SENDER_MAIN, ACTION_BACK);
                SendGossipMenuFor(player, TEXT_ID_RULES, creature->GetGUID());
                break;
            case ACTION_LEAVE:
                CloseGossipMenuFor(player);
                if (!BrawlArena::Instance().IsFighter(player->GetGUID()))
                    player->GetMovementMgr().TeleportTo(MapPandaria, Outside.GetPositionX(), Outside.GetPositionY(),
                        Outside.GetPositionZ(), Outside.GetOrientation());
                break;
            default:
                ShowMain(player, creature);
                break;
        }
    }

    static void ShowRanks(Player* player, Creature* creature)
    {
        Record const* record = GetRecord(player);
        for (uint8 rankIndex = 0; record && rankIndex * FightsPerRank < record->progress; ++rankIndex)
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, Acore::StringFormat("Somebody of rank {}.", rankIndex + 1),
                SENDER_RANK, rankIndex);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back.", SENDER_MAIN, ACTION_BACK);
        SendGossipMenuFor(player, TEXT_ID_AGAIN, creature->GetGUID());
    }

    static void ShowOpponents(Player* player, Creature* creature, uint8 rankIndex)
    {
        Record const* record = GetRecord(player);
        uint32 const end = record ? std::min<uint32>((rankIndex + 1) * FightsPerRank, record->progress) : 0;
        for (uint32 opponent = rankIndex * FightsPerRank; opponent < end; ++opponent)
            AddGossipItemFor(player, GOSSIP_ICON_BATTLE, Acore::StringFormat("I want to fight against {}.",
                Opponents[opponent].name), SENDER_OPPONENT, opponent);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back.", SENDER_MAIN, ACTION_RANKS);
        SendGossipMenuFor(player, TEXT_ID_AGAIN, creature->GetGUID());
    }

    static void SignUpAgainst(Player* player, Creature* creature, uint32 opponent)
    {
        CloseGossipMenuFor(player);

        Record const* record = GetRecord(player);
        if (!record || opponent >= OpponentCount || opponent > record->progress || player->GetLevel() < MinimumLevel)
            return;

        ChatHandler handler(player->GetSession());
        if (player->IsGameMaster())
            handler.PSendSysMessage("Brawler's Guild: turn the game master mode off first, nobody would fight you.");
        else if (BrawlArena::Instance().SignUp(player, uint8(opponent)))
        {
            creature->HandleEmoteCommand(EMOTE_ONESHOT_YES);
            handler.PSendSysMessage("Brawler's Guild: you are number {} on the list for a fight against {}. Stay in "
                "the hall, you are moved into the ring when it is your turn.",
                BrawlArena::Instance().GetPlace(player->GetGUID()), DescribeOpponent(uint8(opponent)));
        }
    }
};

class npc_dc_brawl_quartermaster : public CreatureScript
{
public:
    npc_dc_brawl_quartermaster() : CreatureScript("npc_dc_brawl_quartermaster") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        SendGossipMenuFor(player, TEXT_ID_PRIZES, creature->GetGUID());
        return true;
    }
};

struct npc_dc_brawl_announcer : public ScriptedAI
{
    npc_dc_brawl_announcer(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        BrawlArena::Instance().SetAnnouncer(me->GetGUID());
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

class brawlers_guild_map : public WorldMapScript
{
public:
    brawlers_guild_map() : WorldMapScript("brawlers_guild_map", MapBrawlgarArena) { }

    void OnUpdate(Map* map, uint32 diff) override
    {
        BrawlArena::Instance().Update(map, diff);
    }

    void OnPlayerEnter(Map* /*map*/, Player* player) override
    {
        BrawlArena::Instance().PlayerEnters(player);
    }

    void OnPlayerLeave(Map* /*map*/, Player* player) override
    {
        BrawlArena::Instance().PlayerLeaves(player);
    }
};

class brawlers_guild_player : public PlayerScript
{
public:
    brawlers_guild_player() : PlayerScript("brawlers_guild_player",
        { PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_DELETE_FROM_DB }) { }

    // Before the character is saved, or the marks of the fight are saved too
    void OnPlayerBeforeLogout(Player* player) override
    {
        if (player->GetMapId() == MapBrawlgarArena)
            BrawlArena::Instance().PlayerLeaves(player);
    }

    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 guid) override
    {
        if (sRecordTableExists)
            trans->Append("DELETE FROM dc_pandaria_brawlers_guild WHERE guid = {}", guid);
    }
};

class brawlers_guild_unit : public UnitScript
{
public:
    brawlers_guild_unit() : UnitScript("brawlers_guild_unit", true, { UNITHOOK_MODIFY_HEAL_RECEIVED }) { }

    // Who watches cannot help. The core hands over the two units of a direct heal the other way round than those of a
    // heal over time, so both are asked.
    void ModifyHealReceived(Unit* target, Unit* healer, uint32& heal, SpellInfo const* /*spellInfo*/) override
    {
        if (!target || !healer || target->GetMapId() != MapBrawlgarArena)
            return;

        Player const* first = target->GetCharmerOrOwnerPlayerOrPlayerItself();
        Player const* second = healer->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (first && second && first != second && (BrawlArena::Instance().IsFighter(first->GetGUID())
            || BrawlArena::Instance().IsFighter(second->GetGUID())))
            heal = 0;
    }
};

class brawlers_guild_world : public WorldScript
{
public:
    brawlers_guild_world() : WorldScript("brawlers_guild_world", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        sRecordTableExists = CharacterDatabase.Query("SELECT 1 FROM information_schema.TABLES "
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'dc_pandaria_brawlers_guild'") != nullptr;
        if (!sRecordTableExists)
            LOG_WARN("server.loading",
                ">> Table `dc_pandaria_brawlers_guild` does not exist, the Brawler's Guild takes no names.");
    }
};
}

void AddSC_dc_brawlers_guild_arena()
{
    using namespace DCPandaria::BrawlersGuild;

    new npc_dc_brawl_doorman();
    new npc_dc_brawl_quartermaster();
    RegisterCreatureAI(npc_dc_brawl_announcer);
    new brawlers_guild_map();
    new brawlers_guild_player();
    new brawlers_guild_unit();
    new brawlers_guild_world();
}
