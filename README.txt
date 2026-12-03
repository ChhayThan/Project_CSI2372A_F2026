Student Name: Shuaib Salad
Student Number: 300353229
Student Name: Eric Chhour
Student Number: 300349848
Course Code: CSI2372A

Project: Memoarrr! Memory Card Game (Fall 2026)

Description:
Console implementation of the Memoarrr! memory card game for 2 to 4 players
over 7 rounds. Supports the Base Game, Expert Display Mode (face-up cards
displayed in a row with coordinates), Expert Rules Mode (special abilities
for Octopus, Penguin, Walrus, Crab, and Turtle), and both expert modes
combined.

Project Contents:
- include/Types.h           Shared enumerations (Side, FaceAnimal, FaceBackground, Letter, Number) and Position struct
- include/Card.h, src/Card.cpp
                            Immutable memory card (animal + background) and 3x3 ASCII row rendering
- include/Rubis.h, src/Rubis.cpp
                            Immutable ruby treasure card (1-4 rubies)
- include/DeckFactory.h     Abstract factory class template for shuffled decks
- include/CardDeck.h, src/CardDeck.cpp
                            Singleton deck of all 25 unique memory cards
- include/RubisDeck.h, src/RubisDeck.cpp
                            Singleton deck of 7 ruby cards (3x1, 2x2, 1x3, 1x4)
- include/BoardDisplay.h, src/BoardDisplay.cpp
                            Polymorphic display strategies (StandardBoardDisplay and ExpertBoardDisplay)
- include/Board.h, src/Board.cpp
                            5x5 game board (24 cards, empty center C3), face-up tracking, OutOfRange and NoMoreCards exceptions
- include/Player.h, src/Player.cpp
                            Player name, board side, active status, ruby count, and display mode
- include/Game.h, src/Game.cpp
                            Overall game state encapsulating Board, players, round number, and selected cards
- include/Rules.h, src/Rules.cpp
                            Base game validation, round/game completion checks, and turn order
- include/ExpertRules.h, src/ExpertRules.cpp
                            Polymorphic animal effects for Expert Rules Mode
- include/Input.h, src/Input.cpp
                            Console input parsing and validation helpers
- src/main.cpp              Game setup, private card previews, main 7-round loop, and final score display

Build and Run (C++14 required for std::random_shuffle):
  g++ -std=c++14 -Wall -Wextra -Iinclude src/*.cpp -o memoarrr
  ./memoarrr
