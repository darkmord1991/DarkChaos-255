/*
 * Isle of Thunder (map 1126), story 1: The Assault on Shaol'mara (Alliance) and The Assault on Zeb'tula (Horde).
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/Scenarios/IsleOfThunder at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_iot_arcanital              creatures 69538, 69475
 *   npc_iot_spirit_mask            creature 69476
 *
 * Four stages, the same for both sides, each in its own town:
 *   The ambush         Beastcallers and their raptors fall upon the crash site, three times.
 *   The barricade      The scout leads the way to it; it falls with its defenders.
 *   The beastcaller    Anki and his master Pakutesh, or Kresh the Ripper.
 *   The Arcanital      Mara'kah or Tula'chek, and the masks that keep the barrier up.
 *
 * DC deltas vs LoA:
 *   * The story begins where the scout has crashed. The flight before it is a vehicle ride that playerbots cannot take.
 *   * Pakutesh fights beside his beast, not on its back.
 *   * Hymn of Silence comes from a mask that can be destroyed, instead of a dome to hide in: playerbots do not hide.
 *     While a mask stands the Arcanital takes half the damage.
 */

#include "isle_of_thunder_story_dc.h"
#include "../pandaria_script_helpers.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include <functional>
#include <memory>
#include <vector>

namespace IsleOfThunder
{
namespace
{
enum Stages
{
    STAGE_AMBUSH                = 0,
    STAGE_BARRICADE             = 1,
    STAGE_BEASTCALLER           = 2,
    STAGE_ARCANITAL             = 3
};

enum Creatures
{
    NPC_VEREESA                 = 70041,
    NPC_JAINA                   = 70131,
    NPC_MARAKAH                 = 69538,
    NPC_ELSIA                   = 69485,
    NPC_LORTHEMAR               = 69478,
    NPC_TULACHEK                = 69475,
    NPC_BEASTCALLER             = 70286,
    NPC_RAPTOR                  = 70288,
    NPC_SPIRIT_MASK             = 69476,
    NPC_ZEBTULA_CREDIT          = 873501,
    NPC_SHAOLMARA_CREDIT        = 873502
};

enum Texts
{
    SAY_ARCANITAL_THEY_COME     = 0,
    SAY_ARCANITAL_LEAVES        = 1,
    SAY_ARCANITAL_HOLD          = 2,
    SAY_ARCANITAL_CRUSH         = 3,
    SAY_ARCANITAL_FACE_ME       = 4,            // Tula'chek only
    SAY_ARCANITAL_DEATH         = 5,            // Tula'chek only

    EMOTE_MASK                  = 0
};

enum Spells
{
    SPELL_ARCANITALS_SPARK      = 140324,
    SPELL_WAVES_OF_LIGHT        = 140327,
    SPELL_ARCANITALS_BARRIER    = 140661,
    SPELL_HYMN_OF_SILENCE       = 140315
};

struct Side
{
    uint32 Credit;
    uint32 Scout;
    uint32 Leader;
    uint32 Arcanital;
    uint32 FirstGroup;                          // see AssaultChapter::Groups

    Position Checkpoint;
    Position ScoutStart;
    Position ArcanitalAtAmbush;
    std::vector<StoryEnemy> Ambush;

    std::vector<Position> WayToBarricade;
    Position ArcanitalAtBarricade;
    std::vector<Position> WayToBeastcaller;
    Position ArcanitalAtBeastcaller;
    std::vector<Position> WayToArcanital;
    Position LeaderPlace;

    // Groups of the scout's creature_text
    std::vector<uint8> AfterCrash;
    std::vector<uint8> AfterAmbush;
    uint8 AtBarricade;
    uint8 BarricadeBroken;
    uint8 AtBeastcaller;
    uint8 BeastcallerDead;
    std::vector<uint8> AtTheEnd;
    std::vector<uint8> LeaderWords;
};

Side const AllianceSide =
{
    NPC_SHAOLMARA_CREDIT, NPC_VEREESA, NPC_JAINA, NPC_MARAKAH, 112611,
    { 6509.0f, 5494.0f, 9.4f, 4.2f },
    { 6503.5f, 5488.5f, 11.0f, 0.7f },
    { 6461.4f, 5427.1f, 10.7f, 0.9f },
    {
        { NPC_BEASTCALLER, { 6466.0f, 5437.0f, 10.2f, 0.9f } },
        { NPC_RAPTOR,      { 6469.5f, 5434.0f, 9.8f, 0.9f } },
        { NPC_RAPTOR,      { 6462.5f, 5440.0f, 10.9f, 0.9f } },
        { NPC_BEASTCALLER, { 6511.5f, 5413.0f, 7.8f, 1.6f } },
        { NPC_RAPTOR,      { 6515.0f, 5414.0f, 7.8f, 1.6f } },
        { NPC_RAPTOR,      { 6508.0f, 5414.0f, 7.8f, 1.6f } }
    },
    {
        { 6479.9f, 5463.1f, 13.6f }, { 6455.5f, 5421.9f, 10.4f }, { 6434.5f, 5373.4f, 13.4f },
        { 6392.8f, 5346.3f, 21.4f }, { 6362.0f, 5303.0f, 24.6f, 4.2f }
    },
    { 6326.9f, 5251.0f, 27.7f, 0.79f },
    {
        { 6349.4f, 5277.6f, 25.0f }, { 6322.0f, 5246.2f, 27.9f }, { 6297.2f, 5219.5f, 28.3f },
        { 6288.0f, 5208.0f, 33.0f, 3.9f }
    },
    { 6256.2f, 5179.2f, 31.4f, 0.77f },
    {
        { 6237.4f, 5190.8f, 31.4f }, { 6203.7f, 5203.6f, 21.1f }, { 6161.6f, 5189.2f, 4.2f },
        { 6144.5f, 5152.1f, 0.3f }, { 6147.7f, 5120.0f, 10.5f }, { 6135.4f, 5086.6f, 21.2f },
        { 6135.3f, 5048.2f, 37.0f },
        { 6137.0f, 5024.0f, 37.0f, 4.7f }
    },
    { 6135.7f, 5057.5f, 36.9f, 4.72f },
    { 9, 10 }, { 11, 12 }, 13, 14, 15, 16, { 17, 18 }, { 3, 4, 5 }
};

Side const HordeSide =
{
    NPC_ZEBTULA_CREDIT, NPC_ELSIA, NPC_LORTHEMAR, NPC_TULACHEK, 112616,
    { 6743.0f, 5825.0f, 10.9f, 1.3f },
    { 6748.0f, 5831.0f, 7.4f, 4.1f },
    { 6777.6f, 5918.9f, 5.9f, 4.5f },
    {
        { NPC_BEASTCALLER, { 6770.0f, 5899.7f, 6.0f, 4.4f } },
        { NPC_RAPTOR,      { 6773.5f, 5899.0f, 6.0f, 4.4f } },
        { NPC_RAPTOR,      { 6766.5f, 5901.0f, 6.2f, 4.4f } },
        { NPC_BEASTCALLER, { 6733.0f, 5903.0f, 5.6f, 4.8f } },
        { NPC_RAPTOR,      { 6736.0f, 5901.0f, 5.7f, 4.8f } },
        { NPC_RAPTOR,      { 6730.0f, 5901.0f, 5.6f, 4.8f } }
    },
    {
        { 6762.7f, 5879.1f, 7.7f }, { 6779.8f, 5939.6f, 7.1f }, { 6807.8f, 5996.6f, 8.5f }, { 6845.0f, 6018.8f, 14.2f },
        { 6899.0f, 6018.9f, 10.6f }, { 6918.0f, 6033.0f, 8.8f, 0.4f }
    },
    { 6961.0f, 6046.5f, 12.0f, 3.4f },
    {
        { 6935.9f, 6041.0f, 8.4f }, { 6976.0f, 6052.1f, 11.8f }, { 7008.4f, 6064.5f, 13.1f },
        { 7030.0f, 6059.0f, 20.2f, 6.0f }
    },
    { 7066.0f, 6047.0f, 18.0f, 3.0f },
    {
        { 7067.7f, 6043.4f, 17.8f }, { 7067.5f, 6064.1f, 18.5f }, { 7074.3f, 6105.1f, 11.2f },
        { 7082.7f, 6154.7f, 13.0f }, { 7092.0f, 6192.0f, 5.8f }, { 7112.3f, 6228.4f, 12.5f },
        { 7141.9f, 6257.1f, 25.0f },
        { 7164.0f, 6277.0f, 15.0f, 0.8f }
    },
    { 7186.0f, 6312.0f, 13.3f, 4.0f },
    { 8, 9 }, { 11, 12 }, 13, 14, 15, 16, { 18, 19 }, { 0, 1, 2 }
};

Seconds const AmbushIn = 14s;
uint32 const Ambushes = 3;
}

class AssaultChapter : public StoryChapter
{
public:
    AssaultChapter(StoryInstance& story, bool isHorde)
        : StoryChapter(story, isHorde), _side(isHorde ? HordeSide : AllianceSide), _ambushes(0)
    {
    }

    void Open() override
    {
        _story.SetStory(
            {
                { WORLD_STATE_ASSAULT,      "They were waiting for us. Beat off the ambush!"                    },
                { WORLD_STATE_ASSAULT + 1,  "The entrance of the town is barricaded. Break it down!"            },
                { WORLD_STATE_ASSAULT + 2,  "A beastcaller of the Zandalari stands in the way!"                 },
                { WORLD_STATE_ASSAULT + 3,  "Defeat the Arcanital and break the spirit barrier!"                },
                { WORLD_STATE_FINISHED,     "The shield is down. The town is ours!"                             }
            }, _side.Credit, _side.Checkpoint);

        for (uint32 i = 0; i < GroupCount; ++i)
            _story.SpawnGroup(_side.FirstGroup + i);
    }

    void OnStage(uint32 stage) override
    {
        switch (stage)
        {
            case STAGE_AMBUSH:
                _ambushes = 0;
                PlaceScout(_side.ScoutStart);
                Speak(_side.Scout, _side.AfterCrash, 3s, 4s);
                _story.StartCountdown(WORLD_STATE_STARTS_IN, AmbushIn, [this]
                {
                    _story.ShowSpeaker(_side.Arcanital, _side.ArcanitalAtAmbush, SAY_ARCANITAL_THEY_COME);
                    Ambush();
                });
                break;
            case STAGE_BARRICADE:
                _story.SetCheckpoint(_side.WayToBarricade[1]);
                Speak(_side.Scout, _side.AfterAmbush, 2s, 5s);
                Lead(_side.WayToBarricade, "The barricade", [this]
                {
                    _story.Talk(_side.Scout, _side.AtBarricade);
                    _story.ShowSpeaker(_side.Arcanital, _side.ArcanitalAtBarricade, SAY_ARCANITAL_HOLD);
                    SetScoutFighting(true);
                });
                break;
            case STAGE_BEASTCALLER:
                _story.SetCheckpoint(_side.WayToBarricade.back());
                _story.Talk(_side.Scout, _side.BarricadeBroken);
                Lead(_side.WayToBeastcaller, "The beastcaller", [this]
                {
                    _story.ShowSpeaker(_side.Arcanital, _side.ArcanitalAtBeastcaller, SAY_ARCANITAL_CRUSH);
                    _story.Say({ { 4s, _side.Scout, _side.AtBeastcaller } });
                });
                break;
            case STAGE_ARCANITAL:
                _story.SetCheckpoint(_side.WayToBeastcaller.back());
                _story.Talk(_side.Scout, _side.BeastcallerDead);
                Lead(_side.WayToArcanital, "The Arcanital", nullptr);
                break;
            default:
                break;
        }
    }

    void OnLook(uint32 stage) override
    {
        switch (stage)
        {
            case STAGE_AMBUSH:
            {
                if (!_ambushes)
                    break;

                uint32 const left = _story.CountSummoned();
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT,
                    left + (Ambushes - _ambushes) * uint32(_side.Ambush.size()));
                if (left)
                    break;

                if (_ambushes < Ambushes)
                {
                    Ambush();
                    break;
                }

                _story.ShowSpeaker(_side.Arcanital, _side.ArcanitalAtAmbush, SAY_ARCANITAL_LEAVES, 4s);
                _story.Advance();
                break;
            }
            case STAGE_BARRICADE:
                if (IsBeaten(GROUP_DEFENDERS))
                {
                    _story.KillGroup(_side.FirstGroup + GROUP_BARRICADE);
                    _story.Advance();
                }
                break;
            case STAGE_BEASTCALLER:
                if (IsBeaten(GROUP_BEASTCALLER))
                    _story.Advance();
                break;
            case STAGE_ARCANITAL:
                _story.ShowWorldState(WORLD_STATE_ENEMIES_LEFT, 0);
                if (_story.GetBossState(DATA_LAST_BOSS) == DONE)
                {
                    _story.Complete();
                    Speak(_side.Scout, _side.AtTheEnd, 3s, 5s);
                    _story.Schedule(12s, [this]
                    {
                        _story.SummonPerson(_side.Leader, _side.LeaderPlace);
                        Speak(_side.Leader, _side.LeaderWords, 1s, 6s);
                    });
                }
                break;
            default:
                break;
        }
    }

private:
    enum Groups
    {
        GROUP_PEOPLE            = 0,
        GROUP_BARRICADE,
        GROUP_DEFENDERS,
        GROUP_BEASTCALLER,
        GROUP_TOWN,                             // the Arcanital and all who stand along the way
        GroupCount
    };

    void Ambush()
    {
        ++_ambushes;
        _story.SummonEnemies(_side.Ambush);
        SetScoutFighting(true);
    }

    bool IsBeaten(Groups group)
    {
        return !_story.WatchGroup(_side.FirstGroup + group);
    }

    void Speak(uint32 speaker, std::vector<uint8> const& texts, Milliseconds first, Milliseconds then)
    {
        std::vector<StoryLine> lines;
        for (uint8 const text : texts)
            lines.push_back({ lines.empty() ? first : then, speaker, text });

        _story.Say(lines);
    }

    void PlaceScout(Position const& where)
    {
        if (StoryPersonAI* scout = GetPersonAI(_story, _side.Scout))
            scout->Place(where);
    }

    void SetScoutFighting(bool isFighting)
    {
        if (StoryPersonAI* scout = GetPersonAI(_story, _side.Scout))
            scout->SetFighting(isFighting);
    }

    void Lead(std::vector<Position> const& way, char const* goal, std::function<void()> const& then)
    {
        _story.ShowWay({ way.back() }, goal);
        if (StoryPersonAI* scout = GetPersonAI(_story, _side.Scout))
            scout->Walk(way, true, then);
    }

    Side const& _side;
    uint32 _ambushes;
};

std::unique_ptr<StoryChapter> CreateAssaultChapter(StoryInstance& story, bool isHorde)
{
    return std::make_unique<AssaultChapter>(story, isHorde);
}

// 69538 - Arcanital Mara'kah, 69475 - Arcanital Tula'chek
struct npc_iot_arcanital : public BossAI
{
    enum Events
    {
        EVENT_SPARK                 = 1,
        EVENT_WAVES,
        EVENT_MASK
    };

    npc_iot_arcanital(Creature* creature) : BossAI(creature, DATA_LAST_BOSS) { }

    // The one who only shows himself for a line (ShowSpeaker) must not begin the encounter anew.
    void Reset() override
    {
        if (me->GetSpawnId())
            BossAI::Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_ARCANITAL_FACE_ME, who);
        events.ScheduleEvent(EVENT_SPARK, 3s, 5s);
        events.ScheduleEvent(EVENT_WAVES, 7s);
        events.ScheduleEvent(EVENT_MASK, 14s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SPARK:
                DoCastRandomTarget(SPELL_ARCANITALS_SPARK, 0, 30.0f);
                events.ScheduleEvent(EVENT_SPARK, 6s, 9s);
                break;
            case EVENT_WAVES:
                DoCastVictim(SPELL_WAVES_OF_LIGHT);
                events.ScheduleEvent(EVENT_WAVES, 12s, 15s);
                break;
            case EVENT_MASK:
                CallMask();
                events.ScheduleEvent(EVENT_MASK, 28s);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        BossAI::SummonedCreatureDies(summon, killer);
        DropBarrier(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        BossAI::SummonedCreatureDespawn(summon);
        DropBarrier(summon);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, SAY_ARCANITAL_DEATH, killer);
        BossAI::JustDied(killer);
    }

private:
    // Nobody has to destroy it: it goes by itself after a while.
    void CallMask()
    {
        Position const place = me->GetNearPosition(8.0f, frand(1.8f, 4.5f));
        if (me->SummonCreature(NPC_SPIRIT_MASK, place, TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, MaskStays))
            DoCastSelf(SPELL_ARCANITALS_BARRIER, true);
    }

    void DropBarrier(Creature const* summon)
    {
        if (summon->GetEntry() == NPC_SPIRIT_MASK)
            me->RemoveAurasDueToSpell(SPELL_ARCANITALS_BARRIER);
    }

    static uint32 const MaskStays = 20 * IN_MILLISECONDS;
};

// 69476 - Spirit Mask
struct npc_iot_spirit_mask : public StoryFighterAI
{
    enum Events
    {
        EVENT_HYMN                  = 1
    };

    npc_iot_spirit_mask(Creature* creature) : StoryFighterAI(creature) { }

    void InitializeAI() override
    {
        StoryFighterAI::InitializeAI();
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(EMOTE_MASK);
        _events.ScheduleEvent(EVENT_HYMN, 1500ms);
    }

    void ExecuteEvent(uint32 /*eventId*/) override
    {
        DoCastSelf(SPELL_HYMN_OF_SILENCE);
        _events.ScheduleEvent(EVENT_HYMN, 11s);
    }
};
}

void AddSC_isle_of_thunder_assault()
{
    using namespace IsleOfThunder;

    RegisterIOTCreatureAI(npc_iot_arcanital);
    RegisterIOTCreatureAI(npc_iot_spirit_mask);
}
