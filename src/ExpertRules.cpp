#include "ExpertRules.h"

#include "Input.h"

#include <istream>
#include <ostream>
#include <stdexcept>

// One effect object implements the behavior of one revealed animal.
class AnimalEffect {
    public:
        virtual ~AnimalEffect() = default;
        // Executes the revealed animal's ability and returns any turn or board changes.
        virtual EffectResult apply(
            ExpertRules& rules, Game& game, const Position& position,
            std::istream& input, std::ostream& output
        ) const = 0;
};

// Swaps the revealed octopus with an orthogonally adjacent card chosen by the player.
class OctopusEffect : public AnimalEffect {
    public:
        EffectResult apply(
            ExpertRules& rules, Game& game, const Position& position,
            std::istream& input, std::ostream& output
        ) const override {
            const Position neighbor = readOctopusNeighbor(rules, position, input, output);
            rules.swapOctopus(game, position.letter, position.number,
                              neighbor.letter, neighbor.number);
            output << "Octopus swapped with " << positionText(neighbor) << ".\n";
            return {false, true};
        }
};

// Lets the player turn another face-up card face down unless penguin was revealed first.
class PenguinEffect : public AnimalEffect {
    public:
        EffectResult apply(
            ExpertRules& rules, Game& game, const Position&,
            std::istream& input, std::ostream& output
        ) const override {
            if (game.getPreviousCard() == nullptr) {
                return {false, false};
            }
            Position toHide{};
            if (!readFaceUpPosition(game, rules, input, output, toHide)) {
                output << "Penguin: no card was turned face down.\n";
                return {false, false};
            }
            rules.flipPenguin(game, toHide.letter, toHide.number);
            output << positionText(toHide) << " was turned face down.\n";
            return {false, true};
        }
};

// Prompts the player to block one face-down card for the next player's turn.
class WalrusEffect : public AnimalEffect {
    public:
        EffectResult apply(
            ExpertRules& rules, Game& game, const Position&,
            std::istream& input, std::ostream& output
        ) const override {
            if (!rules.canBlockWalrus(game)) {
                return {false, false};
            }
            output << "Walrus: block one face-down card for the next player.\n";
            const Position blocked = readFaceDownPosition(
                game, rules, input, output, FaceDownChoice::WalrusTarget
            );
            rules.blockForNextTurn(game, blocked.letter, blocked.number);
            output << positionText(blocked) << " is blocked for the next turn.\n";
            return {false, false};
        }
};

// Requires the active player to immediately reveal another card.
class CrabEffect : public AnimalEffect {
    public:
        EffectResult apply(
            ExpertRules&, Game&, const Position&,
            std::istream&, std::ostream& output
        ) const override {
            output << "Crab: reveal another card immediately.\n";
            return {true, false};
        }
};

// Advances turn order so the next active player skips their upcoming turn.
class TurtleEffect : public AnimalEffect {
    public:
        EffectResult apply(
            ExpertRules& rules, Game& game, const Position&,
            std::istream&, std::ostream& output
        ) const override {
            if (!rules.roundOver(game)) {
                const Player& skipped = rules.getNextPlayer(game);
                output << "Turtle: " << skipped.getName()
                       << " skips their next turn.\n";
            }
            return {false, false};
        }
};

ExpertRules::ExpertRules()
    : hasPendingBlock(false), pendingBlockLetter(Letter::A),
      pendingBlockNumber(Number::One), hasCurrentBlock(false),
      currentBlockLetter(Letter::A), currentBlockNumber(Number::One) {
    try {
        registerEffect(FaceAnimal::Octopus, new OctopusEffect());
        registerEffect(FaceAnimal::Penguin, new PenguinEffect());
        registerEffect(FaceAnimal::Walrus, new WalrusEffect());
        registerEffect(FaceAnimal::Crab, new CrabEffect());
        registerEffect(FaceAnimal::Turtle, new TurtleEffect());
    } catch (...) {
        for (const auto& entry : effects) {
            delete entry.second;
        }
        effects.clear();
        throw;
    }
}

ExpertRules::~ExpertRules() {
    for (const auto& entry : effects) {
        delete entry.second;
    }
}

void ExpertRules::registerEffect(FaceAnimal animal, AnimalEffect* effect) {
    try {
        if (effects.emplace(animal, effect).second) {
            return;
        }
    } catch (...) {
        delete effect;
        throw;
    }
    delete effect;
    throw std::logic_error("Duplicate expert effect registration.");
}

void ExpertRules::resetTurnOrder() {
    Rules::resetTurnOrder();
    hasPendingBlock = false;
    hasCurrentBlock = false;
}

void ExpertRules::beginTurn() {
    hasCurrentBlock = hasPendingBlock;
    if (hasPendingBlock) {
        currentBlockLetter = pendingBlockLetter;
        currentBlockNumber = pendingBlockNumber;
    }
    hasPendingBlock = false;
}

bool ExpertRules::isBlocked(Letter letter, Number number) const {
    return hasCurrentBlock && letter == currentBlockLetter && number == currentBlockNumber;
}

EffectResult ExpertRules::applyEffect(
    Game& game, const Position& position, std::istream& input, std::ostream& output
) {
    const Card* card = game.getCurrentCard();
    if (card == nullptr || !isValid(game)) {
        return {false, false};
    }
    const auto found = effects.find(static_cast<FaceAnimal>(*card));
    if (found == effects.end()) {
        throw std::logic_error("No expert effect registered for the revealed animal.");
    }
    return found->second->apply(*this, game, position, input, output);
}

bool ExpertRules::canSwapOctopus(Letter fromLetter, Number fromNumber,
                                 Letter toLetter, Number toNumber) const {
    if (!Board::isPlayablePosition(fromLetter, fromNumber) ||
        !Board::isPlayablePosition(toLetter, toNumber)) {
        return false;
    }
    const int rowDifference = static_cast<int>(fromLetter) - static_cast<int>(toLetter);
    const int columnDifference = static_cast<int>(fromNumber) - static_cast<int>(toNumber);
    return (rowDifference == 0 && (columnDifference == 1 || columnDifference == -1)) ||
           (columnDifference == 0 && (rowDifference == 1 || rowDifference == -1));
}

void ExpertRules::swapOctopus(Game& game, Letter fromLetter, Number fromNumber,
                              Letter toLetter, Number toNumber) const {
    if (!canSwapOctopus(fromLetter, fromNumber, toLetter, toNumber)) {
        throw std::invalid_argument("Octopus swap requires an adjacent card.");
    }
    Card* first = game.getCard(fromLetter, fromNumber);
    Card* second = game.getCard(toLetter, toNumber);
    const bool firstUp = game.isFaceUp(fromLetter, fromNumber);
    const bool secondUp = game.isFaceUp(toLetter, toNumber);
    game.setCard(fromLetter, fromNumber, second);
    game.setCard(toLetter, toNumber, first);
    if (firstUp != secondUp) {
        if (secondUp) {
            game.turnFaceUp(fromLetter, fromNumber);
            game.turnFaceDown(toLetter, toNumber);
        } else {
            game.turnFaceDown(fromLetter, fromNumber);
            game.turnFaceUp(toLetter, toNumber);
        }
    }
}

bool ExpertRules::canFlipPenguin(const Game& game, Letter letter, Number number) const {
    return Board::isPlayablePosition(letter, number) &&
           game.isFaceUp(letter, number) &&
           game.getCard(letter, number) != game.getCurrentCard();
}

void ExpertRules::flipPenguin(Game& game, Letter letter, Number number) const {
    if (!canFlipPenguin(game, letter, number)) {
        throw std::invalid_argument("Penguin requires a different face-up card.");
    }
    game.turnFaceDown(letter, number);
}

bool ExpertRules::canBlockWalrus(const Game& game) const {
    return hasFaceDownCard(game, false);
}

void ExpertRules::blockForNextTurn(const Game& game, Letter letter, Number number) {
    if (!Board::isPlayablePosition(letter, number) ||
        game.isFaceUp(letter, number)) {
        throw std::invalid_argument("Walrus requires a face-down card.");
    }
    pendingBlockLetter = letter;
    pendingBlockNumber = number;
    hasPendingBlock = true;
}
