#pragma once

#include <ostream>

class Board;

// Abstract display strategy for rendering a Board to an output stream.
class BoardDisplay {
    public:
        virtual ~BoardDisplay() = default;

        // Prints the board state to the output stream.
        virtual void print(std::ostream& os, const Board& board) const = 0;
};

// Renders the full 5x5 board grid with row and column labels.
class StandardBoardDisplay : public BoardDisplay {
    public:
        // Prints all 24 playable cards and the empty center C3.
        void print(std::ostream& os, const Board& board) const override;
};

// Renders only face-up cards in a horizontal row with their coordinates below.
class ExpertBoardDisplay : public BoardDisplay {
    public:
        // Prints currently face-up cards in reveal order with coordinates.
        void print(std::ostream& os, const Board& board) const override;
};
