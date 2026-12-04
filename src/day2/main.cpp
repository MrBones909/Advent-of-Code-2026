/*
 * https://adventofcode.com/2026/day/2
 */

#include <algorithm>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <fstream>
#include <vector>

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

void optimizeDistance(vector<char>& waypoint_order) {

	// Temp test
	waypoint_order.push_back('r');
	waypoint_order.push_back('r');
	waypoint_order.push_back('b');
	waypoint_order.push_back('b');
	waypoint_order.push_back('y');
	waypoint_order.push_back('y');

}

int main(int argc, char* argv[]) {

	vector<char> waypoint_order;

	// Handle CLI args
	for (;;) {
		switch (getopt(argc, argv, "o")) {
			case 'o':
				optimizeDistance(waypoint_order);
				break;
			case -1:
				waypoint_order.push_back('r');
				waypoint_order.push_back('o');
				waypoint_order.push_back('y');
				waypoint_order.push_back('g');
				waypoint_order.push_back('b');
				waypoint_order.push_back('v');
				break;
			default:
				cout << "\nUsage: day2 [-o]" << endl;
				exit(EXIT_FAILURE);
		}

		break;
	}

	string input = "input/day2.txt";

	cout << "\nGetting input data from '" << input << "'" << endl;
	string data = getData(input);
	cout << "Input found\n" << endl;

	size_t dist = 0;
	size_t i = 1;
	for (char c : data) {
		// Check if waypoint_order contains char
		if (count(waypoint_order.begin(), waypoint_order.end(), c) > 0) {
			while (c != waypoint_order[i]) {
				dist++;
				i++;
				if (i >= waypoint_order.size()) i = 0;
			}
			if (c == waypoint_order[i]) {
				dist++;
				i++;
				if (i >= waypoint_order.size()) i = 0;
			}
		} else {
			continue;
		}
	}

	cout << "Total Distance: " << dist << endl;

	return 0;

}
