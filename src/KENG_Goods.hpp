#pragma once

#include "KENG_Utils.hpp"

#include <string>

namespace KENG {
    class Good {
        private:
            ui8 id    = 0;
            f32 price = 0.0f;
            std::string name = "nullgd";
        public:
            Good(void);
            Good(ui8 id, f32 price, std::string name);
            ~Good(void);
            f32 Price(void);
            std::string Name(void);
            ui8 Id(void);
    }; // Goods manager class  
} // KENG