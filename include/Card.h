#pragma once

#include "Types.h"
#include <string>

// Represents one memory card combining an animal and a background colour.
class Card {
    public:
        // Returns the number of rows used to print a card.
        int getNRows() const;

        // Converts the card to its animal face.
        operator FaceAnimal() const;

        // Converts the card to its background colour.
        operator FaceBackground() const;

        // Returns the 3-character string for the requested row (0 to 2).
        std::string operator()(int row) const;
    private:
        FaceAnimal animal;
        FaceBackground background;

        // Creates a card; restricted to CardDeck.
        Card(FaceAnimal animal, FaceBackground background);
        friend class CardDeck;
};
