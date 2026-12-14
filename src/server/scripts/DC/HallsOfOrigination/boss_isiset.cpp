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

// DarkChaos downport of Isiset, Construct of Magic (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * the phase and "image alive" flags live on Isiset's AI (GetData / SetData) instead of the instance script
//   * texts follow this world DB's creature_text for 39587: 0 aggro, 1 Supernova, 2 slay, 3 death (no warning line)
//   * Call of Sky (heroic): 90750's TARGET_DEST_DB row is not in spell_target_position here, so Isiset summons the
//     Spatial Flux 48707 at Cata's position herself; spell_isiset_call_of_sky stays bound for 90755
//   * ENCOUNTER_FRAME_SET_COMBAT_RES_LIMIT is not sent (no 3.3.5 client support)

#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "halls_of_origination.h"
#include <array>

namespace HallsOfOrigination::Isiset
{
enum Spells
{
    SPELL_SUPERNOVA                         = 74136,
    SPELL_SUPERNOVA_EFFECT                  = 74137,

    // Starfall / Astral Rain ability
    SPELL_ASTRAL_RAIN_CONTROLLER            = 74381,
    SPELL_ASTRAL_RAIN_1                     = 74134,
    SPELL_ASTRAL_RAIN_2                     = 74365,
    SPELL_ASTRAL_RAIN_3                     = 74371,

    // Adds / Celestial Call ability
    SPELL_ASTRAL_FAMILIAR_CONTROLLER        = 74383,
    SPELL_CELESTIAL_CALL_1                  = 74362,
    SPELL_CELESTIAL_CALL_2                  = 74355,
    SPELL_CELESTIAL_CALL_3                  = 74364,

    // Mana shield / Veil of Sky ability
    SPELL_MANA_SHIELD_CONTROLLER            = 74382,
    SPELL_VEIL_OF_SKY_1                     = 74133,
    SPELL_VEIL_OF_SKY_2                     = 74372,
    SPELL_VEIL_OF_SKY_3                     = 74373,
    SPELL_VEIL_OF_SKY_DAMAGE                = 79370,

    // Mirror Images (at 66% and 33%)
    SPELL_MIRROR_IMAGE_STARRY_SKY_SPAWNER   = 69941,
    SPELL_MIRROR_IMAGE_STARRY_SKY_N         = 69936,
    SPELL_MIRROR_IMAGE_STARRY_SKY_E         = 69939,
    SPELL_MIRROR_IMAGE_STARRY_SKY_W         = 69940,
    SPELL_ASTRAL_SHIFT                      = 74312,
    SPELL_ASTRAL_SHIFT_EXPLOSION            = 74333,
    SPELL_MIRROR_IMAGE_SPAWNER              = 74264,
    SPELL_MIRROR_IMAGE_N                    = 74263,
    SPELL_MIRROR_IMAGE_E                    = 74262,
    SPELL_MIRROR_IMAGE_W                    = 74261,
    SPELL_ADDS_STATE_VISUAL                 = 74289,
    SPELL_STARFALL_STATE_VISUAL             = 74265,
    SPELL_IMAGE_EXPLOSION                   = 74301,

    // Celestial Familiar npc
    SPELL_ORB_VISUAL                        = 74356,
    SPELL_ARCANE_BARRAGE                    = 74374
};

enum NPCs
{
    NPC_CELESTIAL_FAMILIAR                  = 39795,
    NPC_ASTRAL_RAIN                         = 39720, // N
    NPC_CELESTIAL_CALL                      = 39721, // E
    NPC_VEIL_OF_SKY                         = 39722, // W
    NPC_ISISET_SPATIAL_FLUX                 = 48707  // heroic only
};

enum Texts
{
    SAY_AGGRO                               = 0,
    SAY_SUPERNOVA                           = 1,
    SAY_PLAYER_KILL                         = 2,
    SAY_DEATH                               = 3
};

enum Events
{
    EVENT_SUPERNOVA = 1,
    EVENT_ASTRAL_RAIN,
    EVENT_ASTRAL_FAMILIAR,
    EVENT_VEIL_OF_SKY,
    EVENT_IMAGES_ATTACK,
    EVENT_DESPAWN_IMAGES,

    EVENT_ORB_ADD_VISUAL,
    EVENT_ORB_SET_AGGRESSIVE,
    EVENT_ORB_ARCANE_BARRAGE,

    EVENT_IMAGE_ASTRAL_RAIN_ABILITY,
    EVENT_IMAGE_ARCANE_BARRAGE_ABILITY,
    EVENT_IMAGE_VEIL_OF_SKY_ABILITY
};

enum Actions
{
    ACTION_IMAGES_SET_AGGRESSIVE,
    ACTION_MIRROR_IMAGE_DIED,
    ACTION_IMAGES_SET_PASSIVE,
    ACTION_IMAGES_DESPAWN
};

// cata_world spell_target_position 90750 effect 0
Position const SpatialFluxPos = { -489.698f, 415.624f, 343.943f, 2.775074f };

bool IsMirrorImage(uint32 entry)
{
    return entry == NPC_ASTRAL_RAIN || entry == NPC_CELESTIAL_CALL || entry == NPC_VEIL_OF_SKY;
}

// Isiset's phase / alive flags, read by the controller spells through her AI
uint32 GetIsisetData(Unit const* caster, uint32 type)
{
    InstanceScript* instance = caster->GetInstanceScript();
    if (!instance)
        return 0;

    Creature* isiset = instance->GetCreature(DATA_ISISET);
    if (!isiset || !isiset->IsAIEnabled)
        return 0;

    return isiset->AI()->GetData(type);
}

struct boss_isiset : public BossAI
{
    boss_isiset(Creature* creature) : BossAI(creature, DATA_ISISET)
    {
        Initialize();
    }

    void Initialize()
    {
        _transitionPhase = false;
        _mirrorImageDied = false;
        _phase = 1;
        _astralRainAlive = true;
        _celestialCallAlive = true;
        _veilOfSkyAlive = true;
    }

    void Reset() override
    {
        _Reset();
        Initialize();
        me->SetReactState(REACT_AGGRESSIVE);
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_ISISET_PHASE:
                return _phase;
            case DATA_ISISET_ASTRAL_RAIN_ALIVE:
                return _astralRainAlive ? 1 : 0;
            case DATA_ISISET_CELESTIAL_CALL_ALIVE:
                return _celestialCallAlive ? 1 : 0;
            case DATA_ISISET_VEIL_OF_SKY_ALIVE:
                return _veilOfSkyAlive ? 1 : 0;
            default:
                return 0;
        }
    }

    void SetData(uint32 type, uint32 value) override
    {
        switch (type)
        {
            case DATA_ISISET_ASTRAL_RAIN_ALIVE:
                _astralRainAlive = value != 0;
                break;
            case DATA_ISISET_CELESTIAL_CALL_ALIVE:
                _celestialCallAlive = value != 0;
                break;
            case DATA_ISISET_VEIL_OF_SKY_ALIVE:
                _veilOfSkyAlive = value != 0;
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        if (IsHeroic())
            me->SummonCreature(NPC_ISISET_SPATIAL_FLUX, SpatialFluxPos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 3000);
        RescheduleEvents();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        if (_transitionPhase || damage >= me->GetHealth())
            return;

        if ((_phase == 1 && me->HealthBelowPctDamaged(66, damage))
            || (_phase == 2 && me->HealthBelowPctDamaged(33, damage)))
            MirrorImage();
    }

    void DoAction(int32 action) override
    {
        // We only accept action from the first dying image
        if (_mirrorImageDied || action != ACTION_MIRROR_IMAGE_DIED)
            return;

        _mirrorImageDied = true;
        DoImagesAction(ACTION_IMAGES_SET_PASSIVE);
        events.ScheduleEvent(EVENT_DESPAWN_IMAGES, 2s);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer())
            Talk(SAY_PLAYER_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me, 0);
        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ASTRAL_RAIN:
                    DoCastSelf(SPELL_ASTRAL_RAIN_CONTROLLER);
                    events.Repeat(15s, 19s);
                    break;
                case EVENT_ASTRAL_FAMILIAR:
                    DoCastSelf(SPELL_ASTRAL_FAMILIAR_CONTROLLER);
                    events.Repeat(26s, 30s);
                    break;
                case EVENT_VEIL_OF_SKY:
                    DoCastSelf(SPELL_MANA_SHIELD_CONTROLLER);
                    events.Repeat(20s, 25s);
                    break;
                case EVENT_SUPERNOVA:
                    DoCastSelf(SPELL_SUPERNOVA);
                    Talk(SAY_SUPERNOVA);
                    events.Repeat(45s, 50s);
                    break;
                case EVENT_IMAGES_ATTACK:
                    DoImagesAction(ACTION_IMAGES_SET_AGGRESSIVE);
                    break;
                case EVENT_DESPAWN_IMAGES:
                    DoImagesAction(ACTION_IMAGES_DESPAWN);
                    ++_phase;
                    _transitionPhase = false;
                    me->RemoveAurasDueToSpell(SPELL_ASTRAL_SHIFT);
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_UPDATE_PRIORITY, me, 1);
                    RescheduleEvents();
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void DoImagesAction(int32 action)
    {
        summons.DoAction(action, [](ObjectGuid const& guid) { return IsMirrorImage(guid.GetEntry()); });
    }

    void RescheduleEvents()
    {
        events.Reset();
        if (_astralRainAlive)
            events.ScheduleEvent(EVENT_ASTRAL_RAIN, 4s, 6s);
        if (_celestialCallAlive)
            events.ScheduleEvent(EVENT_ASTRAL_FAMILIAR, 7s);
        if (_veilOfSkyAlive)
            events.ScheduleEvent(EVENT_VEIL_OF_SKY, 8s, 10s);
        events.ScheduleEvent(EVENT_SUPERNOVA, 12s, 17s);
    }

    // Mirror Image transition phase
    void MirrorImage()
    {
        _transitionPhase = true;

        events.Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_UPDATE_PRIORITY, me, 0);
        _mirrorImageDied = false;

        DoCastSelf(SPELL_ASTRAL_SHIFT, true);
        DoCastSelf(SPELL_ASTRAL_SHIFT_EXPLOSION, true);
        DoCastSelf(SPELL_MIRROR_IMAGE_STARRY_SKY_SPAWNER, true);
        DoCastSelf(SPELL_MIRROR_IMAGE_SPAWNER, true);

        events.ScheduleEvent(EVENT_IMAGES_ATTACK, 2s);
    }

    bool _transitionPhase;
    bool _mirrorImageDied;
    uint32 _phase;
    bool _astralRainAlive;
    bool _celestialCallAlive;
    bool _veilOfSkyAlive;
};

// 39795 - Celestial Familiar
struct npc_celestial_familiar : public ScriptedAI
{
    npc_celestial_familiar(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.Reset();
        _events.ScheduleEvent(EVENT_ORB_ADD_VISUAL, 1s);
        _events.ScheduleEvent(EVENT_ORB_SET_AGGRESSIVE, 2s);
        _events.ScheduleEvent(EVENT_ORB_ARCANE_BARRAGE, 4s, 6s);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ORB_ADD_VISUAL:
                    DoCastSelf(SPELL_ORB_VISUAL);
                    break;
                case EVENT_ORB_SET_AGGRESSIVE:
                    me->SetReactState(REACT_AGGRESSIVE);
                    break;
                case EVENT_ORB_ARCANE_BARRAGE:
                    DoCastSelf(SPELL_ARCANE_BARRAGE);
                    _events.Repeat(6s, 7s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    EventMap _events;
};

// 39720 - Astral Rain
// 39721 - Celestial Call
// 39722 - Veil of Sky
struct npc_isiset_mirror_image : public ScriptedAI
{
    npc_isiset_mirror_image(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        switch (me->GetEntry())
        {
            case NPC_ASTRAL_RAIN:
                _events.ScheduleEvent(EVENT_IMAGE_ASTRAL_RAIN_ABILITY, 3s, 5s);
                DoCastSelf(SPELL_STARFALL_STATE_VISUAL);
                break;
            case NPC_CELESTIAL_CALL:
                _events.ScheduleEvent(EVENT_IMAGE_ARCANE_BARRAGE_ABILITY, 6s);
                DoCastSelf(SPELL_ADDS_STATE_VISUAL);
                break;
            case NPC_VEIL_OF_SKY:
                _events.ScheduleEvent(EVENT_IMAGE_VEIL_OF_SKY_ABILITY, 8s, 9s);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        // Only one image explodes, the others become passive
        if (me->GetReactState() != REACT_AGGRESSIVE || me->GetHealth() > damage)
            return;

        me->SetReactState(REACT_PASSIVE);
        damage = me->GetHealth() - 1;
        DoCastSelf(SPELL_IMAGE_EXPLOSION, true);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_IMAGES_SET_AGGRESSIVE:
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                if (Unit* target = SelectTarget(SelectTargetMethod::Random))
                    AttackStart(target);
                break;
            case ACTION_IMAGES_SET_PASSIVE:
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                break;
            case ACTION_IMAGES_DESPAWN:
                if (_instance)
                    _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->DespawnOrUnsummon();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_IMAGE_ASTRAL_RAIN_ABILITY:
                    DoCastSelf(SPELL_ASTRAL_RAIN_CONTROLLER);
                    _events.Repeat(16s, 19s);
                    break;
                case EVENT_IMAGE_ARCANE_BARRAGE_ABILITY:
                    DoCastSelf(SPELL_ARCANE_BARRAGE);
                    _events.Repeat(8s, 10s);
                    break;
                case EVENT_IMAGE_VEIL_OF_SKY_ABILITY:
                    DoCastSelf(SPELL_VEIL_OF_SKY_1); // Veil of Sky npc does not cast the controller spell
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    InstanceScript* _instance;
};

// Casts one of three spells by Isiset's phase (1-3), if the image of that ability is still alive
void CastByPhase(Unit* caster, uint32 aliveData, std::array<uint32, 3> const& spells, bool triggered)
{
    if (!GetIsisetData(caster, aliveData))
        return;

    uint32 const phase = GetIsisetData(caster, DATA_ISISET_PHASE);
    if (phase >= 1 && phase <= 3)
        caster->CastSpell(caster, spells[phase - 1], triggered);
}

// 74381 - Astral Rain Controller Spell
class spell_isiset_astral_rain_controller : public SpellScript
{
    PrepareSpellScript(spell_isiset_astral_rain_controller);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        CastByPhase(GetCaster(), DATA_ISISET_ASTRAL_RAIN_ALIVE,
            { SPELL_ASTRAL_RAIN_1, SPELL_ASTRAL_RAIN_2, SPELL_ASTRAL_RAIN_3 }, true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_astral_rain_controller::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 74382 - Mana Shield Controller Spell
class spell_isiset_mana_shield_controller : public SpellScript
{
    PrepareSpellScript(spell_isiset_mana_shield_controller);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        CastByPhase(GetCaster(), DATA_ISISET_VEIL_OF_SKY_ALIVE,
            { SPELL_VEIL_OF_SKY_1, SPELL_VEIL_OF_SKY_2, SPELL_VEIL_OF_SKY_3 }, false);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_mana_shield_controller::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 74383 - Astral Familiar Controller Spell
class spell_isiset_astral_familiar_controller : public SpellScript
{
    PrepareSpellScript(spell_isiset_astral_familiar_controller);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        CastByPhase(GetCaster(), DATA_ISISET_CELESTIAL_CALL_ALIVE,
            { SPELL_CELESTIAL_CALL_1, SPELL_CELESTIAL_CALL_2, SPELL_CELESTIAL_CALL_3 }, true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_astral_familiar_controller::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 74133, 74372, 74373 - Veil of Sky (mana shield): reflects a share of the absorbed spell damage
class spell_isiset_veil_of_sky : public AuraScript
{
    PrepareAuraScript(spell_isiset_veil_of_sky);

    bool Load() override
    {
        // The downported rows carry Cata's raw base points (20 / 40 / 60)
        _reflectPct = GetSpellInfo()->Effects[EFFECT_1].BasePoints;
        return true;
    }

    void Trigger(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        Unit* caster = GetCaster();
        Unit* attacker = dmgInfo.GetAttacker();
        if (!caster || !attacker || dmgInfo.GetDamageType() != SPELL_DIRECT_DAMAGE)
            return;

        int32 const damage = int32(CalculatePct(absorbAmount, _reflectPct));
        if (damage > 0)
            caster->CastCustomSpell(SPELL_VEIL_OF_SKY_DAMAGE, SPELLVALUE_BASE_POINT0, damage, attacker, true);
    }

    void Register() override
    {
        AfterEffectManaShield += AuraEffectManaShieldFn(spell_isiset_veil_of_sky::Trigger, EFFECT_0);
    }

private:
    int32 _reflectPct = 0;
};

// 74137 - Supernova (disorient + triggers 76670)
// 76670 - Supernova (damage)
class spell_isiset_supernova_filter : public SpellScript
{
    PrepareSpellScript(spell_isiset_supernova_filter);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* object)
        {
            Unit const* unit = object->ToUnit();
            return !unit || !unit->IsCharmedOwnedByPlayerOrPlayer() || !unit->isInFront(caster, 2.5f);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_isiset_supernova_filter::FilterTargets,
            m_scriptSpellId == SPELL_SUPERNOVA_EFFECT ? EFFECT_1 : EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 69941 - Mirror Image (starry sky visuals)
class spell_isiset_mirror_image_starry_sky_spawner : public SpellScript
{
    PrepareSpellScript(spell_isiset_mirror_image_starry_sky_spawner);

    void HandleLaunch(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (effIndex != EFFECT_0)
            return;

        Unit* caster = GetCaster();
        if (GetIsisetData(caster, DATA_ISISET_CELESTIAL_CALL_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_STARRY_SKY_N, true);
        if (GetIsisetData(caster, DATA_ISISET_ASTRAL_RAIN_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_STARRY_SKY_E, true);
        if (GetIsisetData(caster, DATA_ISISET_VEIL_OF_SKY_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_STARRY_SKY_W, true);
    }

    void PreventTrigger(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        // This core's 69941 (WotLK row) triggers all three visuals itself (effects 0-2, TRIGGER_SPELL), where Cata's
        // is one script effect: stop the default triggers and cast only the visuals of the images still alive
        OnEffectLaunch += SpellEffectFn(spell_isiset_mirror_image_starry_sky_spawner::HandleLaunch, EFFECT_ALL,
            SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_isiset_mirror_image_starry_sky_spawner::PreventTrigger, EFFECT_ALL,
            SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 74264 - Mirror Image
class spell_isiset_mirror_image_spawner : public SpellScript
{
    PrepareSpellScript(spell_isiset_mirror_image_spawner);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (GetIsisetData(caster, DATA_ISISET_CELESTIAL_CALL_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_N, true);
        if (GetIsisetData(caster, DATA_ISISET_ASTRAL_RAIN_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_E, true);
        if (GetIsisetData(caster, DATA_ISISET_VEIL_OF_SKY_ALIVE))
            caster->CastSpell(caster, SPELL_MIRROR_IMAGE_W, true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_mirror_image_spawner::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 74301 - Image Explosion
class spell_isiset_image_explosion : public SpellScript
{
    PrepareSpellScript(spell_isiset_image_explosion);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        InstanceScript* instance = caster->GetInstanceScript();
        if (!instance)
            return;

        Creature* isiset = instance->GetCreature(DATA_ISISET);
        if (!isiset || !isiset->IsAIEnabled)
            return;

        switch (caster->GetEntry())
        {
            case NPC_ASTRAL_RAIN:
                isiset->AI()->SetData(DATA_ISISET_ASTRAL_RAIN_ALIVE, 0);
                break;
            case NPC_CELESTIAL_CALL:
                isiset->AI()->SetData(DATA_ISISET_CELESTIAL_CALL_ALIVE, 0);
                break;
            case NPC_VEIL_OF_SKY:
                isiset->AI()->SetData(DATA_ISISET_VEIL_OF_SKY_ALIVE, 0);
                break;
            default:
                break;
        }

        isiset->AI()->DoAction(ACTION_MIRROR_IMAGE_DIED);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_image_explosion::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 90755 - Call of Sky (heroic only)
class spell_isiset_call_of_sky : public SpellScript
{
    PrepareSpellScript(spell_isiset_call_of_sky);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        WorldLocation const* dest = GetHitDest();
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!dest || !instance)
            return;

        if (Creature* isiset = instance->GetCreature(DATA_ISISET))
            isiset->SummonCreature(NPC_ISISET_SPATIAL_FLUX, dest->GetPositionX(), dest->GetPositionY(),
                dest->GetPositionZ(), SpatialFluxPos.GetOrientation(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 3000);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_isiset_call_of_sky::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_boss_isiset()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::Isiset;
    RegisterHallsOfOriginationCreatureAI(boss_isiset);
    RegisterHallsOfOriginationCreatureAI(npc_celestial_familiar);
    RegisterHallsOfOriginationCreatureAI(npc_isiset_mirror_image);
    RegisterSpellScript(spell_isiset_astral_rain_controller);
    RegisterSpellScript(spell_isiset_mana_shield_controller);
    RegisterSpellScript(spell_isiset_astral_familiar_controller);
    RegisterSpellScript(spell_isiset_veil_of_sky);
    RegisterSpellScript(spell_isiset_supernova_filter);
    RegisterSpellScript(spell_isiset_mirror_image_starry_sky_spawner);
    RegisterSpellScript(spell_isiset_mirror_image_spawner);
    RegisterSpellScript(spell_isiset_image_explosion);
    RegisterSpellScript(spell_isiset_call_of_sky);
}
