// Legion Assaults, unit test: the round over a year, the marks "done", who gets which quest, the battle, the switch. See a_unit.py.
#include "a_unit_core.h"
#include "events.inc"
#include "BrokenIsles/LegionAssaults/legion_assaults_broken_isles_dc.cpp"
#include "BrokenIsles/LegionAssaults/legion_assault_battle_dc.cpp"

namespace LA = DarkChaos::LegionAssaults;
using LA::Stage;
constexpr uint32 PHASE = 1 | 1 << 18, ZONE_AREA[] = { 7334, 7558, 7503, 7541 };
int Faults = 0, Checks = 0;
std::array<Position, 4> Middle;
#define CHECK(what, text) do { ++Checks; if (!(what)) { ++Faults; std::cout << "  FAULT line " << __LINE__ << ": " << text << "\n"; } } while (0)

void AddQuest(uint32 id, uint8 minLevel, int32 prev, char const* title) { auto& q = Objects.own[id]; q = std::make_unique<Quest>(); q->id = id, q->minLevel = minLevel, q->prev = prev, q->title = title; Objects.quests[id] = q.get(); }
void AddGoal(uint32 id, int k, int32 what, uint32 count) { Objects.own[id]->RequiredNpcOrGo[k] = what, Objects.own[id]->RequiredNpcOrGoCount[k] = count; }
void AddCondition(uint32 id, uint32 event, bool negative) { Conditions.of[id].push_back({ CONDITION_ACTIVE_EVENT, event, negative }); }
void AddEvent(uint16 id, time_t start, time_t end, uint32 occurence, uint32 length) { if (EventMgr._gameEvent.size() < 252) EventMgr._gameEvent.resize(252); GameEventData& e = EventMgr._gameEvent[id]; e.Start = start, e.End = end, e.Occurence = occurence, e.Length = length; }
void AddSummon(uint32 who, uint8 group, uint32 entry, float x, float y, float z, int type, uint32 time) { Objects.groups[{ who, group }].push_back({ entry, { x, y, z }, TempSummonType(type), time }); }
void AddText(uint32 entry, uint8 group, char const* text) { Texts_.text[{ entry, group }] = text; }
void AddBattle(uint8 zone, float x, float y, float z) { Middle[zone] = { x, y, z }; }
void AddHealth(uint32 entry, uint32 health) { Objects.health[entry] = health; }

std::array<ObjectGuid, 4> Controller;
void GameEventMgr::ApplyNewEvent(uint16 id)
{
    if (id < 247 || id > 250)
        return;
    uint8 const zone = uint8(id - 247);
    ++spawned;
    TempSummon* c = Isles.Add(LA::NPC_BATTLE + zone * LA::ENTRIES_PER_ZONE, Middle[zone], 1 << 18);
    c->zone = ZONE_AREA[zone];
    c->ai = AIs.at("npc_legion_assault_battle")(c);
    Controller[zone] = c->guid;
}
void GameEventMgr::UnApplyEvent(uint16 id)
{
    if (id < 247 || id > 250)
        return;
    ++unspawned;
    Isles.creatures.erase(Controller[id - 247]);
    Controller[id - 247] = { };
}

// The world quest scripts do this: what is unfinished leaves the log with its event.
bool Over(uint32 quest) { return !EventMgr.IsActiveEvent(uint16(Conditions.of[quest].at(0).ConditionValue1)); }
void TakeUnfinished(Player& p) { std::erase_if(p.log, [](auto const& i) { return i.second.Status == QUEST_STATUS_INCOMPLETE && Over(i.first); }); }
struct WorldQuestsStandIn : GameEventScript, PlayerScript
{
    WorldQuestsStandIn() : GameEventScript("", { GAMEEVENTHOOK_ON_STOP }), PlayerScript("", { PLAYERHOOK_ON_LOGIN }) { }
    void OnStop(uint16) override { for (auto const& [guid, p] : ObjectAccessor::GetPlayers()) TakeUnfinished(*p); }
    void OnPlayerLogin(Player* p) override { TakeUnfinished(*p); }
};

// ---- the server's life ------------------------------------------------------------------------------------------------
std::vector<GameEventData> Rows;
void Tick(uint32 seconds = 1)
{
    Now += Seconds(seconds);
    if (Now.count() >= TheWorld.nextEvents)
        TheWorld.ForceGameEventUpdate();
    Hook<WorldScript>(WORLDHOOK_ON_UPDATE, [&](WorldScript* s) { s->OnUpdate(seconds * 1000); });
    for (ObjectGuid guid : Controller)
        if (Creature* c = guid.raw ? Isles.GetCreature(guid) : nullptr)
            c->AI()->UpdateAI(seconds * 1000);
    Isles.Clear();
}
void Until(int64 t, uint32 step = 10) { while (Now.count() < t) Tick(uint32(std::min<int64>(step, t - Now.count()))); }
void Restart(int64 at)                                         // down until then, up again: the rows are read anew, what was summoned is gone
{
    Now = Seconds(at);
    Isles.creatures.clear();
    Controller = { };
    LA::LastSeconds = { };
    for (auto& c : LA::Called) c.clear();
    EventMgr._gameEvent = Rows;
    EventMgr._activeEvents.clear();
    EventMgr._isSystemInit = false;
    Hook<WorldScript>(WORLDHOOK_ON_AFTER_CONFIG_LOAD, [](WorldScript* s) { s->OnAfterConfigLoad(false); });
    TheWorld.nextEvents = Now.count() + EventMgr.Update() / 1000;
    EventMgr._isSystemInit = true;
    Hook<WorldScript>(WORLDHOOK_ON_STARTUP, [](WorldScript* s) { s->OnStartup(); });
}
int64 T0, OCC;                                                 // the first start of Azsuna, one round
int64 Start(int n) { return T0 + n * OCC / 4; }                // of the n-th assault, 0 = Azsuna
int Running() { int n = 0; for (uint16 e = 247; e < 251; ++e) n += EventMgr.IsActiveEvent(e); return n; }
void Login(Player& p) { static uint64 next = 0; if (!p.guid.raw) p.guid.raw = ++next; ObjectAccessor::All[p.guid.raw] = &p; Hook<PlayerScript>(PLAYERHOOK_ON_LOGIN, [&](PlayerScript* s) { s->OnPlayerLogin(&p); }); }
void Logout(Player& p) { ObjectAccessor::All.erase(p.guid.raw); }
void Take(Player& p, uint32 id) { Quest const* q = Objects.GetQuestTemplate(id); CHECK(p.CanTakeQuest(q, false), "cannot take " << id); p.AddQuestAndCheckCompletion(q, nullptr); }
void Finish(Player& p, uint32 id) { p.log[id].Status = QUEST_STATUS_COMPLETE; }
void Do(Player& p, uint32 id) { Take(p, id); Finish(p, id); p.RewardQuest(Objects.GetQuestTemplate(id)); }
bool Offered(Player& p, uint32 id) { return p.CanTakeQuest(Objects.GetQuestTemplate(id), false); }
LA::Assault const& Zone(int n) { return LA::Get(uint8(n % 4)); }

// ---- tests ------------------------------------------------------------------------------------------------------------
void TestLoaded()
{
    for (int z = 0; z < 4; ++z)
        CHECK(Zone(z).assaultQuest && Zone(z).battleQuest && Zone(z).footholds.size() == 9, "zone " << z << ": " << Zone(z).assaultQuest << " " << Zone(z).battleQuest << " " << Zone(z).footholds.size());
    CHECK(ErrorLines.empty(), "errors at the start: " << (ErrorLines.empty() ? "" : ErrorLines[0]));
}

void TestYear()                                                 // 13 months of the core's own event code, ten seconds a step
{
    Restart(T0 - 3600);
    int n = 0, was = 0;
    int64 begun = 0;
    while (Now.count() < T0 + 396 * 86400LL)
    {
        Tick(10);
        int const now = Running();
        CHECK(now <= 1, "two at once at " << Now.count());
        if (now && !was)
        {
            CHECK(EventMgr.IsActiveEvent(uint16(247 + n % 4)), "wrong zone, number " << n);
            CHECK(Now.count() - Start(n) >= 0 && Now.count() - Start(n) <= 12, "start " << n << " off by " << Now.count() - Start(n));
            CHECK(LA::LastStart() == uint32(Start(n)), "number of the assault " << n);
            begun = Now.count(), ++n;
        }
        if (!now && was)
            CHECK(std::abs(Now.count() - begun - 6 * 3600) <= 12, "length " << Now.count() - begun);
        was = now;
    }
    CHECK(EventMgr.spawned - EventMgr.unspawned == was, "spawns " << EventMgr.spawned << " " << EventMgr.unspawned);
    std::cout << "a year and a month: " << n << " assaults, one at a time, 6 h each, 18.5 h from start to start, " << n / 4 << " rounds\n";
}

void TestMarks()
{
    int const base = 400;                                       // a round far from the first, Azsuna
    Restart(Start(base) - 600);
    Player on, away, away2, low, between, never, old;
    low.level = 254;
    never.rewarded = { 1234 };
    for (Player* p : { &on, &away, &away2, &low, &between, &never, &old })
        Login(*p);
    CHECK(!never.looked && !on.looked, "a login without marks asks for the setting");
    Until(Start(base) + 60);
    CHECK(on.heard.size() == 1 && on.heard[0].find("Azsuna") != std::string::npos, "announcement at the start");
    CHECK(low.heard.empty(), "announcement for level 254");
    CHECK(!Offered(low, Zone(base).footholds[0]) && !Offered(on, Zone(base + 1).footholds[0]) && Offered(on, Zone(base).assaultQuest), "offers at the start");

    LA::Assault const& z = Zone(base);
    for (Player* p : { &on, &away, &away2, &between, &old })
    {
        Do(*p, z.footholds[0]);
        CHECK(p->GetQuestStatus(z.assaultQuest) == QUEST_STATUS_INCOMPLETE && p->log[z.assaultQuest].have[0] == 1, "the first foothold brings the quest, one counted");
        CHECK(p->settings.at("dc-legion-assaults") == uint32(Start(base)), "the setting");
        CHECK(!Offered(*p, z.footholds[0]), "a foothold twice");
        CHECK(!Offered(*p, z.battleQuest), "the battle without the quest before it");
    }
    Do(on, z.footholds[1]), Do(on, z.footholds[2]), Do(on, z.footholds[3]);
    CHECK(on.GetQuestStatus(z.assaultQuest) == QUEST_STATUS_COMPLETE, "four footholds");
    on.RewardQuest(Objects.GetQuestTemplate(z.assaultQuest));
    CHECK(on.GetQuestStatus(z.battleQuest) == QUEST_STATUS_INCOMPLETE, "the battle comes with the reward");
    Do(on, z.footholds[4]);
    CHECK(!on.log.contains(z.assaultQuest), "the quest comes once per assault");
    // given up and taken again: what is broken already counts
    Do(away, z.footholds[1]), Do(away, z.footholds[2]);
    away.log.erase(z.assaultQuest);
    Take(away, z.assaultQuest);
    CHECK(away.log[z.assaultQuest].have[0] == 3, "counted again: " << away.log[z.assaultQuest].have[0]);
    Do(away, z.footholds[8]);
    CHECK(away.GetQuestStatus(z.assaultQuest) == QUEST_STATUS_COMPLETE, "the fourth after giving up");
    // a full log: nothing comes, and the next foothold brings it
    Player full;
    Login(full);
    for (uint32 i = 0; i < 24; ++i)
    {
        AddQuest(900000 + i, 1, 0, "x"), AddGoal(900000 + i, 0, 1, 1);
        full.log[900000 + i] = { };
    }
    Do(full, z.footholds[0]);
    CHECK(full.log.contains(z.assaultQuest), "24 others and room for one");
    full.log.erase(z.assaultQuest);
    AddQuest(900099, 1, 0, "x"), AddGoal(900099, 0, 1, 1);
    full.log[900099] = { };
    full.log[z.footholds[1]] = { }, full.log.erase(900000), Finish(full, z.footholds[1]);
    full.log[900000] = { };                                    // 26 with it: the log stays full after the reward
    full.RewardQuest(Objects.GetQuestTemplate(z.footholds[1]));
    CHECK(!full.log.contains(z.assaultQuest), "a full log");
    full.log.erase(900000), full.log.erase(900001);
    Do(full, z.footholds[2]);
    CHECK(full.log.contains(z.assaultQuest) && full.log[z.assaultQuest].have[0] == 3, "room again");
    Logout(full);
    for (uint32 i = 0; i < 100; ++i) Objects.quests.erase(900000 + i);
    Logout(away), Logout(away2);
    // the server restarts in the middle: same assault, nothing is given twice
    Restart(Start(base) + 3 * 3600);
    Login(on);
    CHECK(EventMgr.IsActiveEvent(247) && !on.taken && !Offered(on, z.footholds[0]), "restart in the middle");
    std::size_t const heard = on.heard.size();
    Until(Start(base) + 5 * 3600 + 60);
    CHECK(on.heard.size() == heard + 1 && on.heard.back().find("one hour") != std::string::npos, "one hour before the end");
    Finish(old, z.assaultQuest);                                // finished, not handed in
    Until(Start(base) + 6 * 3600 + 60);
    CHECK(!Running() && !on.log.contains(z.battleQuest) && !between.log.contains(z.assaultQuest) && old.log.contains(z.assaultQuest), "the end: unfinished ones go, a finished one stays");
    CHECK(!on.taken && on.heard.size() == heard + 1, "nothing else at the end");
    // a login between two assaults: still the same number
    Until(Start(base) + 8 * 3600);
    Logout(between), Login(between);
    CHECK(!between.taken && between.rewarded.contains(z.footholds[0]), "login between two assaults");
    // a restart after the end, then the next zone while online: everything of the last one is forgotten, also what follows from it
    Restart(Start(base) + 9 * 3600);
    CHECK(!Running(), "restart after the end");
    Login(on);
    CHECK(!on.taken, "restart after the end, login");
    Until(Start(base + 1) + 30);
    CHECK(EventMgr.IsActiveEvent(248) && on.taken == 6 && on.rewarded.empty() && on.settings.at("dc-legion-assaults") == uint32(Start(base + 1)), "change of zone while online: " << on.taken);
    CHECK(!Offered(on, z.footholds[0]) && !Offered(on, z.battleQuest) && Offered(on, Zone(base + 1).footholds[0]) && !Offered(on, Zone(base + 1).battleQuest), "offers after the change");
    CHECK(old.rewarded.empty() && old.log.contains(z.assaultQuest), "the finished quest of the last assault is still there");
    old.RewardQuest(Objects.GetQuestTemplate(z.assaultQuest));
    CHECK(old.rewarded.contains(z.assaultQuest) && !old.log.contains(z.battleQuest), "handed in late: reward, no battle of a zone that is quiet");
    // away for two assaults, login in the middle of the one after them
    Until(Start(base + 3) + 2 * 3600);
    Login(away);
    CHECK(away.taken == 4 && away.rewarded.empty() && away.log.contains(z.assaultQuest), "away for two assaults: " << away.taken);
    Do(away, Zone(base + 3).footholds[0]);
    CHECK(away.settings.at("dc-legion-assaults") == uint32(Start(base + 3)), "and the new number");
    CHECK(!old.rewarded.contains(z.assaultQuest), "the late one, too, is forgotten with the next assault");
    // the same zone again, 74 hours later
    Until(Start(base + 4) + 30);
    Login(away2);
    CHECK(away2.taken == 1 && Offered(away2, z.footholds[0]) && Offered(on, z.footholds[0]) && Offered(away, z.footholds[0]), "the same zone after 74 hours");
    CHECK(!low.taken && !low.looked && !never.looked, "whoever never took part is never looked at");
    low.rewarded = { z.footholds[0] };
    Logout(low), Login(low);
    CHECK(!low.taken && !low.looked, "work at a login below level 255");
    // without the settings: never a second reward
    TheWorld.settings = false;
    LogLines.clear();
    Restart(Start(base + 4) + 3600);
    CHECK(std::ranges::any_of(LogLines, [](std::string const& s) { return s.find("EnablePlayerSettings") != std::string::npos; }), "a line in the log");
    Player none;
    Login(none);
    Do(none, z.footholds[0]);
    CHECK(none.settings.empty(), "no setting is written");
    Until(Start(base + 8) + 60);
    CHECK(!none.taken && !Offered(none, z.footholds[0]), "without the settings a mark stays");
    TheWorld.settings = true;
    for (Player* p : { &on, &away, &away2, &low, &between, &never, &old, &none }) Logout(*p);
    std::cout << "marks: online, away, between two assaults, two later, 74 h later, restarts, level 254, without settings\n";
}

struct Fight
{
    int zone; uint32 offset; std::vector<std::unique_ptr<Player>> own;
    explicit Fight(int z) : zone(z), offset(uint32(z) * LA::ENTRIES_PER_ZONE) { }
    ~Fight() { Isles.players.clear(); for (auto& p : own) Logout(*p); }
    LA::npc_legion_assault_battle* Script() { return static_cast<LA::npc_legion_assault_battle*>(Isles.GetCreature(Controller[zone])->AI()); }
    Player& Join(float away = 10.0f, bool quest = true)
    {
        Player& p = *own.emplace_back(std::make_unique<Player>());
        p.at = { Middle[zone].x + away, Middle[zone].y, Middle[zone].z }, p.phase = PHASE, p.zone = ZONE_AREA[zone];
        Login(p);
        Isles.players.push_back(&p);
        if (quest)
            p.log[Zone(zone).battleQuest] = { };
        return p;
    }
    std::vector<Creature*> Alive(uint32 entry = 0)
    {
        std::vector<Creature*> out;
        for (auto const& [guid, c] : Isles.creatures)
            if (guid != Controller[zone] && c->alive && !(c->goes && c->goes < Now.count()) && (!entry || c->entry == entry + offset))
                out.push_back(c.get());
        return out;
    }
    std::vector<Creature*> Enemies()
    {
        auto v = Alive();
        auto const* allies = Objects.GetSummonGroup(LA::NPC_BATTLE + offset, 0, 7);
        std::erase_if(v, [&](Creature* c) { return std::ranges::any_of(*allies, [&](auto const& d) { return d.entry == c->entry; }) || c->entry == LA::NPC_LEGION_PORTAL + offset; });
        return v;
    }
    static void Kill(Creature* c) { c->alive = false, c->health = 0, c->died = Now.count(); }
    void KillAll() { for (Creature* c : Enemies()) Kill(c); }
    void Wait(uint32 s) { for (uint32 i = 0; i < s; ++i) Tick(); }
    std::size_t Size(uint8 group) { return Objects.GetSummonGroup(LA::NPC_BATTLE + offset, 0, group)->size(); }
    void ToCommander()
    {
        Wait(70);
        for (Creature* c : Alive(LA::NPC_LEGION_PORTAL)) Kill(c);
        for (int i = 0; i < 40 && Alive(LA::NPC_COMMANDER).empty(); ++i) { KillAll(); Wait(1); }
    }
};

void TestBattle(int zone)
{
    Restart(Start(zone) + 600);
    Fight f(zone);
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Wait && f.Alive().empty(), "a battle without players");
    Player& far = f.Join(80.0f);
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Wait, "80 yards are too far");
    Player& without = f.Join(5.0f, false);
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Wait, "without the quest");
    Player& stranger = f.Join(5.0f);
    stranger.phase = 1;
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Wait, "another phase");
    Player& elsewhere = f.Join(3000.0f, false), &hero = f.Join(10.0f), &low = f.Join(3000.0f, false);
    low.level = 254;
    Said.clear();
    f.Wait(6);
    CHECK(f.Script()->_stage == Stage::Muster && f.Alive().size() == f.Size(7) && Said.size() == 1, "the muster");
    CHECK(hero.heard.size() == 1 && elsewhere.heard.size() == 1 && low.heard.empty(), "who hears of it");
    f.Wait(60);
    auto portals = f.Alive(LA::NPC_LEGION_PORTAL);
    CHECK(f.Script()->_stage == Stage::Portals && portals.size() == 4 && hero.heard.size() == 2, "four portals after a minute");
    if (portals.size() != 4) return;
    uint32 const three = Objects.health[LA::NPC_LEGION_PORTAL + f.offset];
    for (Creature* p : portals)
        CHECK(p->maxHealth == p->health && std::abs(p->maxHealth / (three * 1.0) - 1.0) < 0.01 && p->damageReset, "health for three players: " << p->maxHealth << " of " << three);
    f.Wait(22);
    std::size_t const four = f.Enemies().size();
    CHECK(four == f.Size(11) + f.Size(12) + f.Size(13) + f.Size(14), "one group out of each portal: " << four);
    f.Wait(60);
    CHECK(f.Enemies().size() >= four && f.Enemies().size() < 4 + 2 * 3 + 2, "the limit: " << f.Enemies().size());
    for (Creature* e : f.Enemies())
        CHECK(e->victim.raw, "an idle enemy");
    for (int i = 0; i < 3; ++i) Fight::Kill(portals[i]);
    f.KillAll();
    f.Wait(20);
    std::size_t const one = f.Enemies().size();
    CHECK(one == f.Size(11) || one == f.Size(12) || one == f.Size(13) || one == f.Size(14), "only the last portal sends more: " << one);
    Fight::Kill(portals[3]);
    f.KillAll();
    f.Wait(1);
    CHECK(f.Script()->_stage == Stage::Wave1 && f.Enemies().size() == f.Size(2), "the first wave");
    f.Wait(74);
    CHECK(f.Script()->_stage == Stage::Wave1, "it takes its time");
    f.Wait(1);
    CHECK(f.Script()->_stage == Stage::Wave2 && f.Enemies().size() == f.Size(2) + f.Size(3), "the second after 75 seconds");
    f.KillAll();
    f.Wait(6);
    auto commander = f.Alive(LA::NPC_COMMANDER);
    CHECK(f.Script()->_stage == Stage::Commander && commander.size() == 1, "the commander");
    if (commander.empty()) return;
    Creature* c = commander[0];
    CHECK(hero.log[Zone(zone).battleQuest].Status == QUEST_STATUS_INCOMPLETE, "not finished before the end");
    c->health = uint32(c->maxHealth * 0.6);
    f.Wait(3);
    CHECK(f.Enemies().size() == 1 + f.Size(5), "help at 66%, once: " << f.Enemies().size());
    c->health = uint32(c->maxHealth * 0.2);
    f.Wait(3);
    CHECK(f.Enemies().size() == 1 + f.Size(5) + f.Size(6), "help at 33%, once: " << f.Enemies().size());
    hero.alive = false;
    Fight::Kill(c);
    f.Wait(1);
    uint32 const q = Zone(zone).battleQuest;
    CHECK(hero.log[q].Status == QUEST_STATUS_COMPLETE && far.log[q].Status == QUEST_STATUS_COMPLETE, "who was there gets everything, the dead, too");
    CHECK(stranger.log[q].Status == QUEST_STATUS_INCOMPLETE && !without.log.contains(q), "who was not in it gets nothing");
    CHECK(f.Enemies().empty() && f.Alive().size() == f.Size(7), "the rest is gone, the allies stay a moment: " << f.Enemies().size());
    CHECK(hero.heard.back() == (Texts_.text.at({ LA::NPC_BATTLE + f.offset, 3 })), "the news");
    f.Wait(30);
    CHECK(f.Alive().empty(), "the allies leave");
    hero.alive = true;
    stranger.phase = PHASE;                                     // comes too late
    f.Wait(140);
    CHECK(f.Script()->_stage == Stage::Pause, "the pause");
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Muster, "the next battle for the next one");
    for (auto& p : f.own) p->at.x += 500.0f;                    // everybody leaves
    f.Wait(85);
    CHECK(f.Script()->_stage != Stage::Pause, "ninety seconds");
    f.Wait(20);
    CHECK(f.Script()->_stage == Stage::Pause && f.Enemies().empty() && f.Alive(LA::NPC_LEGION_PORTAL).empty(), "lost: nobody left");
    stranger.at.x -= 500.0f;                                    // twelve minutes are the end
    f.Wait(185);
    CHECK(f.Script()->_stage == Stage::Muster, "again");
    int seconds = 0;
    while (f.Script()->_stage != Stage::Pause && seconds < 2000) f.Wait(1), ++seconds;
    CHECK(seconds > 700 && seconds <= 720 && f.Enemies().empty() && stranger.log[q].Status == QUEST_STATUS_INCOMPLETE, "the time limit: " << seconds);
}

void TestBattleEnds()
{
    for (auto [n, share] : { std::pair{ 1, 0.55 }, { 2, 0.8 }, { 5, 1.6 }, { 20, 6.1 } })
    {
        Restart(Start(0) + 600);
        Fight f(0);
        for (int i = 0; i < n; ++i) f.Join();
        f.Wait(66);
        auto p = f.Alive(LA::NPC_LEGION_PORTAL);
        CHECK(p.size() == 4 && std::abs(p[0]->maxHealth / (Objects.health[LA::NPC_LEGION_PORTAL] * share) - 1) < 0.01, "health for " << n);
    }
    {   // too late for a battle: 13 minutes are needed
        Restart(Start(0) + 6 * 3600 - 13 * 60 - 20);
        Fight f(0);
        f.Wait(30);
        f.Join();
        f.Wait(300);
        CHECK(f.Script()->_stage == Stage::Wait, "too late");
    }
    {   // the last possible one, never decided, is over before the event is
        Restart(Start(0) + 6 * 3600 - 13 * 60 - 20);
        Fight f(0);
        f.Join();
        f.Wait(10);
        CHECK(f.Script()->_stage == Stage::Muster, "the last battle");
        while (EventMgr.IsActiveEvent(247) && f.Script()->_stage != Stage::Pause) Tick();
        CHECK(EventMgr.IsActiveEvent(247), "a battle ran into the end of the assault");
        Until(Start(0) + 6 * 3600 + 5, 1);
        CHECK(!Running() && f.Alive().empty(), "after the end somebody stands there");
    }
    for (int stage = 0; stage < 3; ++stage)
    {   // a game master stops the event in the middle: nothing stays behind
        Restart(Start(0) + 3600);
        Fight f(0);
        Player& p = f.Join();
        if (stage == 0) f.Wait(30);
        if (stage == 1) f.Wait(120);
        if (stage == 2) { f.ToCommander(); CHECK(f.Alive(LA::NPC_COMMANDER).size() == 1, "no commander"); }
        CHECK(!f.Alive().empty(), "nobody to clear");
        EventMgr.StopEvent(247, true);
        f.Wait(2);
        CHECK(Isles.creatures.empty(), "left behind at stage " << stage << ": " << Isles.creatures.size());
        CHECK(!p.log.contains(Zone(0).battleQuest), "the quest of a stopped event");
        f.Wait(60);
        CHECK(!Running(), "it starts again by itself");
        EventMgr.StartEvent(247, true);
        CHECK(Running() == 1 && LA::SecondsLeft(0) == 6 * 3600, "started by hand: " << LA::SecondsLeft(0));
    }
    {   // the commander vanishes (grid, command): the battle is not won
        Restart(Start(0) + 3600);
        Fight f(0);
        Player& p = f.Join();
        f.ToCommander();
        CHECK(f.Alive(LA::NPC_COMMANDER).size() == 1, "no commander");
        for (Creature* c : f.Alive(LA::NPC_COMMANDER)) c->DespawnOrUnsummon();
        f.Wait(2);
        CHECK(f.Script()->_stage == Stage::Pause && p.log[Zone(0).battleQuest].Status == QUEST_STATUS_INCOMPLETE, "a vanished commander");
    }
    std::cout << "battle: four zones, 1 to 20 players, won, left, out of time, too late, last one, stopped by hand, vanished commander\n";
}

void TestSwitch()
{
    Settings.set["DC.LegionAssaults.Enable"] = false;
    EventMgr.spawned = EventMgr.unspawned = 0;
    Restart(Start(8) - 600);
    Player p;
    Login(p);
    Until(Start(12) + 60);
    CHECK(!Running() && EventMgr.spawned == EventMgr.unspawned && EventMgr.spawned >= 5 && p.heard.empty(), "switched off: " << EventMgr.spawned << " " << EventMgr.unspawned << " " << p.heard.size());
    CHECK(Isles.creatures.empty(), "switched off, and somebody stands there");
    Restart(Start(12) + 3600);
    CHECK(!Running() && EventMgr.spawned == EventMgr.unspawned, "switched off at a start in the middle of an assault");
    auto const reload = [](bool on) { Settings.set["DC.LegionAssaults.Enable"] = on; Hook<WorldScript>(WORLDHOOK_ON_AFTER_CONFIG_LOAD, [](WorldScript* s) { s->OnAfterConfigLoad(true); }); };
    reload(true);
    Until(Now.count() + 20, 1);
    CHECK(Running() == 1 && EventMgr.IsActiveEvent(247), "switched on in the middle of an assault");
    CHECK(LA::SecondsLeft(0) <= 5 * 3600 && LA::SecondsLeft(0) > 5 * 3600 - 60, "and it ends when it would have ended");
    reload(false);
    Until(Now.count() + 20, 1);
    CHECK(!Running() && Isles.creatures.empty(), "switched off in the middle of an assault");
    reload(true);
    Until(Start(13) + 30);
    CHECK(Running() == 1 && EventMgr.IsActiveEvent(248), "and the round went on");
    Logout(p);
    std::cout << "switch: off at the start, on and off in the middle, the round goes on\n";
}

int main()
{
#include "rows.inc"
    Rows = EventMgr._gameEvent;
    T0 = Rows[247].Start, OCC = Rows[247].Occurence * 60;
    WorldQuestsStandIn standIn;
    AddSC_dc_broken_isles_assaults();
    Restart(T0 - 3600);
    TestLoaded();
    TestYear();
    TestMarks();
    for (int zone = 0; zone < 4; ++zone)
        TestBattle(zone);
    TestBattleEnds();
    TestSwitch();
    std::cout << Checks << " checks, " << Faults << " faults\n";
    return Faults != 0;
}
