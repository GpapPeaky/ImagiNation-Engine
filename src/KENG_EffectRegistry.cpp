#include "KENG_EffectRegistry.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

namespace KENG {

    namespace {
        constexpr const char* EFFECTS_DIR = "effects";

        enum class Source { FILE, DIR };

        struct EffectSource {
            EffectType  type;
            const char* path;   // relative to effects/
            Source      kind;
        };

        // Static layout: only the contents of these files/dirs are variable.
        constexpr EffectSource SOURCES[] = {
            { EffectType::CULTURE_PASSIVE,    "cultures.eff",  Source::FILE },
            { EffectType::RELIGION_PASSIVE,   "religions.eff", Source::FILE },
            { EffectType::IDEAS_PASSIVE,      "ideas.eff",     Source::FILE },
            { EffectType::TERRAIN,            "terrain.eff",   Source::FILE },

            { EffectType::EVENTS_AFTEREFFECT, "events",        Source::DIR  },
            { EffectType::HERITAGE_PASSIVE,   "heritage",      Source::DIR  },
            { EffectType::REALM_TYPE,         "realmtype",     Source::DIR  },
            { EffectType::RESEARCH_PASSIVE,   "research",      Source::DIR  },
            { EffectType::SPIRITS,            "spirits",       Source::DIR  },

            // Not on disk yet. Add when the folders exist:
            { EffectType::MISSION_AFTEREFFECT,   "missions",   Source::DIR },
            { EffectType::DESCISIONS_AFTEREFFECT, "decisions",  Source::DIR },
        };

        // Timed types carry a duration; passive types are permanent (duration 0)
        constexpr bool IsTimed(EffectType t) {
            return t == EffectType::MISSION_AFTEREFFECT
                || t == EffectType::EVENTS_AFTEREFFECT
                || t == EffectType::DESCISIONS_AFTEREFFECT;
        }
    }

    EffectRegistry::EffectRegistry(void) {}
    EffectRegistry::~EffectRegistry(void) {}

    void EffectRegistry::AppendEffects(EffectType type, std::vector<Effect>&& list) {
        auto& bucket = effects.at(static_cast<std::size_t>(type));

        for (auto& e : list) {
            // Catch data-entry mistakes: duration must match the type's lifetime
            if (IsTimed(type) != (e.Duration() > 0)) {
                Utils::LOG_EFF << "[Warning] Effect " << e.Id()
                          << (IsTimed(type) ? " is a timed type but has duration 0\n"
                                            : " is a passive type but has a duration\n");
            }

            // try_emplace does not consume 'e' when the id already exists
            auto [it, inserted] = bucket.try_emplace(e.Id(), std::move(e));
            if (!inserted)
                Utils::LOG_EFF << "[Error] Duplicate effect id " << it->first << "\n";
        }
    }

    std::size_t EffectRegistry::LoadFile(EffectParser& ep, EffectType type, const std::string& fname) {
        const std::size_t before = Count(type);
        AppendEffects(type, ep.ReadEffectFile(fname));
        return Count(type) - before;
    }

    std::size_t EffectRegistry::LoadDirectory(EffectParser& ep, EffectType type, const std::string& dir) {
        std::error_code ec;
        if (!fs::is_directory(dir, ec)) {
            Utils::LOG_EFF << "[Error] Effects directory not found: " << dir << "\n";
            return 0;
        }

        // Collect first and sort, so load order (and duplicate-id reports) are deterministic
        std::vector<fs::path> files;
        for (fs::recursive_directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
            if (it->is_regular_file() && it->path().extension() == ".eff")
                files.push_back(it->path());
        }
        std::sort(files.begin(), files.end());

        std::size_t total = 0;
        for (const auto& f : files)
            total += LoadFile(ep, type, f.string());
        return total;
    }

    void EffectRegistry::ReadEffectFiles(EffectParser& ep) {
        Clear();   // safe to call again

        const fs::path root = EFFECTS_DIR;

        for (const auto& src : SOURCES) {
            const std::string path = (root / src.path).string();

            const std::size_t n = (src.kind == Source::FILE)
                                ? LoadFile(ep, src.type, path)
                                : LoadDirectory(ep, src.type, path);

            std::cout << "[Effects] " << path << ": " << n << " loaded\n";
        }
    }

    const Effect* EffectRegistry::Get(EffectType type, ui32 id) const {
        const auto& bucket = effects.at(static_cast<std::size_t>(type));
        auto it = bucket.find(id);
        return it == bucket.end() ? nullptr : &it->second;
    }

    std::size_t EffectRegistry::Count(EffectType type) const {
        return effects.at(static_cast<std::size_t>(type)).size();
    }

    void EffectRegistry::Clear(void) {
        for (auto& bucket : effects) bucket.clear();
    }

} // KENG