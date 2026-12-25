#include "KENG_Province.hpp"

namespace KENG {
    Province::Province(llui id, std::string name, ui32 color) {
        this->id = id;
        this->name = name;
        this->color = color;
        this->dev = {1, 1, 1};
    }

    Province::~Province(void) {}

    std::string& Province::Name(void) {
        return name;
    }
    
    llui Province::Id(void) const {
        return id;
    }

    ui32 Province::Color(void) const {
        return color;
    }
    
    Development& Province::Dev(void) { return dev; }
    const Development& Province::Dev(void) const { return dev; }

    f32 Province::Unrest(void) {
        return unrest;
    }

    f32 Province::Control(EffectRegistry& ereg) {
        Effect* terrainEffect = ereg.Get(EffectType::TERRAIN, GetTerrain());

        f32 effectiveControl = (control + terrainEffect->ValueOf(EffectParserKeys::CONTROL_FLAT) - unrest);

        return effectiveControl;
    }


    f32 Province::GetIncome(EffectRegistry& ereg) {
        Effect* terrainEffect = ereg.Get(EffectType::TERRAIN, GetTerrain());
        // ... research, spirits, local good bonus etc
        // ...
        // ...
        // ...
        f32 localTax = dev.adm / 4.2f;

        return
            (dev.prd / 2.1f) // Good price // *
            // adm efficiency
            // prod efficiency
            // effects if any
            + (terrainEffect->ValueOf(EffectParserKeys::TAX_FLAT))
            + (localTax + (terrainEffect->ValueOf(EffectParserKeys::TAX_PER) / 100.0f) * localTax)

            * (control + terrainEffect->ValueOf(EffectParserKeys::CONTROL_FLAT) - unrest) / 100.0f; // control
    }

    llui Province::GetMen(EffectRegistry& ereg) {
        Effect* terrainEffect = ereg.Get(EffectType::TERRAIN, GetTerrain());
        // ... research, spirits, local good bonus etc
        // ...
        // ...
        // ...
        f32 localMenBase = dev.mil * 100.f;

        return
            // effects if any
            static_cast<llui>(terrainEffect->ValueOf(EffectParserKeys::MANPOWER_FLAT))
            + static_cast<llui>(
                    (localMenBase + (terrainEffect->ValueOf(EffectParserKeys::MANPOWER_PER) / 100.0f) * localMenBase)
                *   (control + terrainEffect->ValueOf(EffectParserKeys::CONTROL_FLAT) - unrest) / 100.0f  // control
            );
    }

    void Province::SetTerrain(ui8 terId) {
        this->terId = terId;
    }

    ui8 Province::GetTerrain(void) {
        return terId;
    }

    std::string Province::GetTerrainName(TerrainList& terlist) {
        if (terId == 0) return "None";
        return terlist.GetTerrain(terId).Name();
    }

    namespace PROV {
        llui NULL_PROV_ID = 0xffffffff;
    }
}