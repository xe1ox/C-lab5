#include "FileTasks.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <limits>


bool readIntInRange(const std::string& message, int& value, int minValue, int maxValue) {
    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                return true;
            }

            std::cout << "Invalid input!\n";
        } else {
            if (std::cin.eof()) {
                return false;
            }

            std::cout << "Invalid input. Enter an integer.\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }
    }
}


bool hasRussianLetters(const std::string& line) {
    for (size_t i = 0; i + 1 < line.size(); i++) {
        unsigned char first = static_cast<unsigned char>(line[i]);
        unsigned char second = static_cast<unsigned char>(line[i + 1]);

        if ((first == 0xD0 || first == 0xD1) && second >= 0x80 && second <= 0xBF) {
            return true;
        }
    }

    return false;
}


void FileTasks::fillBinaryFile(const char* fileName) {
    std::ofstream file(fileName, std::ios::binary | std::ios::trunc);

    if (!file.is_open()) {
        std::cout << "Cannot create binary file.\n";
        return;
    }

    for (int i = 0; i < 20; i++) {
        int number = rand() % 101 - 50;

        file.write(reinterpret_cast<const char*>(&number),sizeof(number));
    }

    file.close();
    std::cout << "Binary file created successfully.\n";
}


void FileTasks::fillToyFile(const char* fileName) {
    std::ofstream file(fileName, std::ios::binary | std::ios::trunc);

    if (!file.is_open()) {
        std::cout << "Cannot create toy file.\n";
        return;
    }

    const char* toyNames[] = {
        "Building constructor",
        "Metal constructor",
        "Wooden constructor",
        "Toy car",
        "Doll",
        "Toy train",
        "Building blocks",
        "Toy robot"
    };

    for (int i = 0; i < 10; i++) {
        Toy toy{};

        int nameIndex;

        if (i < 3) {
            nameIndex = i;
        } else {
            nameIndex = rand() % 8;
        }

        std::strncpy(toy.name, toyNames[nameIndex],sizeof(toy.name) - 1);

        toy.price = 100 + rand() % 9901;
        toy.minAge = 1 + rand() % 10;
        toy.maxAge = toy.minAge + 1 + rand() % 8;

        file.write(reinterpret_cast<const char*>(&toy),sizeof(toy));
    }

    file.close();
    std::cout << "Toy file created successfully.\n";
}


void FileTasks::fillTextFile(const char* fileName) {
    std::ofstream file(fileName);

    if (!file.is_open()) {
        std::cout << "Cannot create text file.\n";
        return;
    }

    for (int i = 0; i < 20; i++) {
        int number = rand() % 21 - 5;
        file << number << '\n';
    }

    file.close();
    std::cout << "Text file created successfully.\n";
}


void FileTasks::fillTextFileMultiple(const char* fileName) {
    std::ofstream file(fileName);

    if (!file.is_open()) {
        std::cout << "Cannot create text file.\n";
        return;
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            int number = rand() % 40 - 20;
            if (number >= 0) {
                number++;
            }

            file << number;

            if (j < 3) {
                file << ' ';
            }
        }

        file << '\n';
    }

    file.close();
    std::cout << "Text file created successfully.\n";
}


void FileTasks::fillTextLinesFile(const char* fileName) {
    std::ofstream file(fileName);

    if (!file.is_open()) {
        std::cout << "Cannot create text file.\n";
        return;
    }

    file << "Hello world\n";
    file << "Картошка\n";
    file << "Машина\n";
    file << "Good morning\n";
    file << "Water-вода\n";
    file << "Sun\n";
    file << "Еnglish\n";

    file.close();
    std::cout << "Text file created successfully.\n";
}



void FileTasks::task1() {
    int k;

    if (!readIntInRange("Enter k: ", k, 1, 1000000)) {
        return;
    }

    const char* inputName = "task1_input.bin";
    const char* outputName = "task1_result.bin";

    fillBinaryFile(inputName);

    std::ifstream input(inputName, std::ios::binary);

    if (!input.is_open()) {
        std::cout << "Cannot open input file.\n";
        return;
    }

    std::ofstream output(
        outputName,
        std::ios::binary | std::ios::trunc
    );

    if (!output.is_open()) {
        std::cout << "Cannot create output file.\n";
        input.close();
        return;
    }

    int number;
    int count = 0;

    std::cout << "\nNumbers divisible by " << k << ":\n";

    while (input.read(
        reinterpret_cast<char*>(&number), sizeof(number))) {

        if (number % k == 0) {
            output.write(reinterpret_cast<const char*>(&number),sizeof(number));

            std::cout << number << " ";
            count++;
        }
    }

    input.close();
    output.close();

    std::cout << "\nNumbers copied: " << count << "\n";
    std::cout << "Result saved to " << outputName << "\n";
}



void FileTasks::task2() {
    int n;

    if (!readIntInRange("Enter matrix size n (1-20): ",n, 1, 20)) {
        return;
    }

    const char* fileName = "task2_input.bin";

    fillBinaryFile(fileName);

    std::ifstream input(fileName, std::ios::binary);

    if (!input.is_open()) {
        std::cout << "Cannot open input file.\n";
        return;
    }

    std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));

    int number;
    bool hasData = true;

    for (int i = 0; i < n && hasData; i++) {
        for (int j = 0; j < n; j++) {
            if (input.read(reinterpret_cast<char*>(&number),sizeof(number))) {
                matrix[i][j] = number;
            } else {
                hasData = false;
                break;
            }
        }
    }

    input.close();
    std::cout << "\nOriginal matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << '\n';
    }


    std::vector<long long> columnSums(n, 0);

    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            columnSums[j] += matrix[i][j];
        }
    }


    int minColumnIndex = 0;

    for (int j = 1; j < n; j++) {
        if (columnSums[j] < columnSums[minColumnIndex]) {
            minColumnIndex = j;
        }
    }

    std::cout << "\nColumn sums:\n";

    for (int j = 0; j < n; j++) {
        std::cout << "Column " << j << ": "
                  << columnSums[j] << '\n';
    }

    std::cout << "Minimum sum: "
              << columnSums[minColumnIndex] << '\n';


    std::vector<int> minColumn(n);

    for (int i = 0; i < n; i++) {
        minColumn[i] = matrix[i][minColumnIndex];
    }

    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            matrix[i][j] = minColumn[i];
        }
    }

    std::cout << "\nModified matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << '\n';
    }
}



void FileTasks::task3() {
    const char* fileName = "task3_input.bin";

    fillToyFile(fileName);

    std::ifstream input(fileName, std::ios::binary);

    if (!input.is_open()) {
        std::cout << "Cannot open toy file.\n";
        return;
    }

    Toy toy{};
    Toy mostExpensiveToy{};

    bool found = false;

    while (input.read(
        reinterpret_cast<char*>(&toy), sizeof(toy))) {

        std::string toyName = toy.name;

        if (toyName.find("constructor") != std::string::npos) {
            if (!found || toy.price > mostExpensiveToy.price) {
                mostExpensiveToy = toy;
                found = true;
            }
        }
    }

    input.close();

    if (found) {
        std::cout << "\nMost expensive constructor:\n";
        std::cout << "Name: " << mostExpensiveToy.name << '\n';
        std::cout << "Price: " << mostExpensiveToy.price << " rubles\n";
        std::cout << "Age: " << mostExpensiveToy.minAge << "-" << mostExpensiveToy.maxAge << '\n';
    } else {
        std::cout << "No constructors found.\n";
    }
}


void FileTasks::task4() {
    const char* fileName = "task4_input.txt";

    fillTextFile(fileName);

    std::ifstream input(fileName);

    if (!input.is_open()) {
        std::cout << "Cannot open text file.\n";
        return;
    }

    int number;
    int index = 0;
    long long sum = 0;

    std::cout << "\nElements equal to their indices:\n";

    while (input >> number) {
        if (number == index) {
            std::cout << number << " (index " << index << ")\n";
            sum += number;
        }

        index++;
    }

    input.close();

    std::cout << "Sum: " << sum << '\n';
}



void FileTasks::task5() {
    int k;

    if (!readIntInRange("Enter k: ", k, 1, 1000000)) {
        return;
    }

    const char* fileName = "task5_input.txt";

    fillTextFileMultiple(fileName);

    std::ifstream input(fileName);

    if (!input.is_open()) {
        std::cout << "Cannot open text file.\n";
        return;
    }

    int number;
    long long product = 1;
    int count = 0;

    std::cout << "\nNumbers divisible by " << k << ":\n";

    while (input >> number) {
        if (number % k == 0) {
            std::cout << number << " ";

            product *= number;
            count++;
        }
    }

    input.close();

    if (count > 0) {
        std::cout << "\nProduct: " << product << '\n';
    } else {
        std::cout << "\nNo suitable numbers found.\n";
    }
}



void FileTasks::task6() {
    const char* inputName = "task6_input.txt";
    const char* outputName = "task6_result.txt";

    fillTextLinesFile(inputName);

    std::ifstream input(inputName);

    if (!input.is_open()) {
        std::cout << "Cannot open input file.\n";
        return;
    }

    std::ofstream output(outputName);

    if (!output.is_open()) {
        std::cout << "Cannot create output file.\n";
        input.close();
        return;
    }

    std::string line;
    int copiedCount = 0;

    while (std::getline(input, line)) {
        if (!hasRussianLetters(line)) {
            output << line << '\n';
            copiedCount++;
        }
    }

    input.close();
    output.close();

    std::cout << "\nLines copied: " << copiedCount << '\n';
    std::cout << "Result saved to " << outputName << '\n';
}
