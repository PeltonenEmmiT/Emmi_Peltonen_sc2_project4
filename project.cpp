#include <iostream>
#include <random>
#include <mdspan>
#include <vector>
#include <iomanip>
#include <array>
#include <utility>
#include "walker.h"

// The following lines from 11 - 55 were made by Anssi Laine. I obtained these from the exercise instructions on week 4's C++ homework. 
template<class MDS, size_t... I>
auto slice_first(const MDS& m, typename MDS::index_type idx,
                      std::index_sequence<I...>) {
    return std::submdspan(m, idx, ((void)I, std::full_extent)...);
}

template<class T, class E, class L, class A>
std::ostream& operator<<(std::ostream& out, const std::mdspan<T, E, L, A>& mds) {
    using MDS = std::mdspan<T, E, L, A>;
    using idx_t = typename MDS::index_type;

    if constexpr (MDS::rank() == 0) {
        out << mds[];
    } else if constexpr (MDS::rank() == 1) {
        for (idx_t i = 0; i < mds.extent(0); i++)
            out << std::setw(5) << mds[i];
    } else {
        for (idx_t i = 0; i < mds.extent(0); i++){
            out << slice_first(mds, i, std::make_index_sequence<MDS::rank() - 1>{});
            out << '\n';
        }
    }
    return out;
}

template<class T, class E, class L, class A>
auto operator+(std::mdspan<T,E,L,A>& lhs, const std::mdspan<T,E,L,A>& rhs){
    using MDS = std::mdspan<T, E, L, A>;
    using idx_t = typename MDS::index_type;
    if constexpr (MDS::rank() == 0) {
        return lhs;
    } else if constexpr (MDS::rank() == 1) {
        for (idx_t i = 0; i < lhs.extent(0); i++)
            lhs[i] += rhs[i];
    } else {
        for (idx_t i = 0; i < lhs.extent(0); i++){
            auto lhs_slice = slice_first(lhs, i,
                             std::make_index_sequence<MDS::rank() - 1>{});
            auto rhs_slice = slice_first(rhs, i,
                             std::make_index_sequence<MDS::rank() - 1>{});
            lhs_slice = lhs_slice + rhs_slice;
        }
    }
    return lhs;
}
// The copied code ends here and the following is made by me.





int main() {
    // Defining the size of the N x N grid and the amount of walkers
    int N;
    std::cout << "The length of the grid's side: ";
    std::cin >> N;
    int M;
    std::cout << "The amount of walkers: ";
    std::cin >> M;

    // Random generator Mersenne twister
    std::mt19937 generator;
    std::uniform_int_distribution<> distpos(0, N); // The uniform distribution of possible positions

    //int random_x = distpos(generator);
    //int random_y = distpos(generator);
std::vector<Walker> vec1 {};

for (int i = 0; i < M; i++) {
    int random_x = distpos(generator); // Random spawn x-coordinate
    int random_y = distpos(generator); // Random spawn y-coordinate
    Walker walker(random_x, random_y, 0);
    vec1.push_back(walker);  //Health::HEALTHY

}

auto view1 = std::mdspan(vec1.data(), N, N);
//auto sview1 = std::submdspan(view1, std::pair{0, N-1}, std::pair{0, n-1});

std::cout << "The mdspan is" << "\n" << view1 << "\n";

return 0;

}