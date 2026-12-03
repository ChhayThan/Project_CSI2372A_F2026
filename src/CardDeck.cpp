#include "CardDeck.h"
#include "Types.h"

CardDeck::CardDeck() {
    FaceAnimal animals[] = {
        FaceAnimal::Crab, FaceAnimal::Penguin, FaceAnimal::Octopus, FaceAnimal::Turtle, FaceAnimal::Walrus
    };

    FaceBackground backgrounds[] = {
        FaceBackground::Red, FaceBackground::Green, FaceBackground::Purple, FaceBackground::Blue, FaceBackground::Yellow
    };

    for (FaceAnimal animal : animals) {
        for (FaceBackground background : backgrounds) {
            deck.push_back(new Card(animal, background));
        }
    }
    shuffle();
}

CardDeck& CardDeck::make_CardDeck() {
    static CardDeck instance; // Returns the same deck throughout the program.
    return instance;
}
