/*
 * Dark Chaos - what a player takes along to another layer (MapLayerBelongings.h)
 */

#include "MapLayerBelongings.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"
#include "PetDefines.h"
#include "Player.h"
#include "Totem.h"
#include "TotemPackets.h"
#include "Vehicle.h"
#include <algorithm>
#include <unordered_set>

namespace DarkChaos::MapLayer
{
    namespace
    {
        // As near as the corpses whose loot is waited for
        constexpr float SUMMON_RANGE = 50.0f;

        template<class Check>
        bool HasNearby(Player const* player, Check&& check)
        {
            VisibleWorldObjectsMap const* objects = player->GetObjectVisibilityContainer().GetVisibleWorldObjectsMap();
            return objects && std::any_of(objects->begin(), objects->end(), [player, &check](auto const& entry)
            {
                return entry.second->IsWithinDist(player, SUMMON_RANGE) && check(entry.second);
            });
        }

        // An untouched object that can be made anew. A bobber, a ritual or the flag of a duel belongs to something that
        // holds the player anyway, and a chest that was opened would be full again.
        bool CanTake(GameObject const* object)
        {
            switch (object->GetGoType())
            {
                case GAMEOBJECT_TYPE_FISHINGNODE:
                case GAMEOBJECT_TYPE_SUMMONING_RITUAL:
                case GAMEOBJECT_TYPE_DUEL_ARBITER:
                case GAMEOBJECT_TYPE_FLAGSTAND:
                case GAMEOBJECT_TYPE_FLAGDROP:
                case GAMEOBJECT_TYPE_TRANSPORT:
                case GAMEOBJECT_TYPE_MO_TRANSPORT:
                    return false;
                default:
                    break;
            }

            LootState const state = object->getLootState();
            return !object->GetSpawnId() && (state == GO_NOT_READY || state == GO_READY) &&
                (!object->GetRespawnTime() || object->GetRespawnTime() > GameTime::GetGameTime().count());
        }

        bool CanTake(TempSummon const* summon)
        {
            // The view of the player would jump to a new Sentry Totem.
            if (summon->IsPet() || !summon->IsAlive() || summon->IsInCombat() || summon->GetCharmerGUID() ||
                summon->GetVehicle() || summon->HasUnitTypeMask(UNIT_MASK_PUPPET) ||
                summon->GetEntry() == SENTRY_TOTEM_ENTRY || summon->GetSummonType() == TEMPSUMMON_DESPAWNED)
                return false;

            if (summon->GetVehicleKit() && summon->GetVehicleKit()->IsVehicleInUse())
                return false;

            // Made for a rider, who has left it
            return !summon->m_Properties || summon->m_Properties->Category != SUMMON_CATEGORY_VEHICLE;
        }

        bool IsCompanion(TempSummon const* summon)
        {
            return summon->HasUnitTypeMask(UNIT_MASK_MINION) && !summon->IsGuardian() && !summon->IsTotem();
        }

        // A client that loses sight of a totem of its player answers that the slot is empty, and the server then takes
        // away what stands in that slot, which is the new one by then. A client that already has another name for the
        // slot does not answer. The new totem tells its own name (TempSummon::SendTotemCreated).
        void FreeTotemSlot(Player* player, TempSummon const* summon)
        {
            uint32 const slot = summon->m_Properties ? summon->m_Properties->Slot : 0;
            if (slot < SUMMON_SLOT_TOTEM_FIRE || slot >= MAX_TOTEM_SLOT)
                return;

            WorldPackets::Totem::TotemCreated data;
            data.Slot = slot - SUMMON_SLOT_TOTEM_FIRE;
            data.Totem = player->GetGUID();
            player->SendDirectMessage(data.Write());
        }
    }

    bool HasPortalNearby(Player const* player)
    {
        return HasNearby(player, [player](WorldObject* object)
        {
            // Tables, wells and feasts are for the group as well, but can be used so many times only, and come along.
            GameObject const* portal = object->ToGameObject();
            if (!portal || portal->GetGoType() != GAMEOBJECT_TYPE_SPELLCASTER || !portal->GetRespawnTime() ||
                !portal->GetGOInfo()->spellcaster.partyOnly || portal->GetGOInfo()->spellcaster.charges)
                return false;

            ObjectGuid const ownerGuid = portal->GetOwnerGUID();
            Group const* group = player->GetGroup();
            return ownerGuid == player->GetGUID() || (ownerGuid && group && group->IsMember(ownerGuid));
        });
    }

    bool HasSceneNearby(Player const* player)
    {
        return HasNearby(player, [player](WorldObject* object)
        {
            Creature const* creature = object->ToCreature();
            TempSummon const* summon = creature ? creature->ToTempSummon() : nullptr;
            return summon && summon->GetSummonerGUID() == player->GetGUID() && summon->IsAlive() &&
                !summon->HasUnitTypeMask(UNIT_MASK_MINION) && (summon->GetScriptId() || !summon->GetAIName().empty());
        });
    }

    Position Belongings::GetOffset(Player const* player, WorldObject const* object)
    {
        return { object->GetPositionX() - player->GetPositionX(), object->GetPositionY() - player->GetPositionY(),
            object->GetPositionZ() - player->GetPositionZ(), object->GetOrientation() };
    }

    void Belongings::Take(Player* player)
    {
        VisibleWorldObjectsMap const* objects = player->GetObjectVisibilityContainer().GetVisibleWorldObjectsMap();
        if (!objects)
            return;

        // Removing changes the list of what the player sees.
        std::vector<GameObject*> things;
        std::vector<TempSummon*> summons;
        std::unordered_set<ObjectGuid> linkedTraps;
        for (auto const& [guid, object] : *objects)
        {
            if (GameObject* thing = object->ToGameObject())
            {
                if (thing->GetOwnerGUID() != player->GetGUID() || !CanTake(thing))
                    continue;

                things.push_back(thing);
                if (GameObject const* trap = thing->GetLinkedTrap())
                    linkedTraps.insert(trap->GetGUID());
            }
            else if (Creature* creature = object->ToCreature())
            {
                TempSummon* summon = creature->ToTempSummon();
                if (summon && summon->GetSummonerGUID() == player->GetGUID() && CanTake(summon))
                    summons.push_back(summon);
            }
        }

        // The fire of a campfire comes and goes with it.
        std::erase_if(things, [&linkedTraps](GameObject const* thing)
        {
            return linkedTraps.contains(thing->GetGUID());
        });

        for (GameObject* thing : things)
            TakeThing(player, thing);

        // The end of one may be the end of another one.
        for (TempSummon* summon : summons)
            if (CanTake(summon))
                TakeSummon(player, summon);
    }

    void Belongings::TakeThing(Player* player, GameObject* object)
    {
        Thing thing;
        thing.entry = object->GetEntry();
        thing.offset = GetOffset(player, object);
        thing.rotation = object->GetWorldRotation();
        thing.phaseMask = object->GetPhaseMask();
        thing.state = object->GetGoState();
        thing.artKit = object->GetGoArtKit();
        thing.animProgress = object->GetGoAnimProgress();
        thing.spellId = object->GetSpellId();
        thing.uses = object->GetUseCount();
        thing.isListed = player->GetGameObject(thing.spellId) != nullptr;
        if (object->GetRespawnTime())
            thing.timeLeft = int32(object->GetRespawnTime() - GameTime::GetGameTime().count());

        for (uint8 slot = 0; slot < MAX_GAMEOBJECT_SLOT; ++slot)
            if (player->m_ObjectSlot[slot] == object->GetGUID())
                thing.slot = slot;

        // Without the spell its aura stays and its cooldown does not start.
        object->SetSpellId(0);
        player->RemoveGameObject(object, true);
        _things.push_back(thing);
    }

    void Belongings::TakeSummon(Player* player, TempSummon* creature)
    {
        Summon summon;
        summon.entry = creature->GetEntry();
        summon.offset = GetOffset(player, creature);
        summon.properties = creature->m_Properties;
        summon.type = creature->GetSummonType();
        summon.spellId = creature->GetUInt32Value(UNIT_CREATED_BY_SPELL);
        summon.phaseMask = creature->GetPhaseMask();
        summon.timeLeft = creature->IsTotem() ? static_cast<Totem*>(creature)->GetTotemDuration() :
            creature->GetTimer();
        summon.level = creature->GetLevel();
        summon.health = creature->GetHealth();
        summon.maxHealth = creature->GetMaxHealth();
        summon.power = creature->GetPower(creature->getPowerType());
        summon.followAngle = creature->GetFollowAngle();
        summon.isPersonal = creature->IsVisibleBySummonerOnly();
        summon.isAlly = !creature->HasUnitTypeMask(UNIT_MASK_MINION) && creature->GetOwnerGUID() == player->GetGUID();

        FreeTotemSlot(player, creature);
        creature->UnSummon();
        _summons.push_back(summon);
    }

    void Belongings::Place(Player* player) const
    {
        for (Thing const& thing : _things)
            PlaceThing(player, thing);

        for (Summon const& summon : _summons)
            PlaceSummon(player, summon);
    }

    // As Spell::EffectTransmitted and Spell::EffectSummonObject do it
    void Belongings::PlaceThing(Player* player, Thing const& thing)
    {
        Map* map = player->GetMap();
        GameObject* object = new GameObject();
        if (!object->Create(map->GenerateLowGuid<HighGuid::GameObject>(), thing.entry, map, thing.phaseMask,
            player->GetPositionX() + thing.offset.GetPositionX(), player->GetPositionY() + thing.offset.GetPositionY(),
            player->GetPositionZ() + thing.offset.GetPositionZ(), thing.offset.GetOrientation(), thing.rotation,
            thing.animProgress, thing.state, thing.artKit))
        {
            delete object;
            return;
        }

        object->SetRespawnTime(thing.timeLeft);
        for (uint32 use = 0; use < thing.uses; ++use)
            object->AddUse();

        // The owner before the spell: its cooldown is on hold already.
        if (thing.isListed)
            player->AddGameObject(object);
        else
            object->SetOwnerGUID(player->GetGUID());

        object->SetSpellId(thing.spellId);
        map->AddToMap(object, true);
        if (thing.slot)
            player->m_ObjectSlot[*thing.slot] = object->GetGUID();

        if (GameObject* trap = object->GetLinkedTrap())
        {
            trap->SetRespawnTime(thing.timeLeft);
            trap->SetSpellId(thing.spellId);
            trap->SetOwnerGUID(player->GetGUID());
        }
    }

    // As Spell::EffectSummonType and Spell::SummonGuardian do it
    void Belongings::PlaceSummon(Player* player, Summon const& summon)
    {
        Position const place(player->GetPositionX() + summon.offset.GetPositionX(),
            player->GetPositionY() + summon.offset.GetPositionY(),
            player->GetPositionZ() + summon.offset.GetPositionZ(), summon.offset.GetOrientation());
        TempSummon* creature = player->GetMap()->SummonCreature(summon.entry, place, summon.properties, summon.timeLeft,
            player, summon.spellId, 0, summon.isPersonal);
        if (!creature)
        {
            LOG_WARN("dc.layers", "{} ({}) could not take creature {} along to another layer.", player->GetName(),
                player->GetGUID().ToString(), summon.entry);
            return;
        }

        // Its script may have sent it away already.
        if (!creature->IsInWorld())
            return;

        // It comes in the phase of the player. A phase that its script has just chosen stays.
        if (creature->GetPhaseMask() == player->GetPhaseMask())
            creature->SetPhaseMask(summon.phaseMask, true);

        creature->SetTempSummonType(summon.type);
        if (creature->IsTotem())
        {
            creature->SetMaxHealth(summon.maxHealth);
            creature->SetHealth(summon.health);
        }
        else if (creature->IsGuardian())
        {
            Guardian* guardian = static_cast<Guardian*>(creature);
            if (guardian->GetLevel() != summon.level)
            {
                guardian->SetLevel(summon.level);
                guardian->InitStatsForLevel(summon.level);
            }

            guardian->SetHealth(std::min(summon.health, guardian->GetMaxHealth()));
            guardian->SetPower(guardian->getPowerType(), summon.power);
            guardian->SetFollowAngle(summon.followAngle);
            if (!guardian->IsInCombat() && !guardian->IsTrigger())
            {
                guardian->GetMotionMaster()->Clear(false);
                guardian->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, summon.followAngle,
                    MOTION_SLOT_ACTIVE);
            }
        }
        else if (IsCompanion(creature))
        {
            creature->SelectLevel();
            creature->ReplaceAllNpcFlags(NPCFlags(creature->GetCreatureTemplate()->npcflag));
            creature->SetImmuneToAll(true);
            creature->SetReactState(REACT_PASSIVE);
            if (summon.properties->Type != SUMMON_TYPE_JEEVES)
            {
                creature->GetMotionMaster()->Clear(false);
                creature->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, MINI_PET_FOLLOW_ANGLE,
                    MOTION_SLOT_ACTIVE);
            }
        }
        else if (summon.isAlly)
        {
            creature->SetOwnerGUID(player->GetGUID());
            creature->SetFaction(player->GetFaction());
        }
    }
}
