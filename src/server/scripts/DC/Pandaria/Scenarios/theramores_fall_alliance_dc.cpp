/*
 * Theramore's Fall, the Alliance's side (map 1000): the ship's crew, Jaina and the Horde's leaders.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/FallOfTheramoreAlliance/fall_of_theramore_alliance.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tfa_soldier                every soldier without a name of note, and the wyverns
 *   npc_tfa_friend                 creatures 872100 (Captain Torgoley) and 64727 (Lady Jaina Proudmoore)
 *   npc_tfa_marine                 creatures 65548 (Marine Anderson) and 65549 (Marine Halters)
 *   npc_tfa_captain                creatures 65152 (Korthok), 65444 (Mousson) and 65609 (Dazrip)
 *   npc_tfa_warlord_roknah         creature 65442
 *
 * DC deltas vs LoA:
 *   * One table instead of a script for every kind of soldier.
 *   * The marines at the ship fight, but they cannot die. LoA has no script for them.
 *   * Warlord Rok'nah strikes harder and faster below 30 % health. LoA has no script for his fight.
 */

#include "../pandaria_script_helpers.h"
#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "pandaria_scenario.h"
#include "theramores_fall_alliance_dc.h"
#include <vector>

namespace TheramoresFall
{
namespace
{
std::vector<Fighter> const Fighters =
{
    // The Horde in the ruins
    { NPC_ROKNAH_GRUNT, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   5s,     8s,     12s   }
        } },
    { NPC_ROKNAH_SKIRMISHER, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     10s,    14s   }
        } },
    { NPC_SERGEANT_GRUD, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    }
        } },
    { NPC_OVERSEER_LURGUK, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    }
        } },
    { NPC_AIRSHIP_MARINE, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   5s,     8s,     12s   }
        } },
    { NPC_AIRSHIP_CREWMAN, 0.0f,
        {
            { SPELL_SNAP_KICK,          Aim::Victim,   6s,     12s,    16s   }
        } },
    { NPC_ROKNAH_RAIDER, 0.0f,
        {
            { SPELL_CHARGE,             Aim::Somebody, 1s,     12s,    16s   },
            { SPELL_CLEAVE,             Aim::Victim,   4s,     8s,     10s   }
        } },
    { NPC_ROKNAH_HEADHUNTER, 25.0f,
        {
            { SPELL_MULTI_SHOT,         Aim::Victim,   1s,     3s,     4s    }
        } },
    { NPC_ROKNAH_LOA_SINGER, 25.0f,
        {
            { SPELL_POWER_WORD_SHIELD,  Aim::Friend,   2s,     15s,    18s   },
            { SPELL_HEAL,               Aim::Wounded,  6s,     8s,     12s   },
            { SPELL_HOLY_SMITE,         Aim::Victim,   1s,     3500ms, 4500ms }
        } },
    { NPC_ROKNAH_HAG, 25.0f,
        {
            { SPELL_FROSTBOLT,          Aim::Victim,   1s,     4s,     5s    }
        } },
    { NPC_ROKNAH_WAVE_CALLER, 0.0f,
        {
            { SPELL_FROST_SHOCK,        Aim::Victim,   3s,     8s,     10s   },
            { SPELL_HEALING_WAVE,       Aim::Wounded,  6s,     10s,    13s   }
        } },
    { NPC_WAVE_CALLER_ZULGA, 0.0f,
        {
            { SPELL_FROST_SHOCK,        Aim::Victim,   3s,     7s,     9s    },
            { SPELL_HEALING_WAVE,       Aim::Wounded,  6s,     9s,     12s   }
        } },
    { NPC_ROKNAH_FELCASTER, 25.0f,
        {
            { SPELL_FEL_IMMOLATE,       Aim::Somebody, 1s,     14s,    18s   },
            { SPELL_CHAOS_BOLT,         Aim::Victim,   7s,     14s,    18s   },
            { SPELL_FEL_INCINERATE,     Aim::Victim,   3s,     4s,     5s    }
        } },
    { NPC_VICIOUS_WYVERN, 0.0f,
        {
            { SPELL_PRIDEWING_POISON,   Aim::Victim,   3s,     12s,    15s   }
        } },

    // Its captains
    { NPC_CAPTAIN_KORTHOK, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    },
            { SPELL_DANCING_BLADES,     Aim::Itself,   7s,     18s,    22s   }
        } },
    { NPC_CAPTAIN_MOUSSON, 25.0f,
        {
            { SPELL_FROST_NOVA,         Aim::Around,   6s,     14s,    18s   },
            { SPELL_BLIZZARD,           Aim::Somebody, 7s,     16s,    20s   },
            { SPELL_ICE_LANCE,          Aim::Somebody, 5s,     8s,     10s   },
            { SPELL_FROSTBOLT,          Aim::Victim,   1s,     3500ms, 4s    }
        } },
    { NPC_SKY_CAPTAIN_DAZRIP, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    },
            { SPELL_DASHING_SMILE,      Aim::Itself,   6s,     14s,    18s   }
        } },
    { NPC_WARLORD_ROKNAH, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     6s,     8s    },
            { SPELL_CHARGE,             Aim::Somebody, 7s,     14s,    17s   },
            { SPELL_DANCING_BLADES,     Aim::Itself,   11s,    19s,    23s   }
        } }
};

uint32 GetCaptain(Creature const* creature)
{
    switch (creature->GetEntry())
    {
        case NPC_CAPTAIN_MOUSSON:
            return DATA_FIRST_CAPTAIN;
        case NPC_CAPTAIN_KORTHOK:
            return DATA_SECOND_CAPTAIN;
        default:
            return DATA_THIRD_CAPTAIN;
    }
}
}

struct npc_tfa_soldier : public FighterAI
{
    enum Texts
    {
        SAY_ALARM                   = 0         // Overseer Lurguk
    };

    npc_tfa_soldier(Creature* creature) : FighterAI(creature, FindFighter(Fighters, creature)) { }

    void JustEngagedWith(Unit* who) override
    {
        FighterAI::JustEngagedWith(who);
        if (me->GetEntry() == NPC_OVERSEER_LURGUK)
            DCPandaria::SayIfText(me, SAY_ALARM);
    }
};

// 872100, 64727 - Captain Torgoley and Lady Jaina Proudmoore: the way back, and the end of a countdown
class npc_tfa_friend : public CreatureScript
{
public:
    npc_tfa_friend() : CreatureScript("npc_tfa_friend") { }

    struct npc_tfa_friendAI : public ScriptedAI
    {
        npc_tfa_friendAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void AttackStart(Unit* /*who*/) override { }
        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We are ready. Let them come.", GOSSIP_SENDER_MAIN, ActionReady);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);
        else if (action == ActionReady)
            if (InstanceScript* instance = creature->GetInstanceScript())
                instance->SetData(DATA_READY, 0);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetTFAAI<npc_tfa_friendAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

struct npc_tfa_marine : public ScriptedAI
{
    npc_tfa_marine(Creature* creature) : ScriptedAI(creature) { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }
};

struct npc_tfa_captain : public EncounterAI
{
    enum Texts
    {
        SAY_AGGRO                   = 0,        // Korthok, Mousson
        SAY_DEATH                   = 1         // Dazrip
    };

    npc_tfa_captain(Creature* creature)
        : EncounterAI(creature, GetCaptain(creature), FindFighter(Fighters, creature)) { }

    void JustEngagedWith(Unit* who) override
    {
        EncounterAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_DEATH);
        EncounterAI::JustDied(killer);
    }
};

struct npc_tfa_warlord_roknah : public EncounterAI
{
    npc_tfa_warlord_roknah(Creature* creature)
        : EncounterAI(creature, DATA_LAST_FOE, FindFighter(Fighters, creature)) { }

    void Reset() override
    {
        EncounterAI::Reset();
        _isEnraged = false;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_isEnraged || !me->HealthBelowPctDamaged(30, damage))
            return;

        _isEnraged = true;
        _events.ScheduleEvent(EVENT_ENRAGE, 1ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_ENRAGE)
            return;

        DoCastSelf(SPELL_ENRAGE, true);
        _events.ScheduleEvent(EVENT_ENRAGE, 2min);
    }

private:
    enum Events
    {
        EVENT_ENRAGE                = FIRST_OWN_EVENT
    };

    bool _isEnraged = false;
};
}

void AddSC_theramores_fall_alliance_dc()
{
    using namespace TheramoresFall;
    RegisterTFACreatureAI(npc_tfa_soldier);
    new npc_tfa_friend();
    RegisterTFACreatureAI(npc_tfa_marine);
    RegisterTFACreatureAI(npc_tfa_captain);
    RegisterTFACreatureAI(npc_tfa_warlord_roknah);
}
