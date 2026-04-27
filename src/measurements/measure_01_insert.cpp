#include <iostream>
#include <vector>
#include <fstream>
#include <random>
#include <numeric>
#include "../utils/timer.h"
#include "../containers/subvector.h"

void measure_insert_vector(const std::string& filename) {
    std::ofstream out(filename);
    out << "N,std_vector_us,subvector_us\n";

    std::mt19937 rng{42};
    const int repeats = 100;

    for (int N = 1000; N <= 100000; N += 5000) {
        // std::vector
        std::vector<int> std_vec(N);
        std::iota(std_vec.begin(), std_vec.end(), 0);

        auto std_op = [&](std::vector<int>& v) {
            size_t pos = std::uniform_int_distribution<size_t>(0, v.size())(rng);
            v.insert(v.begin() + pos, 42);
        };

        Timer t_std;
        t_std.start();
        for (int i = 0; i < repeats; ++i) {
            std::vector<int> temp_vec = std_vec;
            std_op(temp_vec);
        }
        t_std.stop();
        double avg_std = t_std.elapsed_us() / repeats;

        // subvector
        subvector<int> sub_vec;
        for (int i = 0; i < N; ++i) sub_vec.push_back(i);

        auto sub_op = [&](subvector<int>& v) {
            size_t pos = std::uniform_int_distribution<size_t>(0, v.size())(rng);
            v.insert(pos, 42);
        };

        Timer t_sub;
        t_sub.start();
        for (int i = 0; i < repeats; ++i) {
            subvector<int> temp_sub = sub_vec;
            sub_op(temp_sub);
        }
        t_sub.stop();
        double avg_sub = t_sub.elapsed_us() / repeats;

        out << N << "," << avg_std << "," << avg_sub << "\n";
        std::cout << "Insert N=" << N << " done\n";
    }
    out.close();
}
