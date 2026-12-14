#pragma once

#include "KENG_Utils.hpp"
#include "KENG_Province.hpp"
#include "KENG_TerrainList.hpp"

#include <vector>
#include <unordered_map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>          // std::quoted(...)

namespace KENG {
    class ProvinceRegistry {
        private:
            std::unordered_map<ui32, llui> colorToId;
            std::vector<Province> provinces;
        public:
            ProvinceRegistry(void);
            ~ProvinceRegistry(void);

            void ReadProvinceFile(void); // One specific file History/provinces.kengdat -> Id is set inside the file, to get the index -> id - 1

            void ReadDevelopmentFile(void); // One specific file History/dev.txt -> id and dev

            void ReadTerrainFile(TerrainList& terlist);     // One specific file Map/province_terrain.txt id and terrain_id

            Province& GetProvince(std::array<ui8, 3> color);
            
            Province& GetProvince(llui id);

            std::vector<Province>& Provinces(void);

            void Print(TerrainList& terlist); // Prints the generated entries, debug only.

            llui Count(void);
    };
}