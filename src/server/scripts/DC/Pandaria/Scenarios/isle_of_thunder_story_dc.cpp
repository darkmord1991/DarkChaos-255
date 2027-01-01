/*
 * Isle of Thunder (map 1126): the copy of the map, its people, the talking.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_person         leaders, scouts and soldiers of both factions, the Shado-Pan
 *   npc_iot_lieutenant     bosses on the way who cast one spell after the other
 *   npc_iot_barricade      stands in the way and does nothing
 *
 * DC deltas vs LoA:
 *   * One course for both factions. LoA has two scripts, and it knows one player only.
 *   * The people walk, talk and fight along, but cannot be hurt. Whoever has something to say about it can be asked
 *     for the way back.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GossipDef.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <iterator>
#include <utility>

namespace IsleOfThunder
{
namespace
{
uint32 const LookInterval = 500;
uint32 const RouseInterval = 6 * IN_MILLISECONDS;
float const RouseRange = 90.0f;
uint32 const EventSpell = 1;
uint32 const ShownEnemies = 3;
uint32 const LongestWalk = 25 * IN_MILLISECONDS;        // from one point to the next
float const WaitRange = 45.0f;                          // a guide does not run away from his players
uint32 const LongestWait = 10 * IN_MILLISECONDS;        // and does not wait for ever for those who ran ahead

// What the people do in a fight besides hitting. The amounts are small: they are here for the picture.
// Without a spell they only hit.
struct PersonSpell
{
    uint32 Entry;
    uint32 Spell;
    Milliseconds Every;
    bool IsSoldier;                                     // fights whoever comes near, without the story's word
};

uint32 const SPELL_SHOOT = 140592;
uint32 const SPELL_FIREBALL = 949503;

PersonSpell const PersonSpells[] =
{
    { 69485, SPELL_SHOOT, 3500ms, false },              // Scout Captain Elsia
    { 70041, SPELL_SHOOT, 3500ms, false },              // Vereesa Windrunner
    { 69624, SPELL_SHOOT, 3500ms, true },               // Silver Covenant Spellbow
    { 69625, SPELL_SHOOT, 3500ms, true },               // Sunreaver Ranger
    { 69565, SPELL_SHOOT, 3500ms, false },              // Scout Captain Elsia
    { 69949, SPELL_SHOOT, 3500ms, false },              // Vereesa Windrunner
    { 70044, SPELL_FIREBALL, 4s, true },                // Sunreaver Pyromancer
    { 70213, SPELL_SHOOT, 3500ms, true },               // Silver Covenant Archer
    { 69994, 0, 0ms, true },                            // Sunreaver Spellblade
    { 70396, 0, 0ms, true },                            // Silver Covenant Spellblade
    { 70045, 0, 0ms, true },                            // Sunreaver Assassin
    { 70395, 0, 0ms, true },                            // Silver Covenant Assassin
    { 70046, 0, 0ms, true },                            // Sunreaver Captain
    { 70397, 0, 0ms, true }                             // Silver Covenant Captain
};

PersonSpell const* FindPersonSpell(uint32 entry)
{
    auto const itr = std::find_if(std::begin(PersonSpells), std::end(PersonSpells),
        [entry](PersonSpell const& spell) { return spell.Entry == entry; });
    return itr != std::end(PersonSpells) ? itr : nullptr;
}

StoryAbility const LieutenantAbilities[] =
{
    { 69474, 140079,  5s, 13s, ON_VICTIM   },           // Kresh the Ripper: Berserker Rush
    { 69474, 140112,  3s,  7s, ON_VICTIM   },           //                   Two-Handed Strike
    { 69531, 140222,  4s, 13s, ON_SELF     },           // Anki: Earth Shatter
    { 69559, 137435,  4s, 11s, ON_SOMEBODY, 4 },        // Beastmaster Horaki: Frost Shot
    { 69559, 137424,  8s, 15s, ON_SOMEBODY, 5 },        //                     Hail of Arrows
    { 69559, 139035,  3s,  8s, ON_VICTIM   }            //                     Thundercleave
};
}

StoryInstance::StoryInstance(Map* map)
    : ScenarioInstance(map, { { WORLD_STATE_FINISHED, "" } }, 0, { }), _stagePending(false), _lookTimer(LookInterval),
      _rouseTimer(RouseInterval)
{
    SetHeaders(DataHeader);
    SetBossNumber(ENCOUNTER_COUNT);
}

StoryInstance::~StoryInstance() = default;

void StoryInstance::OnChapter(uint32 chapter)
{
    // A game master came without a guide.
    if (!chapter || chapter > GetChapterOf(STORY_SHAN_BU, true))
    {
        chapter = GetChapterOf(STORY_ASSAULT, false);
        SetChapter(chapter);
    }

    bool const isHorde = chapter % 2 == 0;
    switch ((chapter + 1) / 2)
    {
        case STORY_WALL:
            _chapter = CreateWallChapter(*this, isHorde);
            break;
        case STORY_MINE:
            _chapter = CreateMineChapter(*this, isHorde);
            break;
        case STORY_HARBOUR:
            _chapter = CreateHarbourChapter(*this, isHorde);
            break;
        case STORY_SHAN_BU:
            _chapter = CreateShanBuChapter(*this, isHorde);
            break;
        default:
            _chapter = CreateAssaultChapter(*this, isHorde);
            break;
    }

    _chapter->Open();
    _stagePending = true;
}

void StoryInstance::Update(uint32 diff)
{
    ScenarioInstance::Update(diff);
    if (!_chapter || !GetAnyPlayer())
        return;

    if (_stagePending)
    {
        _stagePending = false;
        _chapter->OnStage(GetStage());
    }

    _plans.Update(diff);

    if (_rouseTimer > diff)
        _rouseTimer -= diff;
    else
    {
        _rouseTimer = RouseInterval;
        RouseSummoned();
    }

    if (_lookTimer > diff)
    {
        _lookTimer -= diff;
        return;
    }

    _lookTimer = LookInterval;
    if (!IsFinished())
        _chapter->OnLook(GetStage());
}

void StoryInstance::OnCreatureCreate(Creature* creature)
{
    ScenarioInstance::OnCreatureCreate(creature);

    // Somebody who only shows himself for a line does not take the place of the real one.
    ObjectGuid& person = _people[creature->GetEntry()];
    if (creature->GetSpawnId() || !person || !instance->GetCreature(person))
        person = creature->GetGUID();
}

void StoryInstance::OnGameObjectCreate(GameObject* go)
{
    ScenarioInstance::OnGameObjectCreate(go);
    if (go->GetSpawnId())
        _objects[go->GetSpawnId()] = go->GetGUID();
}

uint32 StoryInstance::GetData(uint32 type) const
{
    if (type == DATA_READY)
        return IsCountdownRunning() ? 1 : 0;

    return ScenarioInstance::GetData(type);
}

void StoryInstance::SetData(uint32 type, uint32 data)
{
    if (type == DATA_READY)
        SkipCountdown();
    else
        ScenarioInstance::SetData(type, data);
}

void StoryInstance::Advance()
{
    if (IsFinished())
        return;

    StartStage(GetStage() + 1);
    _chapter->OnStage(GetStage());
}

void StoryInstance::Complete()
{
    if (IsFinished())
        return;

    FinishScenario();
    ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
    instance->DoForAllPlayers([](Player* player)
    {
        if (!player->IsGameMaster())
            player->KilledMonsterCredit(NPC_STORY_CREDIT);
    });
}

Creature* StoryInstance::GetPerson(uint32 entry) const
{
    auto const itr = _people.find(entry);
    return itr != _people.end() ? instance->GetCreature(itr->second) : nullptr;
}

void StoryInstance::Talk(uint32 speaker, uint8 text)
{
    DCPandaria::SayIfText(GetPerson(speaker), text, GetAnyPlayer());
}

void StoryInstance::Say(std::vector<StoryLine> const& lines)
{
    Milliseconds time = 0ms;
    for (StoryLine const& line : lines)
    {
        time += line.Delay;
        Schedule(time, [this, line] { Talk(line.Speaker, line.Text); });
    }
}

void StoryInstance::Schedule(Milliseconds time, std::function<void()> const& action)
{
    _plans.Schedule(time, [action](TaskContext const& /*context*/) { action(); });
}

void StoryInstance::SpawnGroup(uint32 groupId)
{
    instance->SpawnGroupSpawn(groupId);
}

// Where those of the group stand who are still to be beaten
std::vector<Position> StoryInstance::FindGroup(uint32 groupId) const
{
    std::vector<Position> places;
    auto const [first, last] = sObjectMgr->GetSpawnDataForGroup(groupId);
    for (auto itr = first; itr != last; ++itr)
    {
        SpawnData const* data = itr->second;
        if (data->type != SPAWN_TYPE_CREATURE)
            continue;

        auto const creature = instance->GetCreatureBySpawnIdStore().find(data->spawnId);
        bool const isLeft = creature != instance->GetCreatureBySpawnIdStore().end() ? creature->second->IsAlive()
            : !instance->GetRespawnTime(data->type, data->spawnId);
        if (isLeft)
            places.emplace_back(data->posX, data->posY, data->posZ);
    }

    return places;
}

uint32 StoryInstance::CountGroup(uint32 groupId) const
{
    return uint32(FindGroup(groupId).size());
}

uint32 StoryInstance::WatchGroup(uint32 groupId)
{
    std::vector<Position> const places = FindGroup(groupId);
    uint32 const left = uint32(places.size());
    ShowWorldState(WORLD_STATE_ENEMIES_LEFT, left);
    if (left && left <= ShownEnemies)
        ScenarioInstance::ShowWay(places, "The last enemies");
    else
        ScenarioInstance::ShowWay(_way, _wayName);

    return left;
}

// Some stages show the way only once: whoever comes later gets the flag too.
void StoryInstance::OnPlayerEnter(Player* player)
{
    ScenarioInstance::OnPlayerEnter(player);
    Schedule(2s, [this]
    {
        if (!IsFinished())
            ScenarioInstance::ShowWay(_way, _wayName);
    });
}

void StoryInstance::ShowWay(std::vector<Position> const& places, std::string const& name)
{
    _way = places;
    _wayName = name;
    ScenarioInstance::ShowWay(places, name);
}

void StoryInstance::SetDoor(uint32 dumpGuid, bool isOpen)
{
    auto const itr = _objects.find(SpawnOf(dumpGuid));
    if (itr != _objects.end())
        HandleGameObject(itr->second, isOpen);
}

void StoryInstance::SummonEnemies(std::vector<StoryEnemy> const& enemies)
{
    for (StoryEnemy const& enemy : enemies)
    {
        Creature* creature = instance->SummonCreature(enemy.Entry, enemy.From);
        if (!creature)
            continue;

        ObjectGuid const guid = creature->GetGUID();
        _summoned.push_back(guid);
        if (enemy.Landing.GetPositionX() == 0.0f)
        {
            Attack(creature);
            continue;
        }

        // Whoever is struck on the way down lands first.
        creature->SetReactState(REACT_PASSIVE);
        creature->SetHomePosition(enemy.Landing);
        creature->GetMotionMaster()->MoveJump(enemy.Landing, 18.0f, 8.0f);
        Schedule(2500ms, [this, guid]
        {
            if (Creature* landed = instance->GetCreature(guid))
            {
                landed->SetReactState(REACT_AGGRESSIVE);
                Attack(landed);
            }
        });
    }
}

// Whoever has beaten the players goes home. They have to be beaten all the same, so they come again.
void StoryInstance::RouseSummoned()
{
    if (!IsEverybodyAlive())
        return;

    std::erase_if(_summoned, [this](ObjectGuid const& guid)
    {
        Creature const* creature = instance->GetCreature(guid);
        return !creature || !creature->IsAlive();
    });

    for (ObjectGuid const& guid : _summoned)
        if (Creature* creature = instance->GetCreature(guid))
            if (creature->HasReactState(REACT_AGGRESSIVE) && !creature->IsInCombat() && !creature->IsInEvadeMode()
                && creature->SelectNearestPlayer(RouseRange))
                Attack(creature);
}

void StoryInstance::SummonPerson(uint32 entry, Position const& where)
{
    instance->SummonCreature(entry, where);
}

void StoryInstance::ShowSpeaker(uint32 entry, Position const& where, uint8 text, Milliseconds stay)
{
    Creature* speaker = instance->SummonCreature(entry, where);
    if (!speaker)
        return;

    SetWaiting(speaker, true);
    DCPandaria::SayIfText(speaker, text, GetAnyPlayer());
    speaker->DespawnOrUnsummon(stay);
}

void StoryInstance::KillGroup(uint32 groupId)
{
    auto const [first, last] = sObjectMgr->GetSpawnDataForGroup(groupId);
    for (auto itr = first; itr != last; ++itr)
    {
        SpawnData const* data = itr->second;
        if (data->type != SPAWN_TYPE_CREATURE)
            continue;

        auto const creature = instance->GetCreatureBySpawnIdStore().find(data->spawnId);
        if (creature != instance->GetCreatureBySpawnIdStore().end() && creature->second->IsAlive())
            creature->second->KillSelf();
    }
}

ObjectGuid StoryInstance::SummonObject(uint32 entry, Position const& where)
{
    GameObject const* object = instance->SummonGameObject(entry, where, 0.0f, 0.0f, 0.0f, 0.0f, DAY);
    return object ? object->GetGUID() : ObjectGuid::Empty;
}

void StoryInstance::RemoveObject(ObjectGuid const& guid)
{
    if (GameObject* object = instance->GetGameObject(guid))
        object->Delete();
}

uint32 StoryInstance::CountSummoned() const
{
    return uint32(std::count_if(_summoned.begin(), _summoned.end(), [this](ObjectGuid const& guid)
    {
        Creature const* creature = instance->GetCreature(guid);
        return creature && creature->IsAlive();
    }));
}

void StoryInstance::Attack(Creature* creature) const
{
    if (!creature || !creature->IsAlive() || !creature->IsAIEnabled || creature->GetVictim())
        return;

    Player* nearest = nullptr;
    for (auto const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster()
                && (!nearest || creature->GetExactDistSq(player) < creature->GetExactDistSq(nearest)))
                nearest = player;

    if (nearest)
        creature->AI()->AttackStart(nearest);
}

bool StoryInstance::IsPlayerNear(Position const& place, float range) const
{
    for (auto const& ref : instance->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->GetExactDist(&place) <= range)
                return true;

    return false;
}

StoryPersonAI::StoryPersonAI(Creature* creature)
    : ScriptedAI(creature), _nextPoint(0), _isRunning(true), _isFighting(false), _isUnderWay(false), _walkTimer(0)
{
}

void StoryPersonAI::InitializeAI()
{
    ScriptedAI::InitializeAI();
    PersonSpell const* spell = FindPersonSpell(me->GetEntry());
    SetFighting(spell && spell->IsSoldier);
}

void StoryPersonAI::Walk(std::vector<Position> const& way, bool isRunning, std::function<void()> const& then)
{
    SetFighting(false);
    _way = way;
    _then = then;
    _nextPoint = 0;
    _isRunning = isRunning;
    _isUnderWay = false;
    _walkTimer = 0;
    me->setActive(true);                                // also where nobody sees him
}

void StoryPersonAI::Place(Position const& where)
{
    _way.clear();
    _then = nullptr;
    _nextPoint = 0;
    _isUnderWay = false;
    me->SetHomePosition(where);
    if (me->GetExactDist(&where) < 2.0f)
        return;

    me->GetMotionMaster()->Clear();
    me->NearTeleportTo(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ(), where.GetOrientation());
}

void StoryPersonAI::SetFighting(bool isFighting)
{
    _isFighting = isFighting;
    me->SetReactState(isFighting ? REACT_AGGRESSIVE : REACT_PASSIVE);
    me->SetImmuneToNPC(!isFighting);
    if (!isFighting)
        me->CombatStop(true);
}

void StoryPersonAI::DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
    SpellSchoolMask /*school*/)
{
    if (me->HealthBelowPctDamaged(40, damage))
        damage = 0;
}

void StoryPersonAI::AttackStart(Unit* target)
{
    if (!_isFighting || !target)
        return;

    PersonSpell const* spell = FindPersonSpell(me->GetEntry());
    if (spell && spell->Spell)
        AttackStartCaster(target, 20.0f);
    else
        ScriptedAI::AttackStart(target);
}

void StoryPersonAI::JustEngagedWith(Unit* /*who*/)
{
    _events.Reset();
    PersonSpell const* spell = FindPersonSpell(me->GetEntry());
    if (spell && spell->Spell)
        _events.ScheduleEvent(EventSpell, 500ms, spell->Every);
}

void StoryPersonAI::EnterEvadeMode(EvadeReason why)
{
    if (!IsWalking())
        ScriptedAI::EnterEvadeMode(why);
}

void StoryPersonAI::MovementInform(uint32 type, uint32 id)
{
    if (type == POINT_MOTION_TYPE && _isUnderWay && id == _nextPoint)
    {
        _isUnderWay = false;
        _walkTimer = 0;
        ++_nextPoint;
    }
}

// The players are ahead of him: he appears at the last place of his way that is near one of them.
bool StoryPersonAI::CatchUp(StoryInstance const& story)
{
    for (std::size_t i = _way.size(); i > _nextPoint; --i)
    {
        Position const& place = _way[i - 1];
        if (!story.IsPlayerNear(place, WaitRange))
            continue;

        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
        _nextPoint = i;
        _walkTimer = 0;
        return true;
    }

    return false;
}

void StoryPersonAI::WalkOn()
{
    Position const& goal = _way[_nextPoint];
    if (_isUnderWay)
    {
        // Something holds him.
        if (_walkTimer >= LongestWalk)
        {
            me->GetMotionMaster()->Clear();
            me->NearTeleportTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ(), goal.GetOrientation());
            _isUnderWay = false;
            _walkTimer = 0;
            ++_nextPoint;
        }

        return;
    }

    if (!me->SelectNearestPlayer(WaitRange))
    {
        StoryInstance const* story = dynamic_cast<StoryInstance const*>(me->GetInstanceScript());
        if (_walkTimer < LongestWait || !story || !story->GetAnyPlayer() || CatchUp(*story))
            return;
    }

    _isUnderWay = true;
    _walkTimer = 0;
    me->SetWalk(!_isRunning);
    me->GetMotionMaster()->MovePoint(uint32(_nextPoint), goal);
}

void StoryPersonAI::UpdateAI(uint32 diff)
{
    if (!_way.empty())
    {
        _walkTimer += diff;
        if (IsWalking())
        {
            WalkOn();
            return;
        }

        Position const end = _way.back();
        std::function<void()> const then = std::move(_then);
        _way.clear();
        _then = nullptr;
        _nextPoint = 0;
        me->SetHomePosition(end);
        me->SetFacingTo(end.GetOrientation());
        if (then)
            then();

        return;
    }

    if (!_isFighting || !UpdateVictim())
        return;

    _events.Update(diff);
    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    if (_events.ExecuteEvent())
    {
        if (PersonSpell const* spell = FindPersonSpell(me->GetEntry()))
        {
            DoCastVictim(spell->Spell);
            _events.ScheduleEvent(EventSpell, spell->Every);
        }

        return;
    }

    DoMeleeAttackIfReady();
}

void StoryFighterAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    _events.Update(diff);
    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    while (uint32 const eventId = _events.ExecuteEvent())
    {
        ExecuteEvent(eventId);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;
    }

    DoMeleeAttackIfReady();
}

Unit* StoryFighterAI::SomebodyElse(float range)
{
    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
    return target ? target : me->GetVictim();
}

void SetWaiting(Creature* creature, bool isWaiting)
{
    creature->SetReactState(isWaiting ? REACT_PASSIVE : REACT_AGGRESSIVE);
    creature->SetImmuneToAll(isWaiting);
    if (isWaiting)
        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    else
        creature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
}

StoryPersonAI* GetPersonAI(StoryInstance const& story, uint32 entry)
{
    Creature* person = story.GetPerson(entry);
    return person ? dynamic_cast<StoryPersonAI*>(person->AI()) : nullptr;
}

// 69474 - Kresh the Ripper, 69531 - Anki, 69559 - Beastmaster Horaki
struct npc_iot_lieutenant : public BossAI
{
    npc_iot_lieutenant(Creature* creature) : BossAI(creature, DATA_LIEUTENANT) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        for (std::size_t i = 0; i < std::size(LieutenantAbilities); ++i)
            if (LieutenantAbilities[i].Entry == me->GetEntry())
                events.ScheduleEvent(uint32(i) + 1, LieutenantAbilities[i].First);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        StoryAbility const& ability = LieutenantAbilities[eventId - 1];
        events.ScheduleEvent(eventId, ability.Again);

        Unit* target = ability.Target == ON_SELF ? me : me->GetVictim();
        if (ability.Target == ON_SOMEBODY)
            if (Unit* somebody = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                target = somebody;

        if (!target)
            return;

        if (ability.Text >= 0)
            Talk(uint8(ability.Text));

        DoCast(target, ability.Spell);
    }
};

// 69515, 69516 - Zandalari Barricade
struct npc_iot_barricade : public NullCreatureAI
{
    npc_iot_barricade(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        NullCreatureAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }
};

class npc_iot_person : public CreatureScript
{
public:
    npc_iot_person() : CreatureScript("npc_iot_person") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetGossipMenuId(), true);

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance && instance->GetData(DATA_READY))
            AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "We are ready.", GOSSIP_SENDER_MAIN, ActionReady);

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
                instance->SetData(DATA_READY, 1);

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetIOTAI<StoryPersonAI>(creature);
    }

private:
    static uint32 const ActionReady = GOSSIP_ACTION_INFO_DEF + 1;
    static uint32 const ActionLeave = GOSSIP_ACTION_INFO_DEF + 2;
};
}

void AddSC_isle_of_thunder_story()
{
    using namespace IsleOfThunder;

    new npc_iot_person();
    RegisterIOTCreatureAI(npc_iot_lieutenant);
    RegisterIOTCreatureAI(npc_iot_barricade);
}
