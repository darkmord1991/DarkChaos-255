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
 * Return to Karazhan (map 1651): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/). LegionCore is GPL-2.0-or-later.
 * The stock raid Karazhan (map 532, EasternKingdoms/Karazhan) is another instance: every script name here ends in _rtk.
 */

#ifndef DEF_RETURN_TO_KARAZHAN_DC_H
#define DEF_RETURN_TO_KARAZHAN_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include <cmath>
#include <initializer_list>
#include <vector>

namespace ReturnToKarazhan
{
#define RTKScriptName "instance_return_to_karazhan"
constexpr char const* DataHeader = "RTK";

uint32 const EncounterCount = 9;
uint32 const MapReturnToKarazhan = 1651;

enum RTKDataTypes
{
    // Encounters. The first four are the lower half, the next four the upper half, Nightbane is optional.
    DATA_OPERA_HALL             = 0,
    DATA_MAIDEN                 = 1,
    DATA_ATTUMEN                = 2,
    DATA_MOROES                 = 3,
    DATA_CURATOR                = 4,
    DATA_MANA_DEVOURER          = 5,
    DATA_SHADE_OF_MEDIVH        = 6,
    DATA_VIZADUUM               = 7,
    DATA_NIGHTBANE              = 8,

    // SetData
    DATA_OPERA_START            = 20,           // Barnes: the play starts
    DATA_OPERA_WIN              = 21,           // the last actor is dead
    DATA_CHESS                  = 22,           // the King has fallen
    DATA_GO_UP                  = 23,           // Khadgar takes the group to the upper half
    DATA_FRAGMENT               = 24,           // a fragment of Medivh's soul is found (value: its entry)

    // GetData
    DATA_OPERA_SCENE            = 30,
    DATA_UPPER_HALF             = 31,
    DATA_FRAGMENTS_FOUND        = 32,           // 1 once all five are found

    // Creatures and objects
    DATA_BARNES                 = 40,
    DATA_CURTAIN                = 41,
    DATA_NETHER_BARRIER         = 42,
    DATA_UPPER_DOOR_1           = 43,
    DATA_UPPER_DOOR_2           = 44,
    DATA_UPPER_DOOR_3           = 45,
    DATA_MIDNIGHT               = 46
};

enum RTKPersistentData
{
    PERSISTENT_OPERA_SCENE      = 0,            // 1 to 3, chosen once per instance
    PERSISTENT_CHESS            = 1,            // DONE once the King has fallen
    PERSISTENT_UPPER_HALF       = 2,            // 1 once a group was taken up: the dead wake there
    PERSISTENT_FRAGMENTS        = 3,            // a bit for each fragment found
    PERSISTENT_COUNT            = 4
};

enum RTKOperaScenes
{
    OPERA_WIKKET                = 1,
    OPERA_WESTFALL_STORY        = 2,
    OPERA_BEAUTIFUL_BEAST       = 3
};

enum RTKActions
{
    ACTION_OPERA_BEGIN          = 1,            // the actors may be fought
    ACTION_OPERA_RESET          = 2             // everybody is dead: the stage is cleared
};

enum RTKCreatures
{
    // Entrance and exit
    NPC_KHADGAR_ENTRANCE        = 115496,
    NPC_KHADGAR_END             = 115497,
    NPC_MEDIVH_END              = 114463,

    // Soul fragments
    NPC_FRAGMENT_GUEST_CHAMBERS = 115013,
    NPC_FRAGMENT_SERVANTS       = 115101,
    NPC_FRAGMENT_BANQUET        = 115103,
    NPC_FRAGMENT_OPERA          = 115105,
    NPC_FRAGMENT_MENAGERIE      = 115113,

    // Opera Hall
    NPC_BARNES                  = 114339,
    NPC_SPECTRAL_PATRON_OPERA   = 116550,
    NPC_BACKUP_SINGER           = 116549,
    NPC_GALINDRE                = 114251,
    NPC_ELFYRA                  = 114284,
    NPC_WINGED_ASSISTANT        = 114324,
    NPC_CAGED_ASSISTANT         = 115005,
    NPC_HOZEN_CAGE              = 115007,
    NPC_TOE_KNEE                = 114261,
    NPC_GANG_RUFFIAN            = 114265,
    NPC_MRRGRIA                 = 114260,
    NPC_SHORELINE_TIDESPEAKER   = 114266,
    NPC_WASH_AWAY               = 114471,
    NPC_COGGLESTON              = 114328,
    NPC_LUMINORE                = 114329,
    NPC_BABBLET                 = 114330,
    NPC_CAULDRONS               = 114522,
    NPC_BELLA                   = 114545,
    NPC_BRUTE                   = 114551,
    NPC_ADEM                    = 114583,       // the Brute once the curse is gone
    NPC_SILVER_FORK             = 116574,
    NPC_MONKEY_KING             = 115022,

    // Maiden of Virtue
    NPC_MAIDEN                  = 113971,

    // Attumen the Huntsman
    NPC_ATTUMEN                 = 114262,
    NPC_MIDNIGHT                = 114264,
    NPC_INTANGIBLE_PRESENCE     = 114315,

    // Moroes
    NPC_MOROES                  = 114312,
    NPC_BARONESS_DOROTHEA       = 114316,
    NPC_LADY_CATRIONA           = 114317,
    NPC_BARON_RAFE              = 114318,
    NPC_LADY_KEIRA              = 114319,
    NPC_LORD_ROBIN              = 114320,
    NPC_LORD_CRISPIN            = 114321,
    NPC_WHIRLING_EDGE           = 114327,

    // The Curator
    NPC_CURATOR                 = 114247,
    NPC_VOLATILE_ENERGY         = 114249,

    // Shade of Medivh
    NPC_SHADE_OF_MEDIVH         = 114350,
    NPC_GUARDIANS_IMAGE         = 114675,

    // Mana Devourer
    NPC_MANA_DEVOURER           = 114252,
    NPC_LOOSE_MANA              = 114408,       // Legion's invisible Will Breaker Stalker, free here

    // Chess
    NPC_CHESS_KING              = 115388,
    NPC_CHESS_QUEEN             = 115395,
    NPC_CHESS_BISHOP_LIGHT      = 115401,
    NPC_CHESS_BISHOP_DARK       = 115402,
    NPC_CHESS_KNIGHT            = 115406,
    NPC_CHESS_ROOK              = 115407,

    // Viz'aduum the Watcher
    NPC_VIZADUUM                = 114790,
    NPC_FEL_CANNON              = 115274,
    NPC_COMMAND_SHIP            = 114913,
    NPC_SOUL_HARVESTER          = 115694,
    NPC_FELGUARD_SENTRY         = 115730,
    NPC_SHADOW_SPITTER          = 115734,
    NPC_DEMONIC_PORTAL          = 115493,

    // Nightbane
    NPC_IMAGE_OF_MEDIVH         = 115038,
    NPC_IMAGE_OF_ARCANAGOS      = 115213,
    NPC_NIGHTBANE               = 114895,
    NPC_BONECURSE               = 114903
};

enum RTKGameObjects
{
    GO_STAGE_CURTAIN            = 259684,
    GO_STAGE_DOOR_LEFT          = 259694,
    GO_STAGE_DOOR_RIGHT         = 259702,
    GO_BALLROOM_DOOR            = 259730,
    GO_MOROES_BARRIER_1         = 269977,
    GO_MOROES_BARRIER_2         = 269978,
    GO_GHOST_TRAP               = 259928,
    GO_UPPER_DOOR_1             = 259689,
    GO_UPPER_DOOR_2             = 266803,
    GO_UPPER_DOOR_3             = 266804,
    GO_CURATOR_WALL             = 266508,
    GO_SHADE_DOOR               = 266846,
    GO_SHADE_BOOKCASE           = 266510,
    GO_NETHER_BARRIER           = 266656,
    GO_TOWER_DOOR               = 266593,
    GO_PORTAL_TO_ENTRANCE       = 266858,

    // The stage's decor
    GO_DECOR_BEAST_BACKGROUND   = 260298,
    GO_DECOR_BEAST_STONE_1      = 260299,
    GO_DECOR_BEAST_STONE_2      = 260300,
    GO_DECOR_BEAST_TREE         = 260301,
    GO_DECOR_BEAST_FLOWER       = 260303,
    GO_DECOR_WESTFALL_FIRST     = 260304,
    GO_DECOR_WESTFALL_LAST      = 260308,
    GO_DECOR_WIKKET_FIRST       = 260311,
    GO_DECOR_WIKKET_LAST        = 260313
};

// Where a group goes when a part of the way cannot be walked (world_safe_locs of Legion: 5818, 5820, 5819, 5844, 5824)
Position const EntrancePos  = { -11049.8f, -1980.71f, 101.89f, 2.1125f };
Position const MenageriePos = { -11144.8f, -1887.55f, 165.77f, 0.6444f };
Position const LibraryPos   = { -4509.2f, -2236.95f, 2926.0f, 3.1433f };
Position const BigRoomPos   = { -4560.0f, -2610.0f, 153.4f, 6.24f };       // on its floor; Legion's is a ledge above
Position const StageCenter  = { -10893.1f, -1763.78f, 90.47f, 4.6f };
Position const SmallRoomPos = { 4144.47f, -2031.66f, 730.56f, 4.7192f };

template <class AI, class T>
inline AI* GetRTKAI(T* obj)
{
    return GetInstanceAI<AI>(obj, RTKScriptName);
}

#define RegisterRTKCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetRTKAI)

// True for a playerbot: it neither clicks what it has to click nor walks through a portal it has not been told about.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Calls the function for every living player of the map who is not a game master.
template <class Function>
inline void ForEachPlayer(Map* map, Function function)
{
    // A copy: a teleport or a death inside the function may change the list.
    std::vector<Player*> players;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                players.push_back(player);

    for (Player* player : players)
        function(player);
}

// The dead count: a group whose person waits for a resurrection is no group of bots.
inline bool HasHuman(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!player->IsGameMaster() && !IsBot(player))
                return true;
    return false;
}

// True while nobody is left around the place who could go on.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    bool wipe = true;
    ForEachPlayer(map, [&](Player* player)
    {
        if (player->IsWithinDist3d(&center, radius))
            wipe = false;
    });
    return wipe;
}

// Takes the living players within the radius (0: all of the map) to a place of the same map, a little apart.
inline void TeleportPlayers(Map* map, Position const& to, Position const* from = nullptr, float radius = 0.0f)
{
    uint8 count = 0;
    ForEachPlayer(map, [&](Player* player)
    {
        if (from && !player->IsWithinDist3d(from, radius))
            return;

        float const angle = float(count) * 1.2566f;
        float const distance = count ? 1.5f : 0.0f;
        ++count;
        player->NearTeleportTo(to.GetPositionX() + distance * std::cos(angle),
            to.GetPositionY() + distance * std::sin(angle), to.GetPositionZ() + 0.5f, to.GetOrientation());
    });
}

// Debuffs of a boss that last "for the rest of the encounter" in Legion: gone with his death or a reset.
inline void RemoveAurasFromPlayers(InstanceScript* instance, std::initializer_list<uint32> spells)
{
    if (instance)
        for (uint32 spellId : spells)
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// Damage of a spell whose own targeting 3.3.5 cannot do ("everybody but", "everybody marked"): the script picks who is
// hit, the player sees the spell in the combat log. Without an amount the spell's own is taken.
inline void HitWithSpell(Unit* caster, Unit* target, uint32 spellId, uint32 amount = 0)
{
    SpellInfo const* spell = sSpellMgr->GetSpellInfo(spellId);
    if (!spell || !target->IsAlive())
        return;

    SpellNonMeleeDamage hit(caster, target, spell, spell->GetSchoolMask());
    hit.damage = amount ? amount : uint32(std::max(spell->Effects[EFFECT_0].CalcValue(caster), 0));
    Unit::DealDamageMods(target, hit.damage, &hit.absorb);
    caster->SendSpellNonMeleeDamageLog(&hit);
    caster->DealSpellDamage(&hit, false);
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// An area trigger of Legion as a helper creature nobody can attack: a player inside has the aura, one who leaves loses
// it. The aura lives only 1.5 seconds and is renewed, so nothing stays behind when the helper goes away. The amount, if
// one is given, takes the place of the spell's own.
struct AreaAuraAI : public ScriptedAI
{
    AreaAuraAI(Creature* creature, uint32 visual, uint32 aura, float radius, int32 amount = 0) :
        ScriptedAI(creature), _visual(visual), _aura(aura), _radius(radius), _amount(amount)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE));
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (_visual)
            DoCastSelf(_visual, true);
        ScheduleTimedEvent(500ms, [this]
        {
            Renew();
        }, 500ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Renew()
    {
        ForEachPlayer(me->GetMap(), [this](Player* player)
        {
            bool const inside = me->GetExactDist2d(player) <= _radius &&
                std::fabs(me->GetPositionZ() - player->GetPositionZ()) <= 6.0f;
            if (!inside)
            {
                player->RemoveAurasDueToSpell(_aura, me->GetGUID());
                return;
            }

            Aura* aura = player->GetAura(_aura, me->GetGUID());
            if (!aura)
            {
                aura = me->AddAura(_aura, player);
                if (!aura)
                    return;

                if (_amount)
                    if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                        effect->ChangeAmount(_amount);
            }

            aura->SetMaxDuration(1500);
            aura->SetDuration(1500);
        });
    }

    uint32 const _visual;
    uint32 const _aura;
    float const _radius;
    int32 const _amount;
};
}

#endif // DEF_RETURN_TO_KARAZHAN_DC_H
