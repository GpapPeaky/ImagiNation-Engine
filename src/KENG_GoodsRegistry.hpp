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

            Good& GetGood(ui8 id);
            
            f32 GetGoodsPrice(ui8 id);
            
            std::vector<Good>& Goods(void);

            void Print(void);
    }; // Goods manager class  
} // KENG