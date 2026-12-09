#include "BoardDisplay.h"

#include "Board.h"
#include "Card.h"
#include "Input.h"

#include <array>
#include <cstddef>
#include <string>
#include <vector>

void StandardBoardDisplay::print(std::ostream& os, const Board& board) const {
    const std::array<std::string, 19>& screenRows = board.getScreenRows();

    for (std::size_t line = 0; line < screenRows.size(); ++line) {
        if (line % 4 == 3) {
            os << '\n';
            continue;
        }

        if (line % 4 == 1) {
            os << static_cast<char>('A' + static_cast<int>(line / 4)) << "   ";
        } else {
            os << "    ";
        }
        os << screenRows[line] << '\n';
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
