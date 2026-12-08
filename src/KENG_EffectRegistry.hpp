#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include "KENG_EffectParser.hpp"
#include "KENG_Effect.hpp"
#include "KENG_EffectType.hpp"

namespace KENG {
    class EffectRegistry {
        private:
            // One bucket per EffectType, keyed by effect id (ids are unique per type, start at id 1)
            std::array<
                std::unordered_map<ui32, Effect>,
                static_cast<std::size_t>(EffectType::EFFECT_TYPES)
            > effects;

            // Move effects into the registry; duplicate per type ids are rejected
            void AppendEffects(EffectType type, std::vector<Effect>&& list);

            // Load every .eff file under dir (recursive, sorted) into one type. Returns count added.
            std::size_t LoadDirectory(EffectParser& ep, EffectType type, const std::string& dir);

        public:
            EffectRegistry(void);
            ~EffectRegistry(void);

            // Loads all effects from effects/ and organises them by type
            void ReadEffectFiles (EffectParser& ep);

            // Read a single file and add its effects. Returns how many were added.
            std::size_t LoadFile(EffectParser& ep, EffectType type, const std::string& fname);

            // nullptr if missing. Pointer stays valid until Clear()/Init()/destruction.
            const Effect* Get(EffectType type, ui32 id) const;

            std::size_t Count(EffectType type) const;
            void Clear(void);
    }; // Effect Registry. Realms, research etc. dereference ONCE, effects from here, by adding/removing

} // KENG