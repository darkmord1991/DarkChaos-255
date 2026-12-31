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
 * Vault of the Wardens: Cordana Felsong (map 1493).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/VaultoftheWardens/boss_cordana.cpp), with the walls and the
 * limits of the Creeping Doom of FelsoriaPlayerbot's copy (FelsoriaCordanaPolicy.h). Both are GPL-2.0-or-later.
 *
 *   boss_cordana_felsong_dc            creature 95888
 *   npc_votw_avatar_of_shadow          creature 104293
 *   npc_votw_avatar_of_vengeance       creature 100351
 *   npc_votw_creeping_doom             creature 100336
 *   npc_votw_drelanim_outro            creature 103860
 *   npc_votw_shadows                   creature 5900007
 *   npc_votw_moonglaive                creature 5900008
 *   npc_votw_fel_glaive                creature 5900009
 *   spell_votw_deepening_shadows       spell 213397
 *
 * DC deltas vs LegionCore:
 *   * Elune's Light: a click on a lit statue or on the light that lies on the ground gives it. If nobody takes it, a
 *     bot does (vault_of_the_wardens_dc.cpp).
 *   * Deepening Shadows grow by a third of a yard a second up to 14 yards; more, and bots would no longer walk out. The
 *     light drives them back by 3.5 yards a second. They vanish after 60 seconds, for a group of bots after 35.
 *   * While veiled she cannot be chosen. The light within 15 yards reveals her, or 45 seconds do. In a group of bots
 *     she is found four seconds after one of them has got the light back, or after 30 seconds.
 *   * An avatar of shadow steals the light when she veils herself; its death gives the light back.
 *   * The Avatar of Vengeance comes at 50 % (heroic and Mythic at 25 %), then every 35 seconds.
 *   * Creeping Doom at 40 % on heroic and Mythic: two walls of ghosts 12 seconds apart, on Mythic four 7 seconds apart.
 *     An explosion strikes nobody twice within three seconds and a fel glaive not within one and a half, because bots
 *     do not look for the gap.
 *
 * What a bot has to do: step out of the shadows, kill the two avatars. The light comes to them by itself.
 */

#include "GameTime.h"
#include "PlayerMovementMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vault_of_the_wardens_dc.h"
#include <map>

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum CordanaTexts
{
    SAY_AGGRO                       = 0,
    SAY_SHADOWSTEP                  = 1,
    EMOTE_SHADOWSTEP                = 2,
    SAY_REVEALED                    = 3,
    SAY_MOONGLAIVE                  = 4,
    SAY_KILL                        = 5,
    SAY_KICK                        = 6,
    SAY_DEATH                       = 7,
    SAY_EVADE                       = 8,
    SAY_KILL_2                      = 9,
    EMOTE_CREEPING_DOOM             = 10,
    SAY_INTRO_1                     = 11,
    SAY_INTRO_2                     = 12,
    SAY_INTRO_3                     = 13,

    // Drelanim, at the end
    SAY_OUTRO_1                     = 0,
    SAY_OUTRO_2                     = 1,
    SAY_OUTRO_3                     = 2
};

enum CordanaSpells
{
    SPELL_ELUNES_LIGHT_LIT          = 201359,
    SPELL_KNOCKDOWN_KICK            = 197251,
    SPELL_TURN_KICK                 = 197250,
    SPELL_DEEPENING_SHADOWS         = 213583,
    SPELL_DEEPENING_SHADOWS_TWO     = 213576,
    SPELL_DEEPENING_SHADOWS_AREA    = 213397,
    SPELL_MOONGLAIVE_AREA           = 197513,
    SPELL_MOONGLAIVE_DETONATION     = 197541,

    // Shadowstep
    SPELL_SHADOWSTEP                = 197823,
    SPELL_VEILED_IN_SHADOW_LOOK     = 204461,
    SPELL_FEL_GLAIVE_LOOK           = 193559,       // Glayvianna's glaive: Cordana's own has no look in the data
    SPELL_FEL_GLAIVE_HIT            = 197334,
    SPELL_STEAL_LIGHT               = 206387,
    SPELL_STOLEN_LIGHT              = 206567,

    // Avatar of Vengeance
    SPELL_AVATAR_OF_VENGEANCE       = 204984,
    SPELL_VENGEANCE_SHIELD          = 205004,
    SPELL_VENGEANCE_BOLT            = 197454,

    // Heroic and Mythic
    SPELL_CREEPING_DOOM             = 197422,
    SPELL_CREEPING_DOOM_AGAIN       = 213685,
    SPELL_CREEPING_DOOM_GHOST       = 213628,
    SPELL_CREEPING_DOOM_EXPLOSION   = 197506
};

enum CordanaPoints
{
    POINT_CENTER                    = 1,
    POINT_VEILED                    = 2,
    POINT_HOVER                     = 3
};

enum CordanaActions
{
    ACTION_GHOST_TOUCH              = 10,
    ACTION_GLAIVE_TOUCH             = 11
};

enum CordanaPhases : uint8
{
    PHASE_FIGHT,
    PHASE_SHADOWS,
    PHASE_DOOM
};

// The ways she walks while veiled.
std::pair<Position, Position> const veiledPaths[] =
{
    { { 4074.16f, -325.45f, -281.11f, 0.0f }, { 4028.46f, -325.07f, -281.11f, 0.0f } },
    { { 4022.30f, -321.86f, -281.11f, 0.0f }, { 4022.86f, -273.61f, -281.11f, 0.0f } },
    { { 4027.00f, -269.02f, -281.11f, 0.0f }, { 4074.33f, -269.34f, -281.11f, 0.0f } }
};

Position const vengeancePlaces[] =
{
    { 4027.47f, -273.93f, -281.11f, 5.5f  },
    { 4074.04f, -274.42f, -281.11f, 3.93f },
    { 4074.04f, -320.78f, -281.11f, 2.36f },
    { 4027.47f, -320.78f, -281.11f, 0.79f }
};

Position const OutroPlace = { 4064.80f, -281.94f, -281.42f, 3.9f };
Position const DungeonExit = { -1811.73f, 6670.42f, 146.691f, 2.5854f };
uint32 const MapBrokenIsles = 1220;

// The four sides from which a wall of ghosts comes: its first place, the step to the next one, the way they look.
struct WallSide
{
    float x;
    float y;
    float stepX;
    float stepY;
    float facing;
};

WallSide const wallSides[] =
{
    { 4020.11f, -267.21f,  0.0f, -2.5f, 0.0f                },
    { 4081.06f, -327.91f, -2.5f,  0.0f, 0.5f * float(M_PI)  },
    { 4081.06f, -267.21f,  0.0f, -2.5f, float(M_PI)         },
    { 4081.06f, -267.21f, -2.5f,  0.0f, 1.5f * float(M_PI)  }
};

uint8 const WallPlaces = 25;
float const WallZ = -281.11f;
float const GhostSpeed = 4.0f;
float const GhostWay = 58.0f;
float const GhostRadius = 1.3f;
float const ExplosionRadius = 5.0f;

float const MoonglaiveSpeed = 20.0f;
float const MoonglaiveWay = 43.0f;
float const FelGlaiveSpeed = 8.0f;
float const FelGlaiveWay = 36.0f;

float const ShadowsFirst = 3.0f;
float const ShadowsMost = 14.0f;
float const ShadowsGrow = 0.35f;                    // yards a second
float const ShadowsShrink = 3.5f;

float const IntroRange = 80.0f;
}

struct boss_cordana_felsong_dc : public BossAI
{
    boss_cordana_felsong_dc(Creature* creature) : BossAI(creature, DATA_CORDANA)
    {
        _intro.Schedule(1s, [this](TaskContext context)
        {
            if (LivingPlayersNear(me, IntroRange).empty())
            {
                context.Repeat(1s);
                return;
            }

            Talk(SAY_INTRO_1);
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_CENTER, CordanaCenter);
            _intro.Schedule(6s, [this](TaskContext /*context*/) { Talk(SAY_INTRO_2); });
            _intro.Schedule(12s, [this](TaskContext /*context*/) { BeReady(); });
        });
    }

    void Reset() override
    {
        _Reset();
        _beside.CancelAll();
        _phase = PHASE_FIGHT;
        _doomsLeft = 0;
        _lightBack = 0ms;
        _lastHits.clear();
        me->SetWalk(false);
        me->SetDisableGravity(false);
        me->SetControlled(false, UNIT_STATE_ROOT);
        Unveil();
        me->RemoveAurasDueToSpell(SPELL_REVEALED);
        me->RemoveAurasDueToSpell(SPELL_VENGEANCE_SHIELD);
        me->RemoveAurasDueToSpell(SPELL_CREEPING_DOOM);
        DarkenRoom();
        SetOutOfReach(me, !_ready);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        _beside.Schedule(1s, [this](TaskContext /*context*/) { LightStatue(); });
        WhenFighting(20s, [this] { Shadowstep(); });
        if (IsHeroic())
            ScheduleHealthCheckEvent(40, [this] { WhenFighting(100ms, [this] { StartDoom(); }); });
        ScheduleHealthCheckEvent(IsHeroic() ? 25 : 50, [this]
        {
            WhenFighting(200ms, [this] { SummonVengeance(); });
        });
    }

    // At the pull and whenever a phase is over.
    void ScheduleTasks() override
    {
        ScheduleTimedEvent(5s, [this]
        {
            DoCastAOE(IsHeroic() ? SPELL_DEEPENING_SHADOWS_TWO : SPELL_DEEPENING_SHADOWS);
        }, 30s);
        ScheduleTimedEvent(8s, [this] { DoCastVictim(SPELL_KNOCKDOWN_KICK); }, 16s);
        ScheduleTimedEvent(11s, [this] { ThrowMoonglaive(); }, 9s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_CENTER)
            BeReady();
        else if (id == POINT_VEILED && _phase == PHASE_SHADOWS)
            _beside.Schedule(100ms, [this](TaskContext /*context*/) { WalkVeiled(); });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_KNOCKDOWN_KICK:
                Talk(SAY_KICK);
                _beside.Schedule(500ms, [this](TaskContext /*context*/)
                {
                    if (Unit* victim = me->GetVictim())
                        if (_phase == PHASE_FIGHT && CarriesLight(victim))
                            DoCast(victim, SPELL_TURN_KICK);
                });
                break;
            case SPELL_DEEPENING_SHADOWS:
            case SPELL_DEEPENING_SHADOWS_TWO:
                me->SummonCreature(NPC_AREA_SHADOWS, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 60000);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_CREEPING_DOOM)
            HoverAndCall();
        else if (spell->Id == SPELL_CREEPING_DOOM_AGAIN)
            CallWalls(IsMythic(me) ? 2 : 1, 5s);
    }

    // A ghost of the Creeping Doom or a fel glaive has touched somebody.
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        Milliseconds const now = GameTime::GetGameTimeMS();
        if (!player || !me->IsEngaged() || now < _lastHits[guid])
            return;

        if (id == ACTION_GLAIVE_TOUCH)
        {
            _lastHits[guid] = now + 1500ms;
            me->CastSpell(player, SPELL_FEL_GLAIVE_HIT, true);
            return;
        }

        if (id != ACTION_GHOST_TOUCH)
            return;

        for (Player* victim : LivingPlayersNear(player, ExplosionRadius))
            _lastHits[victim->GetGUID()] = now + 3s;
        me->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            SPELL_CREEPING_DOOM_EXPLOSION, true);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_AVATAR_OF_VENGEANCE)
            me->AddAura(SPELL_VENGEANCE_SHIELD, me);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_AVATAR_OF_VENGEANCE)
        {
            if (!summons.IsAnyCreatureWithEntryAlive(NPC_AVATAR_OF_VENGEANCE))
                me->RemoveAurasDueToSpell(SPELL_VENGEANCE_SHIELD);
        }
        else if (summon->GetEntry() == NPC_AVATAR_OF_SHADOW && me->IsEngaged())
            me->SummonCreature(NPC_ELUNES_LIGHT, summon->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 70000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(roll_chance_i(50) ? SAY_KILL : SAY_KILL_2);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsEngaged())
            Talk(SAY_EVADE);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _beside.CancelAll();
        Unveil();
        DarkenRoom();
        Talk(SAY_DEATH);
        me->SummonCreature(NPC_DRELANIM_OUTRO, OutroPlace, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void UpdateAI(uint32 diff) override
    {
        _intro.Update(diff);
        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _beside.Update(diff);
            if (_phase != PHASE_FIGHT)
            {
                UpdateVictim();
                return;
            }
        }

        BossAI::UpdateAI(diff);
    }

private:
    void BeReady()
    {
        if (_ready)
            return;

        _ready = true;
        Talk(SAY_INTRO_3);
        me->SetWalk(false);
        me->SetHomePosition(CordanaCenter);
        SetOutOfReach(me, false);
    }

    // A phase never begins inside another one or in the middle of a cast.
    void WhenFighting(Milliseconds delay, std::function<void()> begin)
    {
        _beside.Schedule(delay, [this, begin](TaskContext context)
        {
            if (_phase != PHASE_FIGHT || me->HasUnitState(UNIT_STATE_CASTING))
                context.Repeat(500ms);
            else
                begin();
        });
    }

    void BeginPhase(CordanaPhases phase)
    {
        _phase = phase;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
    }

    void FightOn()
    {
        _phase = PHASE_FIGHT;
        me->SetReactState(REACT_AGGRESSIVE);
        ScheduleTasks();
    }

    // ---- Elune's Light ---------------------------------------------------------------------------------------------
    std::list<Creature*> Statues() const
    {
        std::list<Creature*> statues;
        for (uint32 entry : { NPC_GLOWING_SENTRY, NPC_GLOWING_SENTRY_ROOM })
            me->GetCreatureListWithEntryInGrid(statues, entry, 70.0f);
        return statues;
    }

    void LightStatue()
    {
        std::list<Creature*> const statues = Statues();
        if (statues.empty())
            return;

        Creature* statue = Acore::Containers::SelectRandomContainerElement(statues);
        me->CastSpell(statue, SPELL_ELUNES_LIGHT_LIT, true);
        SendAction(statue, ACTION_LIGHT_ON);
    }

    void DarkenRoom()
    {
        for (Creature* statue : Statues())
            SendAction(statue, ACTION_LIGHT_OFF);
        summons.DespawnEntry(NPC_ELUNES_LIGHT);
        RemoveAurasFromPlayers(instance, { SPELL_ELUNES_LIGHT, SPELL_DEEPENING_SHADOWS_AREA });
    }

    // ---- Shadowstep ------------------------------------------------------------------------------------------------
    void Shadowstep()
    {
        BeginPhase(PHASE_SHADOWS);
        Talk(SAY_SHADOWSTEP);
        Talk(EMOTE_SHADOWSTEP);
        DoCastSelf(SPELL_SHADOWSTEP, true);
        me->AddAura(SPELL_VEILED_IN_SHADOW, me);
        me->AddAura(SPELL_VEILED_IN_SHADOW_LOOK, me);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetWalk(true);
        StealLight();
        WalkVeiled();

        _lightBack = 0ms;
        _veiledFor = 0s;
        _beside.Schedule(1s, [this](TaskContext context)
        {
            if (_phase != PHASE_SHADOWS)
                return;

            _veiledFor += 1s;
            if (IsFound())
                BeRevealed();
            else
                context.Repeat(1s);
        });
        _beside.Schedule(1500ms, [this](TaskContext context)
        {
            if (_phase != PHASE_SHADOWS)
                return;

            // They fly out of the middle like the arms of a spiral.
            Position place = CordanaCenter;
            place.SetOrientation(Position::NormalizeOrientation(0.7f * context.GetRepeatCounter()));
            me->SummonCreature(NPC_AREA_FEL_GLAIVE, place, TEMPSUMMON_TIMED_DESPAWN, 8000);
            context.Repeat(800ms);
        });
    }

    void StealLight()
    {
        Player* carrier = LightCarrier(me->GetMap());
        DarkenRoom();

        // Not in the middle: the glaives start there.
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Position const place = { CordanaCenter.GetPositionX() + 15.0f * std::cos(angle),
            CordanaCenter.GetPositionY() + 15.0f * std::sin(angle), CordanaCenter.GetPositionZ(), angle };
        if (Creature* avatar = me->SummonCreature(NPC_AVATAR_OF_SHADOW, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
        {
            avatar->CastSpell(avatar, SPELL_STOLEN_LIGHT, true);
            if (carrier)
                avatar->CastSpell(carrier, SPELL_STEAL_LIGHT, true);
        }
    }

    void WalkVeiled()
    {
        if (_phase != PHASE_SHADOWS)
            return;

        std::pair<Position, Position> const& path = veiledPaths[urand(0, std::size(veiledPaths) - 1)];
        bool const back = roll_chance_i(50);
        Position const& from = back ? path.second : path.first;
        Position const& to = back ? path.first : path.second;
        me->NearTeleportTo(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), from.GetAngle(&to));
        me->GetMotionMaster()->MovePoint(POINT_VEILED, to);
    }

    bool IsFound()
    {
        if (HasPerson(me->GetMap()))
            return IsLightNear(me) || _veiledFor >= 45s;

        // Bots do not look for her: she is found soon after one of them has the light again.
        if (LightCarrier(me->GetMap()))
            _lightBack += 1s;
        return _lightBack >= 4s || _veiledFor >= 30s;
    }

    void BeRevealed()
    {
        Unveil();
        summons.DespawnEntry(NPC_AREA_FEL_GLAIVE);
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetWalk(false);
        me->AddAura(SPELL_REVEALED, me);
        Talk(SAY_REVEALED);
        FightOn();
    }

    void Unveil()
    {
        me->RemoveAurasDueToSpell(SPELL_VEILED_IN_SHADOW);
        me->RemoveAurasDueToSpell(SPELL_VEILED_IN_SHADOW_LOOK);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
    }

    // ---- glaives, avatars ------------------------------------------------------------------------------------------
    void ThrowMoonglaive()
    {
        Talk(SAY_MOONGLAIVE);
        Position place = me->GetPosition();
        place.SetOrientation(frand(0.0f, 2.0f * float(M_PI)));
        me->SummonCreature(NPC_AREA_MOONGLAIVE, place, TEMPSUMMON_TIMED_DESPAWN, 5000);
    }

    void SummonVengeance()
    {
        Position const place = vengeancePlaces[urand(0, std::size(vengeancePlaces) - 1)];
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_AVATAR_OF_VENGEANCE,
            true);
        _beside.Schedule(1s, [this, place](TaskContext /*context*/)
        {
            me->SummonCreature(NPC_AVATAR_OF_VENGEANCE, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
        });
        WhenFighting(35s, [this] { SummonVengeance(); });
    }

    // ---- Creeping Doom ---------------------------------------------------------------------------------------------
    void StartDoom()
    {
        BeginPhase(PHASE_DOOM);
        me->StopMoving();
        DoCastSelf(SPELL_CREEPING_DOOM);
        _beside.Schedule(3s, [this](TaskContext /*context*/) { HoverAndCall(); });
    }

    void HoverAndCall()
    {
        if (_phase != PHASE_DOOM || _doomsLeft)
            return;

        // The cast may have been broken off: the shield has to stand in any case.
        if (!me->HasAura(SPELL_CREEPING_DOOM))
            me->AddAura(SPELL_CREEPING_DOOM, me);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MoveTakeoff(POINT_HOVER, me->GetPositionX(), me->GetPositionY(),
            CordanaCenter.GetPositionZ() + 5.0f);

        uint8 const walls = IsMythic(me) ? 4 : 2;
        Milliseconds const pause = IsMythic(me) ? 7s : 12s;
        _doomsLeft = walls;
        CallWalls(walls, pause);
        _beside.Schedule(pause * (walls - 1) + 15s, [this](TaskContext /*context*/) { EndDoom(); });
    }

    void EndDoom()
    {
        _doomsLeft = 0;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_CREEPING_DOOM);
        me->SetDisableGravity(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveLand(0, me->GetPositionX(), me->GetPositionY(), CordanaCenter.GetPositionZ());
        FightOn();
        AgainIn(35s);
    }

    // Later walls come without the shield.
    void AgainIn(Milliseconds delay)
    {
        WhenFighting(delay, [this]
        {
            DoCastSelf(SPELL_CREEPING_DOOM_AGAIN);
            AgainIn(70s);
        });
    }

    void CallWalls(uint8 walls, Milliseconds pause)
    {
        Talk(EMOTE_CREEPING_DOOM);
        uint8 side = uint8(urand(0, 3));
        for (uint8 wall = 0; wall < walls; ++wall)
        {
            _beside.Schedule(pause * wall + 100ms, [this, side](TaskContext /*context*/)
            {
                CallWall(wallSides[side]);
            });
            side = (side + (roll_chance_i(50) ? 1 : 3)) % 4;
        }
    }

    void CallWall(WallSide const& side)
    {
        uint8 const gap = uint8(urand(6, 18));
        for (uint8 place = 1; place <= WallPlaces; ++place)
            if (place + 2 < gap || place > gap + 2)
                me->SummonCreature(NPC_CREEPING_DOOM, side.x + side.stepX * (place - 1),
                    side.y + side.stepY * (place - 1), WallZ, side.facing, TEMPSUMMON_TIMED_DESPAWN, 18000);
    }

    TaskScheduler _intro;                           // runs without a fight
    TaskScheduler _beside;                          // runs beside her casts and in every phase
    CordanaPhases _phase = PHASE_FIGHT;
    std::map<ObjectGuid, Milliseconds> _lastHits;
    Milliseconds _veiledFor = 0ms;
    Milliseconds _lightBack = 0ms;
    uint8 _doomsLeft = 0;
    bool _ready = false;
};

struct npc_votw_avatar_of_shadow : public ScriptedAI
{
    npc_votw_avatar_of_shadow(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
};

struct npc_votw_avatar_of_vengeance : public ScriptedAI
{
    npc_votw_avatar_of_vengeance(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING); });
    }

    // It stays where it has come.
    void AttackStart(Unit* target) override
    {
        AttackStartNoMove(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_VENGEANCE_BOLT, 0, 80.0f);
            context.Repeat(5s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

struct npc_votw_creeping_doom : public FlyingAreaAI
{
    npc_votw_creeping_doom(Creature* creature) : FlyingAreaAI(creature, GhostRadius, GhostSpeed) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _cordana = summoner->GetGUID();
        DoCastSelf(SPELL_CREEPING_DOOM_GHOST, true);
        scheduler.Schedule(500ms, [this](TaskContext /*context*/) { Fly(Ahead(GhostWay, me->GetOrientation())); });
    }

    void OnEnter(Player* player) override
    {
        Creature* cordana = ObjectAccessor::GetCreature(*me, _cordana);
        if (_gone || !cordana || !cordana->IsAIEnabled)
            return;

        _gone = true;
        cordana->AI()->SetGUID(player->GetGUID(), ACTION_GHOST_TOUCH);
        me->DespawnOrUnsummon(100ms);
    }

    void OnArrived() override
    {
        me->DespawnOrUnsummon();
    }

private:
    ObjectGuid _cordana;
    bool _gone = false;
};

struct npc_votw_moonglaive : public FlyingAreaAI
{
    npc_votw_moonglaive(Creature* creature) : FlyingAreaAI(creature, 1.5f, MoonglaiveSpeed) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _cordana = summoner->GetGUID();
        DoCastSelf(SPELL_MOONGLAIVE_AREA, true);
        Fly(Ahead(MoonglaiveWay, me->GetOrientation()));
    }

    void OnEnter(Player* player) override
    {
        if (_gone)
            return;

        _gone = true;
        if (Creature* cordana = ObjectAccessor::GetCreature(*me, _cordana))
            cordana->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                SPELL_MOONGLAIVE_DETONATION, true);
        me->DespawnOrUnsummon(100ms);
    }

    void OnArrived() override
    {
        me->DespawnOrUnsummon();
    }

private:
    ObjectGuid _cordana;
    bool _gone = false;
};

struct npc_votw_fel_glaive : public FlyingAreaAI
{
    npc_votw_fel_glaive(Creature* creature) : FlyingAreaAI(creature, 1.2f, FelGlaiveSpeed) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _cordana = summoner->GetGUID();
        DoCastSelf(SPELL_FEL_GLAIVE_LOOK, true);
        Fly(Ahead(FelGlaiveWay, me->GetOrientation()));
    }

    void OnEnter(Player* player) override
    {
        Creature* cordana = ObjectAccessor::GetCreature(*me, _cordana);
        if (cordana && cordana->IsAIEnabled)
            cordana->AI()->SetGUID(player->GetGUID(), ACTION_GLAIVE_TOUCH);
    }

    void OnArrived() override
    {
        me->DespawnOrUnsummon();
    }

private:
    ObjectGuid _cordana;
};

// The pool of shadows. The area itself is a dynamic object, so that bots step out of it; it is cast anew whenever its
// size has changed by a yard, because the client does not redraw a standing one.
struct npc_votw_shadows : public AreaHelperAI
{
    npc_votw_shadows(Creature* creature) : AreaHelperAI(creature, ShadowsFirst)
    {
        scheduler.Schedule(100ms, [this](TaskContext context)
        {
            if (!context.GetRepeatCounter())
                Spread();
            else
                Change();
            context.Repeat(1s);
        });
        if (!HasPerson(me->GetMap()))
            scheduler.Schedule(35s, [this](TaskContext /*context*/) { Vanish(); });
    }

    void OnDespawn() override
    {
        me->RemoveDynObject(SPELL_DEEPENING_SHADOWS_AREA);
        AreaHelperAI::OnDespawn();
    }

private:
    void Change()
    {
        float const radius = GetRadius() + (IsLightNear(me, GetRadius()) ? -ShadowsShrink : ShadowsGrow);
        if (radius < 1.5f)
        {
            Vanish();
            return;
        }

        SetRadius(std::min(radius, ShadowsMost));
        if (std::fabs(GetRadius() - _shown) >= 1.0f)
            Spread();
    }

    void Spread()
    {
        _shown = GetRadius();
        me->RemoveDynObject(SPELL_DEEPENING_SHADOWS_AREA);
        me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_DEEPENING_SHADOWS_AREA, true);
        if (DynamicObject* area = me->GetDynObject(SPELL_DEEPENING_SHADOWS_AREA))
            area->SetFloatValue(DYNAMICOBJECT_RADIUS, _shown);
    }

    void Vanish()
    {
        me->RemoveDynObject(SPELL_DEEPENING_SHADOWS_AREA);
        me->DespawnOrUnsummon(100ms);
    }

    float _shown = 0.0f;
};

struct npc_votw_drelanim_outro : public ScriptedAI
{
    npc_votw_drelanim_outro(Creature* creature) : ScriptedAI(creature)
    {
        SetOutOfReach(me, true);
        scheduler.Schedule(2s, [this](TaskContext /*context*/) { Talk(SAY_OUTRO_1); });
        scheduler.Schedule(8s, [this](TaskContext /*context*/) { Talk(SAY_OUTRO_2); });
        scheduler.Schedule(16s, [this](TaskContext /*context*/) { Talk(SAY_OUTRO_3); });
    }

    // Her one offer: the way out.
    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        player->GetMovementMgr().TeleportTo(MapBrokenIsles, DungeonExit.GetPositionX(), DungeonExit.GetPositionY(),
            DungeonExit.GetPositionZ(), DungeonExit.GetOrientation());
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 213397 - Deepening Shadows: who carries the light stands in them unharmed
class spell_votw_deepening_shadows : public AuraScript
{
    PrepareAuraScript(spell_votw_deepening_shadows);

    bool CheckTarget(Unit* target)
    {
        return target->IsPlayer() && !CarriesLight(target);
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(spell_votw_deepening_shadows::CheckTarget);
    }
};

void AddSC_boss_cordana_felsong_dc()
{
    RegisterVOTWCreatureAI(boss_cordana_felsong_dc);
    RegisterVOTWCreatureAI(npc_votw_avatar_of_shadow);
    RegisterVOTWCreatureAI(npc_votw_avatar_of_vengeance);
    RegisterVOTWCreatureAI(npc_votw_creeping_doom);
    RegisterVOTWCreatureAI(npc_votw_drelanim_outro);
    RegisterVOTWCreatureAI(npc_votw_shadows);
    RegisterVOTWCreatureAI(npc_votw_moonglaive);
    RegisterVOTWCreatureAI(npc_votw_fel_glaive);
    RegisterSpellScript(spell_votw_deepening_shadows);
}
