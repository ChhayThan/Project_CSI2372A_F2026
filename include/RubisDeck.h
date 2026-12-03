#pragma once

#include "DeckFactory.h"
#include "Rubis.h"

// Singleton deck containing the 7 ruby reward cards.
class RubisDeck : public DeckFactory<Rubis> {
    public:
        // Returns the single shared RubisDeck instance.
        static RubisDeck& make_RubisDeck();

    private:
        RubisDeck();
};
