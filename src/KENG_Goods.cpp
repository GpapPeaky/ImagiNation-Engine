#include "KENG_Goods.hpp"

namespace KENG {
    Good::Good(void) {}

    Good::Good(ui8 id, f32 price, std::string name) {
        this->id = id;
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

    ui8 Good::Id(void) {
        return id;
    }
}