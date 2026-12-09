// Console driver for the 7-round Memoarrr! memory game supporting base and expert modes.

#include "BoardDisplay.h"
#include "CardDeck.h"
#include "ExpertRules.h"
#include "Input.h"
#include "Game.h"
#include "Player.h"
#include "Rules.h"
#include "RubisDeck.h"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// The two expert options can be enabled independently or together.
struct GameMode {
    bool expertDisplay;
    bool expertRules;
};

// Reads one of the four supported combinations of display and rules.
GameMode readGameMode(std::istream& input, std::ostream& output) {
    std::string line;
    while (true) {
        output << "Choose a game mode:\n"
               << "1. Base game\n"
               << "2. Expert Display\n"
               << "3. Expert Rules\n"
               << "4. Both expert modes\n"
               << "Enter 1-4: ";
        if (!std::getline(input, line)) {
            throw std::runtime_error("Input ended before a game mode was selected.");
        }
        const std::string choice = trim(line);
        if (choice == "1") return {false, false};
        if (choice == "2") return {true, false};
        if (choice == "3") return {false, true};
        if (choice == "4") return {true, true};
        output << "Invalid mode. Please enter 1, 2, 3, or 4.\n";
    }
}

// Prints the current game state using the Board's configured display strategy.
void displayGame(const Game& game, std::ostream& output) {
    output << game;
}

// Reads a player count from two through four, retrying after invalid input.
int readPlayerCount(std::istream& input, std::ostream& output) {
    std::string line;

    while (true) {
        output << "Enter the number of players (2-4): ";

        if (!std::getline(input, line)) {
            throw std::runtime_error("Input ended before the player count was entered.");
        }

        std::istringstream parser(line);
        int playerCount = 0;
        char extraCharacter = '\0';

        if ((parser >> playerCount) && !(parser >> extraCharacter) &&
            playerCount >= 2 && playerCount <= 4) {
            return playerCount;
        }

        output << "Invalid player count. Please enter 2, 3, or 4.\n";
    }
}

// Reads and trims a non-empty player name, retrying after blank input.
std::string readPlayerName(
    std::istream& input,
    std::ostream& output,
    int playerNumber
) {
    std::string name;

    while (true) {
        output << "Enter the name of player " << playerNumber << ": ";

        if (!std::getline(input, name)) {
            throw std::runtime_error("Input ended before all player names were entered.");
        }

        name = trim(name);
        if (!name.empty()) {
            return name;
        }

        output << "Player name cannot be empty.\n";
    }
}

// Assigns opposite sides for two players and distinct sides for larger games.
std::vector<Side> getPlayerSides(int playerCount) {
    if (playerCount == 2) {
        return {Side::top, Side::bottom};
    }

    if (playerCount == 3) {
        return {Side::top, Side::left, Side::right};
    }

    return {Side::top, Side::bottom, Side::left, Side::right};
}

// Returns the three cards directly in front of the requested board side.
std::vector<Position> getPreviewPositions(Side side) {
    switch (side) {
        case Side::top:
            return {
                {Letter::A, Number::Two},
                {Letter::A, Number::Three},
                {Letter::A, Number::Four}
            };
        case Side::bottom:
            return {
                {Letter::E, Number::Two},
                {Letter::E, Number::Three},
                {Letter::E, Number::Four}
            };
        case Side::left:
            return {
                {Letter::B, Number::One},
                {Letter::C, Number::One},
                {Letter::D, Number::One}
            };
        case Side::right:
            return {
                {Letter::B, Number::Five},
                {Letter::C, Number::Five},
                {Letter::D, Number::Five}
            };
    }

    throw std::logic_error("Player has an invalid board side.");
}

// Waits for the user to press Enter and reports an unexpected end of input.
void waitForEnter(std::istream& input) {
    std::string line;
    if (!std::getline(input, line)) {
        throw std::runtime_error("Input ended during the private card preview.");
    }
}

// Resets all state required at the beginning of a round.
void initializeRound(Game& game, Rules& rules) {
    game.allFacesDown();
    game.setCurrentCard(nullptr);
    rules.resetTurnOrder();

    for (const Player& player : game.getPlayers()) {
        game.getPlayer(player.getSide()).setActive(true);
    }
}

// Reveals and then hides the three cards directly in front of one player.
void showPrivatePreview(
    Game& game,
    const Player& player,
    std::istream& input,
    std::ostream& output
) {
    const std::vector<Position> positions = getPreviewPositions(player.getSide());

    output << "\n" << player.getName()
           << ", ask the other players to look away, then press Enter to view your cards.";
    waitForEnter(input);

    for (const Position& position : positions) {
        game.turnFaceUp(position.letter, position.number);
    }

    output << '\n';
    displayGame(game, output);
    output << "Press Enter when you are finished viewing your cards.";
    waitForEnter(input);

    for (const Position& position : positions) {
        game.turnFaceDown(position.letter, position.number);
    }

    // Move the previous preview out of immediate view before the next player.
    output << std::string(25, '\n');
}

// Gives every player their private preview in insertion order.
void showPrivatePreviews(
    Game& game,
    std::istream& input,
    std::ostream& output
) {
    for (const Player& player : game.getPlayers()) {
        showPrivatePreview(game, player, input, output);
    }
}

// Returns the sole active player after a round has ended.
Player& getRoundWinner(Game& game) {
    for (const Player& player : game.getPlayers()) {
        if (player.isActive()) {
            return game.getPlayer(player.getSide());
        }
    }

    throw std::logic_error("Round ended without an active player.");
}

// Runs base or expert turns until only one player remains active.
Player& playRound(
    Game& game,
    Rules& rules,
    std::istream& inputStream,
    std::ostream& output
) {
    while (!rules.roundOver(game)) {
        const Player& selectedPlayer = rules.getNextPlayer(game);
        const Side selectedSide = selectedPlayer.getSide();
        rules.beginTurn();

        output << "\n" << selectedPlayer.getName() << "'s turn.\n";
        bool revealAgain = true;
        while (revealAgain && selectedPlayer.isActive()) {
            revealAgain = false;
            if (!rules.hasSelectableFaceDownCard(game)) {
                output << "No selectable face-down cards remain. "
                       << selectedPlayer.getName() << " is out of this round.\n";
                game.getPlayer(selectedSide).setActive(false);
                break;
            }

            const Position position =
                readFaceDownPosition(game, rules, inputStream, output);
            game.turnFaceUp(position.letter, position.number);
            game.setCurrentCard(game.getCard(position.letter, position.number));

            // A failed match ends this player's turn before any animal ability.
            if (!rules.isValid(game)) {
                output << "The selected card does not match. "
                       << selectedPlayer.getName() << " is out of this round.\n";
                game.getPlayer(selectedSide).setActive(false);
                break;
            }
            output << "The selected card is valid.\n";
            displayGame(game, output);

            const EffectResult effect = rules.applyEffect(
                game, position, inputStream, output
            );
            revealAgain = effect.revealAgain;
            if (effect.boardChanged) {
                displayGame(game, output);
            }
        }
        if (!selectedPlayer.isActive()) {
            displayGame(game, output);
        }
    }

    return getRoundWinner(game);
}

// Awards the next ruby card to a round winner and advances the round count.
void awardRoundWinner(
    Game& game,
    Player& winner,
    RubisDeck& rubisDeck,
    std::ostream& output
) {
    Rubis* reward = rubisDeck.getNext();
    if (reward == nullptr) {
        throw std::logic_error("Ruby deck was exhausted before all rounds were completed.");
    }

    const int completedRound = game.getRound() + 1;
    winner.addRubis(*reward);
    game.setRound(completedRound);

    output << winner.getName() << " wins round " << completedRound
           << " and receives a ruby card.\n";
}

// Prints a list of tied winner names.
void printWinnerNames(
    const std::vector<Player>& winners,
    std::ostream& output
) {
    for (std::size_t index = 0; index < winners.size(); ++index) {
        if (index > 0) {
            output << (index + 1 == winners.size() ? " and " : ", ");
        }
        output << winners[index].getName();
    }
}

// Prints final scores from least to most rubies and announces every top scorer.
void displayFinalResults(const Game& game, std::ostream& output) {
    std::vector<Player> rankings = game.getPlayers();
    if (rankings.empty()) {
        throw std::logic_error("Cannot display results for a game without players.");
    }

    for (Player& player : rankings) {
        player.setDisplayMode(true);
    }

    std::stable_sort(
        rankings.begin(),
        rankings.end(),
        [](const Player& left, const Player& right) {
            return left.getNRubies() < right.getNRubies();
        }
    );

    output << "\nFinal scores (least to most rubies):\n";
    for (const Player& player : rankings) {
        output << player << '\n';
    }

    const int winningScore = rankings.back().getNRubies();
    std::vector<Player> winners;
    for (const Player& player : rankings) {
        if (player.getNRubies() == winningScore) {
            winners.push_back(player);
        }
    }

    output << (winners.size() == 1 ? "Winner: " : "Winners: ");
    printWinnerNames(winners, output);
    output << " with " << winningScore
           << (winningScore == 1 ? " ruby.\n" : " rubies.\n");
}

// Runs game setup, the 7-round game loop, and final score reporting.
int main() {
    Rules* rules = nullptr;
    try {
        std::cout << "Memoarrr!\n\n";

        const GameMode mode = readGameMode(std::cin, std::cout);

        const int playerCount = readPlayerCount(std::cin, std::cout);
        std::vector<std::string> playerNames;
        playerNames.reserve(playerCount);

        for (int playerNumber = 1; playerNumber <= playerCount; ++playerNumber) {
            playerNames.push_back(readPlayerName(std::cin, std::cout, playerNumber));
        }

        // The singleton deck constructors shuffle when first created.
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        CardDeck::make_CardDeck();
        RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();

        Game game;
        if (mode.expertDisplay) {
            game.setBoardDisplay(new ExpertBoardDisplay());
        }

        const std::vector<Side> playerSides = getPlayerSides(playerCount);

        for (int index = 0; index < playerCount; ++index) {
            game.addPlayer(Player(playerNames[index], playerSides[index]));
        }

        std::cout << "\nGame created successfully.\n";
        std::cout << "Initial game state:\n";
        displayGame(game, std::cout);
        if (mode.expertRules) {
            rules = new ExpertRules();
        } else {
            rules = new Rules();
        }

        while (!rules->gameOver(game)) {
            initializeRound(game, *rules);

            std::cout << "\nPreparing round " << game.getRound() + 1 << ".\n";
            showPrivatePreviews(game, std::cin, std::cout);

            std::cout << "Round " << game.getRound() + 1 << " is ready.\n\n";
            displayGame(game, std::cout);

            Player& roundWinner = playRound(game, *rules, std::cin, std::cout);
            std::cout << '\n';
            awardRoundWinner(game, roundWinner, rubisDeck, std::cout);
        }

        displayFinalResults(game, std::cout);
        delete rules;
        rules = nullptr;
    } catch (const std::exception& error) {
        delete rules;
        std::cerr << "Game error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

