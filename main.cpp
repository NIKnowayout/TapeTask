#include "tape.h"
#include "SortTape.h"
#include "ITape.h"

#include <string>
#include <iostream>
int main() {

	std::cout << "входной файл: \n";
	std::string input;
	std::cin >> input;

	std::cout << "выходной файл: \n";
	std::string output;
	std::cin >> output;

	FileTape in(input, false);
	FileTape out(output, true);

	SortTape s(100, in);

	s.sortTape(out);

	

	return 0;
}
