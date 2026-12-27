/*
 * Dark Chaos - half/half test of the performance rules (DC.Perf.HalfTest)
 *
 * Some rules save work by looking less often: a creature that only bots see
 * waits between its updates, a chase between bots and creatures looks for a new
 * path in steps, and so on. To find out if such a rule changes the fights, the
 * test switches it off for one half of the bots or creature types and compares
 * both halves (dc_bench_fight) from the same server at the same time. The halves
 * are drawn again every hour: some bots are always better than others, so each
 * bot must be in both halves over the day.
 */

#ifndef DC_HALF_TEST_H
#define DC_HALF_TEST_H

#include "Config.h"
#include "Define.h"
#include "GameTime.h"
#include "Log.h"

namespace DarkChaos
{
    // The bits of DC.Perf.HalfTest
    enum class HalfTestRule : uint32
    {
        BotSeenCreatureWait = 0x01, // by creature entry: DC.Perf.BotSeenCreatureUpdateMs
        ChaseStep           = 0x02, // by creature entry or bot guid of the chaser: a new path only every 200 ms
        SettledAuras        = 0x04, // by player guid: no regular look at auras that can't change
        BotSightRefresh     = 0x08, // by bot guid: the list of seen objects is renewed after a fifth of the sight range
        BotTerrainSearch    = 0x10, // by bot guid: zone and floor are searched once per 4 yards
        BotFollowerRepath   = 0x20, // by bot guid: a bot's pet looks for a new path every 400 ms at most
        BotSecondTick       = 0x40, // by bot guid: DC.Perf.BotEverySecondTick
        CreatureLook        = 0x80, // by creature entry: DC.Perf.CreatureLookDistance
        // by bot guid: a hunter or warlock bot gets a lost pet back before it pulls and during a fight (mod-playerbots,
        // DCPetRules). Not for the pets of real players
        BotPetRestore       = 0x100,
        // by bot guid of the owner: how a pet moves (DC/PetMovement.h). The pets of real players always have it
        PetMovement         = 0x200,
        // by bot guid of the owner: a bot's pet is fed (DC/Pets/dc_pet_feeding.cpp). While this is under test, the bonus of
        // a bot's pet ends with the hour
        BotPetFood          = 0x400
    };

    // Seconds between two draws, counted in unix time
    constexpr int64 HALF_TEST_PERIOD = 3600;

    // Half of the ids, another half for each rule and each period, so that several rules can be tested together. The
    // evaluation of the test uses the same numbers: do not change them.
    constexpr bool IsInHalfWithoutRule(HalfTestRule rule, uint32 id, uint32 period)
    {
        uint32 hash = (id + period * 0xC2B2AE3Du) ^ (static_cast<uint32>(rule) * 0x9E3779B9u);
        hash ^= hash >> 16;
        hash *= 0x85EBCA6Bu;
        hash ^= hash >> 13;
        hash *= 0xC2B2AE35u;
        hash ^= hash >> 16;
        return (hash & 1) != 0;
    }

    // Read one time: a change needs a restart
    inline uint32 GetHalfTestRules()
    {
        static uint32 const rules = []()
        {
            uint32 const value = sConfigMgr->GetOption<uint32>("DC.Perf.HalfTest", 0);
            if (value)
                LOG_INFO("server.loading", "DC.Perf.HalfTest = {}: these rules are off for one half", value);

            return value;
        }();

        return rules;
    }

    // True: the rule is under test and this creature entry or player guid is now in the half without it. The answer can
    // change from one tick to the next, so a rule must not keep a state that is wrong after the change.
    inline bool IsRuleOff(HalfTestRule rule, uint32 id)
    {
        if (!(GetHalfTestRules() & static_cast<uint32>(rule)))
            return false;

        return IsInHalfWithoutRule(rule, id, static_cast<uint32>(GameTime::GetGameTime().count() / HALF_TEST_PERIOD));
    }
}

#endif
