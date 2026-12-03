#include "Rubis.h"

Rubis::Rubis(int numberOfRubis) : rubies(numberOfRubis) {}

Rubis::operator int() const {
    return rubies;
}

std::ostream& operator<<(std::ostream& os, const Rubis& rubie) {
    const int value = static_cast<int>(rubie);
    os << value << (value == 1 ? " ruby" : " rubies");
    return os;
}
