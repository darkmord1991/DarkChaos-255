/*
 * Battle on the High Seas (map 1099) instance script.
 *
 * LoA has no script for this scenario. The places, texts and creatures are those of its world database (5.4.8 at
 * 02665d9f), the course follows MoP's stages.
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_battle_on_the_high_seas    map 1099
 *
 * Four ships, five stages, two stories (chapters): the Horde goes from its flagship over its second ship to the
 * Alliance's, the Alliance the other way round.
 *   Fend off the boarding party    on the own flagship: five waves, the last with the enemy's first mate
 *   Help the second ship           four waves more
 *   Steal their explosives         three demolitionists on the three decks of the enemy's ship
 *   Blow it to smithereens!        three places in its hold, then up to the top deck
 *   Defeat the admiral             on the enemy's flagship
 *
 * DC deltas vs MoP:
 *   * Nobody swings on a rope or climbs into a cannon: after a countdown (or when a player says so to the admiral or
 *     the captain) the whole group stands on the next ship, playerbots included.
 *   * Whoever falls into the water or is on another ship than the group is back beside it after three seconds. There
 *     are no jet skis.
 *   * The explosives are taken and planted by walking to them.
 *   * Whoever is still below when the ship explodes loses a quarter of his health and is saved as well.
 *   * Friends and enemies are summoned stage by stage, the templates of the sailors are the same for both stories: the
 *     faction is set here.
 */

#include "Creature.h"
#include "Group.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "battle_on_the_high_seas_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>
#include <map>
#include <vector>

using namespace BattleOnTheHighSeas;

namespace
{
enum Texts
{
    // The group's admiral
    SAY_FEND_THEM_OFF           = 0,
    SAY_VICTORY                 = 1,

    // The captain of the second ship
    SAY_HELP_US                 = 0,
    SAY_LAST_WAVE               = 1,
    SAY_STEAL_EXPLOSIVES        = 2,
    SAY_PLANT_EXPLOSIVES        = 3,
    SAY_TEACH_THEM              = 18,

    // The enemy's admiral
    SAY_THEY_ARE_ON_OUR_SHIP    = 0
};

enum WorldStates
{
    WORLD_STATE_STAGE_BOARDERS  = 9820,
    WORLD_STATE_STAGE_SECOND    = 9821,
    WORLD_STATE_STAGE_STEAL     = 9822,
    WORLD_STATE_STAGE_PLANT     = 9823,
    WORLD_STATE_STAGE_ADMIRAL   = 9824,
    WORLD_STATE_FINISHED        = 9825,
    WORLD_STATE_BOARDERS_IN     = 9826,         // seconds
    WORLD_STATE_ENEMIES         = 9827,
    WORLD_STATE_CANNON_IN       = 9828,         // seconds
    WORLD_STATE_SWING_IN        = 9829,         // seconds
    WORLD_STATE_STOLEN          = 9830,         // of 3
    WORLD_STATE_PLANTED         = 9831,         // of 3
    WORLD_STATE_EXPLODES_IN     = 9832          // seconds
};

ObjectData const creatureData[] =
{
    { NPC_LIEUTENANT_PARKER,       DATA_FIRST_MATE },
    { NPC_LIEUTENANT_DRAKON,       DATA_FIRST_MATE },
    { NPC_LIEUTENANT_FUSEBLAST,    DATA_FUSE       },
    { NPC_LIEUTENANT_SPARKLIGHTER, DATA_FUSE       },
    { NPC_LIEUTENANT_FIZZBOIL,     DATA_FLASKS     },
    { NPC_LIEUTENANT_FIZZEL,       DATA_FLASKS     },
    { NPC_LIEUTENANT_BOLTBLASTER,  DATA_SHOTGUN    },
    { NPC_LIEUTENANT_BLASTHAMMER,  DATA_SHOTGUN    },
    { NPC_ADMIRAL_HODGSON,         DATA_ADMIRAL    },
    { NPC_ADMIRAL_HAGMAN,          DATA_ADMIRAL    },
    { 0,                           0               }
};

uint32 const DemolitionistCount = 3;

// Who sails under which flag. By TeamId.
struct Fleet
{
    uint32 FriendlyAdmiral;
    uint32 Captain;
    uint32 FirstMate;
    uint32 Demolitionists[DemolitionistCount];  // DATA_FUSE, DATA_FLASKS, DATA_SHOTGUN
    uint32 Admiral;                             // as an enemy
};

Fleet const Fleets[2] =
{
    { NPC_ADMIRAL_HODGSON_CREW, NPC_ALLIANCE_CAPTAIN, NPC_LIEUTENANT_PARKER,
        { NPC_LIEUTENANT_FUSEBLAST, NPC_LIEUTENANT_FIZZBOIL, NPC_LIEUTENANT_BOLTBLASTER }, NPC_ADMIRAL_HODGSON },
    { NPC_ADMIRAL_HAGMAN_CREW, NPC_HORDE_CAPTAIN, NPC_LIEUTENANT_DRAKON,
        { NPC_LIEUTENANT_SPARKLIGHTER, NPC_LIEUTENANT_FIZZEL, NPC_LIEUTENANT_BLASTHAMMER }, NPC_ADMIRAL_HAGMAN }
};

enum Ship : uint32
{
    SHIP_ALLIANCE_FLAGSHIP,
    SHIP_HORDE_FLAGSHIP,
    SHIP_ALLIANCE_SECOND,
    SHIP_HORDE_SECOND
};

uint32 const PlacesOnDeck = 4;

// A ship the group defends
struct HomeShip
{
    Position Base;                              // where the group stands and gets up again
    Position Speaker;                           // the admiral or the captain
    Position Crew[PlacesOnDeck];
    Position Landings[PlacesOnDeck];            // of the boarders
    float JumpX;                                // they come from here, seen from the landing
    float JumpY;
};

HomeShip const Flagships[2] =
{
    {
        { 2169.0f, -4238.0f, 14.5f, 0.8f },
        { 2170.5f, -4211.5f, 19.6f, 4.7f },
        {
            { 2164.0f, -4227.0f, 14.4f, 0.3f },
            { 2174.0f, -4245.0f, 14.4f, 0.3f },
            { 2167.5f, -4225.0f, 14.4f, 5.3f },
            { 2173.5f, -4236.0f, 14.4f, 0.3f }
        },
        {
            { 2173.5f, -4228.0f, 14.4f, 3.1f },
            { 2166.0f, -4232.0f, 14.4f, 3.1f },
            { 2172.5f, -4240.5f, 14.4f, 3.1f },
            { 2164.5f, -4245.0f, 14.4f, 3.1f }
        },
        17.0f, 4.0f
    },
    {
        { 2458.5f, -4092.3f, 15.1f, 4.1f },
        { 2456.8f, -4111.1f, 20.0f, 2.0f },
        {
            { 2455.3f, -4100.1f, 15.3f, 3.5f },
            { 2463.9f, -4090.1f, 15.0f, 3.5f },
            { 2465.0f, -4097.5f, 15.0f, 3.05f },
            { 2452.5f, -4094.0f, 15.0f, 3.5f }
        },
        {
            { 2452.6f, -4100.6f, 15.4f, 0.4f },
            { 2459.3f, -4095.5f, 15.0f, 0.4f },
            { 2454.0f, -4088.0f, 14.8f, 0.4f },
            { 2462.0f, -4086.5f, 15.0f, 0.4f }
        },
        -17.0f, 4.0f
    }
};

HomeShip const SecondShips[2] =
{
    {
        { 2344.0f, -4137.0f, 14.6f, 4.1f },
        { 2338.5f, -4128.5f, 14.4f, 5.5f },
        {
            { 2353.0f, -4133.0f, 14.4f, 3.4f },
            { 2340.0f, -4145.0f, 14.5f, 3.4f },
            { 2349.0f, -4126.5f, 14.4f, 4.2f },
            { 2352.0f, -4146.0f, 14.6f, 3.4f }
        },
        {
            { 2342.0f, -4148.0f, 14.6f, 1.6f },
            { 2350.0f, -4148.5f, 14.7f, 1.6f },
            { 2340.0f, -4133.0f, 14.4f, 1.6f },
            { 2349.0f, -4132.5f, 14.4f, 1.6f }
        },
        -16.0f, -6.0f
    },
    {
        { 2329.0f, -4227.0f, 17.3f, 2.4f },
        { 2334.0f, -4229.0f, 17.4f, 2.5f },
        {
            { 2330.8f, -4219.5f, 17.4f, 0.9f },
            { 2323.7f, -4225.8f, 17.0f, 1.5f },
            { 2326.7f, -4208.2f, 11.4f, 1.2f },
            { 2326.9f, -4233.4f, 17.3f, 1.5f }
        },
        {
            { 2332.3f, -4224.2f, 17.1f, 4.4f },
            { 2328.6f, -4230.0f, 17.4f, 4.4f },
            { 2325.5f, -4227.7f, 17.1f, 4.4f },
            { 2322.1f, -4211.8f, 11.4f, 4.4f }
        },
        16.0f, 6.0f
    }
};

uint32 const PrizeSailors = 8;
uint32 const PrizeFires = 11;

// The enemy's second ship, which goes to the bottom
struct PrizeShip
{
    Position Base;
    Position Demolitionists[DemolitionistCount];
    Position Crew[PrizeSailors];                // three on the top deck, three below, two in the hold
    Position Explosives[DemolitionistCount];
    Position Fires[PrizeFires];
};

PrizeShip const Prizes[2] =
{
    {
        { 2338.5f, -4127.0f, 14.5f, 5.2f },
        {
            { 2350.1f, -4149.8f, 14.8f, 2.1f },
            { 2344.1f, -4131.1f, 9.2f, 2.04f },
            { 2339.1f, -4115.7f, 1.9f, 5.07f }
        },
        {
            { 2346.0f, -4137.0f, 14.5f, 2.2f },
            { 2350.0f, -4139.0f, 14.5f, 2.4f },
            { 2345.0f, -4141.5f, 14.6f, 1.9f },
            { 2347.5f, -4143.0f, 9.2f, 1.9f },
            { 2351.0f, -4141.0f, 9.2f, 2.2f },
            { 2344.5f, -4144.5f, 9.2f, 1.6f },
            { 2347.0f, -4144.5f, 1.7f, 1.9f },
            { 2351.0f, -4144.0f, 1.8f, 2.1f }
        },
        {
            { 2348.4f, -4147.8f, 1.7f, 0.0f },
            { 2350.4f, -4130.9f, 1.7f, 0.0f },
            { 2339.9f, -4136.8f, 1.7f, 0.0f }
        },
        {
            { 2353.0f, -4148.0f, 14.8f, 0.0f },
            { 2338.5f, -4129.4f, 14.4f, 0.0f },
            { 2347.5f, -4138.4f, 14.5f, 0.0f },
            { 2343.2f, -4117.4f, 19.1f, 0.0f },
            { 2349.3f, -4145.0f, 14.6f, 0.0f },
            { 2342.0f, -4151.0f, 14.8f, 0.0f },
            { 2352.0f, -4131.0f, 14.4f, 0.0f },
            { 2336.5f, -4107.0f, 20.8f, 0.0f },
            { 2347.8f, -4126.0f, 9.2f, 0.0f },
            { 2339.5f, -4126.4f, 9.2f, 0.0f },
            { 2357.0f, -4143.0f, 14.6f, 0.0f }
        }
    },
    {
        { 2317.5f, -4210.0f, 11.5f, 5.2f },
        {
            { 2333.5f, -4231.5f, 17.4f, 2.3f },
            { 2330.0f, -4231.0f, 11.3f, 2.2f },
            { 2341.5f, -4247.0f, 4.6f, 2.2f }
        },
        {
            { 2327.0f, -4219.0f, 17.6f, 2.2f },
            { 2330.0f, -4221.0f, 17.2f, 2.2f },
            { 2323.5f, -4223.0f, 17.0f, 2.0f },
            { 2325.5f, -4222.5f, 11.3f, 2.0f },
            { 2330.5f, -4221.5f, 11.3f, 2.2f },
            { 2327.5f, -4225.0f, 11.3f, 2.1f },
            { 2322.0f, -4215.0f, 4.6f, 2.2f },
            { 2327.0f, -4219.5f, 4.8f, 2.2f }
        },
        {
            { 2315.0f, -4210.5f, 4.2f, 0.0f },
            { 2329.0f, -4224.0f, 4.9f, 0.0f },
            { 2338.0f, -4238.0f, 4.6f, 0.0f }
        },
        {
            { 2325.0f, -4222.0f, 17.0f, 0.0f },
            { 2335.0f, -4226.0f, 17.2f, 0.0f },
            { 2329.0f, -4231.0f, 17.4f, 0.0f },
            { 2319.5f, -4210.0f, 11.4f, 0.0f },
            { 2326.0f, -4209.0f, 11.4f, 0.0f },
            { 2316.5f, -4204.0f, 22.2f, 0.0f },
            { 2319.5f, -4199.0f, 22.8f, 0.0f },
            { 2339.0f, -4240.0f, 21.7f, 0.0f },
            { 2335.0f, -4245.0f, 22.5f, 0.0f },
            { 2331.0f, -4216.0f, 17.2f, 0.0f },
            { 2337.5f, -4231.0f, 17.4f, 0.0f }
        }
    }
};

// The enemy's flagship
struct LastShip
{
    Position Base;
    Position Admiral;
    Position OnDeck[PlacesOnDeck];
    Position Below[PlacesOnDeck];
    Position Friend;                            // the group's own admiral comes over after the battle
};

LastShip const LastShips[2] =
{
    {
        { 2170.0f, -4246.5f, 14.5f, 1.6f },
        { 2175.6f, -4209.5f, 19.8f, 4.58f },
        {
            { 2166.0f, -4233.0f, 14.4f, 4.7f },
            { 2172.5f, -4233.0f, 14.4f, 4.7f },
            { 2169.0f, -4229.0f, 14.4f, 4.7f },
            { 2174.5f, -4227.0f, 14.4f, 4.7f }
        },
        {
            { 2169.7f, -4227.6f, 8.9f, 3.75f },
            { 2166.2f, -4240.4f, 8.9f, 3.75f },
            { 2166.9f, -4232.6f, 8.9f, 3.75f },
            { 2172.0f, -4231.5f, 8.9f, 3.75f }
        },
        { 2169.0f, -4229.0f, 14.4f, 1.6f }
    },
    {
        { 2458.5f, -4067.0f, 20.4f, 4.7f },
        { 2456.8f, -4111.1f, 20.1f, 2.01f },
        {
            { 2455.0f, -4091.0f, 15.0f, 1.6f },
            { 2462.0f, -4092.0f, 15.0f, 1.6f },
            { 2458.5f, -4095.5f, 15.0f, 1.6f },
            { 2453.0f, -4098.5f, 15.0f, 1.6f }
        },
        {
            { 2458.0f, -4094.0f, 9.2f, 1.6f },
            { 2462.0f, -4090.0f, 9.2f, 1.6f },
            { 2455.0f, -4098.0f, 9.2f, 1.6f },
            { 2460.5f, -4099.0f, 9.2f, 1.6f }
        },
        { 2458.5f, -4095.5f, 15.0f, 4.7f }
    }
};

struct Wave
{
    uint32 Stage;
    Rank Ranks[5];                              // RANK_NONE: nobody
};

Wave const Waves[] =
{
    { STAGE_BOARDERS,    { RANK_SWASHBUCKLER, RANK_SWASHBUCKLER, RANK_CANNONEER } },
    { STAGE_BOARDERS,    { RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_CANNONEER, RANK_DECKHAND, RANK_DECKHAND } },
    { STAGE_BOARDERS,    { RANK_SWASHBUCKLER, RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_SQUALLSHAPER } },
    { STAGE_BOARDERS,    { RANK_OFFICER, RANK_CANNONEER, RANK_SWASHBUCKLER, RANK_DECKHAND, RANK_DECKHAND } },
    { STAGE_BOARDERS,    { RANK_FIRST_MATE, RANK_SWASHBUCKLER, RANK_CANNONEER } },
    { STAGE_SECOND_SHIP, { RANK_SWASHBUCKLER, RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_CANNONEER } },
    { STAGE_SECOND_SHIP, { RANK_OFFICER, RANK_CANNONEER, RANK_DECKHAND, RANK_DECKHAND, RANK_DECKHAND } },
    { STAGE_SECOND_SHIP, { RANK_SWASHBUCKLER, RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_CANNONEER, RANK_SQUALLSHAPER } },
    { STAGE_SECOND_SHIP, { RANK_OFFICER, RANK_SWASHBUCKLER, RANK_SWASHBUCKLER, RANK_SQUALLSHAPER } }
};

Rank const CrewRanks[PlacesOnDeck] = { RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_SQUALLSHAPER, RANK_SWASHBUCKLER };
Rank const PrizeRanks[PrizeSailors] = { RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_DECKHAND, RANK_SWASHBUCKLER,
    RANK_DECKHAND, RANK_DECKHAND, RANK_CANNONEER, RANK_DECKHAND };
Rank const PursuerRanks[] = { RANK_OFFICER, RANK_CANNONEER, RANK_SWASHBUCKLER, RANK_DECKHAND, RANK_DECKHAND };
Rank const OnDeckRanks[PlacesOnDeck] = { RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_SWASHBUCKLER, RANK_CANNONEER };
uint32 const WavesFromBelow = 2;
Rank const BelowRanks[WavesFromBelow][PlacesOnDeck] =
{
    { RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_SQUALLSHAPER, RANK_CANNONEER },
    { RANK_OFFICER, RANK_SWASHBUCKLER, RANK_CANNONEER, RANK_SWASHBUCKLER }
};

uint32 const StepInterval = 1 * IN_MILLISECONDS;
uint32 const StrayTime = 3;                     // seconds
uint32 const BarrelTime = 20;                   // seconds until the explosives of a demolitionist count without a visit
uint32 const PlantTime = 2;                     // seconds beside the place
float const ReachOfHands = 5.0f;
float const TopDeck = 10.0f;                    // lower: the holds, the middle deck of the Alliance (not the Horde's)
float const WaterLine = 1.0f;
uint32 const ExplosionDamage = 25;              // percent of the health

Ship FindShip(Position const& where)
{
    if (where.GetPositionX() > 2400.0f)
        return SHIP_HORDE_FLAGSHIP;

    if (where.GetPositionX() < 2250.0f)
        return SHIP_ALLIANCE_FLAGSHIP;

    return where.GetPositionY() > -4182.0f ? SHIP_ALLIANCE_SECOND : SHIP_HORDE_SECOND;
}
}

class instance_battle_on_the_high_seas : public InstanceMapScript
{
public:
    instance_battle_on_the_high_seas() : InstanceMapScript(BHSScriptName, MapHighSeas) { }

    struct instance_battle_on_the_high_seas_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_battle_on_the_high_seas_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_BOARDERS, "The enemy is swinging over. Fend off the boarding party!"            },
                { WORLD_STATE_STAGE_SECOND,   "Our second ship is under attack. Help its captain!"                  },
                { WORLD_STATE_STAGE_STEAL,
                    "You are on the enemy's ship. Kill the three demolitionists and take their explosives!"         },
                { WORLD_STATE_STAGE_PLANT,    "Plant the explosives at the three marked places in the hold!"        },
                { WORLD_STATE_STAGE_ADMIRAL,  "The cannon takes you to the enemy's flagship. Defeat the admiral!"   },
                { WORLD_STATE_FINISHED,       "The battle on the high seas is won!"                                 }
            }, NPC_KILL_CREDIT, Flagships[TEAM_HORDE].Base)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            SetPersistentDataCount(PERSISTENT_BHS_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnPlayerEnter(Player* player) override
        {
            ScenarioInstance::OnPlayerEnter(player);

            // Without a guide (a game master's teleport): the story of the group's leader
            if (_hasStory)
                return;

            Player const* leader = player;
            if (Group const* group = player->GetGroup())
                if (Player const* other = ObjectAccessor::FindConnectedPlayer(group->GetLeaderGUID()))
                    leader = other;

            uint32 const chapter = leader->GetTeamId() == TEAM_ALLIANCE ? CHAPTER_ALLIANCE : CHAPTER_HORDE;
            SetChapter(chapter);
            OnChapter(chapter);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            // Before the base looks for enemies: they get the health for the size of the group.
            if (GetRank(creature->GetEntry()) != RANK_NONE)
                creature->SetFaction(IsFriendlySailor(creature->GetEntry()) ? FACTION_CREW : FACTION_BOARDERS);

            ScenarioInstance::OnCreatureCreate(creature);
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_READY)
                return IsCountdownRunning() && GetStage() != STAGE_PLANT ? 1 : 0;

            return ScenarioInstance::GetData(type);
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_READY)
                ScenarioInstance::SetData(type, data);
            else if (GetData(DATA_READY))
                SkipCountdown();
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            // Not while a saved copy is loaded
            if (state != DONE || !_isPrepared)
                return true;

            if (type >= DATA_FUSE && type <= DATA_SHOTGUN)
                DropExplosives(GetCreature(type));
            else if (type == DATA_ADMIRAL && !IsFinished())
                Celebrate();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (!_hasStory || !GetAnyPlayer())
                return;

            if (!_isPrepared)
                PrepareStage();

            CollectStrays();
            switch (GetStage())
            {
                case STAGE_BOARDERS:
                case STAGE_SECOND_SHIP:
                    UpdateBoarders();
                    break;
                case STAGE_STEAL:
                    UpdateSteal();
                    break;
                case STAGE_PLANT:
                    UpdatePlant();
                    break;
                case STAGE_ADMIRAL:
                    UpdateAdmiral();
                    break;
                default:
                    break;
            }
        }

    protected:
        void OnChapter(uint32 chapter) override
        {
            if (chapter != CHAPTER_HORDE && chapter != CHAPTER_ALLIANCE)
                return;

            _hasStory = true;
            _side = chapter == CHAPTER_ALLIANCE ? TEAM_ALLIANCE : TEAM_HORDE;
            _enemySide = chapter == CHAPTER_ALLIANCE ? TEAM_HORDE : TEAM_ALLIANCE;
            SetCheckpoint(GetBase());
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            ScenarioInstance::ReadSaveDataMore(data);
            SetCheckpoint(GetBase());
        }

    private:
        enum BHSPersistentData
        {
            PERSISTENT_PLANTED          = PERSISTENT_SCENARIO_COUNT,    // a bit for each place in the hold
            PERSISTENT_BHS_COUNT
        };

        struct Barrel
        {
            ObjectGuid Guid;
            uint32 Time;
        };

        bool IsPlanted(uint32 place) const { return (GetPersistentData(PERSISTENT_PLANTED) & (1 << place)) != 0; }

        bool IsFriendlySailor(uint32 entry) const
        {
            return std::find(std::begin(Sailors[_side]), std::end(Sailors[_side]), entry) != std::end(Sailors[_side]);
        }

        // Where the group belongs now
        Position const& GetBase() const
        {
            switch (GetStage())
            {
                case STAGE_BOARDERS:
                    return Flagships[_side].Base;
                case STAGE_SECOND_SHIP:
                    return SecondShips[_side].Base;
                case STAGE_STEAL:
                case STAGE_PLANT:
                    return Prizes[_enemySide].Base;
                case STAGE_ADMIRAL:
                    return _isBoarded ? LastShips[_enemySide].Base : SecondShips[_side].Base;
                default:
                    return LastShips[_enemySide].Base;
            }
        }

        // The dead get up at the checkpoint by themselves.
        static bool CanMove(Player* player)
        {
            return player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported();
        }

        static void MovePlayer(Player* player, Position const& where)
        {
            player->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(),
                where.GetOrientation(), false, false, true);
        }

        void MoveGroup()
        {
            Position const& where = GetBase();
            SetCheckpoint(where);
            instance->DoForAllPlayers([&where](Player* player)
            {
                if (CanMove(player))
                    MovePlayer(player, where);
            });
        }

        // In the water, on another ship, or just come in
        void CollectStrays()
        {
            Position const& where = GetBase();
            Ship const ship = FindShip(where);
            instance->DoForAllPlayers([&](Player* player)
            {
                uint32& time = _strayTime[player->GetGUID()];
                bool const isStray = CanMove(player)
                    && (FindShip(player->GetPosition()) != ship || player->GetPositionZ() < WaterLine);
                time = isStray ? time + 1 : 0;
                if (time < StrayTime)
                    return;

                time = 0;
                MovePlayer(player, where);
            });
        }

        bool IsPlayerNear(Position const& where, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&where) < range)
                        return true;

            return false;
        }

        void SpeakerSays(uint8 text, Milliseconds delay = 0ms)
        {
            DCPandaria::SayIfText(instance->GetCreature(_speaker), text, GetAnyPlayer(), delay);
        }

        Creature* Summon(uint32 entry, Position const& where, GuidVector& list)
        {
            TempSummon* summon = instance->SummonCreature(entry, where);
            if (summon)
                list.push_back(summon->GetGUID());

            return summon;
        }

        void Dismiss(GuidVector& list)
        {
            for (ObjectGuid const& guid : list)
                if (Creature* creature = instance->GetCreature(guid))
                    creature->DespawnOrUnsummon();

            list.clear();
        }

        uint32 CountEnemies() const
        {
            return uint32(std::count_if(_enemies.begin(), _enemies.end(), [this](ObjectGuid const& guid)
            {
                Creature const* enemy = instance->GetCreature(guid);
                return enemy && enemy->IsAlive();
            }));
        }

        void GoToStage(uint32 stage)
        {
            ShowWorldState(WORLD_STATE_ENEMIES, 0);
            ShowWorldState(WORLD_STATE_STOLEN, 0);
            ShowWorldState(WORLD_STATE_PLANTED, 0);
            StartStage(stage);
            PrepareStage();
            SetCheckpoint(GetBase());
        }

        // Also after a restart of the server: whatever the stage needs is summoned again.
        void PrepareStage()
        {
            _isPrepared = true;
            _wave = 0;
            Dismiss(_enemies);
            if (IsFinished())
            {
                Dismiss(_crew);
                _speaker.Clear();
                if (Creature* admiral = Summon(Fleets[_side].FriendlyAdmiral, LastShips[_enemySide].Friend, _crew))
                    _speaker = admiral->GetGUID();
                return;
            }

            if (GetStage() == STAGE_BOARDERS)
                SummonCrew(Flagships[_side], Fleets[_side].FriendlyAdmiral);
            else if (GetStage() == STAGE_SECOND_SHIP || !instance->GetCreature(_speaker))
                SummonCrew(SecondShips[_side], Fleets[_side].Captain);

            if (GetStage() == STAGE_STEAL)
                SummonPrizeCrew();
            else if (GetStage() == STAGE_PLANT)
            {
                for (uint32 i = 0; i < DemolitionistCount; ++i)
                    MarkPlace(i);

                SendPursuers();
            }
        }

        void SummonCrew(HomeShip const& ship, uint32 speaker)
        {
            Dismiss(_crew);
            _speaker.Clear();
            if (Creature* creature = Summon(speaker, ship.Speaker, _crew))
            {
                // He also speaks while the group is on the enemy's ship.
                creature->setActive(true);
                _speaker = creature->GetGUID();
            }

            for (uint32 i = 0; i < PlacesOnDeck; ++i)
                Summon(Sailors[_side][CrewRanks[i]], ship.Crew[i], _crew);
        }

        // ---------------------------------------------------------------------------------- stages 1 and 2

        void UpdateBoarders()
        {
            uint32 const enemies = CountEnemies();
            ShowWorldState(WORLD_STATE_ENEMIES, enemies);
            if (enemies || IsCountdownRunning())
                return;

            bool const isFlagship = GetStage() == STAGE_BOARDERS;
            if (!_wave && !(isFlagship && GetBossState(DATA_FIRST_MATE) == DONE))
            {
                SpeakerSays(isFlagship ? SAY_FEND_THEM_OFF : SAY_HELP_US, 1500ms);
                StartCountdown(WORLD_STATE_BOARDERS_IN, isFlagship ? 20s : 8s, [this] { SendWave(); });
                return;
            }

            if (_wave && FindWave(_wave))
            {
                SendWave();
                return;
            }

            if (isFlagship)
            {
                SpeakerSays(SAY_VICTORY, 1s);
                StartCountdown(WORLD_STATE_CANNON_IN, 12s, [this]
                {
                    GoToStage(STAGE_SECOND_SHIP);
                    MoveGroup();
                });
            }
            else
            {
                SpeakerSays(SAY_STEAL_EXPLOSIVES, 1s);
                StartCountdown(WORLD_STATE_SWING_IN, 12s, [this]
                {
                    GoToStage(STAGE_STEAL);
                    MoveGroup();
                });
            }
        }

        // The wave with this number (from 0) in the present stage, nullptr after the last
        Wave const* FindWave(uint32 number) const
        {
            for (Wave const& wave : Waves)
                if (wave.Stage == GetStage() && !number--)
                    return &wave;

            return nullptr;
        }

        void SendWave()
        {
            Wave const* wave = FindWave(_wave++);
            if (!wave)
                return;

            HomeShip const& ship = GetStage() == STAGE_BOARDERS ? Flagships[_side] : SecondShips[_side];
            if (GetStage() == STAGE_SECOND_SHIP && !FindWave(_wave))
                SpeakerSays(SAY_LAST_WAVE);

            Dismiss(_enemies);
            for (uint32 i = 0; i < std::size(wave->Ranks); ++i)
            {
                if (wave->Ranks[i] == RANK_NONE)
                    continue;

                uint32 const entry = wave->Ranks[i] == RANK_FIRST_MATE ? Fleets[_enemySide].FirstMate
                    : Sailors[_enemySide][wave->Ranks[i]];
                Position const& landing = ship.Landings[i % PlacesOnDeck];
                Position const from = { landing.GetPositionX() + ship.JumpX, landing.GetPositionY() + ship.JumpY,
                    landing.GetPositionZ() + 8.0f, landing.GetOrientation() };
                if (Creature* boarder = Summon(entry, from, _enemies))
                {
                    boarder->SetHomePosition(landing);
                    boarder->AI()->DoAction(ACTION_BOARD);
                }
            }
        }

        // ---------------------------------------------------------------------------------- stage 3

        void SummonPrizeCrew()
        {
            PrizeShip const& prize = Prizes[_enemySide];
            uint32 dead = 0;
            for (uint32 i = 0; i < DemolitionistCount; ++i)
            {
                if (GetBossState(DATA_FUSE + i) == DONE)
                    ++dead;
                else
                    Summon(Fleets[_enemySide].Demolitionists[i], prize.Demolitionists[i], _enemies);
            }

            if (dead == DemolitionistCount)
                return;

            for (uint32 i = 0; i < PrizeSailors; ++i)
                Summon(Sailors[_enemySide][PrizeRanks[i]], prize.Crew[i], _enemies);
        }

        void DropExplosives(Creature* demolitionist)
        {
            if (!demolitionist || GetStage() != STAGE_STEAL)
                return;

            if (TempSummon* barrel = instance->SummonCreature(NPC_STOLEN_EXPLOSIVES, demolitionist->GetPosition()))
                _barrels.push_back({ barrel->GetGUID(), 0 });
        }

        void UpdateSteal()
        {
            // After a restart no barrel lies there: then the dead demolitionists count.
            std::erase_if(_barrels, [this](Barrel& barrel)
            {
                Creature* creature = instance->GetCreature(barrel.Guid);
                if (creature && ++barrel.Time < BarrelTime
                    && !(barrel.Time > 1 && IsPlayerNear(creature->GetPosition(), ReachOfHands)))
                    return false;

                if (creature)
                    creature->DespawnOrUnsummon();

                return true;
            });

            uint32 dead = 0;
            std::vector<Position> places;
            for (uint32 i = 0; i < DemolitionistCount; ++i)
            {
                if (GetBossState(DATA_FUSE + i) == DONE)
                    ++dead;
                else
                    places.push_back(Prizes[_enemySide].Demolitionists[i]);
            }

            uint32 const stolen = dead - std::min(dead, uint32(_barrels.size()));
            ShowWorldState(WORLD_STATE_STOLEN, stolen);
            ShowWay(places, "Demolitionist");
            if (stolen < DemolitionistCount)
                return;

            GoToStage(STAGE_PLANT);
            SpeakerSays(SAY_PLANT_EXPLOSIVES, 1s);
        }

        // ---------------------------------------------------------------------------------- stage 4

        // The rest of the crew comes down from the decks above.
        void SendPursuers()
        {
            PrizeShip const& prize = Prizes[_enemySide];
            for (uint32 i = 0; i < std::size(PursuerRanks); ++i)
                if (Creature* sailor = Summon(Sailors[_enemySide][PursuerRanks[i]], prize.Crew[i], _enemies))
                    sailor->AI()->DoAction(ACTION_CHARGE);
        }

        // An empty place has a ring on the floor, the other one the explosives.
        void MarkPlace(uint32 place)
        {
            if (Creature* old = instance->GetCreature(_marks[place]))
                old->DespawnOrUnsummon();

            _marks[place].Clear();
            TempSummon* mark = instance->SummonCreature(IsPlanted(place) ? NPC_PLANTED_EXPLOSIVES : NPC_BOMBS_AWAY,
                Prizes[_enemySide].Explosives[place]);
            if (!mark)
                return;

            _marks[place] = mark->GetGUID();
            if (IsPlanted(place))
                return;

            if (Aura* aura = mark->AddAura(SPELL_LANDING_MARK, mark))
            {
                aura->SetMaxDuration(-1);
                aura->SetDuration(-1);
            }
        }

        void UpdatePlant()
        {
            if (IsCountdownRunning())
            {
                if (_isHurried || !IsEverybodyUp())
                    return;

                _isHurried = true;
                StartCountdown(WORLD_STATE_EXPLODES_IN, 3s, [this] { Explode(); });
                return;
            }

            uint32 planted = 0;
            std::vector<Position> places;
            for (uint32 i = 0; i < DemolitionistCount; ++i)
            {
                Position const& place = Prizes[_enemySide].Explosives[i];
                if (!IsPlanted(i))
                {
                    _plantTime[i] = IsPlayerNear(place, ReachOfHands) ? _plantTime[i] + 1 : 0;
                    if (_plantTime[i] < PlantTime)
                    {
                        places.push_back(place);
                        continue;
                    }

                    StorePersistentData(PERSISTENT_PLANTED, GetPersistentData(PERSISTENT_PLANTED) | (1 << i));
                    MarkPlace(i);
                }

                ++planted;
            }

            ShowWorldState(WORLD_STATE_PLANTED, planted);
            ShowWay(places, "Place for the explosives");
            if (planted < DemolitionistCount)
                return;

            // The top deck burns already.
            ShowWorldState(WORLD_STATE_PLANTED, 0);
            Announce("The fuses burn. To the top deck!");
            for (uint32 i = 0; i < DemolitionistCount; ++i)
                Burn(i);

            _isHurried = false;
            ShowWay({ Prizes[_enemySide].Base }, "Top deck");
            StartCountdown(WORLD_STATE_EXPLODES_IN, 25s, [this] { Explode(); });
        }

        bool IsEverybodyUp() const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->GetPositionZ() < TopDeck)
                        return false;

            return true;
        }

        void Burn(uint32 place)
        {
            if (TempSummon* fire = instance->SummonCreature(NPC_FIRE, Prizes[_enemySide].Fires[place]))
                fire->CastSpell(fire, SPELL_CANNON_EXPLOSION, true);
        }

        // The group sees it from the second ship.
        void Explode()
        {
            instance->DoForAllPlayers([](Player* player)
            {
                if (CanMove(player) && player->GetPositionZ() < TopDeck)
                    player->SetHealth(player->GetHealth() - std::min(player->GetHealth() - 1,
                        player->CountPctFromMaxHealth(ExplosionDamage)));
            });

            for (ObjectGuid& mark : _marks)
            {
                if (Creature* creature = instance->GetCreature(mark))
                    creature->DespawnOrUnsummon();

                mark.Clear();
            }

            GoToStage(STAGE_ADMIRAL);
            MoveGroup();
            scheduler.Schedule(1500ms, [this](TaskContext context)
            {
                uint32 const place = DemolitionistCount + context.GetRepeatCounter();
                Burn(place);
                if (place + 1 < PrizeFires)
                    context.Repeat(300ms);
            });
            SpeakerSays(SAY_TEACH_THEM, 5s);
        }

        // ---------------------------------------------------------------------------------- stage 5

        void UpdateAdmiral()
        {
            LastShip const& ship = LastShips[_enemySide];
            if (!_isBoarded)
            {
                if (!IsCountdownRunning())
                    StartCountdown(WORLD_STATE_CANNON_IN, 14s, [this] { BoardFlagship(); });
                return;
            }

            uint32 const enemies = CountEnemies();
            ShowWorldState(WORLD_STATE_ENEMIES, enemies);
            Creature* admiral = GetCreature(DATA_ADMIRAL);
            if (!admiral && GetBossState(DATA_ADMIRAL) != DONE)
                admiral = instance->SummonCreature(Fleets[_enemySide].Admiral, ship.Admiral);

            ShowWay({ ship.Admiral }, _enemySide == TEAM_ALLIANCE ? "Admiral Hodgson" : "Admiral Hagman");
            if (enemies || !admiral || !admiral->IsAlive())
                return;

            if (_wave < WavesFromBelow)
            {
                Dismiss(_enemies);
                uint32 const wave = _wave++;
                for (uint32 i = 0; i < PlacesOnDeck; ++i)
                    if (Creature* sailor = Summon(Sailors[_enemySide][BelowRanks[wave][i]], ship.Below[i], _enemies))
                    {
                        sailor->SetHomePosition(ship.OnDeck[i]);
                        sailor->AI()->DoAction(ACTION_CHARGE);
                    }
                return;
            }

            if (admiral->IsImmuneToPC())
            {
                admiral->SetImmuneToAll(false);
                admiral->SetReactState(REACT_AGGRESSIVE);
            }
        }

        void BoardFlagship()
        {
            LastShip const& ship = LastShips[_enemySide];
            _isBoarded = true;
            _wave = 0;
            Dismiss(_crew);
            _speaker.Clear();
            for (uint32 i = 0; i < PlacesOnDeck; ++i)
                Summon(Sailors[_enemySide][OnDeckRanks[i]], ship.OnDeck[i], _enemies);

            Creature* admiral = GetCreature(DATA_ADMIRAL);
            if (!admiral)
                admiral = instance->SummonCreature(Fleets[_enemySide].Admiral, ship.Admiral);

            MoveGroup();
            DCPandaria::SayIfText(admiral, SAY_THEY_ARE_ON_OUR_SHIP, GetAnyPlayer(), 2s);
        }

        void Celebrate()
        {
            ShowWorldState(WORLD_STATE_ENEMIES, 0);
            FinishScenario();

            // Somebody has to take the group back. The next step of Update calls him.
            _isPrepared = false;
        }

        uint32 _stepTimer = StepInterval;

        bool _hasStory = false;
        TeamId _side = TEAM_HORDE;
        TeamId _enemySide = TEAM_ALLIANCE;

        bool _isPrepared = false;               // the creatures of the stage are there
        uint32 _wave = 0;                       // the next one
        ObjectGuid _speaker;                    // the admiral or the captain of the ship the group defends
        GuidVector _crew;
        GuidVector _enemies;
        std::map<ObjectGuid, uint32> _strayTime;

        std::vector<Barrel> _barrels;
        ObjectGuid _marks[DemolitionistCount];
        uint32 _plantTime[DemolitionistCount] = { };
        bool _isHurried = false;
        bool _isBoarded = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_battle_on_the_high_seas_InstanceMapScript(map);
    }
};

void AddSC_instance_battle_on_the_high_seas()
{
    DCPandaria::AddScenarioGuide({ NPC_ADMIRAL_HAGMAN_OUTSIDE, MapHighSeas, 230,
        "Take us to your flagship. (Scenario \"Battle on the High Seas\", 1 to 3 players)", Flagships[TEAM_HORDE].Base,
        WorldLocation(870, -2509.0f, 497.4f, 2.7f, 3.57f), TEAM_HORDE, CHAPTER_HORDE });
    DCPandaria::AddScenarioGuide({ NPC_ADMIRAL_HODGSON_OUTSIDE, MapHighSeas, 230,
        "Take us to your flagship. (Scenario \"Battle on the High Seas\", 1 to 3 players)",
        Flagships[TEAM_ALLIANCE].Base, WorldLocation(870, -2502.0f, 500.6f, 3.1f, 0.43f), TEAM_ALLIANCE,
        CHAPTER_ALLIANCE });

    new instance_battle_on_the_high_seas();
}
