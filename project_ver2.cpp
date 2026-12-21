#include <iostream>
#include <random>
#include <mdspan>
#include <vector>
#include <algorithm>

// Defining an enumerated class in which each of the three healthstates is defined.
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

        // Combining all and construcing the walker that has all these attributes with an initiaizer list
        Walker(int x, int y, Health state): x(x), y(y), state(state) {}

        // Defining the movement function for the walker 
        void movement(std::mt19937& generator, int N) { // the movement is random so the void movement function has the Mersenne twister (random number generator) as a parameter. Also when the twister is called there is the character & at the end, which ensures that the same twister is used throughout the code.
            std::uniform_int_distribution<int> direction(0, 4); // the walker has 5 possible directions to walk to: up, down, left, right and still, all of which are equally probable and, thus, the uniform distribution
            switch(direction(generator)) { // the switch selects one of the following conditions to be true
                case 0: y++;  // moving up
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

    // Introducing the time evolution of the simulation
    int T;
    std::cout << "How many timestamps? ";
    std::cin >> T;

    // Restricting the possible input values
    while (N <= 0 || M < 0 || T < 1) {
        std::cout << "Invalid input variables. Try again." << "\n";
        std::cout << "The length of the grid's side: ";
        std::cin >> N;
        std::cout << "How many walkers? ";
        std::cin >> M;
        std::cout << "How many timestamps? ";
        std::cin >> T;
    }

    // Generating the population of walkers
    std::vector<Walker> population;

    std::mt19937 generator; // random number generator Mersenne twister
    std::uniform_int_distribution<int> position(0, N-1); // each spawn position is as probable as the others
    std::uniform_int_distribution<int> health(0, 2); // each healthstate is as probable as the others
    std::uniform_real_distribution<double> probability(0.0, 1.0); // a random probability generator

    double vaccinated = 0.6; // the amount of the population who have been vaccinated
    double pat0 = 0.02; // the amount of patiend 0's in the population
    
    // Filling up the vector with individual walkers
    for (int i = 0; i < M; i++) {
        // This is case #1 where there are no vaccinations and no one is immune at the start of the simulation
        //population.emplace_back(position(generator), position(generator), static_cast<Health>(health(generator))); // each plugged walker has random unique attributes
       
        // This is case #2 where some walkers are already vaccinated
        Health state;
        if (probability(generator) < vaccinated) { // the vaccinated/immune population
            state = Health::IMMUNE;
        }
        else if (probability(generator) < vaccinated + pat0) {
            state = Health::SICK;
        }
        else { // the unvaccinated/healthy population
            state = Health::HEALTHY;
        }
        population.emplace_back(position(generator), position(generator), state);
    }
    
    // Generating the grid for the walkers
    std::vector<int> grid(N * N, 0); // the pointer vector for the grid defined with mdspans

    auto Grid = std::mdspan(grid.data(), N , N);

    // Plugging the walkers into the grid
    for (const Walker& walker : population) {
        Grid[walker.x, walker.y]++;
    }


    // Introducing the sickness to the simulation
    double p_c = 0.4; // the probability of a sick walker infecting another occupant of the cell
    double p_h = 0.1; // the probability of a sick walker gaining immunity to the sickness

    std::vector<int> sgrid(N * N, 0); // the pointer vector for the grid of the sick defined with mdspans

    auto Sgrid = std::mdspan(sgrid.data(), N, N);

    for (int t = 1; t <= T; t++) {
        // Moving the walkers
        for (Walker& walker : population) { // as the walkers always move from their latest position, there is no const in the Walker&
            walker.movement(generator, N);
        }

        // Resetting the pointer vector for the grid for all as the walkers can move
        std::fill(grid.begin(), grid.end(), 0); // in other words setting the pointer vector's values to zero

        for (const Walker& walker : population) { // and filling the mdspan grid with the sick at the moment
                Grid[walker.x, walker.y]++;
            }

        // Resetting the pointer vector for the grid for the sick as the sick can move and gain immunity on each iteration
        std::fill(sgrid.begin(), sgrid.end(), 0); // in other words setting the pointer vector's values to zero

        for (const Walker& walker : population) { // and filling the mdspan grid with the sick at the moment
            if (walker.state == Health::SICK) {
                Sgrid[walker.x, walker.y]++;
            }
        }

        // Seeing how the infection spreads and evolves
        for (Walker& walker : population) {
            if (walker.state == Health::HEALTHY) {
                if (Sgrid[walker.x, walker.y] > 0) { // if the healthy walker is in the same cell as a sick walker, then
                    if (probability(generator) < p_c) { // it has a chance p_c to get the infection and
                        walker.state = Health::SICK; // become sick
                    }
                }
            }

            else if (walker.state == Health::SICK) {
                if (probability(generator) < p_h) { // the sick walker has a chance p_h to beat the sickness and
                    walker.state = Health::IMMUNE; // become immune
                }
            }
        }
    
        // Resetting the pointer vector for the grid for the sick as the sick can move and gain immunity on each iteration
        std::fill(sgrid.begin(), sgrid.end(), 0); // in other words setting the pointer vector's values to zero

        for (const Walker& walker : population) { // and filling the mdspan grid with the sick at the moment
            if (walker.state == Health::SICK) {
                Sgrid[walker.x, walker.y]++;
            }
        }
        
        int healthy = 0; // defining counting variables for each healthstate,
        int sick = 0; // which set to zero on each iteration,
        int immune = 0; // so that the total amounts wouldn't be the sums of the values of each iteration 

        for (const Walker& walker : population) {
            if (walker.state == Health::HEALTHY) {
                healthy++;
            }
            if (walker.state == Health::SICK) {
                sick++;
            }
            if (walker.state == Health::IMMUNE) {
                immune++;
            }
        }

        // Printing the grid at each timestamp
        std::cout << "\n" << "\n" << "At timestamp " << t << " the grid is: \n";
        for (int i = 0; i < Grid.extent(0); i++) {
            for (int j = 0; j < Grid.extent(1); j++) {
                std::cout << Grid[i, j] << "\t";
            }
            std::cout << "\n";
        }
        std::cout << "\n" << "In which the sick are located at: " << "\n";
        for (int i = 0; i < Sgrid.extent(0); i++) {
            for (int j = 0; j < Sgrid.extent(1); j++) {
                std::cout << Sgrid[i, j] << "\t";
            }
            std::cout << "\n";
        }
        
        std::cout << "The amount of the healhty: " << healthy << "\n";
        std::cout << "The amount of the sick: " << sick << "\n";
        std::cout << "The amount of the immune: " << immune << "\n";
    }


return 0;

}