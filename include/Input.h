#pragma once

#include "Types.h"

#include <istream>
#include <ostream>
#include <string>

class Game;
class Rules;
class ExpertRules;

enum class FaceDownChoice { Reveal, WalrusTarget };

std::string trim(const std::string& text);
std::string positionText(const Position& position);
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

Position readOctopusNeighbor(
    const ExpertRules& rules, const Position& position,
    std::istream& input, std::ostream& output
);
