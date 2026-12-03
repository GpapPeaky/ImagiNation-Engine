#include "KENG_EffectRegistry.hpp"

namespace KENG {
    EffectRegistry::EffectRegistry(void) {}
    EffectRegistry::~EffectRegistry(void) {}

    void EffectRegistry::AppendEffects(EffectType type, std::vector<Effect> effects) {
        for (auto effect : effects) {
            this->effects.at((size_t)type).push_back(effect);
        }
    }
}