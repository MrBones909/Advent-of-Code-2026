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
#include <list>

// Aliases (experimenting)
typedef std::ifstream		fstream;
typedef std::istringstream	sstream;
typedef std::string 		str;
typedef std::pair<int, int>	coord;
typedef std::vector<coord> 	coords;
typedef std::list<int>		bucket;
typedef std::vector<bucket>	buckets;
auto&	eprint			= 	std::cerr;
auto&	print			=	std::cout;
#define	eprint				eprint 	+
#define print				print  	+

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

buckets getBuckets(coords trees) {

	// Generate empty buckets
	buckets bkts;
	size_t elements = (size_t)(trees.back().second) + 1;
	for (size_t i = 0; i < elements; i++) bkts.push_back(bucket());

	// Find all elements that have the same y value
	for (coord c : trees) {
		// Coordinate variables for clarity
		auto& x		= c.first;
		size_t y 	= (size_t)(c.second);

		// Put coords with same y value in same bucket
		bkts[y].push_back(x);
	}
	return bkts;

}

int countSquares(buckets bkts, bool match_flag) {

	int count = 0;

	// Iterate through buckets
	for (size_t i = 0; i < bkts.size() / 2; i++) {
		bucket bkt = bkts[i];
		// Iterate through bucket elements
		for (int x : bkt) {
			// iterate through linked list
			// start at element after x
			bucket::iterator it = bkt.begin();
			// get to x
			do {
				it++;
			} while (*it != x);
			if (it == bkt.end()--) break;
			while (it != bkt.end()) {
				// track distance between bucket elements as y coord
				size_t y = (size_t)(*it - x) + i;
				if (y > bkts.size()) break;

				// match flags
				bool matches_x = false;
				bool matches_i = false;

				// walk through non-empty lists
				if (!bkts[y].empty()) {
					for (int x2 : bkts[y]) {
						if (x2 == x) {
							matches_x = true;
							if (match_flag)
								print "Match found! " + x +  "," + i + " == " + x2 + "," + y + "\n";
						}
						if (x2 == *it) {
							matches_i = true;
							if (match_flag)
								print "Match found! " + *it + "," + i + " == " + x2 + "," + y + "\n";
							break;
						}
					}
					if (matches_x && matches_i) count++;
				}
				it++;
			}
		}
	}

	return count;

}

void bucketPrinter(buckets bkts) {

	for (size_t y = 0; y < bkts.size(); y++) {
		print std::setw(1) + std::left;
		print "Y Coord: " + y + "\tX Coords: { ";
		for (int x : bkts[y]) {
			print x + ", ";
		}
		print "}" + std::endl;
	}
	print std::endl;

}

void coordPrinter(coords trees) {

	int len = 0;
	for (auto e : trees) {
		print std::setw(1) + std::left;
		print "[\t" + e.first + "\t:\t" + e.second + "\t]\t";
		len++;
		if (len == 4) {
			len = 0;
			print std::endl;
		}
	}
	print std::endl;

}

int main(int argc, char* argv[]) {

	// Flags
	bool bucket_flag 	= false;
	bool coord_flag		= false;
	bool match_flag		= false;

	// CLI args
	for (int i = 0; i < argc; i++) {
		switch (getopt(argc, argv, "bchm")) {
			case 'b':
				bucket_flag = true;
				break;
			case 'c':
				coord_flag 	= true;
				break;
			case 'm':
				match_flag	= true;
				break;
			case -1:
				break;
			default:
				print "\nUsage: day3 [options]\n"				+
					  "  options:\n"							+
					  "    -b: Print buckets debug output\n"	+
					  "    -c: Print coordinates debug output\n";
				break;
		}
	}

	str input = "input/day3.txt";

	print "\nGetting input data from '" + input + "'\n";
	str data = getData(input);
	print "Input found\n\n";

	// Get tree coordinates
	coords trees = getCoords(data);

	// Output coords as columns
	if (coord_flag) {
		print "Tree Coordinates:\n";
		coordPrinter(trees);
	}

	// Generate vector of lists for coordinates with matching y value
	buckets bkts = getBuckets(trees);

	// Output vector of lists
	if (bucket_flag) {
		print "Buckets:\n";
		bucketPrinter(bkts);
	}

	// Count squares
	int count = countSquares(bkts, match_flag);

	print "There are " + count + " squares!\n";

	return 0;

}
