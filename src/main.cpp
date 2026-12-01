#include "CardDeck.h"
#include "Game.h"
#include "Player.h"
#include "Rules.h"
#include "RubisDeck.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Identifies one card position on the Board.
struct Position {
    Letter letter;
    Number number;
};

std::string positionText(const Position& position) {
    return std::string(1, static_cast<char>('A' + static_cast<int>(position.letter))) +
           static_cast<char>('1' + static_cast<int>(position.number));
}

// The two expert options can be enabled independently or together.
struct GameMode {
    bool expertDisplay;
    bool expertRules;
};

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

// Display renderer for the base game or expert display mode, including the board and all players.
void displayGame(const Game& game, const GameMode& mode, std::ostream& output) {
    if (!mode.expertDisplay) {
        output << game;
        return;
    }

    // expert display mode implementation here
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

enum class FaceDownChoice { Reveal, WalrusTarget };

// Reads a face-down card for a reveal or a walrus target.
Position readFaceDownPosition(
    const Game& game,
    const Rules& rules,
    std::istream& input,
    std::ostream& output,
    FaceDownChoice purpose = FaceDownChoice::Reveal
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
    const Game& game, const Rules& rules, std::istream& input,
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
    const Rules& rules, const Position& position, std::istream& input, std::ostream& output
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
    const GameMode& mode,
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
    displayGame(game, mode, output);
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
    const GameMode& mode,
    std::istream& input,
    std::ostream& output
) {
    for (const Player& player : game.getPlayers()) {
        showPrivatePreview(game, player, mode, input, output);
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
    const GameMode& mode,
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
            displayGame(game, mode, output);

            const ExpertAction action = mode.expertRules
                ? rules.expertAction(game) : ExpertAction::None;
            bool boardChanged = false;
            switch (action) {
                case ExpertAction::Octopus: {
                    const Position neighbor =
                        readOctopusNeighbor(rules, position, inputStream, output);
                    rules.swapOctopus(game, position.letter, position.number,
                                      neighbor.letter, neighbor.number);
                    output << "Octopus swapped with " << positionText(neighbor) << ".\n";
                    boardChanged = true;
                    break;
                }
                case ExpertAction::Penguin: {
                    Position toHide{};
                    if (readFaceUpPosition(game, rules, inputStream, output, toHide)) {
                        rules.flipPenguin(game, toHide.letter, toHide.number);
                        output << positionText(toHide) << " was turned face down.\n";
                        boardChanged = true;
                    } else {
                        output << "Penguin: no card was turned face down.\n";
                    }
                    break;
                }
                case ExpertAction::Walrus: {
                    output << "Walrus: block one face-down card for the next player.\n";
                    const Position blocked =
                        readFaceDownPosition(game, rules, inputStream, output,
                                             FaceDownChoice::WalrusTarget);
                    rules.blockForNextTurn(game, blocked.letter, blocked.number);
                    output << positionText(blocked) << " is blocked for the next turn.\n";
                    break;
                }
                case ExpertAction::Crab:
                    output << "Crab: reveal another card immediately.\n";
                    revealAgain = true;
                    break;
                case ExpertAction::Turtle: {
                    const Player* skipped = rules.skipNextPlayer(game);
                    if (skipped != nullptr) {
                        output << "Turtle: " << skipped->getName()
                               << " skips their next turn.\n";
                    }
                    break;
                }
                case ExpertAction::None:
                    break;
            }
            if (boardChanged) {
                displayGame(game, mode, output);
            }
        }
        if (!selectedPlayer.isActive()) {
            displayGame(game, mode, output);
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

int main() {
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
        const std::vector<Side> playerSides = getPlayerSides(playerCount);

        for (int index = 0; index < playerCount; ++index) {
            game.addPlayer(Player(playerNames[index], playerSides[index]));
        }

        std::cout << "\nGame created successfully.\n";
        std::cout << "Initial game state:\n";
        displayGame(game, mode, std::cout);
        Rules rules;

        while (!rules.gameOver(game)) {
            initializeRound(game, rules);

            std::cout << "\nPreparing round " << game.getRound() + 1 << ".\n";
            showPrivatePreviews(game, mode, std::cin, std::cout);

            std::cout << "Round " << game.getRound() + 1 << " is ready.\n\n";
            displayGame(game, mode, std::cout);

            Player& roundWinner = playRound(game, rules, mode, std::cin, std::cout);
            std::cout << '\n';
            awardRoundWinner(game, roundWinner, rubisDeck, std::cout);
        }

        displayFinalResults(game, std::cout);
    } catch (const std::exception& error) {
        std::cerr << "Game error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

