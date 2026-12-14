#pragma once

#include "KENG_Terrain.hpp"

namespace KENG {
    class TerrainList {
        private:
            std::vector<Terrain> terrains; // Terrains vector
        public:
            TerrainList(void);
            ~TerrainList(void);
        
            Terrain& GetTerrain(ui8 id);            
            Terrain& GetTerrain(std::string name);
            
            std::vector<Terrain>& GetTerrains(void);

            void ReadTerrainFile(void); // Parse after parsing effects
    };
} // KENG