#include "KENG_Realm.hpp"

namespace KENG {
    Realm::Realm(llui id, std::string name, ui32 color) {
        this->id = id;
        this->name = name;
        this->color = color;
    }

    Realm::~Realm(void) {}

    llui Realm::Id(void) const {
        return id;
    }

    ui32 Realm::Color(void) const {
        return color;
    }

    std::string& Realm::Name(void) {
        return name;
    }

    bool Realm::HasProvince(llui provID) {
        for (llui id : provinces) {
            if (id == provID) return true;
        }

        return false;
    }

    bool Realm::HasProvince(ProvinceRegistry& pr, ui32 color) {
        llui provID = pr.GetProvince(color).Id();

        return HasProvince(provID);
    }       

    void Realm::AddProvince(llui provID) {
        if (HasProvince(provID)) return; // Already has it

        provinces.push_back(provID);
    }

    void Realm::AddProvince(ProvinceRegistry& pr, ui32 color) {
        if (HasProvince(pr, color)) return; // Already has it
        
        llui provID = pr.GetProvince(color).Id();

        provinces.push_back(provID);
    }
            
    void Realm::RemoveProvince(llui provID) {
        if (!HasProvince(provID)) return; // Doesn't have it

        auto it = std::find(provinces.begin(), provinces.end(), provID);

        if (it != provinces.end()) {
            provinces.erase(it);
        }
    }

    void Realm::RemoveProvince(ProvinceRegistry& pr, ui32 color) {
        if (!HasProvince(pr, color)) return; // Doesn't have it

        llui provID = pr.GetProvince(color).Id();

        RemoveProvince(provID);
    }

    void Realm::InitProvinces(void) {
        std::string strippedName = name;
        // Remove whitespaces
        strippedName.erase(
            std::remove(strippedName.begin(), strippedName.end(), ' '),
            strippedName.end()
        );

        std::string path = "History/owner/" + strippedName + ".txt";

        std::ifstream f(path);

        if (!f.is_open()) {
            Utils::LOG_RLM << "[Warning] No ownership file for the realm " << name << "\n";
            return;
        }

        provinces.clear();

        llui provID;

        while (f >> provID) {
            provinces.push_back(provID);
        }

        f.close();
    }

    std::vector<llui>& Realm::Provinces(void) {
        return provinces;
    }

    llui Realm::Crowns(void) {
        return static_cast<llui>(crowns);
    }

    void Realm::UpdateYearlyIncome(ProvinceRegistry& preg, EffectRegistry& ereg) {
        yearlyIncome = 0; // There might exist a better solution

        for (llui id : provinces) {
            Province& p = preg.GetProvince(id);

            yearlyIncome += p.GetIncome(ereg);
        }
    }

    void Realm::UpdateTreasury(void) {
        crowns += MonthlyIncome();

        std::clamp(crowns, 0.f, static_cast<f32>(INT64_MAX));
    }

    f32 Realm::YearlyIncome(void) {
        return yearlyIncome;
    }

    f32 Realm::MonthlyIncome(void) {
        return YearlyIncome() / 12;
    }

    llui Realm::Men(void) {
        return men;
    }

    void Realm::UpdateYearlyConscription(ProvinceRegistry& preg, EffectRegistry& ereg) {
        yearlyConscription = 0;

        for (llui id : provinces) {
            Province& p = preg.GetProvince(id);

            yearlyConscription += p.GetMen(ereg);
        }
    }

    void Realm::UpdateReserve(void) {
        men += MonthlyReserve();

        std::clamp(men, 0LLU, static_cast<llui>(LONG_MAX));
    }

    llui Realm::YearlyReserve(void) {
        return yearlyConscription;
    }

    llui Realm::MonthlyReserve(void) {
        return static_cast<llui>(YearlyReserve() / 12);
    }

    namespace RLM {
        llui NULL_RLM_ID = 0xffffffff;
    }
}