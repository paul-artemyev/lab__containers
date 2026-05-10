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
    const int repeats = 100;           // Сколько раз повторяем весь тест для усреднения
    const int accesses_per_test = 1000; // Сколько случайных доступов за один тест

    for (size_t bytes = 1024; bytes <= 64*1024*1024; bytes = bytes + bytes / 10) {
        size_t N = bytes / sizeof(int);
        if (N < 1000) N = 1000;  // Минимум 1000 элементов

        // Создаём массив
        std::vector<int> std_vec(N, 42);
        subvector<int> sub_vec;
        for (size_t i = 0; i < N; ++i) sub_vec.push_back(42);

        // std::vector
        Timer t_std;
        t_std.start();
        volatile long long sum_std = 0;
        for (int r = 0; r < repeats; ++r) {
            // Генерируем 1000 случайных индексов
            std::vector<size_t> indices(accesses_per_test);
            for (int k = 0; k < accesses_per_test; ++k) {
                indices[k] = std::uniform_int_distribution<size_t>(0, N - 1)(rng);
            }
            // Доступ по этим индексам
            for (size_t idx : indices) {
                sum_std += std_vec[idx];
            }
        }
        t_std.stop();
        // Суммарное время делим на (повторения * доступы) = время одного доступа
        double ns_per_access_std = t_std.elapsed_ns() / (double)(repeats * accesses_per_test);

        // subvector (аналогично)
        Timer t_sub;
        t_sub.start();
        volatile long long sum_sub = 0;
        for (int r = 0; r < repeats; ++r) {
            std::vector<size_t> indices(accesses_per_test);
            for (int k = 0; k < accesses_per_test; ++k) {
                indices[k] = std::uniform_int_distribution<size_t>(0, N - 1)(rng);
            }
            for (size_t idx : indices) {
                sum_sub += sub_vec[idx];
            }
        }
        t_sub.stop();
        double ns_per_access_sub = t_sub.elapsed_ns() / (double)(repeats * accesses_per_test);

        out << bytes << "," << ns_per_access_std << "," << ns_per_access_sub << "\n";
        std::cout << "Random access " << bytes << " bytes done\n";
    }
    out.close();
}
