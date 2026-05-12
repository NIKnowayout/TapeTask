#include "tape.h"

FileTape::FileTape(const std::string& filename, bool writeMode) : currentPosition(0), N(0) {
    if (writeMode) {
        file.open(filename, std::ios::out | std::ios::trunc);
        N = 0;
    } else {
        file.open(filename, std::ios::in);
        int value;
        N = 0;
        while (file >> value) {
            N++;
        }
        file.clear();  
        file.seekg(0, std::ios::beg);
    }
}

FileTape::~FileTape() {
    if (file.is_open()) file.close();
}

void FileTape::moveRight() {
    if (currentPosition < N) currentPosition++;
}

void FileTape::moveLeft() {
    if (currentPosition > 0) currentPosition--;
}

int FileTape::read() {
    file.seekg(0, std::ios::beg);
    int value;
    for (int i = 0; i <= currentPosition; i++) file >> value; 
    return value;
}

void FileTape::write(int value) {
    file << value << " ";
    file.flush();
    N++;
}

bool FileTape::isEnd() const {
    return currentPosition >= N;
}

int FileTape::getSize() const {
    return N;
}

void FileTape::resetToBegin() {
    currentPosition = 0;
}


void FileTape::close() {
    if (file.is_open()) file.close();
}


