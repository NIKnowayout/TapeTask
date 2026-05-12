#ifndef TAPE_H
#define TAPE_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "ITape.h"

class FileTape : public ITape {
private:
	std::fstream file;
	int currentPosition;
	int N;
public:
	FileTape(const std::string& filename, bool writeMode);
	~FileTape() override;
	void moveLeft() override;
	void moveRight() override;
	int read() override;
	void write(int value) override;
	bool isEnd() const override;
	int getSize() const override;
    	void resetToBegin() override;
    	void close() override;

};


#endif
