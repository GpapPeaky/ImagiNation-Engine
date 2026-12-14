#pragma once

#include "KENG_Utils.hpp"
#include "KENG_Effect.hpp"
#include <vector>

namespace KENG {
    class Terrain {
        private:
            std::string name = "nullter";              // ter name
            ui8 id = 0;                                // starts from 1
            ui32 effId;                                // Effect id, get effect from effect registry
            ui32 color = 0xffffffff;                   // color
        public:
            Terrain();
            Terrain(ui8 id, std::string name, ui32 effId, ui32 color);
            ~Terrain();

            ui8 Id(void);

            ui32 EffId(void);

            std::string& Name(void);

            ui32 Color(void);
    };

    namespace TER {
        extern ui8 NULL_TER_ID;
    }
} // KENG