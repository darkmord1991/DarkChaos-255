/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Darkheart Thicket (map 1466): the instance.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/instance_darkheart_thicket.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 * DC deltas vs LegionCore:
 *   * Saved besides the bosses: the druids' death in Glaidalis' grove, and which of the five Nightmare Dwellers are
 *     dead.
 *   * The invisible dome that keeps the group out of the grove while the druids die opens by itself after twelve
 *     seconds, whatever happens to Glaidalis meanwhile.
 *   * The thorn doors are the real ones of the live game (LegionCore had fire doors of its own). Oakheart has none
 *     there.
 *   * The eggs in the corridor before Dresaron hatch when somebody steps on them, never more than four at a time.
 *   * Bots that are still on their way when the doors shut are taken in.
 */

#include "AreaBoundary.h"
#include "InstanceMapScript.h"
#include "darkheart_thicket_dc.h"

namespace DarkheartThicket
{
DoorData const doorData[] =
{
    { GO_GLAIDALIS_THORNS_FIRST,      DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 1,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 2,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 3,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 4,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 5,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 6,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 7,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 8,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 9,  DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 10, DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 11, DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 12, DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 13, DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_FIRST + 14, DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_GLAIDALIS_THORNS_LAST,       DATA_GLAIDALIS, DOOR_TYPE_ROOM },
    { GO_DRESARON_ENTRANCE,           DATA_DRESARON,  DOOR_TYPE_ROOM },
    { GO_DRESARON_EXIT,               DATA_DRESARON,  DOOR_TYPE_ROOM },
    { GO_XAVIUS_ENTRANCE,             DATA_XAVIUS,    DOOR_TYPE_ROOM },
    { 0,                              0,              DOOR_TYPE_ROOM }
};

ObjectData const creatureData[] =
{
    { NPC_GLAIDALIS,       DATA_GLAIDALIS      },
    { NPC_OAKHEART,        DATA_OAKHEART       },
    { NPC_DRESARON,        DATA_DRESARON       },
    { NPC_SHADE_OF_XAVIUS, DATA_XAVIUS         },
    { 0,                   0                   }
};

ObjectData const gameObjectData[] =
{
    { GO_GLAIDALIS_DOME,   DATA_GLAIDALIS_DOME },
    { 0,                   0                   }
};

BossBoundaryData const boundaries =
{
    { DATA_GLAIDALIS, new CircleBoundary(GlaidalisCenter, 58.0) },
    { DATA_OAKHEART,  new CircleBoundary(OakheartCenter,  75.0) },
    { DATA_DRESARON,  new CircleBoundary(DresaronCenter,  75.0) },
    { DATA_XAVIUS,    new CircleBoundary(XaviusCenter,    65.0) }
};

// Where a bot is set down that the shut doors would keep out: just behind the way in.
struct Room
{
    uint32 boss;
    Position center;
    float radius;
    Position inside;
};

Room const rooms[] =
{
    { DATA_GLAIDALIS, GlaidalisCenter, 42.0f, { 2918.0f,  1972.0f,  190.0f, 3.4f } },
    { DATA_DRESARON,  DresaronCenter,  52.0f, { 3042.0f,  1512.0f,  139.0f, 3.9f } },
    { DATA_XAVIUS,    XaviusCenter,    48.0f, { 2727.0f,  1350.0f,  129.0f, 4.1f } }
};

Seconds const DomeTime = 12s;
Seconds const LongGone = 604800s;                   // a week: longer than any instance lives
std::size_t const MaxCorridorWhelplings = 4;
}

using namespace DarkheartThicket;

class instance_darkheart_thicket : public InstanceMapScript
{
public:
    instance_darkheart_thicket() : InstanceMapScript(DHTScriptName, MapDarkheartThicket) { }

    struct instance_darkheart_thicket_InstanceMapScript : public InstanceScript
    {
        instance_darkheart_thicket_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_COUNT);
            LoadBossBoundaries(boundaries);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(1s, [this](TaskContext context)
            {
                CheckCorridorEggs();
                context.Repeat(500ms);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_DRUIDIC_PRESERVER:
                case NPC_DRUIDIC_PRESERVER_2:
                    if (GetPersistentData(PERSISTENT_GLAIDALIS_INTRO))
                        creature->DespawnOrUnsummon(1s, LongGone);
                    break;
                case NPC_CORRUPTED_DRAGON_EGG:
                    if (GetBossState(DATA_DRESARON) == DONE)
                        creature->DespawnOrUnsummon(1s, LongGone);
                    break;
                case NPC_SHIELD_STALKER:
                    _shield = creature->GetGUID();
                    if (GetPersistentData(PERSISTENT_GLAIDALIS_INTRO))
                        creature->m_Events.AddEventAtOffset([creature]
                        {
                            creature->RemoveAurasDueToSpell(SPELL_GIANT_SHIELD);
                        }, 1s);
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            InstanceScript::OnUnitDeath(unit);

            if (unit->GetEntry() == NPC_NIGHTMARE_DWELLER)
                if (Creature* creature = unit->ToCreature())
                    RecordDweller(uint32(creature->GetSpawnId()));
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state == IN_PROGRESS)
                for (Room const& room : rooms)
                    if (room.boss == type)
                        scheduler.Schedule(2s, [this, &room](TaskContext /*context*/)
                        {
                            if (GetBossState(room.boss) == IN_PROGRESS)
                                DCLegionFight::GatherBots(instance, room.center, room.radius, 25.0f, room.inside);
                        });

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_GLAIDALIS_INTRO || GetPersistentData(PERSISTENT_GLAIDALIS_INTRO))
                return;

            if (data == IN_PROGRESS)
            {
                HandleGameObject(DATA_GLAIDALIS_DOME, false);
                scheduler.Schedule(DomeTime, [this](TaskContext /*context*/)
                {
                    HandleGameObject(DATA_GLAIDALIS_DOME, true);
                });
            }
            else if (data == DONE)
            {
                StorePersistentData(PERSISTENT_GLAIDALIS_INTRO, DONE);
                HandleGameObject(DATA_GLAIDALIS_DOME, true);
                if (Creature* stalker = instance->GetCreature(_shield))
                    stalker->RemoveAurasDueToSpell(SPELL_GIANT_SHIELD);
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_GLAIDALIS_INTRO:
                    return GetPersistentData(PERSISTENT_GLAIDALIS_INTRO);
                case DATA_OAKHEART_AWAKE:
                    return IsOakheartAwake() ? 1 : 0;
                default:
                    return 0;
            }
        }

    private:
        bool IsOakheartAwake() const
        {
            if (GetBossState(DATA_OAKHEART) == DONE)
                return true;

            for (uint32 slot = 0; slot < DwellerCount; ++slot)
                if (!GetPersistentData(PERSISTENT_DWELLER_FIRST + slot))
                    return false;

            return true;
        }

        // The spawn id stays the same over a restart; a Dweller that has come back does not count twice.
        void RecordDweller(uint32 spawnId)
        {
            if (!spawnId)
                return;

            for (uint32 slot = 0; slot < DwellerCount; ++slot)
            {
                uint32 const known = GetPersistentData(PERSISTENT_DWELLER_FIRST + slot);
                if (known == spawnId)
                    return;

                if (known)
                    continue;

                StorePersistentData(PERSISTENT_DWELLER_FIRST + slot, spawnId);
                if (IsOakheartAwake())
                    DCLegionFight::SendAction(GetCreature(DATA_OAKHEART), ACTION_AWAKEN_OAKHEART);
                return;
            }
        }

        void CheckCorridorEggs()
        {
            for (Player* player : DCLegionFight::LivingPlayers(instance))
            {
                // The corridor between Oakheart and Dresaron; nobody looks for eggs anywhere else.
                if (player->GetPositionX() < 3040.0f || player->GetPositionY() < 1520.0f ||
                    player->GetPositionY() > 1660.0f)
                    continue;

                Creature* egg = player->FindNearestCreature(NPC_CORRUPTED_EGG, 1.0f);
                if (!egg)
                    continue;

                std::list<Creature*> whelplings;
                player->GetCreatureListWithEntryInGrid(whelplings, NPC_CORRIDOR_WHELPLING, 60.0f);
                std::erase_if(whelplings, [](Creature* whelpling) { return !whelpling->IsAlive(); });
                if (whelplings.size() >= MaxCorridorWhelplings)
                    continue;

                if (Creature* whelpling = egg->SummonCreature(NPC_CORRIDOR_WHELPLING, egg->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20000))
                    whelpling->AI()->AttackStart(player);
                egg->KillSelf();
            }
        }

        ObjectGuid _shield;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_darkheart_thicket_InstanceMapScript(map);
    }
};

void AddSC_instance_darkheart_thicket_dc()
{
    new instance_darkheart_thicket();
}
