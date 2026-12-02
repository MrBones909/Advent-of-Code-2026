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
		cerr << "Fatal Error: " << msg << endl;
		exit(errno);
	}

	// Store input in string
	string line;
	string data;
	while (getline(ifs, line))
		data.append(line);

	// Close filestream
	ifs.close();

	if (data.empty()) {
		cerr << "Fatal Error: Data is missing" << endl;
		exit(EXIT_FAILURE);
	}

	return data;

}

int main() {

	char waypoint_order[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

	string input = "input/day2.txt";

	cout << "\nGetting input data from '" << input << "'" << endl;
	string data = getData(input);
	cout << "Input found\n" << endl;

	size_t dist = 1;
	for (char c : data) {

		size_t i = 0;
		while (c != waypoint_order[i]) {
			cout << i << ": " << c << " ?= " << waypoint_order[i] << endl;
			i++;
			if (i == sizeof(waypoint_order)) {
				dist += i;
				i = 0;
			}
		}
		dist += i;
	}

	cout << "Total Distance: " << dist;

	return 0;

}

