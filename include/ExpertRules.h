#pragma once

#include "Rules.h"

#include <map>
#include <memory>

class AnimalEffect;

// Adds animal abilities and walrus turn state to the base game rules.
class ExpertRules : public Rules {
    public:
        ExpertRules();
        ~ExpertRules() override;

        // Resets walrus state along with base turn order at round start.
        void resetTurnOrder() override;
        // Transfers a pending walrus block to the current player's turn.
        void beginTurn() override;
        bool isBlocked(Letter letter, Number number) const override;
        // Looks up the revealed animal and runs its effect object.
        EffectResult applyEffect(
            Game& game, const Position& position,
            std::istream& input, std::ostream& output
        ) override;

        // Octopus targets must be adjacent, playable board positions.
        bool canSwapOctopus(Letter fromLetter, Number fromNumber,
                            Letter toLetter, Number toNumber) const;
        void swapOctopus(Game& game, Letter fromLetter, Number fromNumber,
                         Letter toLetter, Number toNumber) const;
        // Penguin may hide a face-up card other than the current card.
        bool canFlipPenguin(const Game& game, Letter letter, Number number) const;
        void flipPenguin(Game& game, Letter letter, Number number) const;
        // Walrus may target any face-down card, including a currently blocked one.
        bool canBlockWalrus(const Game& game) const;
        void blockForNextTurn(const Game& game, Letter letter, Number number);

    private:
        std::map<FaceAnimal, std::unique_ptr<AnimalEffect>> effects;
        bool hasPendingBlock;
        Letter pendingBlockLetter;
        Number pendingBlockNumber;
        bool hasCurrentBlock;
        Letter currentBlockLetter;
        Number currentBlockNumber;
};
