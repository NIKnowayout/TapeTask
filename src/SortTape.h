#ifndef SORTTAPE_H
#define SORTTAPE_H

#include "tape.h"
#include <vector>
#include <algorithm>
#include <iostream>

class SortTape {
private:
    std::vector<int> buffer;
    ITape& inputTape;
    int memory_bytes;

    void addBlockToTape(std::vector<int>& block, ITape& tape);
    void readBlock(std::vector<int>& block, ITape& tape);
    void tapeMerge(ITape& a, ITape& b, ITape& out, int blockSize);
    void copyTape(ITape& from, ITape& to);
    int getBlockCount(ITape& tape, int blockSize);

public:
    SortTape(int mb, ITape& in);
    ~SortTape() = default;
    void sortTape(ITape& answer);
};

#endif
