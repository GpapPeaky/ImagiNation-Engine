#pragma once

#include "KENG_HoverController.hpp"
#include "KENG_Clock.hpp"
#include "../OGL.hpp"

namespace KENG::SDL2 {
    const float MAX_ZOOM = 144.0f;
    const float MIN_ZOOM = 2.0f;

    void Zoom(float direction);

    void HandleRealmPickEvents(bool& quit, OGL_Controller* ctrl, HoverController& hoverCtrl,\
                              RealmRegistry& rreg, KENG::GPU::MapMaskMaterial& mmm, Realm& playerRealm,\
                              KENG::ProvinceRegistry preg, OGL_Object* provMapObj);

    void HandleEvents(bool& quit, OGL_Controller* ctrl, HoverController& provCtrl, ProvinceRegistry& preg, \
                        RealmRegistry& rreg, OGL_Object* provMap, KENG::GPU::MapMaskMaterial& mmm, KENG::Clock& ck \
                    ); // Custom event handling function
}