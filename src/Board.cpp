#include "Board.h"

#include <algorithm>
#include <stdexcept>

Board::Board()
    : cards(5, std::vector<Card*>(5, nullptr)),
      faceUp(5, std::vector<bool>(5, false)),
      faceUpOrder(),
      display(nullptr) {

    CardDeck& deck = CardDeck::make_CardDeck();

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {

            if (!isPlayablePosition(static_cast<Letter>(r), static_cast<Number>(c))) {
                cards[r][c] = nullptr;
                faceUp[r][c] = false;
                continue;
            }

            Card* nextCard = deck.getNext();
            if (nextCard == nullptr) {
                throw NoMoreCards("Not enough cards in the deck to construct the board.");
            }

            cards[r][c] = nextCard;
            faceUp[r][c] = false;
        }
    }

    display = new StandardBoardDisplay();
}

Board::~Board() {
    delete display;
}

bool Board::isPlayablePosition(Letter letter, Number number) {
    const int r = static_cast<int>(letter);
    const int c = static_cast<int>(number);

    return (r >= 0 && r < 5 && c >= 0 && c < 5 && !(r == 2 && c == 2));
}

bool Board::isFaceUp(const Letter& letter, const Number& number) const {
    const int row = static_cast<int>(letter);
    const int col = static_cast<int>(number);

    if (!isPlayablePosition(letter, number)) {
        throw OutOfRange("Invalid card position or center position C3.");
    }

    return faceUp[row][col];
}

bool Board::turnFaceUp(const Letter& letter, const Number& number) {
    const int row = static_cast<int>(letter);
    const int col = static_cast<int>(number);

    if (!isPlayablePosition(letter, number)) {
        throw OutOfRange("Invalid card position or center position C3.");
    }

    if (faceUp[row][col]) {
        return false;
    }

    faceUp[row][col] = true;
    faceUpOrder.push_back({letter, number});
    return true;
}

bool Board::turnFaceDown(const Letter& letter, const Number& number) {
    const int row = static_cast<int>(letter);
    const int col = static_cast<int>(number);

    if (!isPlayablePosition(letter, number)) {
        throw OutOfRange("Invalid card position or center position C3.");
    }

    if (!faceUp[row][col]) {
        return false;
    }

    faceUp[row][col] = false;

    for (auto it = faceUpOrder.begin(); it != faceUpOrder.end(); ++it) {
        if (it->letter == letter && it->number == number) {
            faceUpOrder.erase(it);
            break;
        }
    }
    return true;
}

Card* Board::getCard(const Letter& letter, const Number& number) const {
    const int row = static_cast<int>(letter);
    const int col = static_cast<int>(number);

    if (!isPlayablePosition(letter, number)) {
        throw OutOfRange("Invalid card position or center position C3.");
    }

    return cards[row][col];
}

void Board::setCard(const Letter& letter, const Number& number, Card* card) {
    const int row = static_cast<int>(letter);
    const int col = static_cast<int>(number);

    if (!isPlayablePosition(letter, number)) {
        throw OutOfRange("Invalid card position or center position C3.");
    }

    cards[row][col] = card;
}

void Board::allFacesDown() {
    for (std::vector<bool>& row : faceUp) {
        std::fill(row.begin(), row.end(), false);
    }
    faceUpOrder.clear();
}

const std::vector<Position>& Board::getFaceUpPositions() const {
    return faceUpOrder;
}

void Board::setDisplay(BoardDisplay* newDisplay) {
    if (newDisplay == nullptr) {
        throw std::invalid_argument("Board display strategy cannot be null.");
    }
    if (newDisplay == display) {
        return;
    }
    delete display;
    display = newDisplay;
}

std::ostream& operator<<(std::ostream& os, const Board& board) {
    board.display->print(os, board);
    return os;
}
