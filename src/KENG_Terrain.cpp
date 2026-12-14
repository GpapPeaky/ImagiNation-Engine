#include "KENG_Terrain.hpp"

namespace KENG {
    Terrain::Terrain(void) {}
    Terrain::Terrain(ui8 id, std::string name, ui32 effId, ui32 color) {
        this->id = id; 
        this->name = name;
        this->effId = effId; 
        this->color = color; 
    }
    Terrain::~Terrain(void) {}

    ui8 Terrain::Id(void) {
            return id;
    }

    ui32 Terrain::EffId(void) {
        return effId;
    }

    std::string& Terrain::Name(void) {
        return name;
    }

    ui32 Terrain::Color(void) {
        return color;
    }

    ui8 TER::NULL_TER_ID = 0;
} // KENG