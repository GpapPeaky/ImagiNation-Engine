#include "KENG_EffectParser.hpp"

namespace KENG {
    EffectParser::EffectParser(void) {
        keysStrings = {
            {EffectParserKeys::CONTROL_PER, "CTRL%"},
            {EffectParserKeys::CONTROL_FLAT, "CTRL"},
            {EffectParserKeys::TAX_PER, "TAX%"},
            {EffectParserKeys::TAX_FLAT, "TAX"},
            {EffectParserKeys::GOODS_GAIN_FLAT, "GOODS_GAIN"},
            {EffectParserKeys::GOODS_GAIN_PER, "GOODS_GAIN%"},

            {EffectParserKeys::BUILDING_COST_PER, "BUILD_COST%"},
            {EffectParserKeys::DEV_COST_PER, "DEV_COST%"},

            {EffectParserKeys::TAX_GAIN_PER_TAX_DEV_FLAT, "TAX_PER_TAX_DEV"},
            {EffectParserKeys::TAX_GAIN_PER_TAX_DEV_PER, "TAX_PER_TAX_DEV%"},
            {EffectParserKeys::GOODS_GAIN_PER_PROD_DEV_FLAT, "GOODS_GAIN_PER_PROD_DEV"},
            {EffectParserKeys::GOODS_GAIN_PER_PROD_DEV_PER, "GOODS_GAIN_PER_PROD_DEV%"},

            {EffectParserKeys::MANPOWER_PER, "MNPOWER%"},
            {EffectParserKeys::MANPOWER_FLAT, "MNPOWER"},
            {EffectParserKeys::MANPOWER_REINFORMENT_PER, "UNIT_MNPOWER_REINFORCE%"},
            {EffectParserKeys::RECRUIT_COST_PER, "UNIT_RECRUIT_COST%"},
            {EffectParserKeys::RECRUIT_TIME_PER, "UNIT_RECRUIT_TIME%"},
        
            /* Applies to leaders not units directly */
            {EffectParserKeys::LEADER_LIGHT_ATTACK_FLAT, "LEADER_LATT"},
            {EffectParserKeys::LEADER_LIGHT_ATTACK_PER, "LEADER_LATT%"},
            {EffectParserKeys::LEADER_HEAVY_ATTACK_FLAT, "LEADER_HATT"},
            {EffectParserKeys::LEADER_HEAVY_ATTACK_PER, "LEADER_HATT%"},
            {EffectParserKeys::LEADER_CASUALTIES_DEALT_PER, "LEADER_CAS_DEALT%"},
            {EffectParserKeys::LEADER_LIGHT_DEFENSE_PER, "LEADER_LDEF%"},
            {EffectParserKeys::LEADER_LIGHT_DEFENSE_FLAT, "LEADER_LDEF"},
            {EffectParserKeys::LEADER_HEAVY_DEFENSE_PER, "LEADER_HDEF%"},
            {EffectParserKeys::LEADER_HEAVY_DEFENSE_FLAT, "LEADER_HDEF"},
            {EffectParserKeys::LEADER_MORALE_REINFORCEMENT_PER, "LEADER_MORALE_REINFORCE%"},
            {EffectParserKeys::LEADER_SPEED_PER, "LEADER_SPD%"},
            {EffectParserKeys::LEADER_TACTICS_FLAT, "LEADER_TACTICS"},
    
            {EffectParserKeys::LIGHT_UNIT_LIGHT_ATTACK_FLAT,"UNIT_LUNIT_LATT" },
            {EffectParserKeys::LIGHT_UNIT_LIGHT_ATTACK_PER,"UNIT_LUNIT_LATT%" },
            {EffectParserKeys::LIGHT_UNIT_HEAVY_ATTACK_FLAT,"UNIT_LUNIT_HATT" },
            {EffectParserKeys::LIGHT_UNIT_HEAVY_ATTACK_PER,"UNIT_LUNIT_HATT%" },
            {EffectParserKeys::LIGHT_UNIT_CASUALTIES_DEALT_PER,"UNIT_LUNIT_CAS_DEALT%" },
            {EffectParserKeys::LIGHT_UNIT_LIGHT_DEFENSE_PER,"UNIT_LUNIT_LDEF%" },
            {EffectParserKeys::LIGHT_UNIT_LIGHT_DEFENSE_FLAT,"UNIT_LUNIT_LDEF" },
            {EffectParserKeys::LIGHT_UNIT_HEAVY_DEFENSE_PER,"UNIT_LUNIT_HDEF%" },
            {EffectParserKeys::LIGHT_UNIT_HEAVY_DEFENSE_FLAT,"UNIT_LUNIT_DEF" },
    
            {EffectParserKeys::HEAVY_UNIT_LIGHT_ATTACK_FLAT,"UNIT_HUNIT_LATT" },
            {EffectParserKeys::HEAVY_UNIT_LIGHT_ATTACK_PER,"UNIT_HUNIT_LATT%" },
            {EffectParserKeys::HEAVY_UNIT_HEAVY_ATTACK_FLAT,"UNIT_HUNIT_HATT" },
            {EffectParserKeys::HEAVY_UNIT_HEAVY_ATTACK_PER,"UNIT_HUNIT_HATT%" },
            {EffectParserKeys::HEAVY_UNIT_CASUALTIES_DEALT_PER,"UNIT_HUNIT_CAS_DEALT%" },
            {EffectParserKeys::HEAVY_UNIT_LIGHT_DEFENSE_PER,"UNIT_HUNIT_LDEF%" },
            {EffectParserKeys::HEAVY_UNIT_LIGHT_DEFENSE_FLAT,"UNIT_HUNIT_LDEF" },
            {EffectParserKeys::HEAVY_UNIT_HEAVY_DEFENSE_PER,"UNIT_HUNIT_HDEF%" },
            {EffectParserKeys::HEAVY_UNIT_HEAVY_DEFENSE_FLAT,"UNIT_HUNIT_HDEF" },
    
            {EffectParserKeys::AUX_UNIT_LIGHT_ATTACK_FLAT,"UNIT_AUNIT_LATT" },
            {EffectParserKeys::AUX_UNIT_LIGHT_ATTACK_PER,"UNIT_AUNIT_LATT%" },
            {EffectParserKeys::AUX_UNIT_HEAVY_ATTACK_FLAT,"UNIT_AUNIT_HATT" },
            {EffectParserKeys::AUX_UNIT_HEAVY_ATTACK_PER,"UNIT_AUNIT_HATT%" },
            {EffectParserKeys::AUX_UNIT_CASUALTIES_DEALT_PER,"UNIT_AUNIT_CAS_DEALT%" },
            {EffectParserKeys::AUX_UNIT_LIGHT_DEFENSE_PER,"UNIT_AUNIT_LDEF%" },
            {EffectParserKeys::AUX_UNIT_LIGHT_DEFENSE_FLAT,"UNIT_AUNIT_LDEF" },
            {EffectParserKeys::AUX_UNIT_HEAVY_DEFENSE_PER,"UNIT_AUNIT_HDEF%" },
            {EffectParserKeys::AUX_UNIT_HEAVY_DEFENSE_FLAT,"UNIT_AUNIT_HDEF" },
    
            {EffectParserKeys::ACCEPTED_CULTURAL_CONVERSION_COST_PER, "ACCEPTED_CULTURAL_CONVERSION_COST%"},
            {EffectParserKeys::NON_ACCEPTED_CULTURAL_CONVERSION_COST_PER, "CULTURAL_CONVERSION_COST%"},
            {EffectParserKeys::CULTURAL_ACCEPTANCE_COST_PER, "CULTURAL_ACCEPTANCE_COST%"},
            {EffectParserKeys::RELIGIOUS_CONVERSION_COST_PER, "RELIGIOUS_CONVERSION_COST%"},
            
            {EffectParserKeys::STABILITY_INCREASE_COST_PER, "STAB_COST%"},
            {EffectParserKeys::UNREST, "UNREST"}
        };

        // Build reverse
        for (const auto& [k, name] : keysStrings) keyEnums[name] = k;
    }

    EffectParser::~EffectParser(void) {}

    std::unordered_map<EffectParserKeys, std::string>& EffectParser::Keys(void) {
        return keysStrings;
    }

    std::unordered_map<std::string, EffectParserKeys>& EffectParser::KeyEnums(void) {
        return keyEnums;
    }

    bool EffectParser::IsKey(std::string key) const {
        for (const auto& pair : keysStrings)
            if (pair.second == key) return true;

        return false;
    }

    static std::string Trim(const std::string& s) {
        const char* ws = " \t\r\n";
        size_t b = s.find_first_not_of(ws);
        if (b == std::string::npos) return "";
        size_t e = s.find_last_not_of(ws);
        return s.substr(b, e - b + 1);
    }
    
    // Read an effect file, and return it as a vector of effects
    std::vector<Effect> EffectParser::ReadEffectFile(std::string fname) {
        std::vector<Effect> readEffects;
    
        std::ifstream file(fname);
        if (!file) {
            Utils::LOG_EFF << "[Error] Couldn't open " << fname << "\n";
            return readEffects;
        }
    
        EffectParser parser;
        const auto keyEnums = parser.KeyEnums();   // string -> enum
    
        Effect current;
        bool inEffect = false;
    
        auto flush = [&]() {
            if (inEffect) readEffects.push_back(current);
            inEffect = false;
        };
    
        std::string line;
        int lineNum = 0;
    
        while (std::getline(file, line)) {
            ++lineNum;
    
            // Peek at the first token on the RAW line, so NAME/DESC text keeps any '#'
            size_t start = line.find_first_not_of(" \t\r");
            if (start == std::string::npos) continue;
            size_t end = line.find_first_of(" \t\r", start);
            std::string first = line.substr(start, end == std::string::npos ? end : end - start);
    
            if (first == "NAME" || first == "DESC") {
                if (!inEffect) {
                    Utils::LOG_EFF << "[Error] " << fname << ":" << lineNum
                            << " " << first << " outside an EFFECT block\n";
                    continue;
                }
                std::string text = (end == std::string::npos) ? "" : Trim(line.substr(end));
                if (first == "NAME") current.SetName(text);
                else                 current.SetDesc(text);
                continue;
            }
    
            // Everything else: strip comments, then parse tokens
            size_t pos = line.find('#');
            if (pos != std::string::npos) line.erase(pos);
    
            std::istringstream iss(line);
            std::string token;
            if (!(iss >> token)) continue; // Empty / comment only
    
            if (token == "EFFECT") {
                flush();
                ui32 id, days;
                if (!(iss >> id >> days)) {
                    Utils::LOG_EFF << "[Error] " << fname << ":" << lineNum
                            << " EFFECT needs <id> <duration_days>\n";
                    continue;
                }
                current  = Effect(id, days);   // fresh effect: empty name/desc, zeroed values
                inEffect = true;
                continue;
            }
    
            if (token == "END") { flush(); continue; }
    
            if (!inEffect) {
                Utils::LOG_EFF << "[Error] " << fname << ":" << lineNum
                        << " '" << token << "' outside an EFFECT block\n";
                continue;
            }
    
            auto it = keyEnums.find(token);
            if (it == keyEnums.end()) {
                Utils::LOG_EFF << "[Error] " << fname << ":" << lineNum
                        << " unknown effect key " << token << "\n";
                continue;
            }
    
            f32 value;
            if (!(iss >> value)) {
                Utils::LOG_EFF << "[Error] " << fname << ":" << lineNum
                        << " missing/invalid value for " << token << "\n";
                continue;
            }
    
            current.UpdateValue(static_cast<std::size_t>(it->second), value);
        }
    
        flush(); // file ended without a final END
        return readEffects;
    }
} // KENG