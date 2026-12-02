/*
 * https://adventofcode.com/2026/day/2
 */

#include <cstring>
#include <iostream>
#include <fstream>

using namespace std;

string getData(string input) {

	ifstream ifs;

	// Try read input file
	try {

		ifs.open(input);
		if (ifs.fail())
			throw strerror(errno);

	} catch (const char* msg) {

		cerr << "Fatal Error: " << msg;
		exit(errno);

	}

	// Store input in string
	string line;
	string data;
	while (getline(ifs, line))
		data.append(line + '\n');

	// Close filestream
	ifs.close();

	return data;

}

int main() {

	char waypoint_order[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

	string input = "input/day2.txt";

	cout << "\nGetting input data from '" << input << "'" << endl;
	string data = getData(input);
	cout << "Input found\n" << endl;

	return 0;

}

