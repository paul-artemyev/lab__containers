#include <iostream>
#include <list>
#include <forward_list>
#include <fstream>
#include <string>
#include "../utils/timer.h"
#include "../containers/subforward_list.h"

void measure_pop_front_lists(const std::string& filename) {
    std::ofstream out(filename);
    out << "N,list_us,forward_list_us,subforward_list_us\n";

    const int repeats = 100;

    for (int N = 1000; N <= 10000000; N *= 2) {
        // std::list
        Timer t_list;
        t_list.start();
        for (int i = 0; i < repeats; ++i) {
            std::list<int> lst;
            for (int j = 0; j < N; ++j) lst.push_front(j);
            for (int j = 0; j < N; ++j) lst.pop_front();
        }
        t_list.stop();
        double time_per_element_list = t_list.elapsed_us() / (repeats * N);

        // std::forward_list
        Timer t_flist;
        t_flist.start();
        for (int i = 0; i < repeats; ++i) {
            std::forward_list<int> flst;
            for (int j = 0; j < N; ++j) flst.push_front(j);
            for (int j = 0; j < N; ++j) flst.pop_front();
        }
        t_flist.stop();
        double time_per_element_flist = t_flist.elapsed_us() / (repeats * N);

        // subforward_list
        Timer t_sub;
        t_sub.start();
        for (int i = 0; i < repeats; ++i) {
            subforward_list<int> sfl;
            for (int j = 0; j < N; ++j) sfl.push_front(j);
            for (int j = 0; j < N; ++j) sfl.pop_front();
        }
        t_sub.stop();
        double time_per_element_sub = t_sub.elapsed_us() / (repeats * N);

        out << N << ","
            << time_per_element_list << ","
            << time_per_element_flist << ","
            << time_per_element_sub << "\n";

        std::cout << "Pop_front N=" << N << " done\n";
    }
    out.close();
}
