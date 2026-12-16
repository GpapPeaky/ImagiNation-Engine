#include "auxf/includes.aux"

namespace KENG::INIT {
    void OpenGL(OGL_Camera*& cam, OGL_Controller*& ctrl, OGL_Object*& rootObj) {
        SDL2_InitWin();
        OGL_InitContext(SDL2_Win);
        OGL_InitShaderRegistry();
        OGL_CreateShaderProgram("mapmask", OGLS_TRS_MVP_TextureV, INATE_SHADER_RealmMaskF); /* Pushed into the registry */
        OGL_CreateShaderProgram("provinceoutline", OGLS_TRS_MVP_ColorV, INATE_SHADER_ProvOutlineMaskF); /* No texture, we render geometry */

        /* Main controller, camera and bindings */
        ctrl = OGL_CreateController(15.0f, 0.1f);
        cam = OGL_CreateCamera({0.0f, 0.0f, 50.0f}, {0, 1, 0}, 0.0f, 0.0f);
        OGL_BindCameraToController(ctrl, cam);
        OGL_BindCameraToRenderView(cam);
        OGL_BindControllerWASD2D(ctrl);

        rootObj = OGL_CreateObject(OGL_GetShader("rootobj"));
        OGL_Scene = OGL_CreateNode(rootObj, "root");
    }

    void Registries(ProvinceRegistry& preg, RealmRegistry& rreg, EffectRegistry& ereg, EffectParser& epar, GoodsRegistry& greg, TerrainList& terlist) {
        preg.ReadProvinceFile();
        preg.ReadDevelopmentFile();
        
        rreg.ReadRealmFile();
        rreg.Print(preg);
        
        ereg.ReadEffectFiles(epar);
        
        greg.ReadGoodsFile();
        greg.Print();
        
        terlist.ReadTerrainFile(); // Read possible terrain types and applied effects
        
        preg.ReadTerrainFile(terlist); // Read province terrain types
        
        preg.Print(terlist);
    }
}