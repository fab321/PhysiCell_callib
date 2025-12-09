
#include <iostream>
#include <fstream>
#include <vector>
#include "../core/PhysiCell.h"
#include "../modules/PhysiCell_standard_modules.h"

void save_to_json( double t )
{
    static double next_json_save_time = 0.0; 
    static double json_save_interval = 15.0; // every 15 minutes
    
    if( t < next_json_save_time )
    { return; }
    
    next_json_save_time += json_save_interval; 
    
    char filename [1024]; 
    sprintf( filename , "output/cells_%08d.json" , (int)round(t) ); 
    
    std::ofstream os( filename ); 
    
    os << "{" << std::endl; 
    os << "  \"time\": " << t << "," << std::endl; 
    os << "  \"cells\": [" << std::endl; 
    
    // Look up density indices
    static int oxygen_ID = microenvironment.find_density_index( "oxygen" ); 
    static int immuno_ID = microenvironment.find_density_index( "immunostimulatory factor" ); 

    for( int i=0; i < (*all_cells).size(); i++ )
    {
        Cell* pC = (*all_cells)[i]; 
        os << "    {" << std::endl;
        os << "      \"id\": " << pC->ID << "," << std::endl; 
        os << "      \"type\": " << pC->type << "," << std::endl; 
        
        // Kinematics
        os << "      \"position\": [" << pC->position[0] << "," << pC->position[1] << "," << pC->position[2] << "]," << std::endl;
        os << "      \"velocity\": [" << pC->velocity[0] << "," << pC->velocity[1] << "," << pC->velocity[2] << "]," << std::endl;
        
        // Phenotype
        os << "      \"dead\": " << (pC->phenotype.death.dead ? "true" : "false") << "," << std::endl;
        os << "      \"phase\": " << pC->phenotype.cycle.current_phase().code << "," << std::endl;
        
        // Microenvironment (Measurable fields)
        // nearest_density_vector() returns the vector of densities at the voxel center
        std::vector<double> densities = pC->nearest_density_vector();
        os << "      \"concentrations\": {" << std::endl;
        os << "        \"oxygen\": " << densities[oxygen_ID] << "," << std::endl;
        os << "        \"immunostimulatory_factor\": " << (immuno_ID >= 0 ? densities[immuno_ID] : 0.0) << std::endl;
        os << "      }," << std::endl;

        // Custom data (Internal state, potentially "hidden" or "measurable" depending on context)
        os << "      \"custom_data\": {" << std::endl;
        for( int j=0; j < pC->custom_data.variables.size(); j++ )
        {
            os << "        \"" << pC->custom_data.variables[j].name << "\": " << pC->custom_data.variables[j].value 
               << (j < pC->custom_data.variables.size()-1 ? "," : "") << std::endl;
        }
        os << "      }" << std::endl; 
        
        os << "    }" << (i < (*all_cells).size()-1 ? "," : "") << std::endl; 
    }
    
    os << "  ]" << std::endl; 
    os << "}" << std::endl; 
    
    os.close(); 
}
