/*
 * The Secret Ingredient (map 1157): Sungshin Ironpaw, her guests and the noodle carts.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/SecretIngridient/secret_ingridient.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_sis_sungshin_ironpaw       creature 73316: the way out, and the end of the lesson for those who know it
 *   npc_sis_customer               creatures 72913 to 72926 and 72948 to 72951: the guests
 *   npc_sis_kitchen_helper         creature 873200, Lin Chao-Wei
 *   go_sis_noodle_cart             gameobjects 873200 to 873202: a click cooks the cart's soup
 *
 * The guests and the helper only do what the instance script tells them, see instance_the_secret_ingredient_dc.cpp.
 */

#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "WorldSession.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "the_secret_ingredient_dc.h"

namespace SecretIngredient
{
// 73316 - Sungshin Ironpaw
class npc_sis_sungshin_ironpaw : public CreatureScript
{
public:
    npc_sis_sungshin_ironpaw() : CreatureScript("npc_sis_sungshin_ironpaw") { }

    struct npc_sis_sungshin_ironpawAI : public ScriptedAI
    {
        npc_sis_sungshin_ironpawAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void EnterEvadeMode(EvadeReason /*why*/) override { }
        void UpdateAI(uint32 /*diff*/) override { }
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_OPEN))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I know how to run a noodle stand. Let them all come!",
                GOSSIP_SENDER_MAIN, ActionOpen);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back.", GOSSIP_SENDER_MAIN, ActionLeave);
        DCPandaria::SendGossipMenuWithQuests(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action == ActionLeave)
            DCPandaria::LeaveScenario(player);
        else if (action == ActionOpen)
            if (InstanceScript* instance = creature->GetInstanceScript())
                instance->SetData(DATA_OPEN, 0);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetSISAI<npc_sis_sungshin_ironpawAI>(creature);
    }

private:
    static uint32 const ActionOpen = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};

// Goes where the instance script sends it and fights nobody
struct NoodleStandAI : public ScriptedAI
{
    NoodleStandAI(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->setActive(true);
        me->SetWalk(false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_sis_customer : public NoodleStandAI
{
    npc_sis_customer(Creature* creature) : NoodleStandAI(creature) { }
};

struct npc_sis_kitchen_helper : public NoodleStandAI
{
    npc_sis_kitchen_helper(Creature* creature) : NoodleStandAI(creature) { }
};

// 873200 to 873202 - the noodle carts
class go_sis_noodle_cart : public GameObjectScript
{
public:
    go_sis_noodle_cart() : GameObjectScript("go_sis_noodle_cart") { }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        InstanceScript* instance = go->GetInstanceScript();
        if (!instance || !instance->GetData(DATA_CARTS) || player->IsNonMeleeSpellCast(false))
            return true;

        // Each cart has its own soup, in the same order as the spells
        uint32 const soup = go->GetEntry() - GO_CART_NOODLE;
        if (player->HasAura(SPELL_CARRY_NOODLE + soup))
        {
            ChatHandler(player->GetSession()).SendNotification("You already carry this soup.");
            return true;
        }

        player->CastSpell(player, SPELL_MAKE_NOODLE + soup, false);
        return true;
    }
};
}

void AddSC_the_secret_ingredient()
{
    using namespace SecretIngredient;

    new npc_sis_sungshin_ironpaw();
    RegisterSISCreatureAI(npc_sis_customer);
    RegisterSISCreatureAI(npc_sis_kitchen_helper);
    new go_sis_noodle_cart();
}
