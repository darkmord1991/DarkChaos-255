#include "HotspotJson.h"
#include "DC/CrossSystem/CrossSystemMapCoords.h"
#include "DBCStores.h"
#include "DBCStructure.h"

namespace DCHotspotJson
{

std::string ZoneName(uint32 zoneId)
{
    if (AreaTableEntry const* area = sAreaTableStore.LookupEntry(zoneId))
        if (area->area_name[0] && area->area_name[0][0])
            return area->area_name[0];

    return "Unknown Zone";
}

// Seconds until expiry, clamped at 0 so a hotspot that dies between the caller's
// filter and this call cannot underflow into a huge uint32.
static uint32 SecondsRemaining(Hotspot const& hotspot, time_t now)
{
    if (hotspot.expireTime <= now)
        return 0;

    return static_cast<uint32>(hotspot.expireTime - now);
}

// Where the hotspot lies on its zone's map, 0..1, for clients that cannot read the
// box of a map themselves. Left out when the server knows no box for the zone.
static void SetZonePosition(DCAddon::JsonValue& h, Hotspot const& hotspot)
{
    float nx = 0.0f;
    float ny = 0.0f;
    if (!DarkChaos::CrossSystem::MapCoords::TryComputeNormalized(hotspot.zoneId, hotspot.x, hotspot.y, nx, ny))
        return;

    h.Set("nx", DCAddon::JsonValue(nx));
    h.Set("ny", DCAddon::JsonValue(ny));
}

DCAddon::JsonValue Compact(Hotspot const& hotspot, uint32 xpBonus, time_t now)
{
    DCAddon::JsonValue h;
    h.SetObject();
    h.Set("i", DCAddon::JsonValue(hotspot.id));
    h.Set("m", DCAddon::JsonValue(hotspot.mapId));
    h.Set("z", DCAddon::JsonValue(hotspot.zoneId));
    h.Set("n", DCAddon::JsonValue(ZoneName(hotspot.zoneId)));
    h.Set("x", DCAddon::JsonValue(hotspot.x));
    h.Set("y", DCAddon::JsonValue(hotspot.y));
    h.Set("h", DCAddon::JsonValue(hotspot.z));
    h.Set("t", DCAddon::JsonValue(SecondsRemaining(hotspot, now)));
    h.Set("b", DCAddon::JsonValue(xpBonus));
    SetZonePosition(h, hotspot);
    return h;
}

DCAddon::JsonValue Verbose(Hotspot const& hotspot, uint32 xpBonus, time_t now)
{
    DCAddon::JsonValue h;
    h.SetObject();
    h.Set("id", DCAddon::JsonValue(hotspot.id));
    h.Set("mapId", DCAddon::JsonValue(hotspot.mapId));
    h.Set("zoneId", DCAddon::JsonValue(hotspot.zoneId));
    h.Set("zoneName", DCAddon::JsonValue(ZoneName(hotspot.zoneId)));
    h.Set("x", DCAddon::JsonValue(hotspot.x));
    h.Set("y", DCAddon::JsonValue(hotspot.y));
    h.Set("z", DCAddon::JsonValue(hotspot.z));
    h.Set("timeRemaining", DCAddon::JsonValue(SecondsRemaining(hotspot, now)));
    h.Set("bonusPercent", DCAddon::JsonValue(xpBonus));
    h.Set("name", DCAddon::JsonValue("Hotspot"));
    SetZonePosition(h, hotspot);
    return h;
}

// Same record as the snapshot entry plus action=spawn, so a pushed spawn carries
// zoneName/timeRemaining/bonusPercent and clients can upsert it directly.
DCAddon::JsonValue SpawnEvent(Hotspot const& hotspot, uint32 xpBonus, time_t now)
{
    DCAddon::JsonValue h = Verbose(hotspot, xpBonus, now);
    h.Set("action", DCAddon::JsonValue("spawn"));
    return h;
}

DCAddon::JsonValue ExpireEvent(uint32 hotspotId)
{
    DCAddon::JsonValue h;
    h.SetObject();
    h.Set("id", DCAddon::JsonValue(hotspotId));
    h.Set("action", DCAddon::JsonValue("expire"));
    return h;
}

} // namespace DCHotspotJson
