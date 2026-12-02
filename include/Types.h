#pragma once

// Shared type declarations will be added here.

enum class Side{
    top, 
    bottom, 
    left, 
    right
};

enum class FaceAnimal {
    Octopus,
    Penguin,
    Walrus,
    Crab,
    Turtle
};

enum class FaceBackground {
    Blue,
    Green,
    Yellow,
    Red,
    Purple
};

enum class Letter { 
    A, 
    B, 
    C, 
    D, 
    E 
};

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
