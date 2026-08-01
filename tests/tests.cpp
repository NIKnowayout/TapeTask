#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdio>
#include "tape.h"
#include "SortTape.h"

// тест1  запись и чтение
void testWriteRead() {
    std::cout << "1) запись и чтение ";
    
    std::ofstream out("test1.txt");
    out << "42 17 99 ";
    out.close();
    
    FileTape tape("test1.txt", false);
    
    assert(tape.read() == 42);
    tape.moveRight();
    assert(tape.read() == 17);
    tape.moveRight();
    assert(tape.read() == 99);
    
    std::remove("test1.txt");
    std::cout << "OK" << std::endl;
}
// тест2 мувы
void testMove() {
    std::cout << "2) движение влево/вправо ";
    
    std::ofstream out("test2.txt");
    out << "10 20 30 ";
    out.close();
    
    FileTape tape("test2.txt", false);
    
    assert(tape.read() == 10);
    tape.moveRight();
    assert(tape.read() == 20);
    tape.moveLeft();
    assert(tape.read() == 10);
    tape.moveRight();
    tape.moveRight();
    assert(tape.read() == 30);
    
    std::remove("test2.txt");
    std::cout << "OK" << std::endl;
}
// тест3: isEnd()
void testIsEnd() {
    std::cout << "3) определение конца ленты ";
    
    std::ofstream out("test3.txt");
    out << "1 2 3 ";
    out.close();
    
    FileTape tape("test3.txt", false);
    
    assert(!tape.isEnd());
    tape.moveRight();
    assert(!tape.isEnd());
    tape.moveRight();
    assert(!tape.isEnd());
    tape.moveRight();
    assert(tape.isEnd());
    
    std::remove("test3.txt");
    std::cout << "OK" << std::endl;
}
//тест4
void testSortInMemory() {
    std::cout << "4) сортировка в памяти ";
    
    std::ofstream in("input4.txt");
    in << "5 2 8 1 9 3";
    in.close();
    
    FileTape input("input4.txt", false);
    FileTape output("output4.txt", true);
    
    SortTape sorter(1000, input);
    sorter.sortTape(output);
    
    std::ifstream out("output4.txt");
    int numbers[6];
    for (int i = 0; i < 6; i++) {
        out >> numbers[i];
    }
    
    std::cout << "Результат: ";
    for (int i = 0; i < 6; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;
    
    assert(numbers[0] == 1);
    assert(numbers[1] == 2);
    assert(numbers[2] == 3);
    assert(numbers[3] == 5);
    assert(numbers[4] == 8);
    assert(numbers[5] == 9);
    
    std::remove("input4.txt");
    std::remove("output4.txt");
    
    std::cout << " OK" << std::endl;
}

void testExternalSort() {
    std::cout << "5) внешняя сортировка ";
    
    std::ofstream in("input5.txt");
    in << "9 5 7 3 1 8 6 2 4";
    in.close();
    
    FileTape input("input5.txt", false);
    FileTape output("output5.txt", true);
    
    SortTape sorter(16, input);
    sorter.sortTape(output);
    
    std::ifstream out("output5.txt");
    int numbers[9];
    for (int i = 0; i < 9; i++) {
        out >> numbers[i];
    }
    
    std::cout << "Результат: ";
    for (int i = 0; i < 9; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;
    
    assert(numbers[0] == 1);
    assert(numbers[1] == 2);
    assert(numbers[2] == 3);
    assert(numbers[3] == 4);
    assert(numbers[4] == 5);
    assert(numbers[5] == 6);
    assert(numbers[6] == 7);
    assert(numbers[7] == 8);
    assert(numbers[8] == 9);
    
    std::remove("input5.txt");
    std::remove("output5.txt");
    std::remove("tmp/tmp1.dat");
    std::remove("tmp/tmp2.dat");
    
    std::cout << " OK" << std::endl;
}

int main() {
  
    testWriteRead();
    testMove();
    testIsEnd();
    testSortInMemory();
    testExternalSort();
    
   
    return 0;
}
