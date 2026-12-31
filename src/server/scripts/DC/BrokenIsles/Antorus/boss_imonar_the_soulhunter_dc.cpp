/*
 * Antorus, the Burning Throne - Imonar the Soulhunter
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/AntorusTheBurningThrone/boss_imonar.cpp at 9fa16d1ff).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_antorus_imonar                creature 124158
 *   spell_antorus_sleep_canister       spell 255029
 *   spell_antorus_look                 spell 247388, 247641, 247932, 247962, 248094, 248321, 255472
 *
 * He fights on one end of a bridge. At 66 and at 33 percent he flies to the other end, mines the bridge behind him and
 * channels Conflagration there until somebody interrupts him: he takes no damage, the raid burns, and he grows
 * stronger.
 *
 * DC deltas vs LegionCore:
 *   * Conflagration also ends by itself: a few seconds after half of the raid stands around him, at the latest after
 *     40 seconds. An interrupt ends it at once.
 *   * Bots do not look for a way between mines. In a raid that is mostly bots there are fewer of them, and whoever is
 *     still on the wrong side 20 seconds after he has landed is brought over.
 *   * His rockets hit only those who are not on his platform (Legion: everybody as soon as one player is missing).
 *   * Bleeding and burning of his mines and bombs last 10 seconds on a bot; Slumber Gas 3 seconds.
 *   * The Mythic form (five phases, its own order of abilities) is not ported. The time limit is ours: 10 minutes.
 */

#include "antorus_dc.h"
#include "MoveSpline.h"

using namespace Antorus;
using namespace DCAntorus;

namespace
{
enum ImonarSpells
{
    SPELL_BERSERK               = 26662,        // stock
    SPELL_INFERNAL_ROCKETS      = 248252,

    // On the first platform
    SPELL_SHOCK_LANCE           = 247367,
    SPELL_ELECTRIFY_DAMAGE      = 247542,
    SPELL_SLEEP_CANISTER_CAST   = 254244,
    SPELL_SLEEP_CANISTER        = 255029,
    SPELL_SLUMBER_GAS           = 247565,
    SPELL_PULSE_GRENADE_CAST    = 247376,
    SPELL_PULSE_GRENADE_THROW   = 247381,
    SPELL_PULSE_GRENADE         = 247397,       // look
    SPELL_PULSE_GRENADE_DAMAGE  = 247388,
    SPELL_SHOCKED               = 250224,

    // On the second platform
    SPELL_SEVER                 = 247687,
    SPELL_SHRAPNEL_BLAST_CAST   = 247923,
    SPELL_SHRAPNEL_MINE         = 247939,       // look
    SPELL_SHRAPNEL_BLAST_RAID   = 255641,
    SPELL_SHRAPNEL_BLAST        = 247932,
    SPELL_CHARGED_BLASTS_CAST   = 248254,
    SPELL_CHARGED_BLASTS_MARK   = 257197,
    SPELL_CHARGED_BLASTS_SHOT   = 247727,
    SPELL_CHARGED_BLASTS        = 247716,
    SPELL_SHIP_ARRIVES          = 251446,       // look

    // Back on the first one
    SPELL_EMPOWERED_SHOCK_LANCE = 250255,
    SPELL_EMPOWERED_ELECTRIFY   = 250257,
    SPELL_EMPOWERED_GRENADE_CAST = 248068,
    SPELL_EMPOWERED_GRENADE     = 250006,       // look
    SPELL_EMPOWERED_GRENADE_DAMAGE = 250007,
    SPELL_EMPOWERED_SHRAPNEL_CAST = 248070,
    SPELL_EMPOWERED_SHRAPNEL_MARK = 248077,
    SPELL_EMPOWERED_SHRAPNEL    = 248094,

    // Over the bridge
    SPELL_JETPACKS              = 248995,       // look
    SPELL_LANDING               = 255472,
    SPELL_CONFLAGRATION         = 248233,
    SPELL_GATHERING_POWER       = 248424,
    SPELL_STASIS_TRAP           = 247637,       // look
    SPELL_STASIS_TRAP_DAMAGE    = 247641,
    SPELL_BLASTWIRE             = 247955,       // look
    SPELL_BLASTWIRE_DAMAGE      = 247962,
    SPELL_SHRAPNEL_ON_BRIDGE    = 247944,       // look
    SPELL_BURNING_ORB           = 248208,       // look
    SPELL_BURNING_ORB_DAMAGE    = 248321
};

enum ImonarTexts
{
    SAY_AGGRO                   = 0,
    SAY_SLEEP_CANISTER          = 2,
    SAY_CHARGED_BLASTS          = 3,
    SAY_EMPOWERED_SHRAPNEL      = 4,
    SAY_SWITCH                  = 5,            // the second crossing: the next number
    SAY_DEATH                   = 9
};

enum ImonarEvents
{
    EVENT_SECOND                = 1,
    EVENT_SWITCH,
    EVENT_SHOCK_LANCE,
    EVENT_SLEEP_CANISTER,
    EVENT_PULSE_GRENADE,
    EVENT_SEVER,
    EVENT_SHRAPNEL_BLAST,
    EVENT_CHARGED_BLASTS,
    EVENT_EMPOWERED_SHOCK_LANCE,
    EVENT_EMPOWERED_GRENADE,
    EVENT_EMPOWERED_SHRAPNEL
};

enum class Stage : uint8
{
    Fight,
    Flight,
    Channel
};

uint32 const NPC_BOMBING_RUN    = 124704;
uint32 const NPC_ARTILLERY      = 124889;

float const PlatformRadius      = 35.0f;
float const FlightSpeed         = 14.0f;

Position const BridgeCenter     = { -10575.00f, 8630.00f, 1871.60f, 0.0f };
Position const Platforms[2] =
{
    { -10574.50f, 8723.30f, 1871.56f, 4.71f }, { -10575.80f, 8538.30f, 1871.53f, 1.53f }
};

std::vector<Position> const Flights[2] =
{
    {
        { -10574.0f, 8676.30f, 1881.11f }, { -10579.6f, 8643.87f, 1881.11f }, { -10578.0f, 8618.08f, 1881.11f },
        { -10574.4f, 8575.49f, 1881.11f }, { -10574.1f, 8545.04f, 1881.11f }, { -10575.3f, 8533.70f, 1871.54f }
    },
    {
        { -10574.6f, 8575.29f, 1883.22f }, { -10578.9f, 8614.04f, 1883.17f }, { -10574.9f, 8651.76f, 1882.66f },
        { -10574.9f, 8679.75f, 1881.98f }, { -10574.8f, 8704.43f, 1881.15f }, { -10574.6f, 8722.32f, 1871.56f }
    }
};

// Where mines lie on the bridge.
Position const BridgePlaces[] =
{
    { -10582.4f, 8646.32f, 1871.61f }, { -10575.8f, 8590.96f, 1871.61f }, { -10567.6f, 8616.81f, 1871.61f },
    { -10571.4f, 8661.32f, 1871.61f }, { -10582.5f, 8632.59f, 1871.62f }, { -10566.3f, 8636.89f, 1871.62f },
    { -10570.3f, 8573.80f, 1871.61f }, { -10578.4f, 8688.07f, 1871.64f }, { -10577.7f, 8640.29f, 1871.61f },
    { -10575.5f, 8670.15f, 1871.61f }, { -10571.6f, 8598.17f, 1871.62f }, { -10568.8f, 8651.36f, 1872.08f },
    { -10579.7f, 8571.59f, 1871.61f }, { -10577.6f, 8653.33f, 1871.61f }, { -10567.0f, 8592.85f, 1871.62f },
    { -10569.2f, 8607.08f, 1871.62f }, { -10571.9f, 8583.21f, 1871.61f }, { -10575.9f, 8577.62f, 1871.81f },
    { -10579.5f, 8623.18f, 1871.61f }, { -10578.9f, 8676.86f, 1871.62f }, { -10581.3f, 8587.83f, 1871.84f },
    { -10576.4f, 8601.29f, 1871.62f }, { -10573.1f, 8681.39f, 1871.78f }, { -10572.4f, 8623.89f, 1871.61f },
    { -10567.3f, 8629.06f, 1871.61f }, { -10579.6f, 8662.10f, 1871.62f }, { -10574.5f, 8610.70f, 1871.61f },
    { -10582.8f, 8608.17f, 1871.62f }, { -10583.6f, 8673.48f, 1872.07f }, { -10570.5f, 8644.59f, 1871.61f },
    { -10571.5f, 8686.99f, 1871.64f }, { -10568.8f, 8669.25f, 1871.62f }, { -10574.1f, 8634.14f, 1871.61f },
    { -10583.4f, 8602.47f, 1871.62f }, { -10575.9f, 8617.28f, 1871.61f }, { -10575.7f, 8629.85f, 1871.61f },
    { -10583.0f, 8595.97f, 1871.62f }
};

// From where the burning orbs roll down the bridge: from his end to the other one.
Position const OrbPlaces[2][3] =
{
    { { -10565.9f, 8709.79f, 1872.07f }, { -10583.9f, 8710.04f, 1872.07f }, { -10574.8f, 8710.02f, 1871.84f } },
    { { -10584.5f, 8556.20f, 1871.96f }, { -10575.1f, 8555.80f, 1871.74f }, { -10565.6f, 8555.97f, 1871.94f } }
};

Position const SmallShipPlaces[] =
{
    { -10627.9f, 8495.83f, 1878.13f, 0.64f }, { -10625.3f, 8535.34f, 1878.15f, 0.01f },
    { -10621.7f, 8571.31f, 1878.13f, 5.63f }, { -10538.6f, 8499.77f, 1878.13f, 2.35f },
    { -10531.3f, 8555.84f, 1878.13f, 3.56f }
};

Position const BigShipPlaces[2] =
{
    { -10533.5f, 8757.92f, 1892.45f, 4.14f }, { -10616.6f, 8708.64f, 1904.49f, 0.57f }
};

// What goes off under whoever comes near.
struct MineKind
{
    uint32 look;
    uint32 damage;
    float radius;
    int32 botHealthPct;
};

MineKind const Grenade          = { SPELL_PULSE_GRENADE, SPELL_PULSE_GRENADE_DAMAGE, 3.0f, 12 };
MineKind const Stasis           = { SPELL_STASIS_TRAP, SPELL_STASIS_TRAP_DAMAGE, 3.0f, 10 };
MineKind const Shrapnel         = { SPELL_SHRAPNEL_MINE, SPELL_SHRAPNEL_BLAST, 4.0f, 10 };
MineKind const Blastwire        = { SPELL_BLASTWIRE, SPELL_BLASTWIRE_DAMAGE, 2.0f, 8 };
MineKind const BridgeShrapnel   = { SPELL_SHRAPNEL_ON_BRIDGE, SPELL_SHRAPNEL_BLAST, 4.0f, 10 };
MineKind const BurningOrb       = { SPELL_BURNING_ORB, SPELL_BURNING_ORB_DAMAGE, 5.0f, 12 };
}

// 124158 - Imonar the Soulhunter
struct boss_antorus_imonar : public AntorusBossAI
{
    boss_antorus_imonar(Creature* creature) : AntorusBossAI(creature, DATA_IMONAR, BridgeCenter, 150.0f) { }

    void Reset() override
    {
        AntorusBossAI::Reset();
        _mines.clear();
        _carriers.clear();
        _stage = Stage::Fight;
        _platform = 0;
        _crossings = 0;
        _mineTimer = 0;
        _isBerserk = false;
        me->SetDisableGravity(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // From the far platform he would run home over the bridge.
        me->GetMotionMaster()->Clear();
        me->SetDisableGravity(false);
        Position home = me->GetHomePosition();
        me->NearTeleportTo(home);
        AntorusBossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        AntorusBossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        StartPhase();
    }

    void JustDied(Unit* killer) override
    {
        AntorusBossAI::JustDied(killer);
        me->SetDisableGravity(false);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        AntorusBossAI::DamageTaken(attacker, damage, type, school);
        // On his way and while he gathers power hardly anything reaches him.
        if (_stage != Stage::Fight)
            damage /= 20;
        else if (_crossings < 2 && me->HealthBelowPctDamaged(66 - 33 * _crossings, damage))
            events.RescheduleEvent(EVENT_SWITCH, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunFight(diff))
            return;

        _mineTimer += diff;
        if (_mineTimer >= 500)
        {
            _mineTimer = 0;
            CheckMines();
        }

        switch (_stage)
        {
            case Stage::Fight:
                RunEvents();
                if (_stage == Stage::Fight && !me->HasUnitState(UNIT_STATE_CASTING))
                    DoMeleeAttackIfReady();
                break;
            case Stage::Flight:
                if (me->movespline->Finalized())
                    Land();
                break;
            case Stage::Channel:
                UpdateChannel(diff);
                break;
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SECOND:
                events.Repeat(1s);
                EverySecond();
                break;
            case EVENT_SWITCH:
                Switch();
                break;
            case EVENT_SHOCK_LANCE:
                DoCastVictim(SPELL_SHOCK_LANCE);
                events.Repeat(5s);
                break;
            case EVENT_SLEEP_CANISTER:
                SleepCanister();
                events.Repeat(12s);
                break;
            case EVENT_PULSE_GRENADE:
                PulseGrenades();
                events.Repeat(17s);
                break;
            case EVENT_SEVER:
                DoCastVictim(SPELL_SEVER);
                events.Repeat(7s);
                break;
            case EVENT_SHRAPNEL_BLAST:
                ShrapnelMines();
                events.Repeat(14s);
                break;
            case EVENT_CHARGED_BLASTS:
                ChargedBlasts();
                events.Repeat(20s);
                break;
            case EVENT_EMPOWERED_SHOCK_LANCE:
                DoCastVictim(SPELL_EMPOWERED_SHOCK_LANCE);
                events.Repeat(10s);
                break;
            case EVENT_EMPOWERED_GRENADE:
                EmpoweredGrenades();
                events.Repeat(27s);
                break;
            case EVENT_EMPOWERED_SHRAPNEL:
                EmpoweredShrapnel();
                events.Repeat(22s);
                break;
            default:
                break;
        }
    }

protected:
    void CleanUp() override
    {
        _carriers.clear();
        for (uint32 aura : { SPELL_INFERNAL_ROCKETS, SPELL_SHOCK_LANCE, SPELL_EMPOWERED_SHOCK_LANCE,
            SPELL_SLEEP_CANISTER, SPELL_SLUMBER_GAS, SPELL_SHOCKED, SPELL_SEVER, SPELL_SHRAPNEL_BLAST,
            SPELL_CHARGED_BLASTS, SPELL_EMPOWERED_GRENADE, SPELL_EMPOWERED_SHRAPNEL, SPELL_STASIS_TRAP_DAMAGE })
            RemoveAuraFromPlayers(me, aura);
    }

private:
    struct Mine
    {
        ObjectGuid mark;
        MineKind const* kind;
    };

    struct Carrier
    {
        ObjectGuid player;
        uint32 seconds;
    };

    bool IsOnPlatform(Unit const* unit) const
    {
        return unit->GetExactDist2d(&Platforms[_platform]) < PlatformRadius;
    }

    // The players on his platform; only they can be aimed at.
    std::vector<Player*> OnPlatform() const { return GetFighters(me->GetMap(), Platforms[_platform], PlatformRadius); }

    std::vector<Player*> PickOnPlatform(std::size_t count) const
    {
        std::vector<Player*> players = OnPlatform();
        Acore::Containers::RandomShuffle(players);
        std::stable_partition(players.begin(), players.end(),
            [this](Player* player) { return player != me->GetVictim() && !IsTank(player); });
        if (players.size() > count)
            players.resize(count);

        return players;
    }

    void StartPhase()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SECOND, 3s);
        switch (_crossings)
        {
            case 0:
                events.ScheduleEvent(EVENT_SHOCK_LANCE, 4s);
                events.ScheduleEvent(EVENT_SLEEP_CANISTER, 6s);
                events.ScheduleEvent(EVENT_PULSE_GRENADE, 15s);
                break;
            case 1:
                events.ScheduleEvent(EVENT_SEVER, 7s);
                events.ScheduleEvent(EVENT_CHARGED_BLASTS, 8s);
                events.ScheduleEvent(EVENT_SHRAPNEL_BLAST, 13s);
                break;
            default:
                events.ScheduleEvent(EVENT_EMPOWERED_SHOCK_LANCE, 5s);
                events.ScheduleEvent(EVENT_EMPOWERED_GRENADE, 6s);
                events.ScheduleEvent(EVENT_EMPOWERED_SHRAPNEL, 16s);
                break;
        }
    }

    void EverySecond()
    {
        uint32 const second = _fightTime / IN_MILLISECONDS;
        RelieveTank(me, SPELL_SHOCK_LANCE, 3, 50.0f);
        RelieveTank(me, SPELL_EMPOWERED_SHOCK_LANCE, 3, 50.0f);
        RelieveTank(me, SPELL_SEVER, 3, 50.0f);
        if (second % 3 == 0)
            Electrify(SPELL_SHOCK_LANCE, SPELL_ELECTRIFY_DAMAGE);
        if (second % 4 == 0)
            Electrify(SPELL_EMPOWERED_SHOCK_LANCE, SPELL_EMPOWERED_ELECTRIFY);
        if (second % 2 == 0)
        {
            PulseCarriers();
            Rockets();
        }

        if (!_isBerserk && IsTimeUp(10 * MINUTE * IN_MILLISECONDS))
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }
    }

    // Whoever carries his lance shocks others: one for each time it was hit.
    void Electrify(uint32 lance, uint32 damage)
    {
        uint32 count = 0;
        for (Player* player : OnPlatform())
            if (Aura const* aura = GetAuraFor(player, lance))
                count += aura->GetStackAmount();

        if (!count)
            return;

        for (Player* player : PickOnPlatform(std::min<uint32>(count, 5)))
            if (!HasAuraFor(player, lance))
                StrikeWith(me, player, damage);
    }

    void Rockets()
    {
        for (Player* player : Fighters())
        {
            if (IsOnPlatform(player))
                continue;

            StrikeSparing(me, player, SPELL_INFERNAL_ROCKETS, 10);
            if (!IsBot(player))
                me->AddAura(SpellFor(me, SPELL_INFERNAL_ROCKETS), player);
            else if (urand(0, 2) == 0)
                BringTo(player, Platforms[_platform], 8.0f);
        }
    }

    // Sleeps until it is dispelled or wakes; then the gas puts those around to sleep (spell_antorus_sleep_canister).
    void SleepCanister()
    {
        DoCastSelf(SPELL_SLEEP_CANISTER_CAST);
        DCPandaria::SayIfText(me, SAY_SLEEP_CANISTER);
        for (Player* player : PickOnPlatform(1))
        {
            me->Whisper("A Sleep Canister hits you. It ends with gas for all around you!", LANG_UNIVERSAL, player,
                true);
            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_SLEEP_CANISTER), player))
                if (IsBot(player))
                {
                    aura->SetMaxDuration(8000);
                    aura->SetDuration(8000);
                }
        }
    }

    Creature* LayMine(Position const& place, MineKind const& kind, Milliseconds time, Milliseconds arming)
    {
        Creature* mark = PlaceMark(me, place, time, kind.look);
        if (!mark)
            return nullptr;

        KeepLook(mark, kind.look, time);
        ObjectGuid const guid = mark->GetGUID();
        MineKind const* const type = &kind;
        scheduler.Schedule(arming, [this, guid, type](TaskContext /*context*/) { _mines.push_back({ guid, type }); });
        return mark;
    }

    void PulseGrenades()
    {
        DoCastSelf(SPELL_PULSE_GRENADE_CAST);
        for (Player* player : PickOnPlatform(3))
        {
            Position const place = player->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_PULSE_GRENADE_THROW,
                true);
            LayMine(place, Grenade, 32s, 2500ms);
        }
    }

    void ShrapnelMines()
    {
        DoCastSelf(SPELL_SHRAPNEL_BLAST_CAST);
        for (Player* player : PickOnPlatform(2))
        {
            LayMine(player->GetPosition(), Shrapnel, 1min, 3s);
            for (Player* victim : OnPlatform())
                StrikeWith(me, victim, SPELL_SHRAPNEL_BLAST_RAID);
        }
    }

    void Explode(Creature* mark, MineKind const& kind)
    {
        Position const place = mark->GetPosition();
        // The picture; the damage is the script's (spell_antorus_look).
        mark->CastSpell(mark, SpellFor(me, kind.damage), true);
        bool const isForAll = kind.damage == SPELL_BLASTWIRE_DAMAGE;
        for (Player* player : isForAll ? Fighters() : GetFighters(me->GetMap(), place, kind.radius + 0.5f))
        {
            StrikeSparing(me, player, kind.damage, kind.botHealthPct);
            switch (kind.damage)
            {
                case SPELL_PULSE_GRENADE_DAMAGE:
                    PushFrom(place, player, 6.0f, 11.0f);
                    if (IsHeroic())
                        me->AddAura(SpellFor(me, SPELL_SHOCKED), player);
                    break;
                case SPELL_STASIS_TRAP_DAMAGE:
                case SPELL_SHRAPNEL_BLAST:
                    Burden(player, kind.damage, kind.damage == SPELL_STASIS_TRAP_DAMAGE ? 2000 : 10000);
                    break;
                case SPELL_BURNING_ORB_DAMAGE:
                    Burden(player, kind.damage, 3000);
                    break;
                default:
                    break;
            }
        }
        mark->DespawnOrUnsummon();
    }

    // The lasting part of a hit: a bot, which walks into everything, has it for a shorter time.
    void Burden(Player* player, uint32 spellId, int32 botTime)
    {
        if (!player->IsAlive())
            return;

        if (Aura* aura = me->AddAura(SpellFor(me, spellId), player))
            if (IsBot(player) && aura->GetDuration() > botTime)
            {
                aura->SetMaxDuration(botTime);
                aura->SetDuration(botTime);
            }
    }

    void CheckMines()
    {
        // A copy: whoever explodes may end the fight and with it the list.
        std::vector<Mine> const mines = _mines;
        std::vector<ObjectGuid> gone;
        for (Mine const& mine : mines)
        {
            Creature* mark = me->GetMap()->GetCreature(mine.mark);
            if (!mark)
            {
                gone.push_back(mine.mark);
                continue;
            }

            for (Player* player : GetFighters(me->GetMap(), mark->GetPosition(), mine.kind->radius))
                if (std::abs(player->GetPositionZ() - mark->GetPositionZ()) < 5.0f)
                {
                    gone.push_back(mine.mark);
                    Explode(mark, *mine.kind);
                    break;
                }
        }

        std::erase_if(_mines, [&gone](Mine const& mine)
            { return std::find(gone.begin(), gone.end(), mine.mark) != gone.end(); });
    }

    // Two ships; each follows one player and shoots along the line to where that player is at the end.
    void ChargedBlasts()
    {
        DoCastSelf(SPELL_CHARGED_BLASTS_CAST);
        DCPandaria::SayIfText(me, SAY_CHARGED_BLASTS);
        std::vector<Position> places(std::begin(SmallShipPlaces), std::end(SmallShipPlaces));
        Acore::Containers::RandomShuffle(places);
        std::vector<Player*> const targets = PickOnPlatform(2);
        for (std::size_t i = 0; i < targets.size(); ++i)
        {
            Creature* ship = me->SummonCreature(NPC_BOMBING_RUN, places[i], TEMPSUMMON_TIMED_DESPAWN, 12000);
            if (!ship)
                continue;

            MakeProp(ship);
            ship->SetDisableGravity(true);
            ShowLook(ship, SPELL_SHIP_ARRIVES);
            ObjectGuid const guid = ship->GetGUID();
            MarkThen(targets[i], SPELL_CHARGED_BLASTS_MARK, 7500ms, [this, guid](Player* target)
            {
                Creature* ship = me->GetMap()->GetCreature(guid);
                if (!ship)
                    return;

                FaceNow(ship, target);
                ship->CastSpell(target, SPELL_CHARGED_BLASTS_SHOT, true);
                float const angle = ship->GetAngle(target);
                for (Player* player : Fighters())
                    if (DistanceToRay(ship->GetPosition(), angle, player->GetPosition()) < 5.0f)
                    {
                        StrikeSparing(me, player, SPELL_CHARGED_BLASTS, 25);
                        Burden(player, SPELL_CHARGED_BLASTS, 6000);
                    }
            });
        }
    }

    // Two players whose grenades go off every other second, until he dies. They hurt only those beside them.
    void EmpoweredGrenades()
    {
        DoCastSelf(SPELL_EMPOWERED_GRENADE_CAST);
        for (Player* player : PickOnPlatform(2))
        {
            if (Aura* aura = me->AddAura(SpellFor(me, SPELL_EMPOWERED_GRENADE), player))
                if (IsMostlyBots(me->GetMap()))
                {
                    aura->SetMaxDuration(10000);
                    aura->SetDuration(10000);
                }
            _carriers.push_back({ player->GetGUID(), 0 });
        }
    }

    void PulseCarriers()
    {
        std::erase_if(_carriers, [this](Carrier const& carrier)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, carrier.player);
            return !player || !player->IsAlive() || !HasAuraFor(player, SPELL_EMPOWERED_GRENADE);
        });
        std::vector<Carrier> const carriers = _carriers;
        std::vector<ObjectGuid> hurt;
        for (Carrier const& carrier : carriers)
            if (Player* player = ObjectAccessor::GetPlayer(*me, carrier.player))
                for (Player* other : GetFighters(me->GetMap(), player->GetPosition(), 5.0f))
                    if (other != player && std::find(hurt.begin(), hurt.end(), other->GetGUID()) == hurt.end())
                    {
                        hurt.push_back(other->GetGUID());
                        StrikeSparing(me, other, SPELL_EMPOWERED_GRENADE_DAMAGE, 4);
                    }
    }

    // A big ship bombards the platform: three salvos, one bomb near each player.
    void EmpoweredShrapnel()
    {
        DoCastSelf(SPELL_EMPOWERED_SHRAPNEL_CAST);
        DCPandaria::SayIfText(me, SAY_EMPOWERED_SHRAPNEL);
        if (Creature* ship = me->SummonCreature(NPC_ARTILLERY, BigShipPlaces[urand(0, 1)], TEMPSUMMON_TIMED_DESPAWN,
            12000))
        {
            MakeProp(ship);
            ship->SetDisableGravity(true);
            ShowLook(ship, SPELL_SHIP_ARRIVES);
        }

        for (uint8 i = 0; i < 3; ++i)
            scheduler.Schedule(Milliseconds(2500 + 2000 * i), [this](TaskContext /*context*/)
            {
                if (_stage != Stage::Fight)
                    return;

                for (Player* player : OnPlatform())
                    Bomb(PointFrom(player->GetPosition(), frand(0.0f, 6.0f), RandomAngle()));
            });
    }

    void Bomb(Position const& place)
    {
        MarkTarget(me, place, 2s, SPELL_EMPOWERED_SHRAPNEL_MARK);
        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            for (Player* player : GetFighters(me->GetMap(), place, 3.0f))
            {
                // A salvo comes down all at once, one bomb for each player. A bot, which does not step aside, is hit by
                // one of them, however many stand around it.
                Aura const* last = IsBot(player) ? GetAuraFor(player, SPELL_EMPOWERED_SHRAPNEL) : nullptr;
                if (last && last->GetDuration() > 5000)
                    continue;

                StrikeSparing(me, player, SPELL_EMPOWERED_SHRAPNEL, 10);
                Burden(player, SPELL_EMPOWERED_SHRAPNEL, 6000);
                // Legion's lasts until the end of the fight.
                if (Aura* aura = GetAuraFor(player, SPELL_EMPOWERED_SHRAPNEL))
                    if (aura->GetDuration() > 20000)
                    {
                        aura->SetMaxDuration(20000);
                        aura->SetDuration(20000);
                    }
            }
        });
    }

    // Over to the other end of the bridge. Behind him mines fall on it.
    void Switch()
    {
        if (_crossings >= 2)
            return;

        DCPandaria::SayIfText(me, SAY_SWITCH + _crossings);
        _stage = Stage::Flight;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        for (Mine const& mine : _mines)
            if (Creature* mark = me->GetMap()->GetCreature(mine.mark))
                mark->DespawnOrUnsummon();
        _mines.clear();

        ShowLook(me, SPELL_JETPACKS);
        me->SetDisableGravity(true);
        Movement::PointsArray points;
        points.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (Position const& point : Flights[_platform])
            points.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        me->SetWalk(false);
        me->SetSpeed(MOVE_RUN, FlightSpeed / baseMoveSpeed[MOVE_RUN], true);
        me->GetMotionMaster()->MoveSplinePath(&points);

        MineTheBridge();
    }

    void MineTheBridge()
    {
        std::vector<Position> places(std::begin(BridgePlaces), std::end(BridgePlaces));
        Acore::Containers::RandomResize(places, IsMostlyBots(me->GetMap()) ? 8 : 24);
        float const start = me->GetPositionY();
        bool const isFirst = !_crossings;
        for (std::size_t i = 0; i < places.size(); ++i)
        {
            Position const place = places[i];
            bool const isOdd = i % 2 != 0;
            Milliseconds const when(uint32(std::abs(place.GetPositionY() - start) / FlightSpeed * IN_MILLISECONDS));
            scheduler.Schedule(when, [this, place, isOdd, isFirst](TaskContext /*context*/)
            {
                MineKind const& kind = isFirst ? (isOdd ? Stasis : Grenade) : (isOdd ? Blastwire : BridgeShrapnel);
                LayMine(place, kind, 90s, 1500ms);
            });
        }
    }

    void Land()
    {
        _platform = 1 - _platform;
        ++_crossings;
        _stage = Stage::Channel;
        _channelTime = 0;
        _gatherTimer = 0;
        _orbTimer = 0;
        _nearTime = 0;
        HideLook(me, SPELL_JETPACKS);
        me->GetMotionMaster()->Clear();
        me->SetDisableGravity(false);
        me->SetSpeed(MOVE_RUN, me->GetCreatureTemplate()->speed_run, true);
        // However his flight ended: the rest of the fight is there.
        Position place = Platforms[_platform];
        if (me->GetExactDist(&place) > 15.0f)
            me->NearTeleportTo(place);
        me->SetFacingTo(Platforms[_platform].GetOrientation());
        DoCastSelf(SPELL_LANDING, true);
        SetInterruptible(me, true);
        DoCastSelf(SPELL_CONFLAGRATION);
    }

    // He takes no damage and everybody burns, until he is interrupted or the raid has caught up with him.
    void UpdateChannel(uint32 diff)
    {
        _channelTime += diff;
        _gatherTimer += diff;
        _orbTimer += diff;
        if (_gatherTimer >= (IsHeroic() ? 3000u : 4000u))
        {
            _gatherTimer = 0;
            DoCastSelf(SPELL_GATHERING_POWER, true);
        }

        if (IsHeroic() && _orbTimer >= 3000)
        {
            _orbTimer = 0;
            RollOrb();
        }

        std::vector<Player*> const fighters = Fighters();
        std::size_t const here = std::count_if(fighters.begin(), fighters.end(),
            [this](Player* player) { return IsOnPlatform(player); });
        if (here * 2 >= fighters.size())
            _nearTime += diff;

        if (_channelTime > 20 * IN_MILLISECONDS)
            for (Player* player : fighters)
                if (IsBot(player) && !IsOnPlatform(player))
                    BringTo(player, Platforms[_platform], 8.0f);

        bool const isInterrupted = _channelTime > 500 && !me->HasUnitState(UNIT_STATE_CASTING);
        if (!isInterrupted && _nearTime < 6 * IN_MILLISECONDS && _channelTime < 40 * IN_MILLISECONDS)
            return;

        me->InterruptNonMeleeSpells(false);
        SetInterruptible(me, false);
        me->RemoveAurasDueToSpell(SpellFor(me, SPELL_CONFLAGRATION));
        _stage = Stage::Fight;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = SelectTarget(SelectTargetMethod::MaxThreat, 0, PlatformRadius, true))
            AttackStart(victim);
        StartPhase();
    }

    // Heroic: a burning ball that rolls from his end of the bridge to the other one.
    void RollOrb()
    {
        Position const from = OrbPlaces[_platform][urand(0, 2)];
        Creature* orb = LayMine(from, BurningOrb, 25s, 500ms);
        if (!orb)
            return;

        orb->SetWalk(false);
        orb->SetSpeed(MOVE_RUN, 6.0f / baseMoveSpeed[MOVE_RUN], true);
        orb->GetMotionMaster()->MovePoint(0, from.GetPositionX(), _platform ? 8700.0f : 8565.0f, 1871.8f,
            FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
    }

    std::vector<Mine> _mines;
    std::vector<Carrier> _carriers;
    Stage _stage = Stage::Fight;
    uint8 _platform = 0;
    uint8 _crossings = 0;
    uint32 _mineTimer = 0;
    uint32 _channelTime = 0;
    uint32 _gatherTimer = 0;
    uint32 _orbTimer = 0;
    uint32 _nearTime = 0;
    bool _isBerserk = false;
};

// 255029 - Sleep Canister: whoever wakes from it leaves gas for the others within its radius.
class spell_antorus_sleep_canister : public AuraScript
{
    PrepareAuraScript(spell_antorus_sleep_canister);

    void AfterRemove(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode const mode = GetTargetApplication()->GetRemoveMode();
        if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || !caster->IsAlive())
            return;

        float const radius = caster->GetMap()->IsHeroic() ? 10.0f : 7.0f;
        for (Player* player : GetFighters(target->GetMap(), target->GetPosition(), radius))
        {
            if (player == target)
                continue;

            if (Aura* aura = caster->AddAura(SpellFor(caster, SPELL_SLUMBER_GAS), player))
                if (IsBot(player))
                {
                    aura->SetMaxDuration(3000);
                    aura->SetDuration(3000);
                }
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_antorus_sleep_canister::AfterRemove, EFFECT_0,
            SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_imonar_the_soulhunter_dc()
{
    RegisterAntorusCreatureAI(boss_antorus_imonar);
    RegisterSpellScript(spell_antorus_sleep_canister);
}
