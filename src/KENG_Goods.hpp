#pragma once

#include "KENG_Utils.hpp"

#include <string>

namespace KENG {
    class Good {
        private:
            f32 price = 0.0f;
            std::string name = "nullgd";
        public:
            Good(f32 price, std::string name);
            ~Good(void);
            f32 Price(void);
            std::string Name(void);
    }; // Goods manager class  
} // KENG