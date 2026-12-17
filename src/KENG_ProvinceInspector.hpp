#pragma once

#include "KENG_Utils.hpp"
#include "KENG_ProvinceRegistry.hpp"

namespace KENG {
    class ProvinceInspector {
        public:
            ProvinceInspector();
            ~ProvinceInspector();

            void DrawProvinceInfo(ui32 pid, ProvinceRegistry& preg, OGL_Object* glyphObj,\
            std::map<char, OGL_Character> charMap1, std::map<char, OGL_Character> charMap2,\
            f32 fontHeight, f32 fontHeight2, EffectRegistry& ereg);

    };
} // KENG