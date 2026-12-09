#pragma once

#include "Rules.h"

#include <map>

class AnimalEffect;

// Adds animal abilities and walrus turn state to the base game rules.
class ExpertRules : public Rules {
    public:
        // Registers all five animal effects and initializes walrus block state.
        ExpertRules();

        // Frees all registered animal effect objects.
        ~ExpertRules() override;
        ExpertRules(const ExpertRules&) = delete;
        ExpertRules& operator=(const ExpertRules&) = delete;
        ExpertRules(ExpertRules&&) = delete;
        ExpertRules& operator=(ExpertRules&&) = delete;

        // Resets walrus state along with base turn order at round start.
        void resetTurnOrder() override;

        // Transfers a pending walrus block to the current player's turn.
        void beginTurn() override;

        // Returns true if the coordinate is blocked by a walrus on this turn.
        bool isBlocked(Letter letter, Number number) const override;

        // Looks up the revealed animal and runs its effect object.
        EffectResult applyEffect(
            Game& game, const Position& position,
            std::istream& input, std::ostream& output
        ) override;

        // Octopus targets must be adjacent, playable board positions.
        bool canSwapOctopus(Letter fromLetter, Number fromNumber,
                            Letter toLetter, Number toNumber) const;

        // Swaps two orthogonally adjacent cards while keeping each card's face state.
        void swapOctopus(Game& game, Letter fromLetter, Number fromNumber,
                         Letter toLetter, Number toNumber) const;

        // Penguin may hide a face-up card other than the current card.
        bool canFlipPenguin(const Game& game, Letter letter, Number number) const;

        // Turns a chosen face-up card (other than the current card) face down.
        void flipPenguin(Game& game, Letter letter, Number number) const;

        // Walrus may target any face-down card, including a currently blocked one.
        bool canBlockWalrus(const Game& game) const;

        // Marks a face-down card as blocked for the next player's turn.
        void blockForNextTurn(const Game& game, Letter letter, Number number);

    private:
        // Owns each effect pointer; the destructor deletes every registered effect.
        std::map<FaceAnimal, AnimalEffect*> effects;

        // Associates an animal type with its heap-allocated effect handler.
        void registerEffect(FaceAnimal animal, AnimalEffect* effect);
    
        bool hasPendingBlock;
        Letter pendingBlockLetter;
        Number pendingBlockNumber;
        bool hasCurrentBlock;
        Letter currentBlockLetter;
        Number currentBlockNumber;
};
