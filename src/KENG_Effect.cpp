#include "KENG_Effect.hpp"

namespace KENG {
    Effect::Effect(void) {}
    Effect::Effect(ui32 id, ui32 duration) {
        this->id = id;
        this->durationInDays = duration;
    }

    Effect::~Effect(void) {}

    ui32 Effect::Id(void) const {
        return id;
    }

    std::array<f32, static_cast<std::size_t>(EffectParserKeys::EFFECT_KEY_COUNT)> Effect::Values(void) const {
        return this->vals;
    }

    void Effect::UpdateValue(std::size_t effectArrayIndex, f32 delta) {
        vals.at(effectArrayIndex) += delta;
    }

    void Effect::SetValue(std::size_t effectArrayIndex, f32 value) {
        vals.at(effectArrayIndex) = value;
    }

    f32 Effect::ValueAt(std::size_t effectArrayIndex) const {
        return vals.at(effectArrayIndex);
    }

    f32 Effect::ValueOf(EffectParserKeys key) const {
        return vals[(size_t)key];
    }

    ui32 Effect::Duration(void) const {
        return durationInDays;
    }

    void Effect::SetName(std::string& str) { name = str; }
    void Effect::SetDesc(std::string& str) { desc = str; }

    std::string Effect::Name(void) const { return name; }
    std::string Effect::Desc(void) const { return desc; }
}