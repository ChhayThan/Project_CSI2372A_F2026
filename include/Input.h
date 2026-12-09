#pragma once

#include "Types.h"

#include <istream>
#include <ostream>
#include <string>

class Game;
class Rules;
class ExpertRules;

// Distinguishes normal face-down card reveals from walrus block selections.
enum class FaceDownChoice { Reveal, WalrusTarget };

// Removes leading and trailing whitespace from user-entered text.
std::string trim(const std::string& text);

// Formats a board position as a two-character coordinate string such as A1.
std::string positionText(const Position& position);

// Parses a coordinate string into a Position and returns true if valid.
bool parsePosition(const std::string& text, Position& position);

// Reads a face-down card for a reveal or a walrus target.
Position readFaceDownPosition(
    const Game& game, const Rules& rules, std::istream& input,
    std::ostream& output, FaceDownChoice purpose = FaceDownChoice::Reveal
);

// Returns false when the player chooses to skip the optional penguin flip.
bool readFaceUpPosition(
    const Game& game, const ExpertRules& rules, std::istream& input,
    std::ostream& output, Position& position
);

// Reads a valid orthogonally adjacent board coordinate for an octopus swap.
Position readOctopusNeighbor(
    const ExpertRules& rules, const Position& position,
    std::istream& input, std::ostream& output
);
