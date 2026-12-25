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
 * Court of Stars (map 1571) instance script.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/instance_court_of_stars.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   instance_court_of_stars            map 1571
 *
 * DC deltas vs LegionCore:
 *   * Who the spy is and what every guest wears comes from one saved number, so a restart changes nothing. The sixteen
 *     costumes are Legion's; each one is worn once. The five gossips next to the hall tell one true thing each about
 *     the spy's costume (Legion's own lines), so that the clues always name one single guest.
 *   * Nobody has to talk to anybody: a group without a human finds the spy by itself after a few seconds in the hall,
 *     and with humans the spy gives up after eight minutes.
 *   * The guard at the door of the hall looks for Ly'leth's mask: humans without it are sent back to them, bots
 *     get it on the way.
 *   * The beacons that have been put out are saved, and so are the posts Talixae's guards were sent to.
 *   * The boss scripts look after their places themselves.
 */

#include "GameObject.h"
#include "InstanceMapScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "court_of_stars_dc.h"
#include <array>
#include <numeric>

using namespace CourtOfStars;

namespace
{
DoorData const doorData[] =
{
    { GO_WAYPOINT_DOOR,        DATA_GERDO,     DOOR_TYPE_PASSAGE },
    { GO_MANOR_DOOR,           DATA_TALIXAE,   DOOR_TYPE_PASSAGE },
    { GO_SKYWARD_TERRACE_DOOR, DATA_SPY,       DOOR_TYPE_PASSAGE },
    { GO_SKYWARD_TERRACE_DOOR, DATA_MELANDRUS, DOOR_TYPE_ROOM    },
    { 0,                       0,              DOOR_TYPE_ROOM    }
};

ObjectData const creatureData[] =
{
    { NPC_GERDO,     DATA_GERDO     },
    { NPC_TALIXAE,   DATA_TALIXAE   },
    { NPC_MELANDRUS, DATA_MELANDRUS },
    { NPC_IMACUTYA,  DATA_IMACUTYA  },
    { NPC_BAALGAR,   DATA_BAALGAR   },
    { NPC_JAZSHARIU, DATA_JAZSHARIU },
    { NPC_LYLETH,    DATA_LYLETH    },
    { NPC_FLASK,     DATA_FLASK     },
    { 0,             0              }
};

ObjectData const gameObjectData[] =
{
    { 0, 0 }
};

enum GuestTraits : uint8
{
    TRAIT_MALE      = 0x01,
    TRAIT_GLOVES    = 0x02,
    TRAIT_SLEEVES   = 0x04,
    TRAIT_LIGHT     = 0x08,
    TRAIT_CAPE      = 0x10
};

struct Costume
{
    uint32 Spell;
    uint8 Traits;
};

// Legion's sixteen costumes; no two are alike in the first four traits.
std::array<Costume, 16> const Costumes =
{{
    { 213080, TRAIT_MALE | TRAIT_GLOVES | TRAIT_SLEEVES | TRAIT_LIGHT | TRAIT_CAPE },
    { 213095, TRAIT_MALE | TRAIT_GLOVES | TRAIT_LIGHT | TRAIT_CAPE                 },
    { 213096, TRAIT_MALE | TRAIT_SLEEVES | TRAIT_LIGHT | TRAIT_CAPE                },
    { 213097, TRAIT_MALE | TRAIT_LIGHT                                             },
    { 213098, TRAIT_MALE | TRAIT_GLOVES | TRAIT_SLEEVES                            },
    { 213099, TRAIT_MALE | TRAIT_GLOVES                                            },
    { 213100, TRAIT_MALE | TRAIT_SLEEVES | TRAIT_CAPE                              },
    { 213101, TRAIT_MALE                                                           },
    { 213089, TRAIT_GLOVES | TRAIT_SLEEVES | TRAIT_LIGHT | TRAIT_CAPE              },
    { 213102, TRAIT_GLOVES | TRAIT_LIGHT                                           },
    { 213103, TRAIT_SLEEVES | TRAIT_LIGHT | TRAIT_CAPE                             },
    { 213104, TRAIT_LIGHT | TRAIT_CAPE                                             },
    { 213105, TRAIT_GLOVES | TRAIT_SLEEVES | TRAIT_CAPE                            },
    { 213106, 0                                                                    },
    { 213107, TRAIT_SLEEVES                                                        },
    { 213108, TRAIT_GLOVES                                                         }
}};

static_assert(std::size(SpyPlaces) == std::size(Costumes));

// One of these menus for every trait: what a gossip says when the spy has it and when the spy lacks it. The menus lead
// to the clue by their own data.
struct Clue
{
    uint8 Trait;
    uint32 MenuYes;
    uint32 MenuNo;
};

std::array<Clue, 5> const Clues =
{{
    { TRAIT_MALE,    19728, 19731 },
    { TRAIT_GLOVES,  19751, 19749 },
    { TRAIT_SLEEVES, 19757, 19759 },
    { TRAIT_LIGHT,   19763, 19761 },
    { TRAIT_CAPE,    19753, 19755 }
}};

Position const RumorPlaces[] =
{
    { 956.58f, 3239.40f, 52.25f }, { 906.19f, 3250.20f, 12.95f }, { 1000.83f, 3220.26f, 25.27f },
    { 976.78f, 3130.05f, 52.33f }, { 1017.96f, 3130.88f, 14.87f }
};

static_assert(std::size(RumorPlaces) == std::size(Clues));

float const HallCheckRadius = 20.0f;
uint32 const SpyGivesUpAlone = 20;              // seconds in the hall
uint32 const SpyGivesUpWithHuman = 8 * MINUTE;

uint32 const HallInterval = 1;

// The same numbers for the same seed after every restart.
class SeededShuffle
{
public:
    explicit SeededShuffle(uint32 seed) : _state(seed) { }

    uint32 Next(uint32 limit)
    {
        _state = _state * 1103515245u + 12345u;
        return ((_state >> 16) & 0x7FFF) % limit;
    }

    template <std::size_t N>
    std::array<uint8, N> Order()
    {
        std::array<uint8, N> order;
        std::iota(order.begin(), order.end(), uint8(0));
        for (std::size_t i = N - 1; i > 0; --i)
            std::swap(order[i], order[Next(uint32(i) + 1)]);

        return order;
    }

private:
    uint32 _state;
};
}

class instance_court_of_stars : public InstanceMapScript
{
public:
    instance_court_of_stars() : InstanceMapScript(COSScriptName, MapCourtOfStars) { }

    struct instance_court_of_stars_InstanceMapScript : public InstanceScript
    {
        instance_court_of_stars_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);
            SetPersistentDataCount(PERSISTENT_DATA_COUNT);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);

            scheduler.Schedule(Seconds(HallInterval), [this](TaskContext context)
            {
                WatchHall();
                context.Repeat();
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            switch (creature->GetEntry())
            {
                case NPC_ARCANE_BEACON:
                    _beacons.push_back(creature->GetGUID());
                    break;
                case NPC_SUSPICIOUS_NOBLE:
                    _nobles.push_back(creature->GetGUID());
                    break;
                case NPC_RUMORMONGER:
                    GiveClue(creature);
                    break;
                case NPC_LYLETH:
                    creature->SetVisible(IsBossDone(DATA_TALIXAE));
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (state != DONE)
                return true;

            if (type == DATA_TALIXAE)
            {
                if (Creature* lyleth = GetCreature(DATA_LYLETH))
                    lyleth->SetVisible(true);
            }
            else if (type == DATA_SPY)
            {
                for (auto const& ref : instance->GetPlayers())
                    if (Player* player = ref.GetSource())
                        player->RemoveAurasDueToSpell(SPELL_MASQUERADE);
            }

            return true;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_SPY_PLACE)
                return GetParty().SpyPlace;

            if (type >= DATA_COSTUME_FIRST && type < DATA_COSTUME_FIRST + SpyPlaceCount)
                return Costumes[GetParty().CostumeOf[type - DATA_COSTUME_FIRST]].Spell;

            return 0;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == DATA_BEACONS_CALL)
                CallTheWatch();
        }

    private:
        struct Party
        {
            uint32 Seed = 0;
            uint32 SpyPlace = 0;
            std::array<uint8, 16> CostumeOf{ };     // by place
            std::array<uint8, 5> ClueOf{ };         // by gossip
        };

        // Made when the first guest needs it: the saved data is loaded before any creature.
        Party const& GetParty() const
        {
            if (!_party.Seed)
            {
                uint32 seed = GetPersistentData(PERSISTENT_SPY_SEED);
                if (!seed)
                {
                    seed = urand(1, 1000000);
                    const_cast<instance_court_of_stars_InstanceMapScript*>(this)->StorePersistentData(
                        PERSISTENT_SPY_SEED, seed);
                }

                SeededShuffle shuffle(seed);
                _party.Seed = seed;
                _party.SpyPlace = shuffle.Next(SpyPlaceCount);
                _party.CostumeOf = shuffle.Order<16>();
                _party.ClueOf = shuffle.Order<5>();
            }

            return _party;
        }

        void GiveClue(Creature* gossip)
        {
            uint32 const place = FindPlace(RumorPlaces, gossip);
            if (place == std::size(RumorPlaces))
                return;

            Clue const& clue = Clues[GetParty().ClueOf[place]];
            uint8 const traits = Costumes[GetParty().CostumeOf[GetParty().SpyPlace]].Traits;
            gossip->SetGossipMenuId((traits & clue.Trait) ? clue.MenuYes : clue.MenuNo);
        }

        // Gerdo's signal: a Vigilant Duskwatch comes from every beacon that nobody has put out.
        void CallTheWatch()
        {
            Creature* gerdo = GetCreature(DATA_GERDO);
            if (!gerdo || !gerdo->IsInCombat())
                return;

            uint32 const disabled = GetPersistentData(PERSISTENT_BEACONS);
            for (ObjectGuid const& guid : _beacons)
            {
                Creature* beacon = instance->GetCreature(guid);
                uint32 const place = beacon ? FindPlace(BeaconPlaces, beacon) : std::size(BeaconPlaces);
                if (place == std::size(BeaconPlaces) || (disabled & (1 << place)))
                    continue;

                if (beacon->IsAIEnabled)
                    beacon->AI()->Talk(0);

                if (Creature* guard = gerdo->SummonCreature(NPC_VIGILANT_DUSKWATCH, beacon->GetPosition(),
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30 * IN_MILLISECONDS))
                    guard->SetInCombatWithZone();
            }
        }

        // Between Talixae's death and the spy's only guests with a mask pass the door of the hall.
        void WatchHall()
        {
            if (!IsBossDone(DATA_TALIXAE) || GetBossState(DATA_SPY) == DONE)
                return;

            std::vector<Player*> strangers;
            for (Player* player : GetFighters(instance, HallEntrance, HallCheckRadius))
            {
                if (player->HasAura(SPELL_MASQUERADE))
                    continue;

                if (IsBot(player))
                    player->CastSpell(player, SPELL_MASQUERADE, true);
                else if (!player->IsInCombat())
                    strangers.push_back(player);
            }

            if (!strangers.empty())
            {
                MovePlayers(strangers, EstateGate);
                if (Creature* lyleth = GetCreature(DATA_LYLETH))
                    if (lyleth->IsAIEnabled)
                        lyleth->AI()->Talk(1, strangers.front());
            }

            if (GetBossState(DATA_SPY) == IN_PROGRESS || !IsSomebodyInHall())
                return;

            _hallTime += HallInterval;
            if (_hallTime < (HasHuman(instance) ? SpyGivesUpWithHuman : SpyGivesUpAlone))
                return;

            // Again after a while, should the first one have come to nothing.
            _hallTime = 0;
            for (ObjectGuid const& guid : _nobles)
                if (Creature* noble = instance->GetCreature(guid))
                    if (FindPlace(SpyPlaces, noble) == GetParty().SpyPlace)
                        SendAction(noble, ACTION_REVEAL);
        }

        // A bot that was revived in there has lost its mask and does not go back for another.
        bool IsSomebodyInHall() const
        {
            for (Player const* player : GetFighters(instance))
                if ((IsBot(player) || player->HasAura(SPELL_MASQUERADE))
                    && player->IsWithinDist2d(&HallCenter, 75.0f))
                    return true;

            return false;
        }

        mutable Party _party;
        std::vector<ObjectGuid> _beacons;
        std::vector<ObjectGuid> _nobles;
        uint32 _hallTime = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_court_of_stars_InstanceMapScript(map);
    }
};

void AddSC_instance_court_of_stars_dc()
{
    new instance_court_of_stars();
}
