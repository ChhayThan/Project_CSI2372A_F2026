#include "BoardDisplay.h"

#include "Board.h"
#include "Card.h"
#include "Input.h"

#include <cstddef>
#include <vector>

void StandardBoardDisplay::print(std::ostream& os, const Board& board) const {
    const int ROWS = 5;
    const int COLS = 5;

    for (int row = 0; row < ROWS; ++row) {
        const Letter letter = static_cast<Letter>(row);

        for (int cardRow = 0; cardRow < 3; ++cardRow) {
            if (cardRow == 1) {
                os << static_cast<char>('A' + row) << "   ";
            } else {
                os << "    ";
            }

            for (int col = 0; col < COLS; ++col) {
                const Number number = static_cast<Number>(col);

                if (!Board::isPlayablePosition(letter, number)) {
                    os << "   ";
                } else {
                    const Card* card = board.getCard(letter, number);
                    if (board.isFaceUp(letter, number)) {
                        os << (*card)(cardRow);
                    } else {
                        os << "zzz";
                    }
                }

                if (col < COLS - 1) {
                    os << ' ';
                }
            }
            os << '\n';
        }

        if (row < ROWS - 1) {
            os << '\n';
        }
    }

    os << "\n     1   2   3   4   5\n";
}

void ExpertBoardDisplay::print(std::ostream& os, const Board& board) const {
    const std::vector<Position>& faceUpPositions = board.getFaceUpPositions();

    if (faceUpPositions.empty()) {
        os << "(no face-up cards)\n\n";
        return;
    }

    const int nRows = board.getCard(faceUpPositions[0].letter, faceUpPositions[0].number)->getNRows();

    // Print each row slice of all face-up cards side by side.
    for (int cardRow = 0; cardRow < nRows; ++cardRow) {
        for (std::size_t i = 0; i < faceUpPositions.size(); ++i) {
            const Position& pos = faceUpPositions[i];
            const Card* card = board.getCard(pos.letter, pos.number);
            os << (*card)(cardRow);
            if (i + 1 < faceUpPositions.size()) {
                os << ' ';
            }
        }
        os << '\n';
    }

    // Print each card's coordinate aligned under its 3-character column.
    for (std::size_t i = 0; i < faceUpPositions.size(); ++i) {
        os << positionText(faceUpPositions[i]);
        if (i + 1 < faceUpPositions.size()) {
            os << "  ";
        }
    }
    os << "\n\n";
}
