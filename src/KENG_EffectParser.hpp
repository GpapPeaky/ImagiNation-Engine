#pragma once

#include "KENG_Utils.hpp"
#include "KENG_Effect.hpp"

#include <fstream>
#include <sstream>
#include <iostream>

namespace KENG {
    class EffectParser {
        private:
            std::unordered_map<EffectParserKeys, std::string> keysStrings;
            std::unordered_map<std::string, EffectParserKeys> keyEnums;
        public:
            EffectParser();
            ~EffectParser();

            // Return the keys
            std::unordered_map<EffectParserKeys, std::string>& Keys(void);
            std::unordered_map<std::string, EffectParserKeys>& KeyEnums(void);
            
            // Check if key
            bool IsKey(std::string key) const ;
            
            // Read an effect block
            std::vector<Effect> ReadEffectFile(std::string fname);
    }; // Effect parser object
} // KENG