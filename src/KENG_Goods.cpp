#include "KENG_Goods.hpp"

namespace KENG {
    Good::Good(f32 price, std::string name) {
        this->price = price;
        this->name = name;
    }

    Good::~Good(void) {}

    f32 Good::Price(void) {
        return price;
    }

    std::string Good::Name(void) {
        return name;
    }
}