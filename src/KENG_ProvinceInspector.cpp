#include "KENG_ProvinceInspector.hpp"

namespace KENG {
    ProvinceInspector::ProvinceInspector() {}
    ProvinceInspector::~ProvinceInspector() {}

    void ProvinceInspector::DrawProvinceInfo(ui32 pid, ProvinceRegistry& preg, OGL_Object* glyphObj,\
            std::map<char, OGL_Character> charMap1, std::map<char, OGL_Character> charMap2, f32 fontHeight1, f32 fontHeight2, EffectRegistry& ereg) {
        if (pid == PROV::NULL_PROV_ID) {
            return;
        }

        // Construct province info text
        Province& prov = preg.GetProvince(pid);
        Development& dev = prov.Dev();
        i32 totalDev = dev.Total();
        f32 yearly = prov.GetIncome(ereg);
        f32 monthly = yearly / 12.f;

        const f32 xMargin = 20.f;
        const f32 yMarginFromWindowHeight = 25.f;

        const f32 row1X = 0.f;
        const f32 row2X = 150.f;

        std::string devStr = std::to_string(dev.adm) +\
                       "     " + std::to_string(dev.prd) +\
                       "     " + std::to_string(dev.mil) +\
                       "     " + std::to_string(totalDev); 

        OGL_RenderText(*glyphObj, "     " + prov.Name(), \
            xMargin, (SDL2_WinHeight - fontHeight2 * 5.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap2);
        
        /* Row 1 */
        OGL_RenderText(*glyphObj, "Monthly:", \
            row1X + xMargin, (SDL2_WinHeight - fontHeight1 * 3.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);

        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(monthly), \
            row1X + xMargin, (SDL2_WinHeight - fontHeight1 * 2.f) - yMarginFromWindowHeight, 1.f, {0.f, 1.f, 0.f}, charMap1);

        OGL_RenderText(*glyphObj, "Yearly:", \
            row1X + xMargin, (SDL2_WinHeight - fontHeight1 * 1.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);
        
        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(yearly), \
            row1X + xMargin, (SDL2_WinHeight)                    - yMarginFromWindowHeight, 1.f, {0.f, 1.f, 0.f}, charMap1);

        /* Row 2 */
        OGL_RenderText(*glyphObj, devStr, \
            row2X + xMargin, (SDL2_WinHeight - fontHeight1 * 4.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);

        OGL_RenderText(*glyphObj, "Control:", \
            row2X + xMargin, (SDL2_WinHeight - fontHeight1 * 3.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);

        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(prov.Control(ereg)), \
            row2X + xMargin, (SDL2_WinHeight - fontHeight1 * 2.f) - yMarginFromWindowHeight, 1.f, {0.f, 1.f, 0.f}, charMap1);

        OGL_RenderText(*glyphObj, "Unrest:", \
            row2X + xMargin, (SDL2_WinHeight - fontHeight1 * 1.f) - yMarginFromWindowHeight, 1.f, {1.f, 1.f, 1.f}, charMap1);
        
        OGL_RenderText(*glyphObj, KENG::Utils::Fmt2(prov.Unrest()), \
            row2X + xMargin, (SDL2_WinHeight)                    - yMarginFromWindowHeight, 1.f, {1.f, 0.f, 0.f}, charMap1);
    }
}