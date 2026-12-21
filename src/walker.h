#include <random>

// Defining an enumerated class in which each healthstate is described by a number.
enum class Health {
    HEALTHY,
    SICK,
    IMMUNE

};

// Defining a class called Walker which contains the information of how the walkers behave.
class Walker {
    public:
        int x; // the walker's x-position
        int y; // the walker's y-position
        Health state; // the walker's state: healthy, sick or immune

        // Combining all and construcing the walker that has all these attributes
        Walker(int x, int y, Health state): x(x), y(y), state(state) {}

        // Defining the movement function for the walker 
        void movement(std::mt19937 generator, int N) { // the movement is random so the void movement function has the Mersenne twister (random number generator) as a parameter
            std::uniform_int_distribution<int> direction(0, 4); // the walker has 5 possible directions to walk to: up, down, left, right and still, all of which are equally probable and, thus, the uniform distribution
            switch(direction(generator)) {
                case 0: y++; // moving up
                break;
                case 1: y--; // moving down
                break;
                case 2: x--; // moving left
                break;
                case 3: x++; // moving right
                break;
                case 4: // staying still
                break;
            }

            // Defining the periodic boundaries with the modulo operator
            x = (x + N) % N; // periodic boundary on x
            y = (y + N) % N; // periodic boundary on y
        }
};