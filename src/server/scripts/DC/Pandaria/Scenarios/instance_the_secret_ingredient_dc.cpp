/*
 * The Secret Ingredient (map 1157) instance script.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (instance_secret_ingridient.cpp and secret_ingridient.cpp of
 * src/server/scripts/Pandaria/Scenarios/SecretIngridient at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   instance_the_secret_ingredient     map 1157
 *
 * Three stages, and nobody fights:
 *   The lesson         Sungshin Ironpaw explains the stand with one guest.
 *   Noodle Time        fifteen guests want to be served, some of them eat two bowls.
 *   The evening rush   fifteen more, and some are in a hurry.
 *
 * A guest takes a free seat, orders the soup that goes with the outfit and waits. A click on a noodle cart cooks its
 * soup, the bowl is an aura of the player, and walking up to a guest who wants it hands it over.
 *
 * DC deltas vs LoA:
 *   * The player walks on foot. In MoP the stand is a vehicle with action buttons, a soup is put on it and clicked
 *     again, and the guests are sent from a queue to their seats by a click each.
 *   * Lin Chao-Wei serves a guest when no player has served one for forty seconds, so the shift ends without anybody
 *     who clicks: playerbots do not.
 *   * The bonus goal is twenty soups in a row without a guest who leaves (MoP: 30,000 points).
 *   * MoP's shift is over after some minutes, whatever was sold.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "GameObject.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "pandaria_scenario.h"
#include "the_secret_ingredient_dc.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <vector>

using namespace SecretIngredient;

namespace
{
enum Texts
{
    // Sungshin
    SAY_WELCOME                 = 0,
    SAY_ONCE_SEATED             = 4,
    SAY_MAKE_SOUP               = 5,
    SAY_BRING_SOUP              = 6,
    SAY_EXCELLENT               = 7,
    SAY_TIP_OUTFIT              = 8,
    SAY_TIP_HUNGRY              = 9,
    SAY_TIP_IMPATIENT           = 10,
    SAY_GET_OUT_THERE           = 11,
    SAY_WELL_DONE               = 12,
    SAY_CALL_LIN                = 13,

    // The guests
    SAY_APPETITE                = 0,
    SAY_RUMOUR                  = 1,            // 72916 only
    SAY_ORDER                   = 2,
    SAY_THANKS                  = 3,
    SAY_WRONG_SOUP              = 4,
    SAY_LEAVES                  = 5,

    // Lin
    SAY_SERVES                  = 0
};

enum WorldStates
{
    WORLD_STATE_STAGE_LESSON    = 9940,
    WORLD_STATE_STAGE_SHIFT     = 9941,
    WORLD_STATE_FINISHED        = 9942,
    WORLD_STATE_SERVED          = 9943,         // of 15
    WORLD_STATE_ROW             = 9944,
    WORLD_STATE_ORDERS          = 9945,         // and the next two, one for each soup
    WORLD_STATE_STAGE_RUSH      = 9948
};

enum Events
{
    EVENT_WELCOME               = 1,
    EVENT_FIRST_GUEST,
    EVENT_EXPLAIN_SOUP,
    EVENT_TIP_OUTFIT,
    EVENT_GET_OUT_THERE,
    EVENT_OPEN,
    EVENT_NEXT_GUEST
};

enum PersistentData
{
    PERSISTENT_SERVED           = 1,
    PERSISTENT_BONUS,
    PERSISTENT_COUNT
};

struct Soup
{
    uint32 Carry;
    uint32 Eat;
    uint32 Bowl;
};

// In the order of the carts
std::array<Soup, 3> const Soups =
{{
    { SPELL_CARRY_NOODLE,       SPELL_EAT_NOODLE,       GO_BOWL_NOODLE       },
    { SPELL_CARRY_DRAGONS_NEST, SPELL_EAT_DRAGONS_NEST, GO_BOWL_DRAGONS_NEST },
    { SPELL_CARRY_TREASURES,    SPELL_EAT_TREASURES,    GO_BOWL_TREASURES    }
}};

uint32 const SoupNoodle = 0;

enum class Mood : uint8
{
    Normal,
    Impatient,
    Hungry                                      // eats two bowls
};

// The outfit tells the soup: scholars, merchants, farmhands
uint32 const GuestEntries[][3] =
{
    { NPC_SCHOLAR,           NPC_MERCHANT,           NPC_FARMHAND           },
    { NPC_IMPATIENT_SCHOLAR, NPC_IMPATIENT_MERCHANT, NPC_IMPATIENT_FARMHAND },
    { NPC_HUNGRY_SCHOLAR,    NPC_HUNGRY_MERCHANT,    NPC_HUNGRY_FARMHAND    }
};

struct Seat
{
    Position Stool;                             // looks at the table
    Position Before;                            // on the open side, from where a guest sits down and Lin serves
    Position Bowl;                              // on the table
};

Seat const Seats[] =
{
    { { -263.69f, 601.90f, 167.55f, 4.466f }, { -263.5f, 603.9f, 167.6f, 4.6f }, { -263.92f, 600.98f, 168.82f, 0.0f } },
    { { -257.28f, 602.90f, 167.55f, 4.447f }, { -257.1f, 604.9f, 167.6f, 4.6f }, { -257.52f, 601.98f, 168.82f, 0.0f } },
    { { -258.41f, 597.52f, 167.55f, 4.479f }, { -258.2f, 599.2f, 167.6f, 4.6f }, { -258.63f, 596.60f, 168.82f, 0.0f } },
    { { -252.59f, 598.72f, 167.55f, 4.496f }, { -252.3f, 600.7f, 167.6f, 4.6f }, { -252.79f, 597.79f, 168.82f, 0.0f } }
};

Position const PlayersStart = { -260.2f, 590.5f, 167.7f, 1.4f };
Position const GuestsCome = { -231.36f, 610.79f, 166.9f, 3.1f };
Position const GuestsPassBy = { -267.76f, 603.08f, 167.6f, 3.7f };
Position const GuestsGo = { -277.31f, 597.38f, 167.6f, 3.7f };
Position const LinWaits = { -252.5f, 588.8f, 167.6f, 1.57f };

uint32 const GuestsWanted = 15;                 // in each of the two shifts
uint32 const RowWanted = 20;
float const ServeRange = 4.0f;
float const LinServeRange = 3.0f;
float const WrongSoupRange = 3.0f;
float const SignHeight = 3.2f;                  // over the seat
uint32 const StepInterval = 500;

uint32 const Patience = 35 * IN_MILLISECONDS;
uint32 const PatienceInRush = 30 * IN_MILLISECONDS;
uint32 const ShortPatience = 20 * IN_MILLISECONDS;
uint32 const GettingRestless = 10 * IN_MILLISECONDS;
uint32 const Meal = 10 * IN_MILLISECONDS;
uint32 const LongestWalk = 25 * IN_MILLISECONDS;
uint32 const LinStepsIn = 40 * IN_MILLISECONDS;         // without a soup from a player
uint32 const LinStepsInLesson = 60 * IN_MILLISECONDS;
uint32 const LinLongestWalk = 12 * IN_MILLISECONDS;

enum class GuestState : uint8
{
    Coming,
    SittingDown,
    Waiting,
    Eating,
    Going,
    Gone
};

struct Guest
{
    ObjectGuid Guid;
    std::size_t SeatIndex;
    uint32 SoupIndex;
    Mood Temper;
    GuestState State = GuestState::Coming;
    uint32 Time = LongestWalk;                  // until the state ends by itself
    bool IsPatient = false;                     // the guest of the lesson has all the time in the world
    bool WantsMore = false;
    bool IsRestless = false;
    uint32 GrumblePause = 0;
    ObjectGuid Bowl;                            // over the head or on the table
};
}

class instance_the_secret_ingredient : public InstanceMapScript
{
public:
    instance_the_secret_ingredient() : InstanceMapScript(SISScriptName, MapSecretIngredient) { }

    struct instance_the_secret_ingredient_InstanceMapScript : public DCPandaria::ScenarioInstance
    {
        instance_the_secret_ingredient_InstanceMapScript(Map* map) : ScenarioInstance(map,
            {
                { WORLD_STATE_STAGE_LESSON, "Learn to run the noodle stand!"                                       },
                { WORLD_STATE_STAGE_SHIFT,
                    "Noodle Time! Click a noodle cart to cook and walk up to the customer who ordered that soup."  },
                { WORLD_STATE_STAGE_RUSH,   "The evening rush! Some customers are in a hurry."                     },
                { WORLD_STATE_FINISHED,     "The secret ingredient is in you!"                                     }
            }, NPC_CREDIT_SCENARIO, PlayersStart)
        {
            SetHeaders(DataHeader);
            SetPersistentDataCount(PERSISTENT_COUNT);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            ScenarioInstance::OnCreatureCreate(creature);
            if (creature->GetEntry() == NPC_SUNGSHIN)
                _sungshin = creature->GetGUID();
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            return type == DATA_SUNGSHIN ? _sungshin : ScenarioInstance::GetGuidData(type);
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_OPEN:
                    return GetStage() == STAGE_LESSON ? 1 : 0;
                case DATA_CARTS:
                    return IsFinished() ? 0 : 1;
                default:
                    return ScenarioInstance::GetData(type);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type == DATA_OPEN)
                OpenStand();
            else
                ScenarioInstance::SetData(type, data);
        }

        void Update(uint32 diff) override
        {
            ScenarioInstance::Update(diff);

            // The guests wait for a player who comes back.
            if (!GetAnyPlayer())
                return;

            if (!_hasBegun)
                Begin();

            _events.Update(diff);
            while (uint32 const eventId = _events.ExecuteEvent())
                ExecuteEvent(eventId);

            _stepTime += diff;
            if (_stepTime < StepInterval)
                return;

            UpdateGuests(_stepTime);
            if (!IsFinished())
            {
                HandOverSoups();
                UpdateLin(_stepTime);
            }

            _stepTime = 0;
        }

    protected:
        void ReadSaveDataMore(std::istringstream& data) override
        {
            ScenarioInstance::ReadSaveDataMore(data);
            ShowWorldState(WORLD_STATE_SERVED, IsFinished() ? 0 : GetPersistentData(PERSISTENT_SERVED));
        }

    private:
        bool IsShift() const { return GetStage() == STAGE_SHIFT || GetStage() == STAGE_RUSH; }

        void SungshinSays(uint8 text)
        {
            DCPandaria::SayIfText(instance->GetCreature(_sungshin), text);
        }

        // The first player of a new copy, or of one that was loaded again: the guests are not saved.
        void Begin()
        {
            _hasBegun = true;
            if (IsFinished())
                return;

            if (TempSummon* lin = instance->SummonCreature(NPC_LIN_CHAO_WEI, LinWaits))
                _lin = lin->GetGUID();

            if (GetStage() == STAGE_LESSON)
                _events.ScheduleEvent(EVENT_WELCOME, 4s);
            else
                _events.ScheduleEvent(EVENT_NEXT_GUEST, 4s);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_WELCOME:
                    SungshinSays(SAY_WELCOME);
                    _events.ScheduleEvent(EVENT_FIRST_GUEST, 6s);
                    break;
                case EVENT_FIRST_GUEST:
                    InviteGuest(SoupNoodle, Mood::Normal, true);
                    _events.ScheduleEvent(EVENT_OPEN, 3min);        // if anything goes wrong with that guest
                    break;
                case EVENT_EXPLAIN_SOUP:
                    SungshinSays(SAY_MAKE_SOUP);
                    Announce("Click the noodle cart with the sign of the plain bowl to cook a Noodle Soup.");
                    break;
                case EVENT_TIP_OUTFIT:
                    SungshinSays(SAY_TIP_OUTFIT);
                    _events.ScheduleEvent(EVENT_GET_OUT_THERE, 7s);
                    break;
                case EVENT_GET_OUT_THERE:
                    SungshinSays(SAY_GET_OUT_THERE);
                    _events.ScheduleEvent(EVENT_OPEN, 3s);
                    break;
                case EVENT_OPEN:
                    OpenStand();
                    break;
                case EVENT_NEXT_GUEST:
                    InviteNextGuest();
                    break;
                default:
                    break;
            }
        }

        // ---------------------------------------------------------------------------------- the lesson

        void OpenStand()
        {
            if (GetStage() != STAGE_LESSON)
                return;

            StartStage(STAGE_SHIFT);
            _events.Reset();
            _events.ScheduleEvent(EVENT_NEXT_GUEST, 2s);

            // The guest of the lesson stays.
            for (Guest& guest : _guests)
                if (guest.State == GuestState::Waiting && guest.IsPatient)
                    LetWait(guest);
                else
                    guest.IsPatient = false;
        }

        // ---------------------------------------------------------------------------------- the guests

        void InviteNextGuest()
        {
            if (!IsShift())
                return;

            bool const isRush = GetStage() == STAGE_RUSH;
            uint32 const served = GetPersistentData(PERSISTENT_SERVED);
            _events.ScheduleEvent(EVENT_NEXT_GUEST, isRush ? 5s : served < GuestsWanted / 2 ? 9s : 7s);

            // The first ones are easy.
            Mood mood = Mood::Normal;
            if (++_invited > 3)
            {
                uint32 const roll = urand(0, 99);
                if (roll < 30)
                    mood = Mood::Hungry;
                else if (isRush && roll < 65)
                    mood = Mood::Impatient;
            }

            // Not more of one soup than of the others
            std::array<uint32, 3> seated = { };
            for (Guest const& guest : _guests)
                if (guest.State < GuestState::Going)
                    ++seated[guest.SoupIndex];

            uint32 soup = urand(0, 2);
            for (uint32 i = 0; i < seated.size(); ++i)
                if (seated[i] < seated[soup])
                    soup = i;

            if (!InviteGuest(soup, mood, false))
                return;

            // What Sungshin has not told in the lesson
            if (mood == Mood::Hungry && !_toldHungry)
            {
                _toldHungry = true;
                SungshinSays(SAY_TIP_HUNGRY);
            }
        }

        // False if every seat is taken
        bool InviteGuest(uint32 soup, Mood mood, bool isPatient)
        {
            std::vector<std::size_t> freeSeats;
            for (std::size_t i = 0; i < std::size(Seats); ++i)
                if (std::none_of(_guests.begin(), _guests.end(),
                    [i](Guest const& guest) { return guest.SeatIndex == i && guest.State < GuestState::Going; }))
                    freeSeats.push_back(i);

            if (freeSeats.empty())
                return false;

            uint32 const entry = GuestEntries[std::size_t(mood)][soup] + urand(0, 1);
            TempSummon* creature = instance->SummonCreature(entry, GuestsCome);
            if (!creature)
                return false;

            Guest guest;
            guest.Guid = creature->GetGUID();
            guest.SeatIndex = freeSeats[urand(0, uint32(freeSeats.size()) - 1)];
            guest.SoupIndex = soup;
            guest.Temper = mood;
            guest.IsPatient = isPatient;
            guest.WantsMore = mood == Mood::Hungry;
            creature->GetMotionMaster()->MovePoint(0, Seats[guest.SeatIndex].Before);
            _guests.push_back(guest);
            return true;
        }

        void UpdateGuests(uint32 diff)
        {
            for (Guest& guest : _guests)
            {
                Creature* creature = instance->GetCreature(guest.Guid);
                if (!creature)
                {
                    TakeBowl(guest);
                    guest.State = GuestState::Gone;
                    continue;
                }

                bool const isLate = guest.Time <= diff;
                guest.Time -= std::min(diff, guest.Time);
                guest.GrumblePause -= std::min(diff, guest.GrumblePause);
                Seat const& seat = Seats[guest.SeatIndex];
                switch (guest.State)
                {
                    case GuestState::Coming:
                        if (isLate || creature->GetExactDist2d(&seat.Before) < 1.0f)
                        {
                            guest.State = GuestState::SittingDown;
                            guest.Time = 3 * IN_MILLISECONDS;
                            creature->GetMotionMaster()->MovePoint(0, seat.Stool, FORCED_MOVEMENT_NONE, 0.0f, false);
                        }
                        break;
                    case GuestState::SittingDown:
                        if (isLate || creature->GetExactDist2d(&seat.Stool) < 0.2f)
                            SitDown(guest, creature);
                        break;
                    case GuestState::Waiting:
                        UpdateWaiting(guest, creature, isLate);
                        break;
                    case GuestState::Eating:
                        if (isLate)
                            FinishBowl(guest, creature);
                        break;
                    case GuestState::Going:
                        if (creature->GetExactDist2d(&GuestsPassBy) < 1.5f)
                            creature->GetMotionMaster()->MovePoint(0, GuestsGo);

                        if (isLate || creature->GetExactDist2d(&GuestsGo) < 1.5f)
                        {
                            creature->DespawnOrUnsummon();
                            guest.State = GuestState::Gone;
                        }
                        break;
                    default:
                        break;
                }
            }

            std::erase_if(_guests, [](Guest const& guest) { return guest.State == GuestState::Gone; });
            ShowOrders();
        }

        void SitDown(Guest& guest, Creature* creature)
        {
            Position const& stool = Seats[guest.SeatIndex].Stool;
            creature->GetMotionMaster()->Clear();
            creature->GetMotionMaster()->MoveIdle();
            creature->NearTeleportTo(stool.GetPositionX(), stool.GetPositionY(), stool.GetPositionZ(),
                stool.GetOrientation());
            creature->SetStandState(UNIT_STAND_STATE_SIT_MEDIUM_CHAIR);
            if (IsFinished())
            {
                Leave(guest, creature);
                return;
            }

            Order(guest, creature);
            if (guest.IsPatient)
            {
                DCPandaria::SayIfText(creature, SAY_RUMOUR, nullptr, 4s);
                SungshinSays(SAY_ONCE_SEATED);
                _events.ScheduleEvent(EVENT_EXPLAIN_SOUP, 8s);
            }
        }

        void Order(Guest& guest, Creature* creature)
        {
            DCPandaria::SayIfText(creature, SAY_ORDER);
            Position sign = Seats[guest.SeatIndex].Stool;
            sign.m_positionZ += SignHeight;
            PutBowl(guest, sign);

            guest.State = GuestState::Waiting;
            if (guest.IsPatient)
                creature->CastSpell(creature, SPELL_WAITING_FOR_FOOD, true);
            else
                LetWait(guest);
        }

        // The aura shows how long he still waits.
        void LetWait(Guest& guest)
        {
            guest.IsPatient = false;
            guest.IsRestless = false;
            guest.Time = guest.Temper == Mood::Impatient ? ShortPatience
                : GetStage() == STAGE_RUSH ? PatienceInRush : Patience;
            Creature* creature = instance->GetCreature(guest.Guid);
            if (!creature)
                return;

            creature->CastSpell(creature, SPELL_WAITING_FOR_FOOD, true);
            if (Aura* aura = creature->GetAura(SPELL_WAITING_FOR_FOOD))
            {
                aura->SetMaxDuration(int32(guest.Time));
                aura->SetDuration(int32(guest.Time));
            }
        }

        void UpdateWaiting(Guest& guest, Creature* creature, bool isLate)
        {
            // or Lin is on the way there
            if (guest.IsPatient || guest.Guid == _linServes)
                return;

            if (isLate)
            {
                DCPandaria::SayIfText(creature, SAY_LEAVES);
                _row = 0;
                ShowWorldState(WORLD_STATE_ROW, _row);
                Leave(guest, creature);
            }
            else if (!guest.IsRestless && guest.Time < GettingRestless)
            {
                guest.IsRestless = true;
                creature->HandleEmoteCommand(EMOTE_ONESHOT_QUESTION);
            }
        }

        void Serve(Guest& guest, Creature* creature)
        {
            Soup const& soup = Soups[guest.SoupIndex];
            DCPandaria::SayIfText(creature, SAY_THANKS);
            creature->RemoveAurasDueToSpell(SPELL_WAITING_FOR_FOOD);
            creature->CastSpell(creature, soup.Eat, true);
            PutBowl(guest, Seats[guest.SeatIndex].Bowl);

            guest.State = GuestState::Eating;
            guest.Time = Meal;
            _withoutSoup = 0;

            if (GetStage() == STAGE_LESSON)
            {
                SungshinSays(SAY_EXCELLENT);
                _events.Reset();
                _events.ScheduleEvent(EVENT_TIP_OUTFIT, 5s);
            }
        }

        void FinishBowl(Guest& guest, Creature* creature)
        {
            TakeBowl(guest);
            if (guest.WantsMore && !IsFinished())
            {
                guest.WantsMore = false;
                DCPandaria::SayIfText(creature, SAY_APPETITE);
                Order(guest, creature);
                return;
            }

            Leave(guest, creature);
            if (!IsShift())
                return;

            uint32 const served = GetPersistentData(PERSISTENT_SERVED) + 1;
            if (served < GuestsWanted)
                CountServed(served);
            else if (GetStage() == STAGE_SHIFT)
            {
                CountServed(0);
                StartStage(STAGE_RUSH);
                SungshinSays(SAY_TIP_IMPATIENT);
            }
            else
            {
                CountServed(served);
                CloseStand();
            }
        }

        void CountServed(uint32 served)
        {
            StorePersistentData(PERSISTENT_SERVED, served);
            ShowWorldState(WORLD_STATE_SERVED, served);
        }

        void Leave(Guest& guest, Creature* creature)
        {
            TakeBowl(guest);
            creature->RemoveAurasDueToSpell(SPELL_WAITING_FOR_FOOD);
            creature->SetStandState(UNIT_STAND_STATE_STAND);
            creature->GetMotionMaster()->MovePoint(0, GuestsPassBy);
            guest.State = GuestState::Going;
            guest.Time = LongestWalk;
        }

        void PutBowl(Guest& guest, Position const& where)
        {
            TakeBowl(guest);
            if (GameObject* bowl = instance->SummonGameObject(Soups[guest.SoupIndex].Bowl, where))
                guest.Bowl = bowl->GetGUID();
        }

        void TakeBowl(Guest& guest)
        {
            if (GameObject* bowl = instance->GetGameObject(guest.Bowl))
                bowl->DespawnOrUnsummon();

            guest.Bowl.Clear();
        }

        void ShowOrders()
        {
            std::array<uint32, 3> orders = { };
            for (Guest const& guest : _guests)
                if (guest.State == GuestState::Waiting)
                    ++orders[guest.SoupIndex];

            for (uint32 i = 0; i < orders.size(); ++i)
                ShowWorldState(WORLD_STATE_ORDERS + i, orders[i]);
        }

        // ---------------------------------------------------------------------------------- the soups

        void HandOverSoups()
        {
            for (auto const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive())
                    continue;

                if (!_toldBringSoup && GetStage() == STAGE_LESSON && player->HasAura(Soups[SoupNoodle].Carry))
                {
                    _toldBringSoup = true;
                    SungshinSays(SAY_BRING_SOUP);
                }

                bool carriesSoup = false;
                bool isServing = false;
                for (uint32 i = 0; i < Soups.size(); ++i)
                {
                    if (!player->HasAura(Soups[i].Carry))
                        continue;

                    carriesSoup = true;
                    Guest* guest = FindGuestWhoWants(player, i);
                    Creature* creature = guest ? instance->GetCreature(guest->Guid) : nullptr;
                    if (!creature)
                        continue;

                    isServing = true;
                    player->RemoveAurasDueToSpell(Soups[i].Carry);
                    Serve(*guest, creature);
                    CountRow();
                }

                if (carriesSoup && !isServing && !player->isMoving())
                    Grumble(player);
            }
        }

        // The one who waits for this soup and has the least time left
        Guest* FindGuestWhoWants(Player const* player, uint32 soup)
        {
            Guest* found = nullptr;
            for (Guest& guest : _guests)
                if (guest.State == GuestState::Waiting && guest.SoupIndex == soup
                    && player->GetExactDist(&Seats[guest.SeatIndex].Stool) < ServeRange
                    && (!found || guest.Time < found->Time))
                    found = &guest;

            return found;
        }

        // Somebody stands there with the wrong soup.
        void Grumble(Player const* player)
        {
            for (Guest& guest : _guests)
            {
                if (guest.State != GuestState::Waiting || guest.GrumblePause
                    || player->GetExactDist(&Seats[guest.SeatIndex].Stool) > WrongSoupRange)
                    continue;

                guest.GrumblePause = 10 * IN_MILLISECONDS;
                DCPandaria::SayIfText(instance->GetCreature(guest.Guid), SAY_WRONG_SOUP);
                return;
            }
        }

        void CountRow()
        {
            if (!IsShift())
                return;

            ++_row;
            ShowWorldState(WORLD_STATE_ROW, _row);
            if (_row < RowWanted || GetPersistentData(PERSISTENT_BONUS))
                return;

            StorePersistentData(PERSISTENT_BONUS, 1);
            Announce("Twenty soups in a row! The bonus is yours.");
        }

        // ---------------------------------------------------------------------------------- Lin Chao-Wei

        void UpdateLin(uint32 diff)
        {
            Creature* lin = instance->GetCreature(_lin);
            if (!_linServes)
            {
                Guest const* waiting = FindLongestWaiting();
                if (!waiting)
                    return;

                _withoutSoup += diff;
                if (_withoutSoup < (GetStage() == STAGE_LESSON ? LinStepsInLesson : LinStepsIn))
                    return;

                _withoutSoup = 0;
                _linTime = 0;
                _linServes = waiting->Guid;
                SungshinSays(SAY_CALL_LIN);
                if (lin)
                {
                    lin->CastSpell(lin, Soups[waiting->SoupIndex].Carry, true);
                    lin->GetMotionMaster()->MovePoint(0, Seats[waiting->SeatIndex].Before);
                }

                return;
            }

            auto const guest = std::find_if(_guests.begin(), _guests.end(),
                [this](Guest const& other) { return other.Guid == _linServes; });
            bool const isStillWaiting = guest != _guests.end() && guest->State == GuestState::Waiting;
            _linTime += diff;
            if (isStillWaiting && lin && _linTime < LinLongestWalk
                && lin->GetExactDist2d(&Seats[guest->SeatIndex].Stool) > LinServeRange)
                return;

            _linServes.Clear();
            if (isStillWaiting)
            {
                DCPandaria::SayIfText(lin, SAY_SERVES);
                guest->WantsMore = false;       // a large bowl for the hungry ones
                if (Creature* creature = instance->GetCreature(guest->Guid))
                    Serve(*guest, creature);
            }

            SendLinBack(lin);
        }

        Guest const* FindLongestWaiting() const
        {
            Guest const* found = nullptr;
            for (Guest const& guest : _guests)
                if (guest.State == GuestState::Waiting && (!found || guest.Time < found->Time))
                    found = &guest;

            return found;
        }

        void SendLinBack(Creature* lin)
        {
            if (!lin)
                return;

            for (Soup const& soup : Soups)
                lin->RemoveAurasDueToSpell(soup.Carry);

            lin->GetMotionMaster()->MovePoint(0, LinWaits);
        }

        // ---------------------------------------------------------------------------------- the end

        void CloseStand()
        {
            _events.Reset();
            _linServes.Clear();
            SendLinBack(instance->GetCreature(_lin));
            SungshinSays(SAY_WELL_DONE);
            FinishScenario();
            ShowWorldState(WORLD_STATE_SERVED, 0);
            ShowWorldState(WORLD_STATE_ROW, 0);

            bool const hasBonus = GetPersistentData(PERSISTENT_BONUS) != 0;
            instance->DoForAllPlayers([hasBonus](Player* player)
            {
                if (player->IsGameMaster())
                    return;

                for (Soup const& soup : Soups)
                    player->RemoveAurasDueToSpell(soup.Carry);

                player->KilledMonsterCredit(NPC_CREDIT_SHIFT);
                if (hasBonus)
                    player->KilledMonsterCredit(NPC_CREDIT_BONUS);
            });

            // Whoever still waits goes home without a word.
            for (Guest& guest : _guests)
                if (guest.State == GuestState::Waiting)
                    if (Creature* creature = instance->GetCreature(guest.Guid))
                        Leave(guest, creature);
        }

        EventMap _events;
        uint32 _stepTime = 0;
        bool _hasBegun = false;

        ObjectGuid _sungshin;
        bool _toldBringSoup = false;
        bool _toldHungry = false;

        std::vector<Guest> _guests;
        uint32 _invited = 0;
        uint32 _row = 0;                        // soups of the players since the last guest who left

        ObjectGuid _lin;
        ObjectGuid _linServes;                  // to whom Lin is on the way
        uint32 _linTime = 0;
        uint32 _withoutSoup = 0;                // since the last soup, while somebody waits
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_the_secret_ingredient_InstanceMapScript(map);
    }
};

void AddSC_instance_the_secret_ingredient()
{
    DCPandaria::AddScenarioGuide({ 64231, MapSecretIngredient, 230,
        "Take us to the noodle stand. (Scenario \"The Secret Ingredient\", 1 to 3 players)",
        PlayersStart, WorldLocation(870, -241.5f, 575.0f, 167.75f, 2.86f), TEAM_NEUTRAL });

    new instance_the_secret_ingredient();
}
