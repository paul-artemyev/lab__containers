#include <iostream>
#include <string>
#include <fstream>

#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

void measure_push_back_capacity(const std::string& filename, int N);
void measure_insert_vector(const std::string& filename);
void measure_erase_vector(const std::string& filename);
void measure_push_front_lists(const std::string& filename);
void measure_pop_front_lists(const std::string& filename);
void measure_tree_insert(const std::string& filename);
void measure_traversal(const std::string& filename);
void measure_random_access(const std::string& filename);

void create_data_dir() {
    #ifdef _WIN32
        _mkdir("data");
        _mkdir("plots");
    #else
        mkdir("data", 0777);
        mkdir("plots", 0777);
    #endif
}

int main() {
    create_data_dir();

    /*std::cout << "[0/8] \n";
    measure_push_back_capacity("data/push_back_std_vector.csv", 1000);

    std::cout << "[1/8] \n";
    measure_insert_vector("data/insert.csv");

    std::cout << "[2/8] \n";
    measure_erase_vector("data/erase.csv");

    std::cout << "[3/8] \n";
    measure_push_front_lists("data/push_front.csv");

    std::cout << "[4/8] \n";
    measure_pop_front_lists("data/pop_front.csv");

    std::cout << "[5/8] \n";
    measure_tree_insert("data/tree_insert.csv");

    std::cout << "[6/8] \n";
    measure_traversal("data/traversal.csv");
    */
    std::cout << "[7/8] \n";
    measure_random_access("data/random_access.csv");

    std::cout << "\n all completed\n";
    return 0;
}
