#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include "FileTasks.h"

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    int choice = -1;

    do {
        std::cout << "1. Task 1 - Copy numbers divisible by k\n";
        std::cout << "2. Task 2 - Create and modify a matrix\n";
        std::cout << "3. Task 3 - Find the most expensive constructor\n";
        std::cout << "4. Task 4 - Sum elements equal to their index\n";
        std::cout << "5. Task 5 - Multiply numbers divisible by k\n";
        std::cout << "6. Task 6 - Copy lines without Russian letters\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose task: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }

            std::cout << "Invalid input. Enter a number.\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            continue;
        }

        switch (choice) {
            case 1:
                FileTasks::task1();
                break;

            case 2:
                FileTasks::task2();
                break;

            case 3:
                FileTasks::task3();
                break;

            case 4:
                FileTasks::task4();
                break;

            case 5:
                FileTasks::task5();
                break;

            case 6:
                FileTasks::task6();
                break;

            case 0:
                std::cout << "Program finished.\n";
                break;

            default:
                std::cout << "Invalid task number.\n";
        }

    } while (choice != 0);

    return 0;
}
