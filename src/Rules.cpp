#include "Rules.h"

#include "Card.h"
#include "Types.h"

#include <stdexcept>

Rules::Rules()
    : nextPlayerIndex(0), hasPendingBlock(false),
      pendingBlockLetter(Letter::A), pendingBlockNumber(Number::One),
      hasCurrentBlock(false), currentBlockLetter(Letter::A),
      currentBlockNumber(Number::One) {}

bool Rules::isValid(const Game& game) const {
    const Card* currentCard = game.getCurrentCard();
    if (currentCard == nullptr) {
        return false;
    }

    const Card* previousCard = game.getPreviousCard();
    if (previousCard == nullptr) {
        return true;
    }

    const bool sameAnimal = static_cast<FaceAnimal>(*previousCard) == static_cast<FaceAnimal>(*currentCard);
    const bool sameBackground = static_cast<FaceBackground>(*previousCard) == static_cast<FaceBackground>(*currentCard);

    return sameAnimal || sameBackground;
}

bool Rules::gameOver(const Game& game) const {
    return game.getRound() >= 7;
}

bool Rules::roundOver(const Game& game) const {
    int activePlayers = 0;

    for (const Player& player : game.getPlayers()) {
        if (player.isActive()) {
            ++activePlayers;
        }
    }

    if (activePlayers == 0) {
        throw std::logic_error("Round has no active players.");
    }

    return activePlayers == 1;
}

const Player& Rules::getNextPlayer(const Game& game) {
    const std::vector<Player>& players = game.getPlayers();
    const int numberOfPlayers = static_cast<int>(players.size());

    if (numberOfPlayers == 0) {
        throw std::logic_error("Cannot select a player from an empty game.");
    }
    
    for (int i = 0; i < numberOfPlayers; ++i) {
        const int currPlayerIndex = nextPlayerIndex % numberOfPlayers;
        nextPlayerIndex = (currPlayerIndex + 1) % numberOfPlayers;

        if (players[currPlayerIndex].isActive()) {
            return players[currPlayerIndex];
        }
    }

    throw std::logic_error("Cannot select a player when no players are active.");
}

void Rules::resetTurnOrder() {
    nextPlayerIndex = 0;
    hasPendingBlock = false;
    hasCurrentBlock = false;
}

void Rules::beginTurn() {
    hasCurrentBlock = hasPendingBlock;
    if (hasPendingBlock) {
        currentBlockLetter = pendingBlockLetter;
        currentBlockNumber = pendingBlockNumber;
    }
    hasPendingBlock = false;
}

bool Rules::isBlocked(Letter letter, Number number) const {
    return hasCurrentBlock && letter == currentBlockLetter && number == currentBlockNumber;
}

bool Rules::hasSelectableFaceDownCard(const Game& game) const {
    return hasFaceDownCard(game, true);
}

bool Rules::hasFaceDownCard(const Game& game, bool excludeCurrentBlock) const {
    const Letter letters[] = {Letter::A, Letter::B, Letter::C, Letter::D, Letter::E};
    const Number numbers[] = {
        Number::One, Number::Two, Number::Three, Number::Four, Number::Five
    };

    for (Letter letter : letters) {
        for (Number number : numbers) {
            if (Board::isPlayablePosition(letter, number) &&
                !game.isFaceUp(letter, number) &&
                (!excludeCurrentBlock || !isBlocked(letter, number))) {
                return true;
            }
        }
    }
    return false;
}

ExpertAction Rules::expertAction(const Game& game) const {
    const Card* card = game.getCurrentCard();
    if (card == nullptr || !isValid(game)) {
        return ExpertAction::None;
    }

    switch (static_cast<FaceAnimal>(*card)) {
        case FaceAnimal::Octopus: return ExpertAction::Octopus;
        case FaceAnimal::Penguin:
            return game.getPreviousCard() == nullptr
                ? ExpertAction::None : ExpertAction::Penguin;
        case FaceAnimal::Walrus:
            return hasFaceDownCard(game, false)
                ? ExpertAction::Walrus : ExpertAction::None;
        case FaceAnimal::Crab: return ExpertAction::Crab;
        case FaceAnimal::Turtle: return ExpertAction::Turtle;
    }
    return ExpertAction::None;
}

bool Rules::canSwapOctopus(Letter fromLetter, Number fromNumber,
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

void Rules::swapOctopus(Game& game, Letter fromLetter, Number fromNumber,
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

bool Rules::canFlipPenguin(const Game& game, Letter letter, Number number) const {
    return Board::isPlayablePosition(letter, number) &&
           game.isFaceUp(letter, number) &&
           game.getCard(letter, number) != game.getCurrentCard();
}

void Rules::flipPenguin(Game& game, Letter letter, Number number) const {
    if (!canFlipPenguin(game, letter, number)) {
        throw std::invalid_argument("Penguin requires a face-up card.");
    }
    game.turnFaceDown(letter, number);
}

void Rules::blockForNextTurn(const Game& game, Letter letter, Number number) {
    if (!Board::isPlayablePosition(letter, number) ||
        game.isFaceUp(letter, number)) {
        throw std::invalid_argument("Walrus requires a face-down card.");
    }
    pendingBlockLetter = letter;
    pendingBlockNumber = number;
    hasPendingBlock = true;
}

const Player* Rules::skipNextPlayer(const Game& game) {
    if (roundOver(game)) {
        return nullptr;
    }
    return &getNextPlayer(game);
}

