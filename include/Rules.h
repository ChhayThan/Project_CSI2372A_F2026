#pragma once

#include "Game.h"

#include <istream>
#include <ostream>

// Describes whether a valid reveal changes the turn or the visible board.
struct EffectResult {
    bool revealAgain;  // The current player must choose another card now.
    bool boardChanged; // Display the board again after the effect.
};

// Evaluates base-game matches, progress, and cyclic player turns.
class Rules {
    public:
        // Initializes turn selection to the first player.
        Rules();
        virtual ~Rules() = default;

        // Returns true when the current card matches the previous card (or is the first reveal).
        bool isValid(const Game& game) const;

        // Returns true once all seven rounds have been completed.
        bool gameOver(const Game& game) const;

        // Returns true when only one active player remains in the round.
        bool roundOver(const Game& game) const;

        // Returns the next active player in cyclic turn order.
        const Player& getNextPlayer(const Game& game);

        // Restarts player selection and any mode-specific round state.
        virtual void resetTurnOrder();

        // Applies any rule state waiting for the next player.
        virtual void beginTurn();

        // Base rules block no coordinates; expert rules may override this.
        virtual bool isBlocked(Letter letter, Number number) const;

        // Checks for a face-down card that the current player may select.
        bool hasSelectableFaceDownCard(const Game& game) const;

        // Base rules have no animal effects; expert rules override this hook.
        virtual EffectResult applyEffect(
            Game& game, const Position& position,
            std::istream& input, std::ostream& output
        );

    protected:
        // Scans the board, optionally excluding a rule-blocked position.
        bool hasFaceDownCard(const Game& game, bool respectBlock) const;

    private:
        int nextPlayerIndex;
};
