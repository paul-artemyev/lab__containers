#include <iostream>
#include <set>
#include <map>
#include <fstream>
#include <random>
#include "../utils/timer.h"
#include "../containers/subset.h"

void measure_tree_insert(const std::string& filename) {
    std::ofstream out(filename);
    out << "N,set_us,multiset_us,map_us,multimap_us,subset_us\n";

    std::mt19937 rng{42};
    const int repeats = 100;

    for (int N = 1000; N <= 100000; N *= 2) {
        // std::set
        Timer t_set;
        t_set.start();
        for (int i = 0; i < repeats; ++i) {
            std::set<int> s;
            for (int j = 0; j < N; ++j) {
                s.insert(std::uniform_int_distribution<int>(0, N*10)(rng));
            }
        }
        t_set.stop();
        double avg_set = t_set.elapsed_us() / repeats;

        // std::multiset
        Timer t_mset;
        t_mset.start();
        for (int i = 0; i < repeats; ++i) {
            std::multiset<int> ms;
            for (int j = 0; j < N; ++j) {
                ms.insert(std::uniform_int_distribution<int>(0, N*10)(rng));
            }
        }
        t_mset.stop();
        double avg_mset = t_mset.elapsed_us() / repeats;

        // std::map
        Timer t_map;
        t_map.start();
        for (int i = 0; i < repeats; ++i) {
            std::map<int, int> m;
            for (int j = 0; j < N; ++j) {
                int key = std::uniform_int_distribution<int>(0, N*10)(rng);
                m[key] = j;
            }
        }
        t_map.stop();
        double avg_map = t_map.elapsed_us() / repeats;

        // std::multimap
        Timer t_mmap;
        t_mmap.start();
        for (int i = 0; i < repeats; ++i) {
            std::multimap<int, int> mm;
            for (int j = 0; j < N; ++j) {
                int key = std::uniform_int_distribution<int>(0, N*10)(rng);
                mm.insert({key, j});
            }
        }
        t_mmap.stop();
        double avg_mmap = t_mmap.elapsed_us() / repeats;

        // subset
        Timer t_sub;
        t_sub.start();
        for (int i = 0; i < repeats/10; ++i) {
            subset<int> sub;
            for (int j = 0; j < N; ++j) {
                sub.insert(std::uniform_int_distribution<int>(0, N*10)(rng));
            }
        }
        t_sub.stop();
        double avg_sub = t_sub.elapsed_us() / (repeats/10);

        out << N << "," << avg_set/N << "," << avg_mset/N << ","
            << avg_map/N << "," << avg_mmap/N << "," << avg_sub/N << "\n";
        std::cout << "Tree insert N=" << N << " done\n";
    }
    out.close();
}
