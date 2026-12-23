/*
 * Greenstone Village (map 1024) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_greenstone_village.cpp and greenstone_village.cpp of
 * src/server/scripts/Pandaria/Scenarios/GreenstoneVillage at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_greenstone_village    map 1024
 *
 * Five stages:
 *   Rescue the villagers       seven villagers cower between spirits of the forest. One is safe when the spirits
 *                              nearby are dead.
 *   Rescue the dojo            the Jade Destroyer or the Beast of Jade besieges Brewmaster Tzu.
 *   Find the stolen barrels    seventeen barrels of brew lie about in the forest, Tzu needs seven.
 *   Rescue the masons          three masons lie among the spirits of their quarter.
 *   Vengeful Hui               the spirit of the mountain.
 *
 * DC deltas vs LoA:
 *   * A flag on the map leads to the next villager, barrel or mason (MoP: marks of the scenario on the map).
 *   * A barrel is found by going to it, and Tzu's apprentices take it home. In MoP a player carries one after the other
 *     to Tzu. After five minutes the brew is ready anyway.
 *   * A mason gets up when the spirits nearby are dead and a player comes near (MoP: by a click).
 *   * Tzu's Volatile Greenstone Brew is a buff that explodes by itself at times when its bearer strikes (MoP: a
 *     button).
 *   * The monster in the dojo and Hui are summoned for their stage (LoA: spawned and hidden).
 *   * The villagers call when a player comes near (LoA: area triggers, which this client does not have).
 */

#include "Creature.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "greenstone_village_dc.h"
#include "pandaria_scenario.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace GreenstoneVillage;

namespace
{
enum Texts
{
    // Villagers and masons
    SAY_HELP                    = 0,
    SAY_THANKS                  = 1,
    SAY_MASON_THANKS            = 0,
    SAY_LIN_HUI                 = 2,
    SAY_LIN_TOO_FAR             = 3,

    // Tzu
    SAY_TZU_THANKS              = 0,
    SAY_TZU_TIRED               = 1,
    SAY_TZU_BARRELS             = 2,
    SAY_TZU_BARREL_HOME         = 3,
    SAY_TZU_BREW                = 4,

    SAY_ZUE_RUN                 = 0
};

enum Spells
{
    SPELL_VOLATILE_BREW         = 119091
};

enum WorldStates
{
    WORLD_STATE_STAGE_VILLAGERS = 9630,
    WORLD_STATE_STAGE_DOJO      = 9631,
    WORLD_STATE_STAGE_BARRELS   = 9632,
    WORLD_STATE_STAGE_MASONS    = 9633,
    WORLD_STATE_STAGE_HUI       = 9634,
    WORLD_STATE_FINISHED        = 9635,
    WORLD_STATE_VILLAGERS       = 9636,         // how many are safe
    WORLD_STATE_BARRELS         = 9637,         // how many are found
    WORLD_STATE_BREW_READY_IN   = 9638,         // seconds
    WORLD_STATE_MASONS          = 9639,         // how many are safe
    WORLD_STATE_HUI_IN          = 9640          // seconds
};

// Somebody to rescue from the spirits that were spawned within the range
struct Captive
{
    uint32 Entry;
    uint32 Stage;
    float Range;
};

Captive const Captives[] =
{
    { NPC_PORTLY_SHUNG,     STAGE_VILLAGERS, 20.0f },
    { NPC_WOODCARVER_LIUPO, STAGE_VILLAGERS, 20.0f },
    { NPC_LA_THE_GENTLE,    STAGE_VILLAGERS, 20.0f },
    { NPC_MEILA,            STAGE_VILLAGERS, 20.0f },
    { NPC_GRACEFUL_SWAN,    STAGE_VILLAGERS, 24.0f },       // the Cursed Brew in her inn as well
    { NPC_SCRIBE_RINJI,     STAGE_VILLAGERS, 20.0f },
    { NPC_MAYOR_LIN,        STAGE_VILLAGERS, 20.0f },
    { NPC_BARREL_CHEST_HUO, STAGE_MASONS,    15.0f },
    { NPC_STONECUTTER_LON,  STAGE_MASONS,    15.0f },
    { NPC_KIRI_JADE_EYES,   STAGE_MASONS,    15.0f }
};

ObjectData const creatureData[] =
{
    { NPC_COWARDLY_ZUE,   DATA_ZUE },
    { NPC_BREWMASTER_TZU, DATA_TZU },
    { 0,                  0        }
};

Position const Entrance = { 2006.24f, -2032.13f, 220.9f, 1.63f };
Position const ZueWaits = { 2005.0f, -2036.0f, 221.6f, 1.6f };
Position const LinLands = { 1984.63f, -1918.79f, 203.92f, 5.441f };
Position const TzuRests = { 1951.65f, -1880.72f, 202.69f, 4.0f };
Position const MonsterPos = { 1938.19f, -1861.92f, 203.4f, 4.57f };
Position const HuiPos = { 2257.34f, -1835.97f, 231.03f, 4.637f };

uint32 const BarrelsWanted = 7;
float const CallRange = 35.0f;
float const RescueRange = 40.0f;
float const MasonRange = 15.0f;
float const BarrelRange = 6.0f;
Seconds const BarrelTime = 300s;
Seconds const HuiWait = 15s;
uint32 const StepInterval = 1 * IN_MILLISECONDS;

bool IsSpirit(uint32 entry)
{
    switch (entry)
    {
        case NPC_WILY_WOODLING:
        case NPC_SASSY_SEEDLING:
        case NPC_GREENSTONE_TERROR:
        case NPC_CURSED_JADE:
        case NPC_BELLIGERENT_BLOSSOM:
        case NPC_CURSED_BREW:
            return true;
        default:
            return false;
    }
}
}

class instance_greenstone_village : public InstanceMapScript
{
public:
    instance_greenstone_village() : InstanceMapScript(GSVScriptName, MapGreenstoneVillage) { }

    struct instance_greenstone_village_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_greenstone_village_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_VILLAGERS, "Rescue the villagers of Greenstone from the forest spirits!"      },
                { WORLD_STATE_STAGE_DOJO,      "Rescue Brewmaster Tzu in the dojo!"                               },
                { WORLD_STATE_STAGE_BARRELS,   "Find the stolen barrels of brew in the forest round the village!" },
                { WORLD_STATE_STAGE_MASONS,
                    "Rescue the masons north of the village! Tzu's brew explodes at times when you strike."       },
                { WORLD_STATE_STAGE_HUI,       "The masons are safe, but the mountain trembles..."                },
                { WORLD_STATE_FINISHED,        "Greenstone Village is safe!"                                      }
            }, NPC_VENGEFUL_HUI, Entrance)
        {
            SetHeaders(DataHeader);
            SetBossNumber(ENCOUNTER_COUNT);
            LoadObjectData(creatureData, nullptr);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);

            uint32 const entry = creature->GetEntry();
            if (entry == NPC_BURGLED_BARREL)
                _barrels.push_back(creature->GetGUID());
            else if (IsSpirit(entry) && !creature->IsSummon())
                _spirits.push_back({ creature->GetGUID(), creature->GetPosition() });
            else
                for (uint32 i = 0; i < std::size(Captives); ++i)
                    if (Captives[i].Entry == entry)
                    {
                        _captives[i].Guid = creature->GetGUID();
                        ShowFear(creature, Captives[i], !IsStageDone(Captives[i].Stage));
                    }
        }

        void OnPlayerLeave(Player* player) override
        {
            ScenarioInstance::OnPlayerLeave(player);
            player->RemoveAurasDueToSpell(SPELL_VOLATILE_BREW);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!ScenarioInstance::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            if (type == DATA_JADE_MONSTER && GetStage() == STAGE_DOJO)
                StartBarrels();
            else if (type == DATA_HUI && !IsFinished())
                FinishScenario();

            return true;
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);
            if (IsFinished())
                return;

            if (_stepTimer > diff)
            {
                _stepTimer -= diff;
                return;
            }

            _stepTimer = StepInterval;
            if (GetAnyPlayer())
                UpdateStep();
        }

    private:
        struct Spirit
        {
            ObjectGuid Guid;
            Position Home;
        };

        struct CaptiveState
        {
            ObjectGuid Guid;
            bool HasCalled = false;
            bool IsRescued = false;
        };

        bool IsStageDone(uint32 stage) const { return GetStage() > stage; }

        void Says(uint32 dataType, uint8 text)
        {
            DCPandaria::SayIfText(GetCreature(dataType), text);
        }

        bool IsPlayerNear(WorldObject const* object, float range) const
        {
            for (auto const& ref : instance->GetPlayers())
                if (Player const* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDist(object, range))
                        return true;

            return false;
        }

        void UpdateStep()
        {
            // The quarter of the masons: the flag on the map needs to know where they are.
            if (!_isQuarterLoaded)
            {
                _isQuarterLoaded = true;
                instance->LoadGrid(HuiPos.GetPositionX(), HuiPos.GetPositionY());
            }

            switch (GetStage())
            {
                case STAGE_VILLAGERS:
                    if (Creature* zue = GetCreature(DATA_ZUE); zue && !_zueRan && IsPlayerNear(zue, 60.0f))
                    {
                        _zueRan = true;
                        DCPandaria::SayIfText(zue, SAY_ZUE_RUN);
                        zue->SetWalk(false);
                        zue->SetHomePosition(ZueWaits);
                        zue->GetMotionMaster()->MovePoint(0, ZueWaits);
                    }

                    if (UpdateCaptives(WORLD_STATE_VILLAGERS, "Villager in danger", RescueRange))
                        StartStage(STAGE_DOJO);
                    break;
                case STAGE_DOJO:
                    UpdateDojo();
                    break;
                case STAGE_BARRELS:
                    UpdateBarrels();
                    break;
                case STAGE_MASONS:
                    GiveBrew();
                    if (UpdateCaptives(WORLD_STATE_MASONS, "Mason in danger", MasonRange))
                        StartStage(STAGE_HUI);
                    break;
                case STAGE_HUI:
                    GiveBrew();
                    UpdateHui();
                    break;
                default:
                    break;
            }
        }

        // ---------------------------------------------------------------------------------- villagers and masons

        static void ShowFear(Creature* creature, Captive const& captive, bool isInDanger)
        {
            if (captive.Stage == STAGE_MASONS)
                creature->SetStandState(isInDanger ? UNIT_STAND_STATE_SLEEP : UNIT_STAND_STATE_STAND);
            else if (!isInDanger)
                creature->ClearEmoteState();
            else
                creature->SetEmoteState(captive.Entry == NPC_LA_THE_GENTLE ? EMOTE_STATE_READY2H : EMOTE_STATE_COWER);
        }

        bool AreSpiritsDead(Creature const* captive, float range) const
        {
            return std::none_of(_spirits.begin(), _spirits.end(), [&](Spirit const& spirit)
            {
                if (spirit.Home.GetExactDist2d(captive) > range)
                    return false;

                Creature const* creature = instance->GetCreature(spirit.Guid);
                return creature && creature->IsAlive();
            });
        }

        // True when everybody of this stage is safe
        bool UpdateCaptives(uint32 worldState, char const* flagName, float range)
        {
            uint32 rescued = 0, all = 0;
            std::vector<Position> inDanger;
            for (uint32 i = 0; i < std::size(Captives); ++i)
            {
                Captive const& captive = Captives[i];
                if (captive.Stage != GetStage())
                    continue;

                ++all;
                CaptiveState& state = _captives[i];
                Creature* creature = instance->GetCreature(state.Guid);
                if (state.IsRescued || !creature)
                {
                    rescued += state.IsRescued ? 1 : 0;
                    continue;
                }

                if (!state.HasCalled && captive.Stage == STAGE_VILLAGERS && IsPlayerNear(creature, CallRange))
                {
                    state.HasCalled = true;
                    DCPandaria::SayIfText(creature, SAY_HELP);
                }

                // The spirits of a place nobody has been to are not there yet.
                if (IsPlayerNear(creature, range) && AreSpiritsDead(creature, captive.Range))
                {
                    state.IsRescued = true;
                    ++rescued;
                    Rescue(creature, captive);
                    continue;
                }

                inDanger.push_back(creature->GetPosition());
            }

            ShowWorldState(worldState, rescued);
            ShowWay(inDanger, flagName);
            if (rescued < all)
                return false;

            ShowWorldState(worldState, 0);
            return true;
        }

        // The place of the nearest player who stands on the ground. Without one the old checkpoint stays.
        void SetCheckpointAt(Creature const* creature)
        {
            Player const* rescuer = nullptr;
            for (auto const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->IsGameMaster() || player->IsFalling())
                    continue;

                if (!rescuer || creature->GetExactDistSq(player) < creature->GetExactDistSq(rescuer))
                    rescuer = player;
            }

            if (rescuer)
                SetCheckpoint(rescuer->GetPosition());
        }

        void Rescue(Creature* creature, Captive const& captive)
        {
            ShowFear(creature, captive, false);
            DCPandaria::SayIfText(creature, captive.Stage == STAGE_MASONS ? SAY_MASON_THANKS : SAY_THANKS);
            SetCheckpointAt(creature);

            if (captive.Entry != NPC_MAYOR_LIN)
                return;

            // She has fled onto a rock.
            DCPandaria::SayIfText(creature, SAY_LIN_HUI, nullptr, 3s);
            DCPandaria::SayIfText(creature, SAY_LIN_TOO_FAR, nullptr, 7s);
            ObjectGuid const guid = creature->GetGUID();
            scheduler.Schedule(11s, [this, guid](TaskContext const& /*context*/)
            {
                if (Creature* lin = instance->GetCreature(guid))
                {
                    lin->SetHomePosition(LinLands);
                    lin->GetMotionMaster()->MoveJump(LinLands, 15.0f, 5.0f);
                }
            });
        }

        // ---------------------------------------------------------------------------------- the dojo

        void UpdateDojo()
        {
            if (GetBossState(DATA_JADE_MONSTER) == DONE)
            {
                StartBarrels();
                return;
            }

            ShowWay({ MonsterPos }, "The dojo");
            Creature const* monster = instance->GetCreature(_monster);
            if (monster && monster->IsAlive())
                return;

            if (TempSummon* summon = instance->SummonCreature(urand(0, 1) ? NPC_JADE_DESTROYER : NPC_BEAST_OF_JADE,
                MonsterPos))
                _monster = summon->GetGUID();
        }

        void StartBarrels()
        {
            StartStage(STAGE_BARRELS);
            SetCheckpoint(TzuRests);
            scheduler.Schedule(2s, [this](TaskContext const& /*context*/) { Says(DATA_TZU, SAY_TZU_THANKS); })
                .Schedule(5s, [this](TaskContext const& /*context*/)
            {
                Says(DATA_TZU, SAY_TZU_TIRED);
                if (Creature* tzu = GetCreature(DATA_TZU))
                {
                    tzu->SetWalk(true);
                    tzu->SetHomePosition(TzuRests);
                    tzu->GetMotionMaster()->MovePoint(0, TzuRests);
                }
            }).Schedule(11s, [this](TaskContext const& /*context*/) { Says(DATA_TZU, SAY_TZU_BARRELS); });
        }

        // ---------------------------------------------------------------------------------- the barrels

        void UpdateBarrels()
        {
            if (!IsCountdownRunning())
                StartCountdown(WORLD_STATE_BREW_READY_IN, BarrelTime, [this] { BrewIsReady(); });

            std::vector<Position> hidden;
            std::erase_if(_barrels, [&](ObjectGuid const& guid)
            {
                Creature* barrel = instance->GetCreature(guid);
                if (!barrel || !barrel->IsAlive())
                    return true;

                if (!IsPlayerNear(barrel, BarrelRange))
                {
                    hidden.push_back(barrel->GetPosition());
                    return false;
                }

                ++_barrelsFound;
                barrel->DespawnOrUnsummon(2s);
                Announce(Acore::StringFormat("Tzu's apprentices take the barrel home: {} of {}.", _barrelsFound,
                    BarrelsWanted));
                if (_barrelsFound < BarrelsWanted)
                    Says(DATA_TZU, SAY_TZU_BARREL_HOME);
                return true;
            });

            if (_barrelsFound >= BarrelsWanted)
            {
                SkipCountdown();
                return;
            }

            ShowWorldState(WORLD_STATE_BARRELS, _barrelsFound);
            ShowWay(hidden, "Stolen barrel");
        }

        void BrewIsReady()
        {
            ShowWorldState(WORLD_STATE_BARRELS, 0);
            StartStage(STAGE_MASONS);
            Says(DATA_TZU, SAY_TZU_BREW);
        }

        // Again for whoever has died or comes later
        void GiveBrew()
        {
            instance->DoForAllPlayers([](Player* player)
            {
                if (player->IsAlive() && !player->HasAura(SPELL_VOLATILE_BREW))
                    player->CastSpell(player, SPELL_VOLATILE_BREW, true);
            });
        }

        // ---------------------------------------------------------------------------------- Hui

        void UpdateHui()
        {
            Creature const* hui = instance->GetCreature(_hui);
            if (IsCountdownRunning() || (hui && hui->IsAlive()))
                return;

            StartCountdown(WORLD_STATE_HUI_IN, HuiWait, [this]
            {
                Announce("Vengeful Hui has appeared in the Masons' Quarter, north of Greenstone Village. "
                    "Challenge him!");
                ShowWay({ HuiPos }, "Vengeful Hui");
                if (TempSummon* summon = instance->SummonCreature(NPC_VENGEFUL_HUI, HuiPos))
                    _hui = summon->GetGUID();
            });
        }

        uint32 _stepTimer = StepInterval;
        bool _isQuarterLoaded = false;
        std::vector<Spirit> _spirits;
        CaptiveState _captives[std::size(Captives)];
        bool _zueRan = false;
        ObjectGuid _monster;
        GuidVector _barrels;
        uint32 _barrelsFound = 0;
        ObjectGuid _hui;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_greenstone_village_InstanceMapScript(map);
    }
};

void AddSC_instance_greenstone_village()
{
    new instance_greenstone_village();
}
