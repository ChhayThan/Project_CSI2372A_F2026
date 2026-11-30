#pragma once

#include "Game.h"

enum class ExpertAction {
    Octopus,
    Penguin,
    Walrus,
    Crab,
    Turtle,
    None
};

// Evaluates card matches, game progress, round progress, and player turns.
class Rules {
    public:
        // Creates rules with turn selection starting at the first player.
        Rules();

        // Returns whether the current card is a valid continuation of the turn.
        bool isValid(const Game& game) const;

        // Returns whether seven rounds have been completed.
        bool gameOver(const Game& game) const;

        // Returns whether exactly one player remains active in the round.
        bool roundOver(const Game& game) const;

        // Returns the next active player and advances the cyclic turn index.
        const Player& getNextPlayer(const Game& game);

        // Restarts turn selection at the first player.
        void resetTurnOrder();

        // Starts a turn, applying a pending walrus block to its first selection.
        void beginTurn();

        // Returns whether the position is blocked for the current selection.
        bool isBlocked(Letter letter, Number number) const;

        // Ends a walrus block after the affected player's first selection.
        void selectionMade();

        // Returns whether the current player has a selectable face-down card.
        bool hasSelectableFaceDownCard(const Game& game) const;

        // Determines the ability triggered by a valid revealed card.
        ExpertAction expertAction(const Game& game) const;

        // Validates and performs an octopus swap, preserving each card's face state.
        bool canSwapOctopus(Letter fromLetter, Number fromNumber,
                            Letter toLetter, Number toNumber) const;
        void swapOctopus(Game& game, Letter fromLetter, Number fromNumber,
                         Letter toLetter, Number toNumber) const;

        // Validates and performs a penguin flip.
        bool canFlipPenguin(const Game& game, Letter letter, Number number) const;
        void flipPenguin(Game& game, Letter letter, Number number) const;

        // Validates and records a walrus block for the next player.
        void blockForNextTurn(const Game& game, Letter letter, Number number);

        // Advances past the next active player when a turtle is revealed.
        const Player* skipNextPlayer(const Game& game);

    private:
        int nextPlayerIndex;
        bool hasPendingBlock;
        Letter pendingBlockLetter;
        Number pendingBlockNumber;
        bool hasCurrentBlock;
        Letter currentBlockLetter;
        Number currentBlockNumber;

        bool hasFaceDownCard(const Game& game, bool excludeCurrentBlock) const;
};

