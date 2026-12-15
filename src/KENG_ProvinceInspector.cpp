#include "KENG_ProvinceInspector.hpp"

namespace KENG {
    ProvinceInspector::ProvinceInspector() {}
    ProvinceInspector::~ProvinceInspector() {}

    void ProvinceInspector::DrawProvinceInfo(ui32 pid, ProvinceRegistry& preg, OGL_Object* glyphObj,\
            std::map<char, OGL_Character> charMap1, std::map<char, OGL_Character> charMap2, f32 fontHeight) {
        if (pid == PROV::NULL_PROV_ID) {
            return;
        }

        // Construct province info text
        Province& prov = preg.GetProvince(pid);
        f32 yearly = prov.GetIncome();
        f32 monthly = yearly / 12.f;

        const f32 xMargin = 20.f;
        const f32 yMarginFromWindowHeight = 25.f;

        OGL_RenderText(*glyphObj, "     " + prov.Name(), \
            xMargin, (SDL2_WinHeight - fontHeight * 4.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap2);

        OGL_RenderText(*glyphObj, "Monthly:", \
            xMargin, (SDL2_WinHeight - fontHeight * 3.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);

        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(monthly), \
            xMargin, (SDL2_WinHeight - fontHeight * 2.f) - yMarginFromWindowHeight, 1.f, {0.f, 1.f, 0.f}, charMap1);

        OGL_RenderText(*glyphObj, "Yearly:", \
            xMargin, (SDL2_WinHeight - fontHeight * 1.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);
        
        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(yearly), \
            xMargin, (SDL2_WinHeight)                    - yMarginFromWindowHeight, 1.f, {0.f, 1.f, 0.f}, charMap1);
    }
}