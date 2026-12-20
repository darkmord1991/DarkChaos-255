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

// DarkChaos downport of the Blackrock Caverns (map 645) instance script, from CataTC 4.3.4.
// AC deltas vs the source:
//   * Raz the Crazed                    -> summoned once per area: Rom'ogg's Reset no longer summons a second Raz
//                                          (it did after every evade) and the area index never goes back
//   * Element Wardens (new)             -> the dead-warden count lives here and is saved, so Obsidius stays free
//                                          after an evade (his AI counted them and lost the count on respawn)
//   * summon forwarding                 -> skipped when the boss summoned the creature himself (this core already
//                                          calls his JustSummoned then)
//   * save data                         -> numbers (CataTC streamed a uint8, i.e. a character)

#include "Creature.h"
#include "CreatureAI.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "blackrock_caverns.h"

namespace BlackrockCaverns
{
ObjectData const creatureData[] =
{
    { BOSS_ROMOGG_BONECRUSHER,          DATA_ROMOGG_BONECRUSHER         },
    { BOSS_CORLA_HERALD_OF_TWILIGHT,    DATA_CORLA_HERALD_OF_TWILIGHT   },
    { BOSS_KARSH_STEELBENDER,           DATA_KARSH_STEELBENDER          },
    { BOSS_BEAUTY,                      DATA_BEAUTY                     },
    { BOSS_ASCENDANT_LORD_OBSIDIUS,     DATA_ASCENDANT_LORD_OBSIDIUS    },
    { NPC_RAZ_THE_CRAZED,               DATA_RAZ_THE_CRAZED             },
    { 0,                                0                               } // End
};

class instance_blackrock_caverns : public InstanceMapScript
{
public:
    instance_blackrock_caverns() : InstanceMapScript(BCScriptName, MapBlackrockCaverns) { }

    struct instance_blackrock_caverns_InstanceMapScript : public InstanceScript
    {
        instance_blackrock_caverns_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            LoadObjectData(creatureData, nullptr);
            _lastRazAreaIndex = RAZ_AREA_INDEX_ROMOGG;
            _deadElementalWardens = 0;
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_ROMOGG_BONECRUSHER && state == DONE)
                if (Creature* raz = GetCreature(DATA_RAZ_THE_CRAZED))
                    if (raz->IsAIEnabled)
                        raz->AI()->DoAction(ACTION_BREAK_OUT_OF_PRISON);

            return true;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_QUAKE:
                case NPC_ANGERED_EARTH:
                    ForwardSummon(DATA_ROMOGG_BONECRUSHER, creature);
                    break;
                case NPC_BOUND_FLAMES:
                    ForwardSummon(DATA_KARSH_STEELBENDER, creature);
                    break;
                case NPC_TWILIGHT_PORTAL:
                    // The vehicle seats are flagged unusable; the click comes from npc_spellclick_spells
                    creature->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_RAZ_LAST_AREA_INDEX:
                    return _lastRazAreaIndex;
                case DATA_DEAD_ELEMENTAL_WARDENS:
                    return _deadElementalWardens;
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_RAZ_LAST_AREA_INDEX:
                    SetRazAreaIndex(data);
                    break;
                case DATA_DEAD_ELEMENTAL_WARDENS:
                    if (_deadElementalWardens < ElementalWardenCount)
                    {
                        ++_deadElementalWardens;
                        SaveToDB();
                    }
                    break;
                default:
                    break;
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << uint32(_lastRazAreaIndex) << ' ' << uint32(_deadElementalWardens) << ' ';
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 areaIndex = RAZ_AREA_INDEX_ROMOGG;
            uint32 deadWardens = 0;
            data >> areaIndex >> deadWardens;
            _lastRazAreaIndex = areaIndex <= RAZ_AREA_INDEX_OBSIDIUS ? uint8(areaIndex) : uint8(RAZ_AREA_INDEX_ROMOGG);
            _deadElementalWardens = uint8(std::min<uint32>(deadWardens, ElementalWardenCount));
        }

    private:
        uint8 _lastRazAreaIndex;
        uint8 _deadElementalWardens;

        // Raz waits in his cage next to Rom'ogg (index 0) and is summoned again further in once the players reach
        // Corla's ledge (1) and Obsidius (2). Rom'ogg asks for the cage summon from his Reset.
        void SetRazAreaIndex(uint32 index)
        {
            if (index > RAZ_AREA_INDEX_OBSIDIUS)
                return;

            if (index == RAZ_AREA_INDEX_ROMOGG)
            {
                if (_lastRazAreaIndex != RAZ_AREA_INDEX_ROMOGG || GetBossState(DATA_ROMOGG_BONECRUSHER) == DONE
                    || GetCreature(DATA_RAZ_THE_CRAZED))
                    return;
            }
            else if (index <= _lastRazAreaIndex)
                return;

            _lastRazAreaIndex = uint8(index);
            instance->SummonCreature(NPC_RAZ_THE_CRAZED, RazTheCrazedSummonPositions[index]);
            SaveToDB();
        }

        void ForwardSummon(uint32 bossData, Creature* summon)
        {
            Creature* boss = GetCreature(bossData);
            if (!boss || !boss->IsAIEnabled)
                return;

            if (TempSummon const* tempSummon = summon->ToTempSummon())
                if (tempSummon->GetSummonerGUID() == boss->GetGUID())
                    return;

            boss->AI()->JustSummoned(summon);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blackrock_caverns_InstanceMapScript(map);
    }
};
}

void AddSC_instance_blackrock_caverns()
{
    using namespace BlackrockCaverns;
    new instance_blackrock_caverns();
}
