#include <iostream>
#include <fstream> 

using namespace std;

int main() {
	// Read input file
	ifstream input("input/day1.txt");

	// Store input in string
	string line;
	string data;
	while (getline(input, line)) {
		data.append(line + '\n');
	}

	// Close filestream
	input.close();

	// TODO: Make key value pairs, key is number and value is count
	// TODO: Sort the pairs by count, take top three and multiply keys

	return 0;
}

