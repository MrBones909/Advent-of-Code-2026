/*
 * https://adventofcode.com/2026/day/3
 */

#include <cstring>
#include <iostream>
#include <fstream>

// Aliases (experimenting)
typedef std::ifstream	fstream;
typedef std::string 	str;
auto&	eprint		= 	std::cerr;
auto&	print		=	std::cout;
#define end				std::endl
#define	eprint			eprint +
#define print			print  +

// Operator overloading (experimenting)
std::ostream& operator+(std::ostream &os, const str &rs) {
	return os << rs;
}
std::ostream& operator+(std::ostream &os, std::ostream&(*nl)(std::ostream&)) {
	return os << nl;
}

str getData(str input) {

	fstream ifs;

	// Try read input file
	try {
		ifs.open(input);
		if (ifs.fail())
			throw strerror(errno);
	} catch (const char* msg) {
		eprint "Fatal Error: " + msg + end;
		exit(errno);
	}

	// Store input in string
	str line;
	str data;
	while (getline(ifs, line))
		data.append(line);

	// Close filestream
	ifs.close();

	if (data.empty()) {
		eprint "Fatal Error: Data is missing" + end;
		exit(EXIT_FAILURE);
	}

	return data;

}

int main() {

	str input = "input/day3.txt";

	print "\nGetting input data from '" + input + "'" + end;
	str data = getData(input);
	print "Input found\n" + end;

	return 0;

}
