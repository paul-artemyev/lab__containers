#include <iostream>
#include <vector>
#include <fstream>
#include <random>
#include <numeric>
#include <algorithm>
#include "../utils/timer.h"
#include "../containers/subvector.h"

void measure_random_access(const std::string& filename) {
    std::ofstream out(filename);
    out << "size_bytes,std_vector_ns,subvector_ns\n";

    std::mt19937 rng{42};
    const int repeats = 100;

    for (size_t bytes = 1024; bytes <= 64*1024*1024; bytes = bytes * 1414 / 1000) {
        size_t N = bytes / sizeof(int);
        if (N < 100) N = 100;

        std::vector<size_t> indices(N);
        std::iota(indices.begin(), indices.end(), 0);
        std::shuffle(indices.begin(), indices.end(), rng);

        // std::vector
        std::vector<int> std_vec(N, 42);
        Timer t_std;
        t_std.start();
        volatile long long sum_std = 0;
        for (int r = 0; r < repeats; ++r) {
            for (size_t idx : indices) {
                sum_std += std_vec[idx];
            }
        }
        t_std.stop();
        double ns_per_access_std = t_std.elapsed_ns() / (repeats * N);

        // subvector
        subvector<int> sub_vec;
        for (size_t i = 0; i < N; ++i) sub_vec.push_back(42);

        Timer t_sub;
        t_sub.start();
        volatile long long sum_sub = 0;
        for (int r = 0; r < repeats; ++r) {
            for (size_t idx : indices) {
                sum_sub += sub_vec[idx];
            }
        }
        t_sub.stop();
        double ns_per_access_sub = t_sub.elapsed_ns() / (repeats * N);

        out << bytes << "," << ns_per_access_std << "," << ns_per_access_sub << "\n";
        std::cout << "Random access " << bytes << " bytes done\n";
    }
    out.close();
}
