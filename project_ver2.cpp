#include <iostream>
#include <random>
#include <mdspan>
#include <vector>

// Defining an enumerated class in which each of the three healthstates is described by a number.
enum class Health {
    HEALTHY = 0,
    SICK = 1,
    IMMUNE = 2

};

// Defining a class called Walker which contains the information of how the walkers behave.
class Walker {
    public:
        int x; // the walker's x-position
        int y; // the walker's y-position
        Health state; // the walker's state: healthy, sick or immune

        // Combining all and construcing the walker that has all these attributes with an initiaizer list
        Walker(int x, int y, Health state): x(x), y(y), state(state) {}

        // Defining the movement function for the walker 
        void movement(std::mt19937& generator, int N) { // the movement is random so the void movement function has the Mersenne twister (random number generator) as a parameter. Also when the twister is called there is the character & at the end, which ensures that the same twister is used throughout the code.
            std::uniform_int_distribution<int> direction(0, 4); // the walker has 5 possible directions to walk to: up, down, left, right and still, all of which are equally probable and, thus, the uniform distribution
            switch(direction(generator)) { // the switch selects one of the following conditions to be true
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

int main() {
    // Defining the size of the N x N grid and the amount of walkers
    int N, M;
    std::cout << "The length of the grid's side: ";
    std::cin >> N;
    std::cout << "How many walkers? ";
    std::cin >> M;

    // Restricting the possible input values
    while (N <= 0 || M < 0) {
        std::cout << "Invalid input variables. Try again.";
        std::cout << "The length of the grid's side: ";
        std::cin >> N;
        std::cout << "How many walkers? ";
        std::cin >> M;
    }


    // Generating the population of walkers
    std::vector<Walker> population;

    std::mt19937 generator; // random number generator Mersenne twister
    std::uniform_int_distribution<int> position(0, N-1); // each spawn position is as probable as the others
    std::uniform_int_distribution<int> health(0, 2); // each healthstate is as probable as the others
    
    // Filling up the vector with individual walkers
    for (int i = 0; i < M; i++) {
        population.emplace_back(position(generator), position(generator), static_cast<Health>(health(generator))); // each plugged walker has random unique attributes
    }
    

    // Generating the grid for the walkers
    std::vector<int> grid(N * N, 0); // the pointer vector for the grid defined with mdspans

    auto Grid = std::mdspan(grid.data(), N , N);

    // Plugging the walkers into the grid
    for (const Walker& walker : population) {
        Grid[walker.x, walker.y]++;
    }

    // Printing the grid
    for (int i = 0; i < Grid.extent(0); i++) {
        for (int j = 0; j < Grid.extent(1); j++) {
            std::cout << Grid[i, j] << "\t";
        }
        std::cout << "\n";

    }


return 0;

}