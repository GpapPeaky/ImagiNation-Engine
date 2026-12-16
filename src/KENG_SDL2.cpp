#include "KENG_SDL2.hpp"

void KENG::SDL2::Zoom(float direction) {
    float z = OGL_RenderView->pos.z;

    // Distance-based zoom speed
    float zoomSpeed = z * 0.1f;

    z += direction * zoomSpeed;

    // Clamp zoom range
    if (z < MIN_ZOOM) z = MIN_ZOOM;
    if (z > MAX_ZOOM) z = MAX_ZOOM;

    OGL_RenderView->pos.z = z;
}

void KENG::SDL2::HandleRealmPickEvents(bool& quit, OGL_Controller* ctrl, HoverController& hoverCtrl,\
                              RealmRegistry& rreg, KENG::GPU::MapMaskMaterial& mmm, Realm& playerRealm,\
                              KENG::ProvinceRegistry preg, OGL_Object* provMapObj) {
    /* Update hover */
    
    hoverCtrl.GetHoveredProvince(preg, *provMapObj);
    hoverCtrl.GetHoveredRealm(rreg, hoverCtrl.HoverProv());
    
    i32 mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    // MOUSE PAN TESTING
    if (mouseX < 1) {
        ctrl->cam->pos -= ctrl->cam->right;
    } else if (mouseX > SDL2_WinWidth - 10) {
        ctrl->cam->pos += ctrl->cam->right;
    } else if (mouseY < 1) {
        ctrl->cam->pos += ctrl->cam->up;
    } else if (mouseY > SDL2_WinHeight - 10) {
        ctrl->cam->pos -= ctrl->cam->up;
    }

    SDL_Event e;
    while(SDL_PollEvent(&e)){
        if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_RETURN) && playerRealm.Id() != KENG::RLM::NULL_RLM_ID) {
            quit = true;
        }

        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_q ))) {
            mmm.mm = GPU::OWNERSHIP;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_e ))) {
            mmm.mm = GPU::DEV;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_r ))) {
            mmm.mm = GPU::INCOME;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_t ))) {
            mmm.mm = GPU::TERRAIN;
        }

        /* ESCAPE */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_ESCAPE ))) {
            hoverCtrl.ResetClickedRealm();
            playerRealm = hoverCtrl.ClickedRealm(); // Reset

            // mmm.selectedRealmID = -1; // Reset
        }

        /* - */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_MINUS ))) {
            Zoom(+1.0f);
        }

        /* + */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_EQUALS ))) {
            Zoom(-1.0f);
        }

        /* Basic mouse zoom in/out */
        if (e.type == SDL_MOUSEWHEEL) {
            if (ctrl->mouseZoom) {
                if (e.wheel.y > 0.0f) {
                    Zoom(-1.0f);
                } else if (e.wheel.y < 0.0f) {
                    Zoom(+1.0f);
                }
            }
        }

        /* Mouse movement */
        if(e.type == SDL_MOUSEMOTION){
            float xRel = e.motion.xrel;
            float yRel = e.motion.yrel;
            
            OGL_HandleControllerMouse(ctrl, xRel, yRel);
        }

        /* Mouse buttons */
        if(e.type == SDL_MOUSEBUTTONDOWN){
            if (e.button.button == SDL_BUTTON_LEFT) {
                hoverCtrl.SetHoveredRealmAsClicked();
                playerRealm = hoverCtrl.HoverRealm();
                // mmm.selectedRealmID = hoverCtrl.ClickedRealm().Id();
                // std::cout << hoverCtrl.ClickedRealm().Name() << "\n";
            }
        }
    }

    return;
}

void KENG::SDL2::HandleEvents(bool& quit, OGL_Controller* ctrl, HoverController& hoverCtrl, ProvinceRegistry& preg, \
                              RealmRegistry& rreg, OGL_Object* provMap, KENG::GPU::MapMaskMaterial& mmm, KENG::Clock& ck) {
    /* Update hover */
    
    hoverCtrl.GetHoveredProvince(preg, *provMap);
    hoverCtrl.GetHoveredRealm(rreg, hoverCtrl.HoverProv());

    /* OPT: Make sure this is called once in each frame */
    i32 mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    // MOUSE PAN TESTING
    if (mouseX < 1) {
        ctrl->cam->pos -= ctrl->cam->right;
    } else if (mouseX > SDL2_WinWidth - 10) {
        ctrl->cam->pos += ctrl->cam->right;
    } else if (mouseY < 1) {
        ctrl->cam->pos += ctrl->cam->up;
    } else if (mouseY > SDL2_WinHeight - 10) {
        ctrl->cam->pos -= ctrl->cam->up;
    }
    
    SDL_Event e;
    while(SDL_PollEvent(&e)){
        if(e.type == SDL_QUIT ){
            quit = true;
        }

        if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_1)) {
            ck.SetSpeed(KENG::ClockSpeed::ONE);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_2)) {
            ck.SetSpeed(KENG::ClockSpeed::TWO);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_3)) {
            ck.SetSpeed(KENG::ClockSpeed::THREE);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_4)) {
            ck.SetSpeed(KENG::ClockSpeed::FOUR);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_5)) {
            ck.SetSpeed(KENG::ClockSpeed::FIVE);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_6)) {
            ck.SetSpeed(KENG::ClockSpeed::SIX);
        } else if ((e.type == SDL_KEYDOWN) && (e.key.keysym.sym == SDLK_SPACE)) {
            ck.TogglePause();
        }

        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_q ))) {
            mmm.mm = GPU::OWNERSHIP;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_e ))) {
            mmm.mm = GPU::DEV;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_r ))) {
            mmm.mm = GPU::INCOME;
        } else if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_t ))) {
            mmm.mm = GPU::TERRAIN;
        }

        /* ESCAPE */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_ESCAPE ))) {
            hoverCtrl.ResetClickedProvince(); // RESET
            hoverCtrl.ResetClickedRealm();

            mmm.selectedRealmID = -1; // Reset
        }

        /* - */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_MINUS ))) {
            Zoom(+1.0f);
        }

        /* + */
        if ((e.type == SDL_KEYDOWN && (e.key.keysym.sym == SDLK_EQUALS ))) {
            Zoom(-1.0f);
        }

        /* Basic mouse zoom in/out */
        if (e.type == SDL_MOUSEWHEEL) {
            if (ctrl->mouseZoom) {
                if (e.wheel.y > 0.0f) {
                    Zoom(-1.0f);
                } else if (e.wheel.y < 0.0f) {
                    Zoom(+1.0f);
                }
            }
        }

        /* Mouse movement */
        if(e.type == SDL_MOUSEMOTION){
            float xRel = e.motion.xrel;
            float yRel = e.motion.yrel;
            
            OGL_HandleControllerMouse(ctrl, xRel, yRel);
        }

        /* Mouse buttons */
        if(e.type == SDL_MOUSEBUTTONDOWN){
            if (e.button.button == SDL_BUTTON_LEFT){
                hoverCtrl.SetHoveredProvinceAsClicked();
                // std::cout << hoverCtrl.ClickedProvince().Name() << "\n";
            } 

            else if (e.button.button == SDL_BUTTON_RIGHT) {
                hoverCtrl.SetHoveredRealmAsClicked();
                mmm.selectedRealmID = hoverCtrl.ClickedRealm().Id();
                // std::cout << hoverCtrl.ClickedRealm().Name() << "\n";
            }
        }
    }

    return;
}