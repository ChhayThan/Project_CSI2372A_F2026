#pragma once

// Identifies which side of the board a player sits on.
enum class Side {
    top,
    bottom,
    left,
    right
};

// The five animals appearing on memory cards.
enum class FaceAnimal {
    Octopus,
    Penguin,
    Walrus,
    Crab,
    Turtle
};

// The five background colours appearing on memory cards.
enum class FaceBackground {
    Blue,
    Green,
    Yellow,
    Red,
    Purple
};

// Row coordinates (A through E) on the board.
enum class Letter {
    A,
    B,
    C,
    D,
    E
};

// Column coordinates (1 through 5) on the board.
enum class Number {
    One,
    Two,
    Three,
    Four,
    Five
};

// A row and column on the board.
struct Position {
    Letter letter;
    Number number;
};
