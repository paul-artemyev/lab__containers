#include <iostream>
#include <vector>
#include <list>
#include <forward_list>
#include <set>
#include <map>
#include <fstream>
#include "../utils/timer.h"

template<typename Container>
double measure_traversal_time(Container& c) {
    Timer t;
    t.start();
    for (auto& x : c) {
        ++x;
    }
    t.stop();
    return t.elapsed_us();
}

void measure_traversal(const std::string& filename) {
    std::ofstream out(filename);
    out << "N,vector_us,list_us,forward_list_us,set_us,map_us\n";

    const int repeats = 10;

    for (int N = 1000; N <= 500000; N *= 2) {
        double avg_vector = 0, avg_list = 0, avg_flist = 0, avg_set = 0, avg_map = 0;

        for (int r = 0; r < repeats; ++r) {
            // vector
            std::vector<int> vec(N, 0);
            avg_vector += measure_traversal_time(vec);

            // list
            std::list<int> lst(N, 0);
            avg_list += measure_traversal_time(lst);

            // forward_list
            std::forward_list<int> flst(N, 0);
            avg_flist += measure_traversal_time(flst);

            // set
            std::set<int> s;
            for (int i = 0; i < N; ++i) s.insert(i);
            Timer t_set;
            t_set.start();
            volatile int sum = 0;
            for (const auto& x : s) sum += x;
            t_set.stop();
            avg_set += t_set.elapsed_us();

            // map
            std::map<int, int> m;
            for (int i = 0; i < N; ++i) m[i] = i;
            Timer t_map;
            t_map.start();
            for (auto& x : m) ++x.second;
            t_map.stop();
            avg_map += t_map.elapsed_us();
        }

        out << N << ","
            << avg_vector/repeats << ","
            << avg_list/repeats << ","
            << avg_flist/repeats << ","
            << avg_set/repeats << ","
            << avg_map/repeats << "\n";

        std::cout << "Traversal N=" << N << " done\n";
    }
    out.close();
}
