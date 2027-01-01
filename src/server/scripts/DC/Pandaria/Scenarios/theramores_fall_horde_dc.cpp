/*
 * Theramore's Fall, the Horde's side (map 999): Captain Drok's people, the spy and the defenders of the city.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/FallOfTheramoreHorde/fall_of_theramore_horde.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_tfh_soldier                every soldier without a name of note, and the gryphons
 *   npc_tfh_friend                 whoever does not fight: Drok's people, Thalen, the council, the barrels, the tanks
 *   npc_tfh_captain                creatures 59088 (Tellern), 58948 (Lanara) and 59089 (Dashing)
 *   npc_tfh_hedric_evencane        creature 58840
 *
 * Baldruc and Big Bessa have the scripts of Gash'nul and the Gatecrusher (theramores_fall_dc.cpp).
 *
 * DC deltas vs LoA:
 *   * One table instead of a script for every kind of soldier.
 *   * Hedric Evencane has the abilities of the other captains; he strikes harder and faster below half of his health,
 *     when he takes his dagger.
 */

#include "../pandaria_script_helpers.h"
#include "CreatureScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "pandaria_scenario.h"
#include "theramores_fall_horde_dc.h"
#include <vector>

namespace TheramoresFall
{
namespace
{
std::vector<Fighter> const Defenders =
{
    { NPC_THERAMORE_FOOTMAN, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   5s,     8s,     12s   }
        } },
    { NPC_FLEET_MARINE, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   5s,     8s,     12s   }
        } },
    { NPC_FLEET_SAILOR, 0.0f,
        {
            { SPELL_SNAP_KICK,          Aim::Victim,   6s,     12s,    16s   }
        } },
    { NPC_FLEET_SQUALLSHAPER, 25.0f,
        {
            { SPELL_FROST_SHOCK,        Aim::Somebody, 4s,     9s,     12s   },
            { SPELL_FROSTBOLT,          Aim::Victim,   1s,     3500ms, 4500ms }
        } },
    { NPC_THERAMORE_MARKSMAN, 25.0f,
        {
            { SPELL_MULTI_SHOT,         Aim::Victim,   1s,     4s,     5s    }
        } },
    { NPC_THERAMORE_FAITHFUL, 25.0f,
        {
            { SPELL_POWER_WORD_SHIELD,  Aim::Friend,   2s,     15s,    18s   },
            { SPELL_HEAL,               Aim::Wounded,  6s,     8s,     12s   },
            { SPELL_HOLY_SMITE,         Aim::Victim,   1s,     3500ms, 4500ms }
        } },
    { NPC_THERAMORE_ARCANIST, 25.0f,
        {
            { SPELL_ARCANE_EXPLOSION,   Aim::Around,   5s,     7s,     9s    },
            { SPELL_SLOW,               Aim::Somebody, 3s,     14s,    18s   },
            { SPELL_ARCANE_BLAST,       Aim::Victim,   1s,     3500ms, 4500ms }
        } },
    { NPC_THERAMORE_OFFICER, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    }
        } },
    { NPC_KNIGHT_OF_THERAMORE, 0.0f,
        {
            { SPELL_CHARGE,             Aim::Somebody, 1s,     14s,    18s   },
            { SPELL_CLEAVE,             Aim::Victim,   4s,     8s,     10s   },
            { SPELL_HEAL,               Aim::Wounded,  8s,     14s,    18s   }
        } },

    // The captains
    { NPC_CAPTAIN_TELLERN, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    },
            { SPELL_DANCING_BLADES,     Aim::Itself,   7s,     18s,    22s   }
        } },
    { NPC_SQUALLSHAPER_LANARA, 25.0f,
        {
            { SPELL_FROST_NOVA,         Aim::Around,   6s,     14s,    18s   },
            { SPELL_BLIZZARD,           Aim::Somebody, 7s,     16s,    20s   },
            { SPELL_ICE_LANCE,          Aim::Somebody, 5s,     8s,     10s   },
            { SPELL_FROSTBOLT,          Aim::Victim,   1s,     3500ms, 4s    }
        } },
    { NPC_CAPTAIN_DASHING, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     7s,     9s    },
            { SPELL_DASHING_SMILE,      Aim::Itself,   6s,     14s,    18s   }
        } },
    { NPC_HEDRIC_EVENCANE, 0.0f,
        {
            { SPELL_CLEAVE,             Aim::Victim,   4s,     6s,     8s    },
            { SPELL_CHARGE,             Aim::Somebody, 7s,     14s,    17s   },
            { SPELL_DANCING_BLADES,     Aim::Itself,   11s,    19s,    23s   }
        } }
};

uint32 GetCaptain(uint32 entry)
{
    switch (entry)
    {
        case NPC_CAPTAIN_TELLERN:
            return DATA_FIRST_CAPTAIN;
        case NPC_SQUALLSHAPER_LANARA:
            return DATA_SECOND_CAPTAIN;
        default:
            return DATA_THIRD_CAPTAIN;
    }
}
}

struct npc_tfh_soldier : public FighterAI
{
    npc_tfh_soldier(Creature* creature) : FighterAI(creature, FindFighter(Defenders, creature)) { }
};

// Captain Drok and Thalen Songweaver also know the way back.
class npc_tfh_friend : public CreatureScript
{
public:
    npc_tfh_friend() : CreatureScript("npc_tfh_friend") { }

    struct npc_tfh_friendAI : public ScriptedAI
    {
        npc_tfh_friendAI(Creature* creature) : ScriptedAI(creature)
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
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetTFHAI<npc_tfh_friendAI>(creature);
    }

private:
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 1;
};

struct npc_tfh_captain : public EncounterAI
{
    npc_tfh_captain(Creature* creature)
        : EncounterAI(creature, GetCaptain(creature->GetEntry()), FindFighter(Defenders, creature)) { }
};

struct npc_tfh_hedric_evencane : public EncounterAI
{
    npc_tfh_hedric_evencane(Creature* creature)
        : EncounterAI(creature, DATA_LAST_FOE, FindFighter(Defenders, creature)) { }

    void Reset() override
    {
        EncounterAI::Reset();
        _hasDagger = false;
        SetEquipmentSlots(true);
    }

    void JustEngagedWith(Unit* who) override
    {
        EncounterAI::JustEngagedWith(who);
        SetEquipmentSlots(false, ItemSword, ItemShield);
        DCPandaria::SayIfText(me, EMOTE_SWORD_AND_SHIELD);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_hasDagger || !me->HealthBelowPctDamaged(50, damage))
            return;

        _hasDagger = true;
        _events.ScheduleEvent(EVENT_DAGGER, 1ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DAGGER:
                SetEquipmentSlots(false, ItemSword, ItemDagger);
                DCPandaria::SayIfText(me, EMOTE_DAGGER);
                [[fallthrough]];
            case EVENT_ENRAGE:
                DoCastSelf(SPELL_ENRAGE, true);
                _events.ScheduleEvent(EVENT_ENRAGE, 2min);
                break;
            default:
                break;
        }
    }

private:
    enum Texts
    {
        EMOTE_SWORD_AND_SHIELD      = 0,
        EMOTE_DAGGER                = 1
    };

    enum Events
    {
        EVENT_DAGGER                = FIRST_OWN_EVENT,
        EVENT_ENRAGE
    };

    // Stock items, for the look
    static int32 const ItemSword    = 1899;
    static int32 const ItemShield   = 1984;
    static int32 const ItemDagger   = 2092;

    bool _hasDagger = false;
};
}

void AddSC_theramores_fall_horde_dc()
{
    using namespace TheramoresFall;
    RegisterTFHCreatureAI(npc_tfh_soldier);
    new npc_tfh_friend();
    RegisterTFHCreatureAI(npc_tfh_captain);
    RegisterTFHCreatureAI(npc_tfh_hedric_evencane);
}
