/*
 * The Brawler's Guild in Brawl'gar Arena (map 1043): its loader, called by dc_pandaria_loader.cpp.
 */

void AddSC_dc_brawlers_guild_ai();
void AddSC_dc_brawlers_guild_arena();
void AddSC_dc_brawlers_guild_ranks_1_2();
void AddSC_dc_brawlers_guild_ranks_3_4();
void AddSC_dc_brawlers_guild_ranks_5_6();
void AddSC_dc_brawlers_guild_ranks_7();

void AddSC_dc_pandaria_brawlers_guild()
{
    AddSC_dc_brawlers_guild_ai();
    AddSC_dc_brawlers_guild_arena();
    AddSC_dc_brawlers_guild_ranks_1_2();
    AddSC_dc_brawlers_guild_ranks_3_4();
    AddSC_dc_brawlers_guild_ranks_5_6();
    AddSC_dc_brawlers_guild_ranks_7();
}
