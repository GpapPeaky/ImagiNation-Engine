#pragma once

#include "KENG_Utils.hpp"
#include "KENG_Dev.hpp"
#include "KENG_Goods.hpp"
#include "KENG_EffectRegistry.hpp"
#include "KENG_TerrainList.hpp"

#include <string>
#include <array>

namespace KENG {
    class Province {
        private:
            llui id                               = 0;
            std::string name                      = "PROV";
            Development dev                       = { 1, 1, 1 }; // Read from History/dev.txt
            ui32 color                            = 0xffffff;
            f32 control                           = 100.0f;      // Default
            f32 unrest                            = 0.0f;
            ui8 goodId                            = 0;
            ui8 terId                             = 0;           // Read from Map/terrain.txt
            // TODO: Buildings                  // Read from History/buildings.txt
        public:
            Province(llui id, std::string name, ui32 color);
            ~Province(void);

            std::string& Name(void);
    
            llui Id(void) const ;

            ui32 Color(void) const ;

            Development& Dev(void);
            const Development& Dev(void) const;

            f32 GetIncome(EffectRegistry& ereg);
            llui GetMen(EffectRegistry& ereg);

            void SetTerrain(ui8 terId);
            ui8 GetTerrain(void);

            f32 Unrest(void);
            f32 Control(EffectRegistry& ereg);

            std::string GetTerrainName(TerrainList& terlist);
    }; // Province class

    namespace PROV {
        extern llui NULL_PROV_ID;
    }
} // Kallergis engine namespace