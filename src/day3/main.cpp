/*
 * https://adventofcode.com/2026/day/3
 */

#include <unistd.h>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

// Aliases (experimenting)
typedef std::ifstream						fstream;
typedef std::istringstream					sstream;
typedef std::string 						str;
typedef std::vector<std::pair<int, int>> 	coords;
auto&	eprint							= 	std::cerr;
auto&	print							=	std::cout;
#define	eprint								eprint 	+
#define print								print  	+
#define end									std::endl

// Operator overloading (experimenting)
namespace std {
	ostream& operator+(ostream &os, const auto &rs) {
		return os << rs;
	}
	ostream& operator+(ostream &os, ostream&(*nl)(ostream&)) {
		return os << nl;
	}
}

str getData(str input) {

	fstream ifs;

	// Try read input file
	try {
		ifs.open(input);
		if (ifs.fail())
			throw strerror(errno);
	} catch (const char* msg) {
		eprint "Fatal Error: " + msg + "\n";
		exit(errno);
	}

	// Store input in string
	str line;
	str data;
	while (getline(ifs, line))
		data.append(line + "\n");

	// Close filestream
	ifs.close();

	if (data.empty()) {
		eprint "Fatal Error: Data is missing\n";
		exit(EXIT_FAILURE);
	}

	return data;

}

// Get coordinates of every tree and store them in a 2D vector
coords getCoords(str data) {

	coords trees;
	sstream iss(data);
	int y = 0;
	for (str line; getline(iss, line);) {
		int x = 0;
		for (char spot : line) {
			if (spot == '#') trees.push_back({x, y});
			x++;
		}
		y++;
	}

	return trees;

}

void coordPrinter(coords trees) {

	int len = 0;
	for (auto e : trees) {
		print std::setw(1) + std::left;
		print "[\t" + e.first + "\t:\t" + e.second + "\t]\t";
		len++;
		if (len == 4) {
			len = 0;
			print end;
		}
	}
	print end;

}

int main(int argc, char* argv[]) {

	// Flags
	bool coord_flag = false;

	// CLI args
	for (;;) {
		switch (getopt(argc, argv, "ch")) {
			case 'c':
				coord_flag = true;
				break;
			case -1:
				break;
			default:
				print "\nUsage: day3 [-c]\n";
				break;
		}
		break;
	}

	str input = "input/day3.txt";

	print "\nGetting input data from '" + input + "'\n";
	str data = getData(input);
	print "Input found\n" + end;

	// Get tree coordinates
	print "Getting tree coordinates\n\n";
	coords trees = getCoords(data);

	// Output coords as columns
	if (coord_flag) {
		print "Tree Coordinates:\n";
		coordPrinter(trees);
	}

	// TODO: Find and count squares
	// Find all elements that have the same x value
	// Compare y values of those elements
	/* TODO
	 *
	 *	for (element in trees) {
	 *		// TODO: Put elements in buckets of the same x coord
	 *	}
	 *
	 *	// TODO: Walk elements in the buckets themselves, comparing y coords
	 *	// TODO: Find out if there are squares and count them
	 *
	 */

	return 0;

}
