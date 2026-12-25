#include "auxf/includes.aux"

i32 main(i32, char**){
    OGL_Camera* cam         = nullptr;
    OGL_Controller* ctrl    = nullptr;
    OGL_Object* rootObj     = nullptr;
    KENG::INIT::OpenGL(cam, ctrl, rootObj);

    /* Registries */
    KENG::ProvinceRegistry preg;
    KENG::RealmRegistry rreg;
    KENG::EffectParser epar;
    KENG::EffectRegistry ereg;
    KENG::GoodsRegistry greg;
    KENG::TerrainList terlist;
    KENG::ProvinceInspector inspec;
    KENG::INIT::Registries(preg, rreg, ereg, epar, greg, terlist);

    // NOTE:
    //
    // int a = 10;
    // int b = 20;
    // int& ref = a;  // ref refers to a
    // ref = b;       // Copies b's VALUE into a
    //
    KENG::Realm nullRealm(KENG::RLM::NULL_RLM_ID, "nullrlm", 0xffffff);
    KENG::Realm* playerRealm = &nullRealm;

    /* Clock */
    KENG::Clock ck;
    ui8 gameCycles = 0;

    const f32 mapScale = 30.f;
    
    OGL_Object* provinceMapObj = OGL_CreateObject(OGL_GetShader("tex"));       /* Not need for an object node */
    OGL_CreateTextureQuad(*provinceMapObj->mesh);
    OGL_LoadBitmapToObject(*provinceMapObj, "History/provinces/province_map.png");
    TRS::S(*provinceMapObj, {mapScale * SDL2_AspectRatio, mapScale, 1.f});

    /* Text rendering */
    OGL_Object* glyphRenderObject = OGL_CreateObject(OGL_GetShader("glyph"));
    OGL_CreateTextQuad(*glyphRenderObject->mesh);

    /* Realm mask rendering, shader auxilliaries */
    OGL_Object* maskedMap = OGL_CreateObject(OGL_GetShader("mapmask"));
    OGL_CreateTextureQuad(*maskedMap->mesh);
    TRS::S(*maskedMap, {mapScale * SDL2_AspectRatio, mapScale, 1.f});

    /* Background */
    OGL_Object* bgObject = OGL_CreateObject(OGL_GetShader("tex"));
    OGL_CreateTextureQuad(*bgObject->mesh);
    OGL_LoadBitmapToObject(*bgObject, "assets/img/bg.png");
    TRS::S(*bgObject, {mapScale * SDL2_AspectRatio, mapScale, 1.f});

    /* CPU Side for palettes and realm mask */
    i32 provMapW, provMapH;
    std::vector<std::array<f32,3>> realmPaletteCPU   = KENG::GPU::BuildRealmPaletteCPU(rreg, preg.Count());
    std::vector<std::array<f32,3>> incomePaletteCPU  = KENG::GPU::BuildIncomePaletteCPU(preg, preg.Count(), ereg);
    std::vector<std::array<f32,3>> terrainPaletteCPU = KENG::GPU::BuildTerrainPaletteCPU(preg, preg.Count(), terlist);

    /* Realm mask */
    KENG::GPU::MapMaskMaterial mmm;
    mmm.mat.shader      = OGL_GetShader("mapmask");
    mmm.provinceCount   = (float)(preg.Count() + 1);
    mmm.provIdxTex      = KENG::GPU::BuildProvinceIndexTexture("History/provinces/province_map.png", preg, provMapW, provMapH);
    mmm.rlmIdxTex       = KENG::GPU::BuildRealmIndexTexture(preg, rreg);
    mmm.realmPalTex     = KENG::GPU::BuildRealmPaletteTexture(realmPaletteCPU);
    mmm.devPalTex       = KENG::GPU::BuildDevPaletteTexture(preg, preg.Count());
    mmm.incomePalTex    = KENG::GPU::BuildIncomePaletteTexture(incomePaletteCPU);
    mmm.terrainPalTex   = KENG::GPU::BuildTerrainPaletteTexture(terrainPaletteCPU);

    // whenever any province's development changes
    // KENG::GPU::UpdateDevPaletteTexture(mmm.devPalTex, preg, provinceCount);
    // anytime:
    // KENG::GPU::UpdateIncomePaletteTexture(mmm.incPalTex, preg, provinceCount);

    /* Outlines */
    OGL_Object* provinceOutlines = OGL_CreateObject(OGL_GetShader("provinceoutline"));
    std::vector<glm::vec3> outlineVertices = KENG::GPU::BuildProvinceOutlineVertices("History/provinces/province_map.png", provMapW, provMapH);
    OGL_CreateLineMesh(*provinceOutlines->mesh, outlineVertices);
    TRS::S(*provinceOutlines, {mapScale * SDL2_AspectRatio, mapScale, 1.f}); // Match scale

    /* Font */
    ui32 hoverFontHeight = 22;
    ui32 UIClockFontHeight = 20;
    ui32 UIProvInpecFontHeight = 16;
    FT_Library FTLib = OGL_InitFreeType();
    FT_Face provinceHover_FTFace = OGL_LoadFont(FTLib, "assets/fonts/LibreCaslonDisplay-Regular.ttf", hoverFontHeight);
    FT_Face UIClock_FTFace = OGL_LoadFont(FTLib, "assets/fonts/LibreCaslonDisplay-Regular.ttf", UIClockFontHeight);
    FT_Face UIProvInspec_FTFace = OGL_LoadFont(FTLib, "assets/fonts/LibreCaslonDisplay-Regular.ttf", UIProvInpecFontHeight);
    std::map<char, OGL_Character> hover_CharMap = OGL_LoadCharacters(provinceHover_FTFace);
    std::map<char, OGL_Character> UIClock_CharMap = OGL_LoadCharacters(UIClock_FTFace);
    std::map<char, OGL_Character> UIProvInspec_CharMap = OGL_LoadCharacters(UIProvInspec_FTFace);
    // FT_Done_Face(face); // Do when we are done with it, will be used in realm names which are dynamic so we keep it 

    /* Controllers */
    KENG::HoverController hoverCtrl;

    /* Hierarchy */
    // OGL_AttachChild(OGL_Scene, onodeRealmMap);           // Render manually, to avoid some problems

    ui32 lastTime = SDL_GetTicks();
    bool realmPicked = false;
    while (!realmPicked) {
        ui32 now = SDL_GetTicks();
        OGL_GameDt = (now - lastTime) / 1000.0f;            /* Convert to seconds */
        lastTime = now;

        SDL_GetMouseState(&ctrl->lastX, &ctrl->lastY);
        KENG::SDL2::HandleRealmPickEvents(realmPicked, ctrl, hoverCtrl, rreg, mmm, *playerRealm, preg, provinceMapObj);      /* Creates a new event to poll per call (Might need to be optimised) */
        const ui8* keys = SDL_GetKeyboardState(NULL);
        OGL_HandleControllerKeyboard(ctrl, keys, OGL_GameDt);

        /* Rendering order matters */
        /* Need to pass each uniform before drawing */
        
        /* Updates */
        OGL_SetScreenBackground(0.f, 0.f, 0.f, 1.f);
        OGL_RenderVisitChildren(OGL_Scene); // Normal render visit for other objects
        
        KENG::GPU::RenderProvinceOutlines(provinceOutlines, {0.0f, 0.0f, 0.0f}); /* Outlines, on top of the realm masks */
        KENG::GPU::RenderMapMask(maskedMap, mmm); /* Actual coloured realm map rendering */
        OGL_Render(bgObject); // Manually render, figure this out
        
        llui hoveredRealmID = hoverCtrl.HoverRealm().Id();
        llui leftClickedRealmID = hoverCtrl.ClickedRealm().Id();

        if (playerRealm->Id() == KENG::RLM::NULL_RLM_ID) {
            OGL_RenderText(*glyphRenderObject, "Please select a realm to play as", \
                SDL2_WinWidth / 2, SDL2_WinHeight / 2, 1.0f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        } else {
            OGL_RenderText(*glyphRenderObject, "Selected " + playerRealm->Name(), \
                SDL2_WinWidth / 2, SDL2_WinHeight / 2, 1.0f, {1.f, 1.f, 1.f}, UIClock_CharMap);

            OGL_RenderText(*glyphRenderObject, "Press enter to play", \
                SDL2_WinWidth / 2, SDL2_WinHeight / 2 + UIClockFontHeight, 1.0f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        }

        // Hovering
        if (hoveredRealmID != KENG::RLM::NULL_RLM_ID) {
            #if defined(INE_DEBUG)
                OGL_RenderText(*glyphRenderObject, hoverCtrl.HoverRealm().Name(), \
                (f32)ctrl->lastX + (f32)hoverFontHeight, (f32)ctrl->lastY + (f32)(hoverFontHeight * 2), \
                1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);
            #endif
        }

        // Clicked
        if (leftClickedRealmID != KENG::RLM::NULL_RLM_ID) {
            playerRealm = &rreg.GetRealm(leftClickedRealmID);
        }

        /* Swap frame buffers */
        SDL_GL_SwapWindow(SDL2_Win);

        /* Accumulate time */
        OGL_GameTime += OGL_GameDt;
        /* Frame limiter to OGL_FrameLimit FPS */
        ui32 frameTime = SDL_GetTicks() - now;
        if(frameTime < 1000 / OGL_FrameLimit){
            SDL_Delay(1000 / OGL_FrameLimit - frameTime);
        }
    }

    /* Initial update */
    for (auto& rlm : rreg.Realms()) {
        rlm.UpdateYearlyIncome(preg, ereg);
        rlm.UpdateTreasury(); // Provide the monthly income

        rlm.UpdateYearlyConscription(preg, ereg);
        rlm.UpdateReserve();
    }

    lastTime = SDL_GetTicks();
    bool OGL_GameQuit = false;
    while(!OGL_GameQuit){
        ui32 now = SDL_GetTicks();
        OGL_GameDt = (now - lastTime) / 1000.0f;            /* Convert to seconds */
        lastTime = now;

        SDL_GetMouseState(&ctrl->lastX, &ctrl->lastY);
        KENG::SDL2::HandleEvents(OGL_GameQuit, ctrl, hoverCtrl, preg, rreg, provinceMapObj, mmm, ck);      /* Creates a new event to poll per call (Might need to be optimised) */
        const ui8* keys = SDL_GetKeyboardState(NULL);
        OGL_HandleControllerKeyboard(ctrl, keys, OGL_GameDt);
        
        /* Rendering order matters */
        /* Need to pass each uniform before drawing */
        
        /* Updates */
        OGL_SetScreenBackground(0.f, 0.f, 0.f, 1.f);
        OGL_RenderVisitChildren(OGL_Scene); // Normal render visit for other objects
        
        KENG::GPU::RenderProvinceOutlines(provinceOutlines, {0.0f, 0.0f, 0.0f}); /* Outlines, on top of the realm masks */
        KENG::GPU::RenderMapMask(maskedMap, mmm); /* Actual coloured realm map rendering */
        OGL_Render(bgObject); // Manually render, figure this out
        
        llui hoveredProvinceID = hoverCtrl.HoverProv().Id();
        llui hoveredRealmID = hoverCtrl.HoverRealm().Id();
        llui leftClickedProvinceID = hoverCtrl.ClickedProvince().Id();
        llui rightClickedRealmID = hoverCtrl.ClickedRealm().Id();

        // Hovering
        if (hoveredProvinceID != KENG::PROV::NULL_PROV_ID && hoveredRealmID != KENG::RLM::NULL_RLM_ID) {
            #if defined(INE_DEBUG)
                OGL_RenderText(*glyphRenderObject, hoverCtrl.HoverProv().Name(), \
                (f32)ctrl->lastX + (f32)hoverFontHeight, (f32)ctrl->lastY + (f32)(hoverFontHeight / 2), \
                1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);

                OGL_RenderText(*glyphRenderObject, hoverCtrl.HoverRealm().Name(), \
                (f32)ctrl->lastX + (f32)hoverFontHeight, (f32)ctrl->lastY + (f32)(hoverFontHeight * 2), \
                1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);

                OGL_RenderText(*glyphRenderObject, std::to_string(hoveredProvinceID), \
                (f32)ctrl->lastX + (f32)hoverFontHeight, (f32)ctrl->lastY + (f32)(hoverFontHeight * 3), \
                1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);

                OGL_RenderText(*glyphRenderObject, "Treasury: " + KENG::Utils::Fmt2(hoverCtrl.HoverRealm().Crowns()), \
                (f32)ctrl->lastX + (f32)hoverFontHeight, (f32)ctrl->lastY + (f32)(hoverFontHeight * 6), \
                1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);
            #endif
        }

        if (rightClickedRealmID != KENG::RLM::NULL_RLM_ID) {
            OGL_RenderText(*glyphRenderObject, hoverCtrl.ClickedRealm().Name(), \
            0.0f, hoverFontHeight * 2, \
            1.0f, {1.0f, 1.0f, 1.0f}, hover_CharMap);
        } 

        /* Prov inspector */
        inspec.DrawProvinceInfo(leftClickedProvinceID, preg, glyphRenderObject, UIProvInspec_CharMap, UIClock_CharMap, UIProvInpecFontHeight, UIClockFontHeight, ereg);

        OGL_RenderText(*glyphRenderObject, "Clock speed: " + ck.SpeedName(ck.GetSpeed()), \
        static_cast<f32>(SDL2_WinWidth) - 600.f, UIClockFontHeight, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);

        OGL_RenderText(*glyphRenderObject, ck.GetCalendar().ToString(), \
                static_cast<f32>(SDL2_WinWidth) - 600.f, UIClockFontHeight * 2, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
                
        OGL_RenderText(*glyphRenderObject, playerRealm->Name(), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        
        OGL_RenderText(*glyphRenderObject, "CROWNS: " + KENG::Utils::Fmt1(playerRealm->Crowns()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 2, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        
        OGL_RenderText(*glyphRenderObject, "MONTHLY INCOME: " + KENG::Utils::Fmt2(playerRealm->MonthlyIncome()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 3, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        
        OGL_RenderText(*glyphRenderObject, "YEARLY INCOME: " + KENG::Utils::Fmt2(playerRealm->YearlyIncome()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 4, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);

        OGL_RenderText(*glyphRenderObject, "MEN: " + std::to_string(playerRealm->Men()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 5, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);

        OGL_RenderText(*glyphRenderObject, "MONTHLY CONSCRIPTION: " + std::to_string(playerRealm->MonthlyReserve()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 6, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        
        OGL_RenderText(*glyphRenderObject, "YEARLY CONSCRIPTION: " + std::to_string(playerRealm->YearlyReserve()), \
            static_cast<f32>(SDL2_WinWidth) - 400.f, UIClockFontHeight * 7, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        

        if (ck.IsPaused()) {
            OGL_RenderText(*glyphRenderObject, "PAUSED", \
                static_cast<f32>(SDL2_WinWidth) - 600.f, UIClockFontHeight * 3, 1.f, {1.f, 1.f, 1.f}, UIClock_CharMap);
        }

        /* TEST */
        // static bool addedOther = false;
        // if (!addedOther) {
            // KENG::Realm& rlm = rreg.Realms().at(1);
            // // Added new provs, update realm map mask palette texture
            // rlm.AddProvince(0); // -> ADDS THE SEA, AVOID
            // rlm.AddProvince(1);
            // KENG::GPU::UpdateRealmPaletteEntry(mmm.palTex, 1, KENG::Utils::UnpackRGB_01(rlm.Color()));
            // rlm.AddProvince(2);
            // KENG::GPU::UpdateRealmPaletteEntry(mmm.palTex, 2, KENG::Utils::UnpackRGB_01(rlm.Color()));
            // rlm.AddProvince(3);
            // KENG::GPU::UpdateRealmPaletteEntry(mmm.palTex, 3, KENG::Utils::UnpackRGB_01(rlm.Color()));
        // }
        
        /* Swap frame buffers */
        SDL_GL_SwapWindow(SDL2_Win);
        
        gameCycles++;
        if (!ck.IsPaused()) {
            if (gameCycles % static_cast<ui8>(ck.GetSpeed()) == 0) {
                if (ck.Update()) { // MONTHLY TICK
                    for (auto& rlm : rreg.Realms()) {
                        rlm.UpdateYearlyIncome(preg, ereg);
                        rlm.UpdateTreasury(); // Provide the monthly income

                        rlm.UpdateYearlyConscription(preg, ereg);
                        rlm.UpdateReserve();
                    }

                } // Game updates, not graphical ones

            }
        }
            
        /* Accumulate time */
        OGL_GameTime += OGL_GameDt;
        /* Frame limiter to OGL_FrameLimit FPS */
        ui32 frameTime = SDL_GetTicks() - now;
        if(frameTime < 1000 / OGL_FrameLimit){
            SDL_Delay(1000 / OGL_FrameLimit - frameTime);
        }
    }

    /* Cleanup */
    SDL_DestroyWindow(SDL2_Win);
    SDL_Quit();

    return SUCCESS; 
}
