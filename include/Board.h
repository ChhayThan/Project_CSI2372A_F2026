#pragma once

#include "BoardDisplay.h"
#include "Card.h"
#include "CardDeck.h"
#include "Types.h"

#include <array>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

// Represents the 5x5 game board (24 cards with an empty center at C3).
class Board {
    public:
        // Constructs a 5x5 board from CardDeck with all cards face down.
        Board();

        // Frees the owned display strategy.
        ~Board();

        Board(const Board&) = delete;
        Board& operator=(const Board&) = delete;

        // Returns whether the coordinate contains a card (C3 is empty).
        static bool isPlayablePosition(Letter letter, Number number);

        // Returns true if the card at the given position is face up.
        bool isFaceUp(const Letter& letter, const Number& number) const;

        // Turns the card face up and returns false if it was already face up.
        bool turnFaceUp(const Letter& letter, const Number& number);

        // Turns the card face down and returns false if it was already face down.
        bool turnFaceDown(const Letter& letter, const Number& number);

        // Returns a pointer to the card at the given location.
        Card* getCard(const Letter& letter, const Number& number) const;

        // Updates the card pointer stored at the given location.
        void setCard(const Letter& letter, const Number& number, Card* card);

        // Turns all cards on the board face down.
        void allFacesDown();

        // Returns currently face-up coordinates in reveal order.
        const std::vector<Position>& getFaceUpPositions() const;

        // Returns the 19x19 character rows representing the board grid display.
        const std::array<std::string, 19>& getScreenRows() const;

        // Takes ownership of a new display strategy and deletes the previous one.
        void setDisplay(BoardDisplay* newDisplay);

        // Prints the board using its active display strategy.
        friend std::ostream& operator<<(std::ostream& os, const Board& board);

    private:
        // 5x5 grid storing pointers to the cards on the table (center C3 is nullptr).
        std::vector<std::vector<Card*>> cards;

        // 5x5 grid tracking whether each card is currently face up (true) or face down (false).
        std::vector<std::vector<bool>> faceUp;

        // Tracks currently face-up coordinates in reveal order.
        std::vector<Position> faceUpOrder;

        // Owned display strategy deleted in the destructor.
        BoardDisplay* display;

        // 19x19 character buffer representing the 5x5 card grid display.
        std::array<std::string, 19> screenRows;

        // Refreshes the 3x3 character slice in screenRows for one board cell.
        void updateScreenCell(int row, int col);
};

// Exception thrown when an invalid coordinate or C3 is accessed.
class OutOfRange : public std::runtime_error {
    public:
        OutOfRange(const std::string& msg)
            : std::runtime_error(msg) {}
};

// Exception thrown when CardDeck has too few cards to construct a Board.
class NoMoreCards : public std::runtime_error {
    public:
        NoMoreCards(const std::string& message = "No more cards available in the deck")
            : std::runtime_error(message) {}
};
