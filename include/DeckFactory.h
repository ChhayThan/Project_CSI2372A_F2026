#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

// Abstract factory base class template managing a shuffled deck of Card or Rubis items.
template <typename C>
class DeckFactory {
    public:
        DeckFactory(const DeckFactory&) = delete;
        DeckFactory& operator=(const DeckFactory&) = delete;

        // Shuffles all items in the deck and resets the draw index.
        void shuffle();

        // Returns the next item in the deck, or nullptr if the deck is empty.
        C* getNext();

        // Returns true if no items remain in the deck.
        bool isEmpty() const;

        // Pure virtual destructor that frees all owned deck items.
        virtual ~DeckFactory() = 0;

    protected:
        std::vector<C*> deck;
        std::size_t currentIndex;

        // Protected constructor so only derived deck classes can instantiate it.
        DeckFactory();
};

template <typename C>
DeckFactory<C>::DeckFactory() : currentIndex(0) {}

template <typename C>
void DeckFactory<C>::shuffle() {
    std::random_shuffle(deck.begin(), deck.end());
    currentIndex = 0;
}

template <typename C>
C* DeckFactory<C>::getNext() {
    if (isEmpty()) {
        return nullptr;
    }

    return deck[currentIndex++];
}

template <typename C>
bool DeckFactory<C>::isEmpty() const {
    return currentIndex >= deck.size();
}

template <typename C>
DeckFactory<C>::~DeckFactory() {
    // Pure virtual destructors still need a body; derived destructors call this automatically to free deck items.
    for (C* item : deck) {
        delete item;
    }
}
