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

// Tomb of Sargeras (map 1676): every script of the raid. Called by the loader of the Broken Isles.

void AddSC_instance_tomb_of_sargeras_dc();
void AddSC_tomb_of_sargeras_dc();
void AddSC_boss_goroth_dc();
void AddSC_boss_demonic_inquisition_dc();
void AddSC_boss_harjatan_dc();
void AddSC_boss_sisters_of_the_moon_dc();
void AddSC_boss_mistress_sasszine_dc();
void AddSC_boss_desolate_host_dc();
void AddSC_boss_maiden_of_vigilance_dc();
void AddSC_boss_fallen_avatar_dc();
void AddSC_boss_kiljaeden_dc();

void AddSC_dc_brokenisles_tomb_of_sargeras()
{
    AddSC_instance_tomb_of_sargeras_dc();
    AddSC_tomb_of_sargeras_dc();
    AddSC_boss_goroth_dc();
    AddSC_boss_demonic_inquisition_dc();
    AddSC_boss_harjatan_dc();
    AddSC_boss_sisters_of_the_moon_dc();
    AddSC_boss_mistress_sasszine_dc();
    AddSC_boss_desolate_host_dc();
    AddSC_boss_maiden_of_vigilance_dc();
    AddSC_boss_fallen_avatar_dc();
    AddSC_boss_kiljaeden_dc();
}
