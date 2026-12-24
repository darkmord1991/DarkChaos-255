// Legion Assaults and the world quest window: the messages the staged server module (dc_addon_world_quests.cpp) really sends for our rows. See a_window.py.
// q_unit_core.h (world quests) stands in for the core. Prints: scene, seconds now, opcode, the text of the message.
#include "q_unit_core.h"
#include "BrokenIsles/WorldQuests/world_quests_broken_isles_dc.cpp"
#include "AddonExtension/dc_addon_world_quests.cpp"

namespace WQ = DarkChaos::WorldQuests;
namespace Op = DCAddon::Opcode::WorldQuests;
void DCAddon::SendHeldQuestPopups(Player*) { }

static void AddQuest(uint32 id, uint32 flags, uint32 special, uint32 level, int32 sort, int32 money, int32 group, char const* title)
{
    auto q = std::make_unique<Quest>();
    q->id = id; q->flags = flags; q->special = special; q->minLevel = level; q->sort = sort; q->money = money; q->group = group; q->title = title;
    Objects.raw[id] = q.get();
    Objects.quests[id] = std::move(q);
}
static void AddGoal(uint32 id, int k, int32 target, uint32 n, char const* line) { Quest* q = Objects.raw[id]; q->RequiredNpcOrGo[k] = target; q->RequiredNpcOrGoCount[k] = n; q->ObjectiveText[k] = line; }
static void AddChoice(uint32 id, int k, uint32 item, uint32 n) { Objects.raw[id]->RewardChoiceItemId[k] = item; Objects.raw[id]->RewardChoiceItemCount[k] = n; }
static void AddReputation(uint32 id, int k, uint32 faction, int32 v) { Objects.raw[id]->RewardFactionId[k] = faction; Objects.raw[id]->RewardFactionValueId[k] = v; }
static void AddCondition(uint32 id, uint32 group, uint32 event, bool no) { Conditions.of[id].push_back({ CONDITION_ACTIVE_EVENT, event, no, group }); }
static void AddField(std::vector<Field> row) { WorldDatabase.fields.push_back(std::move(row)); }
static void AddCreature(uint32 id, char const* name) { Objects.creatures[id] = { name }; }
static void AddEvent(uint16 id, int64 start, int64 end, uint32 occurence, uint32 length) { EventMgr.events[id] = { start, end, occurence, length }; }
static void AddPrevious(uint32 id, uint32 before) { Objects.raw[id]->after = before; }

struct Zone { uint32 assault = 0, battle = 0; std::vector<uint32> footholds; };
static Zone Zones[4];
struct AssaultScript : PlayerScript                                // what legion_assaults_broken_isles_dc.cpp does (a_unit.py tests that one)
{
    AssaultScript() : PlayerScript("assault", { PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST }) { }
    static void Give(Player* p, uint32 id) { if (Quest const* q = Objects.GetQuestTemplate(id); p->CanTakeQuest(q, false)) p->AddQuestAndCheckCompletion(q, nullptr); }
    void OnPlayerCompleteQuest(Player* p, Quest const* q) override
    {
        for (int z = 0; z < 4; ++z)
            if (q->id == Zones[z].assault)
                Give(p, Zones[z].battle);
            else if (std::ranges::find(Zones[z].footholds, q->id) != Zones[z].footholds.end())
                Give(p, Zones[z].assault), p->KilledMonsterCredit(8650011 + z);
    }
};

static std::string Scene;
static void Say(Player* p)
{
    for (auto const& m : DCAddon::Outbox)
        if (m.to == p)
            std::cout << Scene << "\t" << Now.count() << "\t" << int(m.opcode) << "\t" << m.body.Encode() << "\n";
    DCAddon::Outbox.clear();
}
static void Tick(int seconds = 1)
{
    for (int i = 0; i < seconds; ++i)
    {
        Now += 1s;
        for (uint16 e = WQ::FIRST_EVENT; e <= WQ::LAST_ASSAULT_EVENT; ++e)
            if (bool const on = EventMgr.events[e].isValid() && EventMgr.CheckOneGameEvent(e); on != EventMgr.active.contains(e))
            {
                if (on) EventMgr.active.insert(e); else EventMgr.active.erase(e);
                Hook<GameEventScript>(on ? GAMEEVENTHOOK_ON_START : GAMEEVENTHOOK_ON_STOP, [&](GameEventScript* s) { if (on) s->OnStart(e); else s->OnStop(e); });
            }
        Hook<WorldScript>(WORLDHOOK_ON_UPDATE, [](WorldScript* s) { s->OnUpdate(1000); });
    }
}
static void Client(Player* p, uint8 opcode, std::string const& json) { DCAddon::MessageRouter::Instance().handlers.at(opcode)(p, { json }); }
// every page of the list, as the window asks for them; then once more with the version it holds
static void List(Player* p, std::string const& scene)
{
    DCAddon::Outbox.clear();
    Scene = scene;
    std::string version = "0";
    for (uint32 off = 0;;)
    {
        Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":" + (off ? version : "0") + ",\"off\":" + std::to_string(off) + "}");
        DCAddon::JsonValue const body = DCAddon::Outbox.back().body;
        Say(p);
        version = std::to_string(body["v"].AsUInt32());
        off += body["q"].Size();
        if (body["done"].AsUInt32() == 1)
            break;
    }
    Scene = scene + " again";
    Client(p, Op::CMSG_REQUEST_LIST, "{\"v\":" + version + ",\"off\":0}");
    Say(p);
}
static void Do(Player* p, uint32 id, std::string const& scene)
{
    Quest const* q = Objects.GetQuestTemplate(id);
    if (!WQ::IsInLog(p, id))
        p->AddQuestAndCheckCompletion(q, nullptr);
    for (int k = 0; k < 4; ++k)
        for (uint32 n = 0; n < q->RequiredNpcOrGoCount[k]; ++n)
            p->Count(id, q->RequiredNpcOrGo[k]);
    DCAddon::Outbox.clear();
    Scene = scene;
    for (int i = 0; i < 2; ++i)
        Tick(), Say(p);
    if (WQ::IsInLog(p, id))
        Client(p, Op::CMSG_COMPLETE, "{\"q\":" + std::to_string(id) + ",\"c\":1}");
    Say(p);
}

int main()
{
    EventMgr.events.resize(WQ::LAST_ASSAULT_EVENT + 1);
    constexpr int64 START = 1796101200;                            // 2026-12-01 06:00 CET, the world quests' first event
    for (int d = 0; d < 15; ++d)
        EventMgr.events[WQ::FIRST_EVENT + d] = { START + d * 86400ll, START + 4000 * 86400ll, 15 * 1440, 2880 };
    AddSC_world_quests_broken_isles_dc();
    AddSC_dc_addon_world_quests();
    auto const startup = [] { Hook<WorldScript>(WORLDHOOK_ON_STARTUP, [](WorldScript* s) { s->OnStartup(); }); };
    auto const join = [](uint64 guid) { Player* p = new Player(); p->guid.raw = guid; p->x = p->y = -9000; ObjectAccessor::All[p->guid] = p; Hook<PlayerScript>(PLAYERHOOK_ON_LOGIN, [&](PlayerScript* s) { s->OnPlayerLogin(p); }); return p; };
    {
#include "rows_worldquests.inc"
    }
    startup();
    Now = Seconds(START + 20 * 86400ll);
    Tick();
    List(join(1), "no assaults");                                  // a server without our files
    {
#include "rows_assaults.inc"
    }
    new AssaultScript();
    startup();
    int64 const round = int64(EventMgr.events[247].Occurence) * 60;
    for (int z = 0; z < 4; ++z)
    {
        std::string const name = std::to_string(z) + " ";
        int64 const start = EventMgr.events[247].Start + 8 * round + z * round / 4;
        Now = Seconds(start + 100);
        Tick();
        Player* p = join(10 + z);
        List(p, name + "open");
        Do(p, Zones[z].footholds[0], name + "first foothold");
        Do(p, Zones[z].footholds[1], name + "second foothold");
        List(p, name + "running");
        for (uint32 id : Zones[z].footholds)
            if (WQ::Find(id)->kind == WQ::KIND_ASSAULT_ELITE && !p->IsQuestRewarded(id))
                Do(p, id, name + "elite");
        List(p, name + "finished");
        Do(p, Zones[z].assault, name + "assault quest");
        List(p, name + "done");
        Do(p, Zones[z].battle, name + "battle");
        Now = Seconds(start + 6 * 3600 - 5);
        Tick();
        List(p, name + "ending");
        DCAddon::Outbox.clear();
        Scene = name + "the end";
        for (int i = 0; i < 12; ++i)
            Tick(), Say(p);
        List(p, name + "between");
    }
}
