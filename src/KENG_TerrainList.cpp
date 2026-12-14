#include "KENG_TerrainList.hpp"

namespace KENG {
    TerrainList::TerrainList(void) {}
    TerrainList::~TerrainList(void) {}

    Terrain& TerrainList::GetTerrain(ui8 id) {
        static Terrain nullTerrain;
        for (Terrain& t : terrains)
            if (t.Id() == id) return t;
        return nullTerrain;
    }
    
    Terrain& TerrainList::GetTerrain(std::string name) {
        for (Terrain& t : terrains) {
            if (t.Name() == name) {
                return t;
            }
        }

        static Terrain nullTerrain;
        return nullTerrain;
    }
    
    std::vector<Terrain>& TerrainList::GetTerrains(void) {
        return terrains;
    }

    void TerrainList::ReadTerrainFile(void) {
        static const char* TERRAIN_FILE_PATH = "settings/terrain.txt"; 

        std::ifstream file(TERRAIN_FILE_PATH);
        if (!file.is_open()) {
            std::cerr << "[TerrainList] Could not open " << TERRAIN_FILE_PATH << "\n";
            return;
        }
 
        terrains.clear();
 
        std::string line;
        size_t lineNo = 0;
        while (std::getline(file, line)) {
            ++lineNo;
 
            // Strip trailing comments and whitespace
            size_t hash = line.find('#');
            if (hash != std::string::npos) line.erase(hash);
            line = Utils::Trim(line);
            if (line.empty()) continue;
 
            std::istringstream ss(line);
            unsigned effId, r, g, b;
            std::string name;
 
            if (!(ss >> effId >> name >> r >> g >> b)) {
                std::cerr << "[TerrainList] Malformed line " << lineNo << ": " << line << "\n";
                continue;
            }
            if (r > 255 || g > 255 || b > 255) {
                std::cerr << "[TerrainList] Color out of range on line " << lineNo << "\n";
                continue;
            }
            if (terrains.size() >= 255) { // ui8 id limit
                std::cerr << "[TerrainList] Too many terrains (max 255), stopping at line " << lineNo << "\n";
                break;
            }
 
            ui32 color = (static_cast<ui32>(r) << 16) | (static_cast<ui32>(g) << 8) | static_cast<ui32>(b); // 0xRRGGBB
            ui8 id = static_cast<ui8>(terrains.size() + 1);
 
            terrains.emplace_back(id, name, static_cast<ui32>(effId), color);
        }

        Utils::LOG_PROV << "Terrains loaded: " << terrains.size() << "\n";
            for (KENG::Terrain& t : terrains)
                Utils::LOG_PROV << (int)t.Id() << " " << t.Name() << " effId = " << t.EffId() << "\n";
    }
} // KENG