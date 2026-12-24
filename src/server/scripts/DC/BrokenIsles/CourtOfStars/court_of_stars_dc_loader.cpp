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

// Court of Stars (map 1571): registration.

void AddSC_instance_court_of_stars_dc();
void AddSC_court_of_stars_dc();
void AddSC_boss_patrol_captain_gerdo_dc();
void AddSC_boss_talixae_flamewreath_dc();
void AddSC_boss_advisor_melandrus_dc();

void AddSC_dc_court_of_stars()
{
    AddSC_instance_court_of_stars_dc();
    AddSC_court_of_stars_dc();
    AddSC_boss_patrol_captain_gerdo_dc();
    AddSC_boss_talixae_flamewreath_dc();
    AddSC_boss_advisor_melandrus_dc();
}
