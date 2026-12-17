#pragma once

#include "KENG_Utils.hpp"
#include "KENG_EffectParserKeys.hpp"
#include "KENG_EffectType.hpp"

namespace KENG {
    class Effect {
        private:
            ui32 id = 0;                     // Effect id
            ui32 durationInDays = 0;       // Duration in days
            // Access via EffectParserKeys as indeces to the vector
            std::array<f32, static_cast<std::size_t>(EffectParserKeys::EFFECT_KEY_COUNT)> vals = 
                    { 0.0f }; // Actual effect values postive -> adds, negative -> removes
            std::string name = "EFF";
            std::string desc = "EFF_DESC";
        public:
            Effect(void);
            Effect(ui32 id, ui32 duration);

            ~Effect(void);

            ui32 Id(void) const ;

            std::array<f32, static_cast<std::size_t>(EffectParserKeys::EFFECT_KEY_COUNT)> Values(void) const ; // Get the effect values

            // Change a value on an index
            void UpdateValue(std::size_t effectArrayIndex, f32 delta);

            // Set a value to something
            void SetValue(std::size_t effectArrayIndex, f32 value);

            // Get a value
            f32 ValueAt(std::size_t effectArrayIndex) const ;

            f32 ValueOf(EffectParserKeys key) const ;

            ui32 Duration(void) const ;

            void SetName(std::string& str);
            void SetDesc(std::string& str);

            std::string Name(void) const ;
            std::string Desc(void) const ;
    }; // Effect class
} // KENG