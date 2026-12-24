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

// The world bosses of the Broken Isles (map 1220). AddSC_dc_broken_isles_world_bosses has to be called once by the
// loader of the Broken Isles, or by dc_script_loader.cpp as long as there is none.

void AddSC_world_bosses_broken_isles_dc();
void AddSC_boss_levantus_dc();
void AddSC_boss_calamir_dc();
void AddSC_boss_withered_jim_dc();
void AddSC_boss_humongris_dc();
void AddSC_boss_sharthos_dc();
void AddSC_boss_flotsam_dc();
void AddSC_boss_drugon_dc();
void AddSC_boss_nithogg_dc();
void AddSC_boss_soultakers_dc();
void AddSC_boss_ana_mouz_dc();
void AddSC_boss_nazak_dc();

void AddSC_dc_broken_isles_world_bosses()
{
    AddSC_world_bosses_broken_isles_dc();
    AddSC_boss_levantus_dc();
    AddSC_boss_calamir_dc();
    AddSC_boss_withered_jim_dc();
    AddSC_boss_humongris_dc();
    AddSC_boss_sharthos_dc();
    AddSC_boss_flotsam_dc();
    AddSC_boss_drugon_dc();
    AddSC_boss_nithogg_dc();
    AddSC_boss_soultakers_dc();
    AddSC_boss_ana_mouz_dc();
    AddSC_boss_nazak_dc();
}
