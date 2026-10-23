#include <iostream>

int main(int argc, char *argv[]) {
    std::string line;

    if (!(std::cin >> line)) {
        return 1;
    }

    std::cout << line << std::endl;
    std::cerr << line << std::endl;

    return 0;
}
