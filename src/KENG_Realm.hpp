#pragma once

#include "KENG_Utils.hpp"
#include "KENG_ProvinceRegistry.hpp"
#include "KENG_RealmType.hpp"
#include "KENG_Culture.hpp"

#include <string>
#include <vector>
#include <algorithm>

namespace KENG {
    class Realm {
        private:
            llui id = 0;
            std::vector<llui> provinces; // Province id's further data is taken from the registry
            ui32 color       = 0xffffff; // Realm color
            std::string name = "REALM"; 
            RealmType type;               // Realm type
            Culture primaryCulture;       // Primary culture
            f32 crowns = 0.f;             // Crowns
            f32 yearlyIncome = 0.f;       // Update to apply it /12 per month
            llui men = 0;                 // Manpower
            llui yearlyConscription = 0;  // Update to apply it /12 per month
        public:
            Realm(llui id, std::string name, ui32 color);

            ~Realm(void);

            llui Id(void) const ;

            ui32 Color(void) const ;

            std::string& Name(void);

            bool HasProvince(llui provID);      // Check if the realm own a province of specific id
            bool HasProvince(ProvinceRegistry& pr, ui32 color);       // Check if the realm own a province of specific color

            void AddProvince(llui provID);  // Add province of specific id
            void AddProvince(ProvinceRegistry& pr, ui32 color);  // Add province of specific color
            
            void RemoveProvince(llui provID); // Remove province of specific id
            void RemoveProvince(ProvinceRegistry& pr, ui32 color); // Remove province of specific color

            void InitProvinces(void);   // Assign province ids, read from file realms/ownership/realmName.txt

            Culture& RealmCulture(void) const ; // Get realm primary culture
            
            RealmType& GovernmentType(void) const ; // Get realm type

            std::vector<llui>& Provinces(void);

            llui Crowns(void); // get crowns

            void UpdateYearlyIncome(ProvinceRegistry& preg, EffectRegistry& ereg); // Get total income values

            void UpdateTreasury(void); // Monthly update total income / 12 add to crowns

            f32 YearlyIncome(void);
            f32 MonthlyIncome(void);

            // ------------ Men. ------------

            llui Men(void);

            void UpdateYearlyConscription(ProvinceRegistry& preg, EffectRegistry& ereg);

            void UpdateReserve(void);

            llui YearlyReserve(void);
            llui MonthlyReserve(void);
    };

    namespace RLM {
        extern llui NULL_RLM_ID;
    }
}