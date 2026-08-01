#include "SortTape.h"
#include <cstdio>
#include <memory>
#include <algorithm>

SortTape::SortTape(int mb, ITape& in) : inputTape(in), memory_bytes(mb) {
    buffer.resize(memory_bytes / 4);
}

void SortTape::sortTape(ITape& answer) {
    int blockSize = memory_bytes / 4;
    //(M >= N*4)
    if (inputTape.getSize() <= blockSize) {
        buffer.resize(inputTape.getSize());
        readBlock(buffer, inputTape);
        addBlockToTape(buffer, answer);
        return;
    }

    //M < N*4
    FileTape tmpA("tmp/tmpA.txt", true);
    FileTape tmpB("tmp/tmpB.txt", true);

    buffer.resize(blockSize);
    int curBlock = 0;

    while (!inputTape.isEnd()) {
        readBlock(buffer, inputTape);

        if (curBlock % 2 == 0) addBlockToTape(buffer, tmpA);
        else addBlockToTape(buffer, tmpB);

        curBlock++;
    }

    tmpA.close();
    tmpB.close();

    while (true) {
        {
            FileTape readerA("tmp/tmpA.txt", false);
            FileTape readerB("tmp/tmpB.txt", false);
            FileTape writer("tmp/tmpC.txt", true);

            readerA.resetToBegin();
            readerB.resetToBegin();
            tapeMerge(readerA, readerB, writer, blockSize);
            writer.close();
        } // readerA, readerB гарантированно закрыты и уничтожены здесь

        FileTape check("tmp/tmpC.txt", false);
        if (check.getSize() <= blockSize * 2) {
            check.resetToBegin();
            copyTape(check, answer);
            check.close();
            break;
        }
        check.close();

        blockSize *= 2;
        {
            FileTape newA("tmp/tmpA.txt", true);
            FileTape newB("tmp/tmpB.txt", true);
            FileTape reader("tmp/tmpC.txt", false);

            buffer.resize(blockSize);
            curBlock = 0;

            while (!reader.isEnd()) {
                readBlock(buffer, reader);
                if (curBlock % 2 == 0) addBlockToTape(buffer, newA);
                else addBlockToTape(buffer, newB);
                curBlock++;
            }

            newA.close();
            newB.close();
        } // newA, newB закрыты здесь
    }
}

void SortTape::tapeMerge(ITape& a, ITape& b, ITape& out, int blockSize) {
    a.resetToBegin();
    b.resetToBegin();

    while (!a.isEnd() || !b.isEnd()) {
        int countA = 0, countB = 0;
        int valueA, valueB;

        bool hasA = (countA < blockSize && !a.isEnd())
            ? (valueA = a.read(), a.moveRight(), countA++, true) : false;
        bool hasB = (countB < blockSize && !b.isEnd())
            ? (valueB = b.read(), b.moveRight(), countB++, true) : false;

        while (hasA && hasB) {
            if (valueA < valueB) {
                out.write(valueA);
                out.moveRight();
                hasA = (countA < blockSize && !a.isEnd())
                    ? (valueA = a.read(), a.moveRight(), countA++, true) : false;
            } else {
                out.write(valueB);
                out.moveRight();
                hasB = (countB < blockSize && !b.isEnd())
                    ? (valueB = b.read(), b.moveRight(), countB++, true) : false;
            }
        }

        while (hasA) {
            out.write(valueA);
            out.moveRight();
            hasA = (countA < blockSize && !a.isEnd())
                ? (valueA = a.read(), a.moveRight(), countA++, true) : false;
        }
        while (hasB) {
            out.write(valueB);
            out.moveRight();
            hasB = (countB < blockSize && !b.isEnd())
                ? (valueB = b.read(), b.moveRight(), countB++, true) : false;
        }
    }
}

void SortTape::copyTape(ITape& from, ITape& to) {
    from.resetToBegin();
    while (!from.isEnd()) {
        to.write(from.read());
        to.moveRight();
        from.moveRight();
    }
}

void SortTape::addBlockToTape(std::vector<int>& block, ITape& tape) {
    for (int val : block) {
        tape.write(val);
        tape.moveRight();
    }
}

void SortTape::readBlock(std::vector<int>& block, ITape& tape) {
    int i = 0;
    for (; i < (int)block.size() && !tape.isEnd(); i++) {
        block[i] = tape.read();
        tape.moveRight();
    }
    block.resize(i);
    if (i > 0) std::sort(block.begin(), block.end());
}