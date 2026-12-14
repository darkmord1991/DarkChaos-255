/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// DarkChaos downport of the Grim Batol (map 670) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * OnUnitDeath (no AC hook)          -> the Battered Red Drake reports its Net's death (DATA_NET_DESTROYED);
//                                          five destroyed Nets free the drakes, as before
//   * EncounterCount 5                  -> 4 (the four bosses; CataTC's fifth slot was never used)
//   * save data                         -> the drake state is streamed as a number (CataTC streamed a uint8, i.e.
//                                          a character, and read it back the same way)
//   * drake despawn                     -> skips drakes whose vehicle kit is in use (CataTC asked for a charmer)

#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Vehicle.h"
#include "grim_batol.h"

namespace GrimBatol
{
ObjectData const creatureData[] =
{
    { BOSS_GENERAL_UMBRISS,         DATA_GENERAL_UMBRISS            },
    { BOSS_FORGEMASTER_THRONGUS,    DATA_FORGEMASTER_THRONGUS       },
    { BOSS_DRAHGA_SHADOWBURNER,     DATA_DRAHGA_SHADOWBURNER        },
    { BOSS_ERUDAX,                  DATA_ERUDAX                     },
    { NPC_VALIONA,                  DATA_VALIONA                    },
    { NPC_FACELESS_PORTAL_STALKER,  DATA_FACELESS_PORTAL_STALKER    },
    { 0,                            0                               } // End
};

enum Events
{
    EVENT_DESPAWN_BATTERED_RED_DRAKES = 1
};

uint8 const NetsToFreeTheDrakes = 5;

class instance_grim_batol : public InstanceMapScript
{
public:
    instance_grim_batol() : InstanceMapScript(GBScriptName, MapGrimBatol) { }

    struct instance_grim_batol_InstanceMapScript : public InstanceScript
    {
        instance_grim_batol_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, nullptr);
            _initialized = false;
            _destroyedNets = 0;
            _batteredRedDrakeState = STATE_EMPRISONED;
        }

        void OnPlayerEnter(Player* /*player*/) override
        {
            if (_initialized)
                return;

            if (_batteredRedDrakeState != STATE_DESPAWNED)
                instance->SummonCreatureGroup(SUMMON_GROUP_BATTERED_DRAKES);

            _initialized = true;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_BLITZ_STALKER:
                case NPC_GROUND_SIEGE_STALKER:
                    ForwardSummon(DATA_GENERAL_UMBRISS, creature);
                    break;
                case NPC_CAVE_IN_STALKER:
                case NPC_FIXATE_STALKER:
                    ForwardSummon(DATA_FORGEMASTER_THRONGUS, creature);
                    break;
                case NPC_INVOKED_FLAMING_SPIRIT:
                case NPC_SEEPING_TWILIGHT:
                case NPC_DEVOURING_FLAMES:
                    ForwardSummon(DATA_DRAHGA_SHADOWBURNER, creature);
                    break;
                case NPC_SHADOW_GALE_STALKER:
                case NPC_HATCHED_TWILIGHT_EGG:
                case NPC_TWILIGHT_HATCHLING:
                    ForwardSummon(DATA_ERUDAX, creature);
                    break;
                case NPC_ALEXSTRASZAS_EGG:
                    creature->SetCorpseDelay(DAY);
                    creature->SetHealth(creature->GetMaxHealth());
                    _alexstraszasEggGuidSet.insert(creature->GetGUID());
                    break;
                case NPC_BATTERED_RED_DRAKE_BOMBARDMENT:
                    _batteredRedDrakeGuidSet.insert(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type != DATA_ERUDAX)
                return true;

            if (Creature* portal = GetCreature(DATA_FACELESS_PORTAL_STALKER))
            {
                if (state == IN_PROGRESS)
                    portal->CastSpell(portal, SPELL_PORTAL_VISUAL);
                else
                    portal->RemoveAurasDueToSpell(SPELL_PORTAL_VISUAL);
            }

            if (state == FAIL)
            {
                for (ObjectGuid const& guid : _alexstraszasEggGuidSet)
                    if (Creature* egg = instance->GetCreature(guid))
                        egg->DespawnOrUnsummon(0ms, 30s);

                _alexstraszasEggGuidSet.clear();
            }
            else if (state == DONE)
            {
                for (ObjectGuid const& guid : _alexstraszasEggGuidSet)
                    if (Creature* egg = instance->GetCreature(guid))
                        egg->DespawnOrUnsummon();
            }
            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_BATTERED_RED_DRAKE_STATE)
                return _batteredRedDrakeState;

            return 0;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            switch (type)
            {
                case DATA_NET_DESTROYED:
                    if (++_destroyedNets == NetsToFreeTheDrakes && _batteredRedDrakeState == STATE_EMPRISONED)
                    {
                        _batteredRedDrakeState = STATE_FREED;
                        SaveToDB();
                    }
                    break;
                case DATA_START_BATTERED_RED_DRAKE_DESPAWN_EVENT:
                    _batteredRedDrakeState = STATE_DESPAWNED;
                    SaveToDB();
                    if (!_events.HasTimeUntilEvent(EVENT_DESPAWN_BATTERED_RED_DRAKES))
                        _events.ScheduleEvent(EVENT_DESPAWN_BATTERED_RED_DRAKES, 3min);
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId != EVENT_DESPAWN_BATTERED_RED_DRAKES)
                    continue;

                for (ObjectGuid const& guid : _batteredRedDrakeGuidSet)
                    if (Creature* drake = instance->GetCreature(guid))
                        if (!drake->GetVehicleKit() || !drake->GetVehicleKit()->IsVehicleInUse())
                            drake->DespawnOrUnsummon();
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << uint32(_batteredRedDrakeState) << ' ';
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 state = STATE_EMPRISONED;
            data >> state;
            _batteredRedDrakeState = state <= STATE_DESPAWNED ? uint8(state) : uint8(STATE_EMPRISONED);
        }

    private:
        GuidSet _alexstraszasEggGuidSet;
        GuidSet _batteredRedDrakeGuidSet;
        uint8 _batteredRedDrakeState;
        uint8 _destroyedNets;
        bool _initialized;
        EventMap _events;

        void ForwardSummon(uint32 bossData, Creature* summon)
        {
            if (Creature* boss = GetCreature(bossData))
                if (boss->IsAIEnabled)
                    boss->AI()->JustSummoned(summon);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_grim_batol_InstanceMapScript(map);
    }
};
}

void AddSC_instance_grim_batol()
{
    using namespace GrimBatol;
    new instance_grim_batol();
}
