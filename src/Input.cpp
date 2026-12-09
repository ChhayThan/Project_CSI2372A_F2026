#include "Input.h"

#include "ExpertRules.h"
#include "Game.h"
#include "Rules.h"

#include <cctype>
#include <istream>
#include <ostream>
#include <stdexcept>

// Formats a board position as a two-character coordinate string such as A1.
std::string positionText(const Position& position) {
    return std::string(1, static_cast<char>('A' + static_cast<int>(position.letter))) +
           static_cast<char>('1' + static_cast<int>(position.number));
}

// Removes leading and trailing whitespace from user-entered text.
std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::string::size_type first = text.find_first_not_of(whitespace);

    if (first == std::string::npos) {
        return "";
    }

    const std::string::size_type last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

// Converts a coordinate such as A1 or d4 into its Board enumerations.
bool parsePosition(const std::string& text, Position& position) {
    const std::string coordinate = trim(text);
    if (coordinate.size() != 2) {
        return false;
    }

    const char row = static_cast<char>(
        std::toupper(static_cast<unsigned char>(coordinate[0]))
    );
    const char column = coordinate[1];

    if (row < 'A' || row > 'E' || column < '1' || column > '5') {
        return false;
    }

    position.letter = static_cast<Letter>(row - 'A');
    position.number = static_cast<Number>(column - '1');
    return true;
}

// Reads a face-down card for a reveal or a walrus target.
Position readFaceDownPosition(
    const Game& game,
    const Rules& rules,
    std::istream& input,
    std::ostream& output,
    FaceDownChoice purpose
) {
    std::string line;

    while (true) {
        output << (purpose == FaceDownChoice::Reveal
            ? "Select a face-down card (A1-E5): "
            : "Choose a face-down card to block (A1-E5): ");

        if (!std::getline(input, line)) {
            throw std::runtime_error("Input ended before a card was selected.");
        }

        Position position{};
        if (!parsePosition(line, position)) {
            output << "Invalid coordinate. Enter a row A-E followed by a column 1-5.\n";
            continue;
        }

        if (!Board::isPlayablePosition(position.letter, position.number)) {
            output << "C3 is the empty center and cannot be selected.\n";
            continue;
        }

        if (game.isFaceUp(position.letter, position.number)) {
            output << "That card is already face up. Choose another card.\n";
            continue;
        }

        if (purpose == FaceDownChoice::Reveal &&
            rules.isBlocked(position.letter, position.number)) {
            output << "That card is blocked for this turn. Choose another card.\n";
            continue;
        }

        return position;
    }
}

// Reads a face-up card for penguin, or returns false if the player skips.
bool readFaceUpPosition(
    const Game& game, const ExpertRules& rules, std::istream& input,
    std::ostream& output, Position& position
) {
    std::string line;
    while (true) {
        output << "Choose a face-up card to turn down (A1-E5), or S to skip: ";
        if (!std::getline(input, line)) {
            throw std::runtime_error("Input ended before the penguin choice.");
        }
        const std::string choice = trim(line);
        if (choice == "S" || choice == "s") {
            return false;
        }
        if (!parsePosition(line, position) ||
            !rules.canFlipPenguin(game, position.letter, position.number)) {
            output << "Choose another face-up card or S to skip.\n";
            continue;
        }
        return true;
    }
}

// Reads the adjacent card selected for an octopus swap.
Position readOctopusNeighbor(
    const ExpertRules& rules, const Position& position, std::istream& input, std::ostream& output
) {
    std::string line;
    Position neighbor{};
    while (true) {
        output << "Octopus: choose an adjacent card to swap with: ";
        if (!std::getline(input, line)) {
            throw std::runtime_error("Input ended before the octopus choice.");
        }
        if (parsePosition(line, neighbor) &&
            rules.canSwapOctopus(position.letter, position.number,
                                 neighbor.letter, neighbor.number)) {
            break;
        }
        output << "Choose an adjacent card in the same row or column.\n";
    }

    return neighbor;
}

