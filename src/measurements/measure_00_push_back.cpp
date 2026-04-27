#include <iostream>
#include <vector>
#include <fstream>
#include "../containers/subvector.h"

void measure_push_back_capacity(const std::string& filename, int N) {
    std::ofstream out(filename);
    out << "i,size,capacity\n";

    std::vector<int> v;
    for (int i = 0; i < N; ++i) {
        v.push_back(i);
        out << i << "," << v.size() << "," << v.capacity() << "\n";
    }
    out.close();

    // subvector
    std::ofstream out2("data/push_back_subvector.csv");
    out2 << "i,size,capacity\n";
    subvector<int> sv;
    for (int i = 0; i < N; ++i) {
        sv.push_back(i);
        out2 << i << "," << sv.size() << "," << sv.capacity() << "\n";
    }
    out2.close();
}
