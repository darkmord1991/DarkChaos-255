/*
 * Antorus, the Burning Throne - what the bosses' spells share, the ways between the parts of the raid, trash
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/antorus.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   npc_antorus_beacon                 creature 125720, 128303, 128304
 *   npc_antorus_teleport_pod           creature 128289
 *   npc_antorus_magni                  creature 128169
 *   npc_antorus_flameweaver            creature 127233
 *   go_antorus_portal                  object 277335, 277475, 277474, 277381
 *   spell_antorus_bound_by_fel         spell 252621
 *   spell_antorus_annihilation         spell 252740
 *   spell_antorus_spare_12             spell 252743
 *
 * Bound in the heads of the bosses' files: spell_antorus_look, spell_antorus_spare_<percent>, spell_antorus_blow.
 *
 * DC deltas vs LegionCore:
 *   * The pods over the broken bridge carry nobody along a path; they set down at the other end.
 *   * Bound by Fel ends after 20 seconds at the latest, also for bots who do not run together.
 *   * Soulburn (253600) does not jump on.
 */

#include "GameObjectAI.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "antorus_dc.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum TrashSpells
{
    SPELL_FEL_FIREBALL_CAST     = 252614,
    SPELL_FEL_FIREBALL          = 252606,
    SPELL_BOUND_BY_FEL          = 252621,
    SPELL_BOUND_BY_FEL_DAMAGE   = 252623,
    SPELL_ANNIHILATION_MISSILE  = 252742        // hits with 252743
};

enum TrashEvents
{
    EVENT_FEL_FIREBALL          = 1,
    EVENT_BOUND_BY_FEL
};

enum BeaconActions
{
    GO_TO_IMONAR                = GOSSIP_ACTION_INFO_DEF + 1,
    GO_TO_START,
    GO_TO_THRONE
};

// The other side of the broken bridge.
Position const PodGoals[2] =
{
    { -3095.90f, 10481.50f, -113.00f, 1.18f },
    { -3184.40f, 10346.20f, -111.50f, 4.33f }
};
float const PodDivide           = -3140.0f;

struct PortalGoal
{
    uint32 Entry;
    Position Goal;
};

PortalGoal const Portals[] =
{
    { 277335, { -3703.94f, -1594.51f, 634.29f, 1.47f } },
    { 277475, { -3108.25f, 10155.50f, -87.39f, 3.42f } },
    { 277474, { -4311.26f, -11160.00f, 772.10f, 6.17f } },
    { 277381, { -3778.42f, -1518.35f, 632.58f, 6.17f } }
};
}

// 125720, 128303, 128304 - Lightforged Beacon: from one part of the raid to another, as soon as the way is won.
struct npc_antorus_beacon : public ScriptedAI
{
    npc_antorus_beacon(Creature* creature) : ScriptedAI(creature) { }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance || instance->IsEncounterInProgress())
        {
            CloseGossipMenuFor(player);
            return;
        }

        if (instance->GetData(DATA_WAY_TO_IMONAR) == DONE && !IsNear(ImonarPos))
            AddGossipItemFor(player, GOSSIP_ICON_TAXI, "Take me to the Soulhunter's bridge.", GOSSIP_SENDER_MAIN,
                GO_TO_IMONAR);
        if (!IsNear(EntrancePos))
            AddGossipItemFor(player, GOSSIP_ICON_TAXI, "Take me to the Light's Breach.", GOSSIP_SENDER_MAIN,
                GO_TO_START);
        if (instance->GetBossState(DATA_IMONAR) == DONE && instance->GetBossState(DATA_KINGAROTH) == DONE
            && !IsNear(ThronePos))
            AddGossipItemFor(player, GOSSIP_ICON_TAXI, "Take me to the Burning Throne.", GOSSIP_SENDER_MAIN,
                GO_TO_THRONE);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 optionId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(optionId);
        CloseGossipMenuFor(player);
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance || instance->IsEncounterInProgress())
            return;

        switch (action)
        {
            case GO_TO_IMONAR:
                BringTo(player, ImonarPos);
                break;
            case GO_TO_START:
                BringTo(player, EntrancePos);
                break;
            case GO_TO_THRONE:
                BringTo(player, ThronePos);
                break;
            default:
                break;
        }
    }

private:
    bool IsNear(Position const& place) const { return me->IsWithinDist2d(&place, 50.0f); }
};

// 128289 - Lightforged Teleport Pod
struct npc_antorus_teleport_pod : public ScriptedAI
{
    npc_antorus_teleport_pod(Creature* creature) : ScriptedAI(creature) { }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        BringTo(player, PodGoals[me->GetPositionX() < PodDivide ? 0 : 1]);
    }
};

// 128169 - Magni Bronzebeard: sends the raid to Argus.
struct npc_antorus_magni : public ScriptedAI
{
    npc_antorus_magni(Creature* creature) : ScriptedAI(creature)
    {
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    void sGossipHello(Player* player) override
    {
        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "We are ready to face the Unmaker.", GOSSIP_SENDER_MAIN,
            GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
    }

    void sGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*optionId*/) override
    {
        CloseGossipMenuFor(player);
        InstanceScript const* instance = me->GetInstanceScript();
        if (instance && !instance->IsEncounterInProgress())
            BringTo(player, ArgusPos);
    }
};

// 277335, 277475, 277474, 277381 - Portal
struct go_antorus_portal : public GameObjectAI
{
    go_antorus_portal(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool /*reportUse*/) override
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance || instance->IsEncounterInProgress() || player->IsInCombat())
            return true;

        for (PortalGoal const& portal : Portals)
            if (portal.Entry == me->GetEntry())
                BringTo(player, portal.Goal, 2.0f);
        return true;
    }
};

// 127233 - Flameweaver: chains two players to each other.
struct npc_antorus_flameweaver : public ScriptedAI
{
    npc_antorus_flameweaver(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override { events.Reset(); }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FEL_FIREBALL, 1500ms);
        events.ScheduleEvent(EVENT_BOUND_BY_FEL, 10s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SpellFor(me, SPELL_FEL_FIREBALL_CAST))
            for (Player* player : PickVictims(me, 40.0f, 3))
                me->CastSpell(player, SpellFor(me, SPELL_FEL_FIREBALL), true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_FEL_FIREBALL:
                DoCastVictim(SPELL_FEL_FIREBALL_CAST);
                events.Repeat(6s, 7s);
                break;
            case EVENT_BOUND_BY_FEL:
            {
                std::vector<Player*> const targets = PickVictims(me, 40.0f, 2);
                if (targets.size() == 2)
                    for (Player* player : targets)
                        me->AddAura(SpellFor(me, SPELL_BOUND_BY_FEL), player);
                events.Repeat(20s, 25s);
                break;
            }
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }
};

// 252621 - Bound by Fel: burns both until they have stood together for a moment.
class spell_antorus_bound_by_fel : public AuraScript
{
    PrepareAuraScript(spell_antorus_bound_by_fel);

    void Tick(AuraEffect const* effect)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !target->IsPlayer() || effect->GetTickNumber() > 40)
        {
            Remove();
            return;
        }

        StrikeSparing(caster, target, SPELL_BOUND_BY_FEL_DAMAGE, 2);
        for (Player* player : GetFighters(target->GetMap(), target->GetPosition(), 8.0f))
            if (player != target && player->HasAura(GetId()))
            {
                player->RemoveAurasDueToSpell(GetId());
                Remove();
                return;
            }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_antorus_bound_by_fel::Tick, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 252740 - Annihilation: three missiles around the caster.
class spell_antorus_annihilation : public SpellScript
{
    PrepareSpellScript(spell_antorus_annihilation);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        for (uint8 i = 0; i < 3; ++i)
        {
            Position place = PointFrom(caster->GetPosition(), frand(4.0f, 15.0f), RandomAngle());
            caster->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            caster->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                SPELL_ANNIHILATION_MISSILE, true);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_antorus_annihilation::HandleAfterCast);
    }
};

// Only the picture of a spell: the script of the boss sees to what it does. Without this the damage would come twice.
class spell_antorus_look : public SpellScript
{
    PrepareSpellScript(spell_antorus_look);

    void Prevent(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
    }

    void PreventTouch()
    {
        PreventHitDamage();
        PreventHitAura();
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_antorus_look::Prevent, EFFECT_ALL, SPELL_EFFECT_ANY);
        OnEffectLaunchTarget += SpellEffectFn(spell_antorus_look::Prevent, EFFECT_ALL, SPELL_EFFECT_ANY);
        OnEffectHit += SpellEffectFn(spell_antorus_look::Prevent, EFFECT_ALL, SPELL_EFFECT_ANY);
        OnEffectHitTarget += SpellEffectFn(spell_antorus_look::Prevent, EFFECT_ALL, SPELL_EFFECT_ANY);
        OnHit += SpellHitFn(spell_antorus_look::PreventTouch);
    }
};

// A hit that takes at most a part of a bot's health. Of the boss' own victim it takes what it takes.
class spell_antorus_spare : public SpellScript
{
    PrepareSpellScript(spell_antorus_spare);

public:
    spell_antorus_spare(int32 healthPct) : _healthPct(healthPct) { }

private:
    void HandleHit()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), _healthPct));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_antorus_spare::HandleHit);
    }

    int32 const _healthPct;
};

// A blow that hurts more with every one before it. Legion says so with an aura the client of 3.3.5 does not know (more
// damage taken from one mechanic); here it is a dummy aura with the percentage, and this adds it up.
class spell_antorus_blow : public SpellScript
{
    PrepareSpellScript(spell_antorus_blow);

    // Before the hit: the aura of this blow must not count for it.
    void CountMarks(SpellMissInfo /*missInfo*/)
    {
        _bonus = 0;
        Unit* target = GetHitUnit();
        Aura const* aura = target ? target->GetAura(GetSpellInfo()->Id) : nullptr;
        if (!aura)
            return;

        for (uint8 i = EFFECT_0; i < MAX_SPELL_EFFECTS; ++i)
            if (AuraEffect const* effect = aura->GetEffect(i))
                if (effect->GetAuraType() == SPELL_AURA_DUMMY)
                    _bonus = std::max(_bonus, GetSpellInfo()->Effects[i].CalcValue() * aura->GetStackAmount());
    }

    void HandleHit()
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 const damage = CalculatePct(GetHitDamage(), 100 + _bonus);
        SetHitDamage(SpareBot(target, damage, GetCaster()->GetVictim() == target ? 80 : 30));
    }

    void Register() override
    {
        BeforeHit += BeforeSpellHitFn(spell_antorus_blow::CountMarks);
        OnHit += SpellHitFn(spell_antorus_blow::HandleHit);
    }

    int32 _bonus = 0;
};

void AddSC_antorus_dc()
{
    RegisterAntorusCreatureAI(npc_antorus_beacon);
    RegisterAntorusCreatureAI(npc_antorus_teleport_pod);
    RegisterAntorusCreatureAI(npc_antorus_magni);
    RegisterAntorusCreatureAI(npc_antorus_flameweaver);
    RegisterAntorusGameObjectAI(go_antorus_portal);
    RegisterSpellScript(spell_antorus_bound_by_fel);
    RegisterSpellScript(spell_antorus_annihilation);
    RegisterSpellScript(spell_antorus_look);
    RegisterSpellScriptWithArgs(spell_antorus_spare, "spell_antorus_spare_8", 8);
    RegisterSpellScriptWithArgs(spell_antorus_spare, "spell_antorus_spare_12", 12);
    RegisterSpellScriptWithArgs(spell_antorus_spare, "spell_antorus_spare_20", 20);
    RegisterSpellScriptWithArgs(spell_antorus_spare, "spell_antorus_spare_30", 30);
    RegisterSpellScript(spell_antorus_blow);
}
