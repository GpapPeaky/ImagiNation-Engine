#pragma once

namespace KENG {
    enum class GoodTypes {
        // --- Agricultural Staples & Food ---
        GRAIN = 0,
        LIVESTOCK,
        FISH,
        SALT,
        OLIVES,
        FRUIT,
        SUGAR,

        // --- Beverages ---
        WINE,
        ALE,
        TEA,

        // --- Metals & Mining ---
        IRON,
        COPPER,
        GOLD,
        SILVER,
        COAL,
        STONE,

        // --- Military & Naval ---
        HORSES,
        TIMBER,
        NAVAL_SUPPLIES,
        ARMOR,
        WEAPONS,

        // --- Raw Fibers & Textiles ---
        WOOL,
        CLOTH,
        LEATHER,
        FURS,
        SILK,
        DYES,

        // --- Artisan & Manufactured ---
        POTTERY,
        GLASS,
        WAX,
        PAPER,
        PORCELAIN,
        MUSICAL_INSTRUMENTS,

        // --- Spices & Aromatics ---
        SPICES,
        INCENSE,
        ROSEWATER,

        // --- High-Value Luxuries & Labor ---
        GEMS,
        PEARLS,
        IVORY,
        SLAVES,

        // --- Narcotics & Stimulants ---
        OPIUM,
        MARIJUANA,
        TOBACCO,
        COCAINE,
        HEROIN,

        COUNT // Utility value for total number of goods (45)
    }; // GoodTypes
} // KENG