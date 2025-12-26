#include <iostream>
#include "myproject/utils.hpp"

int main() {
    std::cout << "Running unit tests...\n";
    printMessage();

    // Simple test example
    int x = 5;
    if (x + 2 == 7) {
        std::cout << "Test passed!\n";
    } else {
        std::cout << "Test failed!\n";
    }
    return 0;
}
