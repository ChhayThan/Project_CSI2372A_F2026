#pragma once

#include <ostream>

// Represents a ruby treasure card worth 1 to 4 rubies.
class Rubis {
    public:
        // Converts the ruby card to its integer value.
        operator int() const;

        // Prints the ruby card value to the output stream.
        friend std::ostream& operator<<(std::ostream& os, const Rubis& rubie);

    private:
        int rubies;

        // Creates a ruby card; restricted to RubisDeck.
        Rubis(int numberOfRubis);
        friend class RubisDeck;
};
