#pragma once

#include "KENG_Goods.hpp"

#include <vector>

namespace KENG {
    class GoodsManager {
        private:
            std::vector<Good> goods; // Goods type shi
        public:
            GoodsManager(void);
            ~GoodsManager(void);
            void ReadGoodsFiles(void);
            f32 GetGoodsPrice(void);
            std::vector<Good>& Goods(void);
    }; // Goods manager class  
} // KENG