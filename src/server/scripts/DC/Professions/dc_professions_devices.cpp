/*
 * DarkChaos: the summoned devices of the 750-975 Engineering recipes (professions phase 8.4m).
 *
 * The devices are data (tools/professions/gen_phase8_devices.py: creature and object templates, displays, the
 * Blingtron dailies); these two creature scripts do the parts the data can not:
 *
 * - Failure Detection Pylon (100997, item 132515, a wild summon): while no living party or raid member of its
 *   summoner within 100 yards is in combat, it offers a resurrection (362542: 35% health and mana, at the pylon) to
 *   each dead member in that range whose spirit is not released. A declined offer is made again after a minute.
 *   Nothing in battlegrounds and arenas.
 * - Deployable Bullet Dispenser (101550, item 132509, an ally summon with its owner's faction): from half a second
 *   after it lands, every 1.5 sec (ten shots in its 15 sec) it shoots (362543) the owner's victim, else the owner's
 *   selected unit while the owner is in combat, else a unit attacking the owner or the turret, within 30 yards and
 *   in line of sight. Like a guardian (Unit::SetMinion) it is player controlled, so it may shoot what its owner may
 *   attack, neutral mobs included, and nothing else.
 * The generator writes the two spells; their ids and ranges are checked there against spec/phase8_devices.json.
 */

#include "CreatureScript.h"
#include "Group.h"
#include "Map.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include "dc_professions.h"

#include <unordered_map>
#include <vector>

namespace
{
    enum DCProfessionDeviceSpells : uint32
    {
        SPELL_DC_FAILURE_DETECTION = 362542,
        SPELL_DC_BULLET_VOLLEY     = 362543
    };

    constexpr float PYLON_RANGE = 100.0f;
    constexpr Milliseconds PYLON_INTERVAL = 3s;
    constexpr Milliseconds PYLON_REOFFER = 60s;

    constexpr float TURRET_RANGE = 30.0f;
    constexpr Milliseconds TURRET_FIRST_SHOT = 500ms;
    constexpr Milliseconds TURRET_INTERVAL = 1500ms;

    // The player who used the device, while online in any map; nullptr otherwise.
    Player* DeviceUser(Creature* me)
    {
        TempSummon* summon = me->ToTempSummon();
        Unit* summoner = summon ? summon->GetSummonerUnit() : nullptr;
        return summoner ? summoner->ToPlayer() : nullptr;
    }
}

// 100997 - Failure Detection Pylon
struct npc_dc_prof_failure_detection_pylon : public ScriptedAI
{
    npc_dc_prof_failure_detection_pylon(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.CancelAll();
        if (me->GetMap()->IsBattlegroundOrArena())
            return;

        scheduler.Schedule(PYLON_INTERVAL, [this](TaskContext context)
        {
            _clock += PYLON_INTERVAL;
            OfferResurrections();
            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // The summoner's party or raid members in the pylon's map, or the summoner alone.
    std::vector<Player*> Members(Player* summoner) const
    {
        std::vector<Player*> members;
        if (Group* group = summoner->GetGroup())
        {
            for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
                if (Player* member = itr->GetSource())
                    if (member->IsInMap(me))
                        members.push_back(member);
        }
        else if (summoner->IsInMap(me))
            members.push_back(summoner);

        return members;
    }

    void OfferResurrections()
    {
        Player* summoner = DeviceUser(me);
        if (!summoner)
            return;

        std::vector<Player*> const members = Members(summoner);
        for (Player* member : members)
            if (member->IsAlive() && member->IsInCombat() && me->IsWithinDistInMap(member, PYLON_RANGE))
                return;                                     // combat has not ended

        for (Player* member : members)
        {
            if (member->IsAlive() || member->HasPlayerFlag(PLAYER_FLAGS_GHOST) || member->isResurrectRequested())
                continue;

            if (!me->IsWithinDistInMap(member, PYLON_RANGE))
                continue;

            auto const offered = _offered.find(member->GetGUID());
            if (offered != _offered.end() && _clock < offered->second + PYLON_REOFFER)
                continue;

            if (me->CastSpell(member, SPELL_DC_FAILURE_DETECTION, true) == SPELL_CAST_OK)
                _offered[member->GetGUID()] = _clock;
        }
    }

    std::unordered_map<ObjectGuid, Milliseconds> _offered;   // member -> _clock of the last offer
    Milliseconds _clock = 0ms;
};

// 101550 - Deployable Bullet Dispenser
struct npc_dc_prof_bullet_dispenser : public ScriptedAI
{
    npc_dc_prof_bullet_dispenser(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
            return;

        // As Unit::SetMinion does for a player's guardian: attack checks then go by the owner's rules.
        me->SetUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED);
        me->SetLevel(player->GetLevel());
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        scheduler.CancelAll();
        scheduler.Schedule(TURRET_FIRST_SHOT, [this](TaskContext context)
        {
            Shoot();
            context.Repeat(TURRET_INTERVAL);
        });
    }

    // The turret only shoots; it never melees, chases or picks its own fights.
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool CanShoot(Player* owner, Unit* target) const
    {
        return target && target->IsAlive() && owner->IsValidAttackTarget(target) && me->IsValidAttackTarget(target)
            && me->IsWithinDistInMap(target, TURRET_RANGE) && me->IsWithinLOSInMap(target);
    }

    Unit* PickTarget(Player* owner) const
    {
        if (CanShoot(owner, owner->GetVictim()))
            return owner->GetVictim();

        Unit* selected = owner->IsInCombat() ? owner->GetSelectedUnit() : nullptr;
        if (CanShoot(owner, selected))
            return selected;

        for (Unit* attacker : owner->getAttackers())
            if (CanShoot(owner, attacker))
                return attacker;

        for (Unit* attacker : me->getAttackers())
            if (CanShoot(owner, attacker))
                return attacker;

        return nullptr;
    }

    void Shoot()
    {
        Player* owner = DeviceUser(me);
        if (!owner || !owner->IsAlive() || !owner->IsInMap(me))
            return;

        Unit* target = PickTarget(owner);
        if (!target)
            return;

        me->SetFacingToObject(target);
        me->CastSpell(target, SPELL_DC_BULLET_VOLLEY, true);
    }
};

void AddSC_dc_professions_devices()
{
    RegisterCreatureAI(npc_dc_prof_failure_detection_pylon);
    RegisterCreatureAI(npc_dc_prof_bullet_dispenser);
}
