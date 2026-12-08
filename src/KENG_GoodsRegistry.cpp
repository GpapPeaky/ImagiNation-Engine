#include "KENG_GoodsRegistry.hpp"

namespace KENG {
    GoodsRegistry::GoodsRegistry(void) {}

    GoodsRegistry::~GoodsRegistry(void) {}

    void GoodsRegistry::ReadGoodsFile(void) {
        // read 
    }

    std::vector<Good>& GoodsRegistry::Goods(void) {
        return goods;
    }
} // KENG