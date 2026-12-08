#pragma once

#include "KENG_Goods.hpp"

#include <vector>

namespace KENG {
    class GoodsRegistry {
        private:
            std::vector<Good> goods; // Goods type shi
        public:
            GoodsRegistry(void);
            
            ~GoodsRegistry(void);
            
            void ReadGoodsFile(void);
            
            f32 GetGoodsPrice(void);
            
            std::vector<Good>& Goods(void);
    }; // Goods manager class  
} // KENG