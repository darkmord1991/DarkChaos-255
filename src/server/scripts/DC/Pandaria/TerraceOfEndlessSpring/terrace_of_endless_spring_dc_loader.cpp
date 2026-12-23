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
 * Terrace of Endless Spring (map 996): the one entry point of the raid's scripts. dc_pandaria_loader.cpp calls it.
 */

// Declared here and called below; each of them sits in the file of the same name.
void AddSC_instance_terrace_of_endless_spring_dc();
void AddSC_terrace_of_endless_spring_dc();
void AddSC_boss_protectors_of_the_endless_dc();
void AddSC_boss_tsulong_dc();
void AddSC_boss_lei_shi_dc();
void AddSC_boss_sha_of_fear_dc();

void AddSC_dc_pandaria_terrace_of_endless_spring()
{
    AddSC_instance_terrace_of_endless_spring_dc();
    AddSC_terrace_of_endless_spring_dc();
    AddSC_boss_protectors_of_the_endless_dc();
    AddSC_boss_tsulong_dc();
    AddSC_boss_lei_shi_dc();
    AddSC_boss_sha_of_fear_dc();
}
