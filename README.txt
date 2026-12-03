Student Name: Shuaib Salad
Student Number: 300353229
Student Name: Eric Chhour
Student Number: 300349848
Course Code: CSI2372A

Project: Memoarrr! Memory Card Game (Fall 2026)

Description
-----------
Console implementation of the Memoarrr! memory card game for 2 to 4 players
over 7 rounds. Supports Base Game, Expert Display Mode, Expert Rules Mode,
and both expert modes combined.

Project Contents
----------------
- Types (include/Types.h): Shared enums (Side, FaceAnimal, FaceBackground, Letter, Number) and Position struct.
- Card (include/Card.h, src/Card.cpp): Immutable memory card with 3x3 ASCII row rendering.
- Rubis (include/Rubis.h, src/Rubis.cpp): Immutable ruby treasure card (1 to 4 rubies).
- DeckFactory (include/DeckFactory.h): Abstract factory template for shuffled decks.
- CardDeck (include/CardDeck.h, src/CardDeck.cpp): Singleton deck of all 25 unique memory cards.
- RubisDeck (include/RubisDeck.h, src/RubisDeck.cpp): Singleton deck of 7 ruby reward cards.
- BoardDisplay (include/BoardDisplay.h, src/BoardDisplay.cpp): Polymorphic standard 5x5 and expert row display strategies.
- Board (include/Board.h, src/Board.cpp): 5x5 board (24 cards, empty center C3), face-up tracking, and board exceptions.
- Player (include/Player.h, src/Player.cpp): Player identity, board side, active status, and ruby score.
- Game (include/Game.h, src/Game.cpp): Overall game state combining Board, players, rounds, and selected cards.
- Rules (include/Rules.h, src/Rules.cpp): Base game match validation, round/game completion, and turn order.
- ExpertRules (include/ExpertRules.h, src/ExpertRules.cpp): Animal abilities for Octopus, Penguin, Walrus, Crab, and Turtle.
- Input (include/Input.h, src/Input.cpp): Console input parsing and coordinate validation.
- Main (src/main.cpp): Game setup, private card previews, 7-round loop, and final scores.

Build and Run
-------------
Requires C++14 (for std::random_shuffle):

  g++ -std=c++14 -Wall -Wextra -Iinclude src/*.cpp -o memoarrr.exe
  .\memoarrr.exe
