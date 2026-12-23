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
 * Scholomance of Pandaria (map 1007) script loader: the one entry AddDCPandariaScripts() calls. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_scholomance_mop_dc();
void AddSC_boss_instructor_chillheart_mop_dc();
void AddSC_boss_jandice_barov_mop_dc();
void AddSC_boss_rattlegore_mop_dc();
void AddSC_boss_lilian_voss_mop_dc();
void AddSC_boss_darkmaster_gandling_mop_dc();
void AddSC_scholomance_mop_dc();

void AddSC_dc_pandaria_scholomance_mop()
{
    AddSC_instance_scholomance_mop_dc();
    AddSC_boss_instructor_chillheart_mop_dc();
    AddSC_boss_jandice_barov_mop_dc();
    AddSC_boss_rattlegore_mop_dc();
    AddSC_boss_lilian_voss_mop_dc();
    AddSC_boss_darkmaster_gandling_mop_dc();
    AddSC_scholomance_mop_dc();
}
