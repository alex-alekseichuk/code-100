#include <iostream>
#include <iomanip>

const int LOWER = 0;
const int UPPER = 300;
const int STEP = 20;

int main() {
    int fahr;

    for (fahr = LOWER; fahr <= UPPER; fahr += STEP) {
        std::cout << std::setw(3) << fahr << ' '
            << std::setw(6) << std::fixed << std::setprecision(1)
            << (5.0 / 9.0) * (fahr - 32)
            << std::endl;
    }

    return 0;
}

