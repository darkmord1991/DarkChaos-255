/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Throne of Thunder (map 1098) script loader: the one entry AddDCPandariaScripts() calls. Do not also list the AddSC_*
 * entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_throne_of_thunder_dc();
void AddSC_boss_jinrokh_dc();
void AddSC_boss_horridon_dc();
void AddSC_boss_council_of_elders_dc();
void AddSC_boss_tortos_dc();
void AddSC_boss_megaera_dc();
void AddSC_boss_jikun_dc();
void AddSC_boss_durumu_dc();
void AddSC_boss_primordius_dc();
void AddSC_boss_dark_animus_dc();
void AddSC_boss_iron_qon_dc();
void AddSC_throne_of_thunder_halls_dc();
void AddSC_boss_twin_consorts_dc();
void AddSC_boss_lei_shen_dc();
void AddSC_boss_ra_den_dc();
void AddSC_throne_of_thunder_pinnacle_dc();
void AddSC_throne_of_thunder_dc();

void AddSC_dc_pandaria_throne_of_thunder()
{
    AddSC_instance_throne_of_thunder_dc();
    AddSC_boss_jinrokh_dc();
    AddSC_boss_horridon_dc();
    AddSC_boss_council_of_elders_dc();
    AddSC_boss_tortos_dc();
    AddSC_boss_megaera_dc();
    AddSC_boss_jikun_dc();
    AddSC_throne_of_thunder_dc();
    AddSC_boss_durumu_dc();
    AddSC_boss_primordius_dc();
    AddSC_boss_dark_animus_dc();
    AddSC_boss_iron_qon_dc();
    AddSC_throne_of_thunder_halls_dc();
    AddSC_boss_twin_consorts_dc();
    AddSC_boss_lei_shen_dc();
    AddSC_boss_ra_den_dc();
    AddSC_throne_of_thunder_pinnacle_dc();
}
