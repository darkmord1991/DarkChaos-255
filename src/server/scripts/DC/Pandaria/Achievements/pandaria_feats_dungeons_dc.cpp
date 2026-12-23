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
 * The feats of the nine five-man dungeons (pandaria_feats_dc.h).
 *
 * Where it is not as in MoP:
 *   * And Stay Dead!: Whitemane raises at most five here, so five have to fall again (MoP: 13).
 *   * Sanguinarian, Return to Sender: the stacks are read when the victim dies.
 *   * Hate Leads to Suffering: every living player has 100 hatred at the moment Taran Zhu gives up.
 */

#include "pandaria_feats_dc.h"
#include "Creature.h"
#include "SpellAuras.h"
#include <algorithm>
#include <list>

namespace DCPandariaFeats
{
namespace
{
enum DungeonMaps
{
    MAP_SHADOPAN_MONASTERY      = 959,
    MAP_JADE_SERPENT            = 960,
    MAP_STORMSTOUT_BREWERY      = 961,
    MAP_SETTING_SUN             = 962,
    MAP_MOGUSHAN_PALACE         = 994,
    MAP_SCARLET_HALLS           = 1001,
    MAP_SCARLET_MONASTERY       = 1004,
    MAP_SCHOLOMANCE             = 1007,
    MAP_NIUZAO_TEMPLE           = 1011
};

// The boss numbers of the instance scripts.
enum DungeonBosses
{
    BOSS_WISE_MARI              = 0,
    BOSS_OOK_OOK                = 0,
    BOSS_KIPTILAK               = 0,
    BOSS_RAIGONN                = 3,
    BOSS_TARAN_ZHU              = 3,
    BOSS_TRIAL_OF_THE_KING      = 0,
    BOSS_GEKKAN                 = 1,
    BOSS_HOUNDMASTER_BRAUN      = 0,
    BOSS_WHITEMANE              = 2,
    BOSS_JANDICE_BAROV          = 1,
    BOSS_RATTLEGORE             = 2
};

enum DungeonFeats
{
    FEAT_ROLLIN                 = 6089,
    FEAT_RATTLE_NO_MORE         = 6394,
    FEAT_GLINTROK_N_ROLL        = 6478,
    FEAT_BOMBERMAN              = 6479,
    FEAT_ATTENTION_TO_DETAIL    = 6531,
    FEAT_HUMANE_SOCIETY         = 6684,
    FEAT_AIR_SUPPORT            = 6688,
    FEAT_AND_STAY_DEAD          = 6929,
    FEAT_MANTID_SWARM           = 6945
};

enum DungeonCriteria
{
    CRITERIA_ROLLIN             = 18407,
    CRITERIA_RATTLE_NO_MORE     = 19007,
    CRITERIA_SANGUINARIAN       = 19009,
    CRITERIA_RETURN_TO_SENDER   = 19147,
    CRITERIA_ATTENTION          = 19278,
    CRITERIA_OBVIOUS_SOLUTION   = 19806,
    CRITERIA_MANTID_SWARM       = 20062,
    CRITERIA_SPIRITUALIST       = 20063,
    CRITERIA_AND_STAY_DEAD      = 20284,
    CRITERIA_HUMANE_SOCIETY     = 20983,
    CRITERIA_AIR_SUPPORT        = 21277
};

enum DungeonCredits
{
    CREDIT_CLINGER              = 116271,
    CREDIT_HOPOCALYPSE          = 116286,
    CREDIT_CONSCRIPTINATOR      = 118797,
    CREDIT_GLINTROK_N_ROLL      = 118994,
    CREDIT_BOMBERMAN            = 119342,
    CREDIT_TARAN_ZHU            = 123095,
    CREDIT_TRIAL_OF_THE_KING    = 124356,
    CREDIT_HATE                 = 124979
};

enum DungeonSpells
{
    SPELL_HATRED                = 107085,
    SPELL_MUNITION_EXPLOSION    = 107153,
    SPELL_BREW_EXPLOSION        = 107351,
    SPELL_RUSTING               = 113765,
    SPELL_FLASH_BANG            = 113866,
    SPELL_BOILING_BLOODTHIRST   = 114141,
    SPELL_CLINGER               = 116271,
    SPELL_SMASH                 = 116286,
    SPELL_RESIN_RESIDUE         = 118795,
    SPELL_SCOUT_WARNING         = 119076,
    SPELL_DETONATE              = 119395,
    SPELL_HYDROPHOBIA           = 128437
};

enum DungeonNpcs
{
    NPC_OOK_OOK                 = 56637,
    NPC_DESTROYING_SHA          = 56765,
    NPC_VOLATILE_ENERGY         = 56766,
    NPC_KRIKTHIK_ENGULFER       = 56912,
    NPC_KRIKTHIK_PROTECTORATE   = 56929,
    NPC_KRIKTHIK_SWARM_BRINGER  = 56930,
    NPC_SHA_MANIFESTATION       = 58201,
    NPC_SCARLET_FANATIC         = 58555,
    NPC_SCARLET_PURIFIER        = 58569,
    NPC_SCARLET_ZEALOT          = 58590,
    NPC_SCARLET_JUDICATOR       = 58605,
    NPC_SCARLET_INITIATE        = 58783,
    NPC_ILLUSION                = 59220,
    NPC_OBEDIENT_HOUND          = 59309,
    NPC_EMPOWERED_ZOMBIE        = 59930,
    NPC_AMBERWING               = 61699
};

// The mark of the boss script on whoever Whitemane has raised.
constexpr char const* RaisedMarkKey = "DCScarletMonasteryRaised";

// The cells of the Sealed Chambers; the same creatures stand elsewhere in the monastery too.
Position const ShaPrisons[] =
{
    { 3979.1f, 2980.9f, 780.0f },
    { 4070.7f, 2925.1f, 780.0f },
    { 4015.7f, 2829.4f, 780.1f }
};
constexpr float ShaPrisonSize = 12.0f;

// 960 - Hydrophobia: the aura of the feat goes as soon as the water touches the player (her spells take it away).
void WatchWiseMari(Map* map, EncounterState state)
{
    for (auto const& ref : map->GetPlayers())
    {
        Player* player = ref.GetSource();
        if (!player)
            continue;

        if (state != IN_PROGRESS)
            player->RemoveAurasDueToSpell(SPELL_HYDROPHOBIA);
        else if (map->IsHeroic() && player->IsAlive())
            player->AddAura(SPELL_HYDROPHOBIA, player);
    }
}

// 961 - Keep Rollin' Rollin' Rollin': twenty barrels on Ook-Ook.
void WatchBrewExplosion(AuraEvent const& event)
{
    if (event.IsApplied && event.Target->GetEntry() == NPC_OOK_OOK)
        ++NotesOf(event.Target->GetMap(), FEAT_ROLLIN).Count;
}

// 961 - Hopocalypse Now!, How Did He Get Up There?: the boss script gives an aura to everybody.
void WatchBreweryAuras(AuraEvent const& event)
{
    if (event.IsApplied && event.Target->IsPlayer())
        Credit(event.Target->ToPlayer(), event.What->GetId() == SPELL_SMASH ? CREDIT_HOPOCALYPSE : CREDIT_CLINGER);
}

// 994 - Glintrok N' Roll: Gekkan falls within five minutes of the scout's warning.
void WatchScout(Unit* caster)
{
    NotesOf(caster->GetMap(), FEAT_GLINTROK_N_ROLL).Time = Now();
}

bool IsGekkanInTime(Map* map)
{
    uint32 const warned = NotesOf(map, FEAT_GLINTROK_N_ROLL).Time;
    return warned && getMSTimeDiff(warned, Now()) <= 5 * MINUTE * IN_MILLISECONDS;
}

// 959 - Hate Leads to Suffering
bool IsEveryoneFullOfHate(Map* map)
{
    return IsEveryHuman(map, true, [](Player* player)
    {
        Aura const* hatred = player->GetAura(SPELL_HATRED);
        return hatred && hatred->GetCharges() >= 100;
    });
}

// 959 - The Obvious Solution: nobody lives in the cells any more.
bool AreShaPrisonsEmpty(Player* /*player*/, Creature* victim)
{
    for (uint32 entry : { NPC_DESTROYING_SHA, NPC_VOLATILE_ENERGY, NPC_SHA_MANIFESTATION })
    {
        std::list<Creature*> prisoners;
        victim->GetCreatureListWithEntryInGrid(prisoners, entry, 200.0f);
        for (Creature* prisoner : prisoners)
            if (prisoner->IsAlive())
                for (Position const& prison : ShaPrisons)
                    if (prisoner->GetExactDist(&prison) <= ShaPrisonSize)
                        return false;
    }

    return true;
}

// 962 - Bomberman: fifteen explosions within fifteen seconds.
void WatchExplosions(Unit* caster)
{
    Map* map = caster->GetMap();
    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (script && script->GetBossState(BOSS_KIPTILAK) == IN_PROGRESS &&
        IsWithin(NotesOf(map, FEAT_BOMBERMAN), 15, 15s))
        CreditMap(map, CREDIT_BOMBERMAN);
}

// 962 - Conscriptinator: three stacks of resin.
void WatchResin(AuraEvent const& event)
{
    if (event.IsApplied && event.What->GetStackAmount() >= 3 && event.Target->IsPlayer())
        Credit(event.Target->ToPlayer(), CREDIT_CONSCRIPTINATOR);
}

// One of those who should live has died.
template <uint32 Feat>
void CountDeath(Creature* dead)
{
    ++NotesOf(dead->GetMap(), Feat).Count;
}

template <uint32 Feat>
bool IsNothingCounted(Player* /*player*/, Creature* victim)
{
    return !NotesOf(victim->GetMap(), Feat).Count;
}

// 1004 - And Stay Dead!: whoever she raised has fallen again.
void WatchRaised(Creature* dead)
{
    if (dead->CustomData.Get<DataMap::Base>(RaisedMarkKey))
        ++NotesOf(dead->GetMap(), FEAT_AND_STAY_DEAD).Count;
}

// 1004 - Empowered Spiritualist: three of the zombies are alive.
bool AreZombiesAlive(Player* /*player*/, Creature* victim)
{
    std::list<Creature*> zombies;
    victim->GetCreatureListWithEntryInGrid(zombies, NPC_EMPOWERED_ZOMBIE, 200.0f);
    return std::count_if(zombies.begin(), zombies.end(), [](Creature* zombie) { return zombie->IsAlive(); }) >= 3;
}

// 1007 - Attention to Detail: a false image blinds everybody when it is destroyed.
void WatchFlashBang(Unit* caster)
{
    if (caster->GetEntry() == NPC_ILLUSION)
        ++NotesOf(caster->GetMap(), FEAT_ATTENTION_TO_DETAIL).Count;
}

// 1007 - Rattle No More: never more than five stacks of rust.
void WatchRust(AuraEvent const& event)
{
    if (event.IsApplied && event.What->GetStackAmount() > 5)
        ++NotesOf(event.Target->GetMap(), FEAT_RATTLE_NO_MORE).Count;
}
}

void AddDungeonFeats(Watch& watch)
{
    // Who gives up and does not die, and the feats that are read when the boss is done.
    watch.Credits.push_back({ MAP_SHADOPAN_MONASTERY, BOSS_TARAN_ZHU, CREDIT_TARAN_ZHU, nullptr });
    watch.Credits.push_back({ MAP_SHADOPAN_MONASTERY, BOSS_TARAN_ZHU, CREDIT_HATE, &IsEveryoneFullOfHate });
    watch.Credits.push_back({ MAP_MOGUSHAN_PALACE, BOSS_TRIAL_OF_THE_KING, CREDIT_TRIAL_OF_THE_KING, nullptr });
    watch.Credits.push_back({ MAP_MOGUSHAN_PALACE, BOSS_GEKKAN, CREDIT_GLINTROK_N_ROLL, &IsGekkanInTime });

    watch.Fights.push_back({ MAP_STORMSTOUT_BREWERY, BOSS_OOK_OOK,           FEAT_ROLLIN              });
    watch.Fights.push_back({ MAP_SETTING_SUN,        BOSS_KIPTILAK,          FEAT_BOMBERMAN           });
    watch.Fights.push_back({ MAP_SETTING_SUN,        BOSS_RAIGONN,           FEAT_MANTID_SWARM        });
    watch.Fights.push_back({ MAP_SCARLET_HALLS,      BOSS_HOUNDMASTER_BRAUN, FEAT_HUMANE_SOCIETY      });
    watch.Fights.push_back({ MAP_SCARLET_MONASTERY,  BOSS_WHITEMANE,         FEAT_AND_STAY_DEAD       });
    watch.Fights.push_back({ MAP_SCHOLOMANCE,        BOSS_JANDICE_BAROV,     FEAT_ATTENTION_TO_DETAIL });
    watch.Fights.push_back({ MAP_SCHOLOMANCE,        BOSS_RATTLEGORE,        FEAT_RATTLE_NO_MORE      });

    watch.States.push_back({ MAP_JADE_SERPENT, BOSS_WISE_MARI, &WatchWiseMari });

    for (uint32 entry : { NPC_KRIKTHIK_ENGULFER, NPC_KRIKTHIK_PROTECTORATE, NPC_KRIKTHIK_SWARM_BRINGER })
        watch.Deaths[entry] = &CountDeath<FEAT_MANTID_SWARM>;
    watch.Deaths[NPC_OBEDIENT_HOUND] = &CountDeath<FEAT_HUMANE_SOCIETY>;
    watch.Deaths[NPC_AMBERWING] = &CountDeath<FEAT_AIR_SUPPORT>;
    for (uint32 entry : { NPC_SCARLET_FANATIC, NPC_SCARLET_PURIFIER, NPC_SCARLET_ZEALOT, NPC_SCARLET_JUDICATOR,
        NPC_SCARLET_INITIATE })
        watch.Deaths[entry] = &WatchRaised;

    watch.Auras[SPELL_BREW_EXPLOSION] = &WatchBrewExplosion;
    watch.Auras[SPELL_SMASH] = &WatchBreweryAuras;
    watch.Auras[SPELL_CLINGER] = &WatchBreweryAuras;
    watch.Auras[SPELL_RESIN_RESIDUE] = &WatchResin;
    watch.Auras[SPELL_RUSTING] = &WatchRust;

    watch.Casts[SPELL_SCOUT_WARNING] = &WatchScout;
    watch.Casts[SPELL_MUNITION_EXPLOSION] = &WatchExplosions;
    watch.Casts[SPELL_FLASH_BANG] = &WatchFlashBang;

    watch.Checks[CRITERIA_ROLLIN] = [](Player* /*player*/, Creature* victim)
    {
        return NotesOf(victim->GetMap(), FEAT_ROLLIN).Count >= 20;
    };
    watch.Checks[CRITERIA_AND_STAY_DEAD] = [](Player* /*player*/, Creature* victim)
    {
        return NotesOf(victim->GetMap(), FEAT_AND_STAY_DEAD).Count >= 5;
    };
    watch.Checks[CRITERIA_AIR_SUPPORT] = [](Player* /*player*/, Creature* victim)
    {
        return NotesOf(victim->GetMap(), FEAT_AIR_SUPPORT).Count > 0;
    };
    watch.Checks[CRITERIA_SANGUINARIAN] = [](Player* /*player*/, Creature* victim)
    {
        return victim->GetAuraCount(SPELL_BOILING_BLOODTHIRST) >= 99;
    };
    watch.Checks[CRITERIA_RETURN_TO_SENDER] = [](Player* /*player*/, Creature* victim)
    {
        return victim->GetAuraCount(SPELL_DETONATE) >= 20;
    };
    watch.Checks[CRITERIA_OBVIOUS_SOLUTION] = &AreShaPrisonsEmpty;
    watch.Checks[CRITERIA_SPIRITUALIST] = &AreZombiesAlive;
    watch.Checks[CRITERIA_MANTID_SWARM] = &IsNothingCounted<FEAT_MANTID_SWARM>;
    watch.Checks[CRITERIA_HUMANE_SOCIETY] = &IsNothingCounted<FEAT_HUMANE_SOCIETY>;
    watch.Checks[CRITERIA_ATTENTION] = &IsNothingCounted<FEAT_ATTENTION_TO_DETAIL>;
    watch.Checks[CRITERIA_RATTLE_NO_MORE] = &IsNothingCounted<FEAT_RATTLE_NO_MORE>;
}
}
