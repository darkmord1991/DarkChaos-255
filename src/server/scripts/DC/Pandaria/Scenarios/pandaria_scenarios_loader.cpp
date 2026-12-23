/*
 * Loader of the Pandaria scenarios. One function for dc_pandaria_loader.cpp.
 */

void AddSC_dc_pandaria_scenario();

// Arena of Annihilation (map 1031)
void AddSC_instance_arena_of_annihilation();
void AddSC_arena_of_annihilation();

// A Brewing Storm (map 1005)
void AddSC_instance_a_brewing_storm();
void AddSC_a_brewing_storm();

// Greenstone Village (map 1024)
void AddSC_instance_greenstone_village();
void AddSC_greenstone_village();

// Unga Ingoo (map 1048)
void AddSC_instance_unga_ingoo();
void AddSC_unga_ingoo();

void AddSC_dc_pandaria_scenarios()
{
    AddSC_dc_pandaria_scenario();

    AddSC_instance_arena_of_annihilation();
    AddSC_arena_of_annihilation();

    AddSC_instance_a_brewing_storm();
    AddSC_a_brewing_storm();

    AddSC_instance_greenstone_village();
    AddSC_greenstone_village();

    AddSC_instance_unga_ingoo();
    AddSC_unga_ingoo();
}
