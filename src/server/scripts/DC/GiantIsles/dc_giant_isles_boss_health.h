/*
 * Giant Isles world bosses: max health by head count.
 *
 * Oondasta, Thok and Nalak are open-world bosses fought by anything from a
 * party to a server-wide zerg, so one fixed health pool is wrong for most
 * pulls. Following Ascension CoA's world bosses (boss_world_coa.cpp
 * ApplyWorldHealth), max health becomes
 *
 *     per-player health x clamp(players within the radius, min, max)
 *
 * Per-player health is DC.WorldBoss.HeadcountHealth.PerPlayer.<Boss>, else
 * the shared .PerPlayer, else the boss's own health (template, rank rate)
 * divided by .ReferencePlayers, so by default a pull of ReferencePlayers
 * players gets exactly the health the boss has without this.
 *
 *  - Counted: players within the radius in the boss's phase, alive, not GMs
 *    or spectators (Acore::AnyPlayerInObjectRangeCheck). Bots are players.
 *  - At engage the count starts over. In combat it is redone every
 *    .RecountSeconds and only ever goes up: players who join raise the
 *    health, players who die or leave do not lower it, so dying never makes
 *    the boss easier.
 *  - Health percent is kept on every change, so the 75/50/25 announcements
 *    and Thok's 30% frenzy fire where they did.
 *  - The player damage requirement for loot (Creature::
 *    IsDamageEnoughForLootingAndReward) is scaled with max health, the same
 *    as RaidFlex does; a boss raised to several times its spawn health would
 *    otherwise still need only half its spawn health from players, and one
 *    lowered below half could never be damaged enough.
 *  - Reset (evade) puts the boss's own health back. If anything else
 *    rewrote the health base in between (respawn runs SelectLevel), that
 *    value stands and becomes the new reference.
 *
 * Config is read once per pull at engage, so a .reload config applies from
 * the next pull and the in-combat recount reads no config.
 */

#ifndef DC_GIANT_ISLES_BOSS_HEALTH_H
#define DC_GIANT_ISLES_BOSS_HEALTH_H

#include "CellImpl.h"
#include "Config.h"
#include "Creature.h"
#include "Duration.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Log.h"
#include "Player.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <list>
#include <string>
#include <utility>

namespace DCGiantIsles
{
    class HeadcountHealth
    {
    public:
        // bossKey names the per-boss config key: DC.WorldBoss.HeadcountHealth.PerPlayer.<bossKey>.
        explicit HeadcountHealth(std::string bossKey) : _bossKey(std::move(bossKey)) { }

        // At engage: reads this pull's config and counts from scratch.
        void OnEngage(Creature* me)
        {
            LoadSettings();
            _headcount = 0;

            if (!_settings.enabled)
            {
                Restore(me);
                return;
            }

            Apply(me, CountPlayers(me));
        }

        // In combat: a higher count raises the health, a lower one is ignored.
        void OnRecount(Creature* me)
        {
            if (!IsActive())
                return;

            uint32 const players = CountPlayers(me);
            if (Clamp(players) > _headcount)
                Apply(me, players);
        }

        // On reset: the boss's own health back, keeping the percent.
        void Restore(Creature* me)
        {
            if (_scaled && IsStillOurs(me))
                Write(me, _naturalBase, _naturalCreateHealth);

            _scaled = false;
            _headcount = 0;
        }

        // True when this pull is scaled and wants the periodic recount.
        [[nodiscard]] bool IsActive() const { return _settings.enabled && _scaled && _settings.recountSeconds; }
        [[nodiscard]] Milliseconds RecountInterval() const { return Seconds(_settings.recountSeconds); }

    private:
        struct Settings
        {
            bool enabled = false;
            uint32 perPlayer = 0;        // 0 = the boss's own health / referencePlayers
            uint32 referencePlayers = 10;
            uint32 minPlayers = 5;
            uint32 maxPlayers = 40;
            float radius = 100.0f;
            uint32 recountSeconds = 10;  // 0 = count at engage only
        };

        static constexpr float MIN_RADIUS = 10.0f;
        static constexpr float MAX_RADIUS = 250.0f;   // the visibility distance cap; the search walks grid cells

        void LoadSettings()
        {
            std::string const prefix = "DC.WorldBoss.HeadcountHealth.";

            _settings.enabled = sConfigMgr->GetOption<bool>(prefix + "Enable", true);

            uint32 const shared = sConfigMgr->GetOption<uint32>(prefix + "PerPlayer", 0);
            uint32 const own = sConfigMgr->GetOption<uint32>(prefix + "PerPlayer." + _bossKey, 0);
            _settings.perPlayer = own ? own : shared;

            _settings.referencePlayers = std::max<uint32>(1, sConfigMgr->GetOption<uint32>(prefix + "ReferencePlayers",
                10));
            _settings.minPlayers = std::max<uint32>(1, sConfigMgr->GetOption<uint32>(prefix + "MinPlayers", 5));
            _settings.maxPlayers = std::max(_settings.minPlayers, sConfigMgr->GetOption<uint32>(prefix + "MaxPlayers",
                40));
            _settings.radius = std::clamp(sConfigMgr->GetOption<float>(prefix + "Radius", 100.0f), MIN_RADIUS,
                MAX_RADIUS);
            _settings.recountSeconds = sConfigMgr->GetOption<uint32>(prefix + "RecountSeconds", 10);
        }

        [[nodiscard]] uint32 Clamp(uint32 players) const
        {
            return std::clamp(players, _settings.minPlayers, _settings.maxPlayers);
        }

        [[nodiscard]] uint32 CountPlayers(Creature* me) const
        {
            std::list<Player*> players;
            Acore::AnyPlayerInObjectRangeCheck check(me, _settings.radius, true, true);
            Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(me, players, check);
            Cell::VisitObjects(me, searcher, _settings.radius);
            return uint32(players.size());
        }

        [[nodiscard]] static bool NearlyEqual(float a, float b)
        {
            return std::fabs(a - b) <= std::max(1.0f, std::fabs(b) * 1e-5f);
        }

        [[nodiscard]] bool IsStillOurs(Creature* me) const
        {
            return NearlyEqual(me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE), _appliedBase);
        }

        void Apply(Creature* me, uint32 players)
        {
            // First pull, or the base was rewritten since (respawn): what is there now is the boss's own health.
            if (!_scaled || !IsStillOurs(me))
            {
                _naturalBase = me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
                _naturalCreateHealth = me->GetCreateHealth();
                _scaled = false;
            }

            if (_naturalBase < 1.0f)
                return;

            double const perPlayer = _settings.perPlayer ? double(_settings.perPlayer)
                : double(_naturalBase) / double(_settings.referencePlayers);
            uint32 const clamped = Clamp(players);

            // The health fields are uint32 and the stat system works in float: stay well inside both.
            double const cap = double(std::numeric_limits<int32>::max());
            double const base = std::clamp(perPlayer * clamped, 1.0, cap);
            double const createHealth = std::clamp(double(_naturalCreateHealth) * base / double(_naturalBase), 1.0,
                cap);

            uint32 const oldMax = me->GetMaxHealth();
            Write(me, float(base), uint32(createHealth));

            _appliedBase = me->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
            _headcount = clamped;
            _scaled = true;

            LOG_DEBUG("scripts.dc", "GiantIsles: {} ({}) {} players within {:.0f} yd (clamped {}), {:.0f} a player, "
                "max health {} -> {}", me->GetName(), me->GetEntry(), players, _settings.radius, clamped, perPlayer,
                oldMax, me->GetMaxHealth());
        }

        static void Write(Creature* me, float base, uint32 createHealth)
        {
            uint32 const oldMax = me->GetMaxHealth();
            float const pct = oldMax ? me->GetHealthPct() : 100.0f;

            me->SetCreateHealth(createHealth);
            me->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, base);
            me->UpdateMaxHealth();

            uint32 const newMax = me->GetMaxHealth();
            if (me->IsAlive() && newMax)
            {
                // llround, not lround: long is 32 bits on Windows.
                long long const health = std::llround(double(newMax) * double(pct) / 100.0);
                me->SetHealth(uint32(std::clamp<long long>(health, 1, newMax)));
            }

            me->ScalePlayerDamageReq(oldMax, newMax);
        }

        std::string _bossKey;
        Settings _settings;
        float _naturalBase = 0.0f;
        uint32 _naturalCreateHealth = 0;
        float _appliedBase = 0.0f;
        uint32 _headcount = 0;
        bool _scaled = false;
    };
}

#endif
