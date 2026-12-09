#pragma once

#include "Card.h"
#include "DeckFactory.h"

// Singleton deck containing all 25 unique memory cards.
class CardDeck : public DeckFactory<Card> {
    public:
        // Returns the single shared CardDeck instance.
        static CardDeck& make_CardDeck();

    private:
        // Populates and shuffles all 25 animal and background combinations.
        CardDeck();
};
