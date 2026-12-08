#include "KENG_Goods.hpp"

namespace KENG {
    GoodsManager::GoodsManager(void) {} // ?

    GoodsManager::~GoodsManager(void) {}

    void GoodsManager::ReadGoodsFiles(void) {
        // read 
    }

    std::vector<Good>& GoodsManager::Goods(void) {
        return goods;
    }
} // KENG