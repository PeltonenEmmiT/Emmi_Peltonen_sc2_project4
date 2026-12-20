#include <iostream>
#include "walker.h"

void Walker::print() const{
    std::cout << x << "\t" << y << "\t" << state << "\n";
}