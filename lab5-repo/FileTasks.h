
#ifndef FILETASKS_H
#define FILETASKS_H

struct Toy {
    char name[100];
    double price;
    int minAge;
    int maxAge;
};

class FileTasks {
public:
    static void fillBinaryFile(const char* fileName);
    static void fillToyFile(const char* fileName);
    static void fillTextFile(const char* fileName);
    static void fillTextFileMultiple(const char* fileName);
    static void fillTextLinesFile(const char* fileName);


    static void task1();
    static void task2();
    static void task3();
    static void task4();
    static void task5();
    static void task6();
};

#endif
