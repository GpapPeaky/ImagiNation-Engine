#include "KENG_GoodsRegistry.hpp"

namespace KENG {
    GoodsRegistry::GoodsRegistry(void) {}

    GoodsRegistry::~GoodsRegistry(void) {}

    void GoodsRegistry::ReadGoodsFile(void) {
        static const char* GOODS_FILE_PATH = "settings/goods.txt"; 

        std::ifstream file(GOODS_FILE_PATH);
        if (!file.is_open()) {
            std::cerr << "[GoodsRegistry] Could not open " << GOODS_FILE_PATH << "\n";
            return;
        }

        goods.clear();
 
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
            f32 price;
            std::string name;
 
            if (!(ss >> name >> price)) {
                std::cerr << "[GoodsRegistry] Malformed line " << lineNo << ": " << line << "\n";
                continue;
            }
            if (price < 0.0f) {
                std::cerr << "[GoodsRegistry] Negative price at line " << lineNo << "\n";
                continue;
            }
            if (goods.size() >= 255) { // ui8 id limit
                std::cerr << "[GoodsRegistry] Too many terrains (max 255), stopping at line " << lineNo << "\n";
                break;
            }
 
            // base-1, access via id - 1 for index in province
            ui8 id = static_cast<ui8>(goods.size() + 1);
 
            goods.emplace_back(id, price, name);
        }
    }

    Good& GoodsRegistry::GetGood(ui8 id) {
        ui8 index = id - 1;
        static Good nullgd;
        
        if (index == 0 || id > goods.size()) { return nullgd; } 

        return goods.at(index);
    }

    f32 GoodsRegistry::GetGoodsPrice(ui8 id) {
        Good& g = GetGood(id);
        
        return g.Price();
    }

    std::vector<Good>& GoodsRegistry::Goods(void) {
        return goods;
    }

    void GoodsRegistry::Print(void) {
        for (Good& g : goods) {
            std::cout << "[Good] " << g.Name() << ": " << g.Price() << "\n";
        }
    }
} // KENG