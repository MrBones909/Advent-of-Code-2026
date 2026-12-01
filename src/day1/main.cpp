/* 
 * https://adventofcode.com/2026/day/1
 */

#include <iostream>
#include <fstream> 
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

string getData(string input) {

	// Read input file
	ifstream ifs(input);

	// Store input in string
	string line;
	string data;
	while (getline(ifs, line)) {
		data.append(line + '\n');
	}

	// Close filestream
	ifs.close();

	return data;

}

map<int, int> getIdCount(string data) {

	// key is id, value is count
	map<int, int> idcount;

	// Iterate through lines of data
	istringstream iss(data);
	for (string id_str; getline(iss, id_str); ) {
		int id = stoi(id_str);
		if (idcount.count(id) == 0) {
			// Add new id with starting count of 1
			idcount.insert({id, 1});
		} else {
			// Iterate id count
			idcount[id]++;
		}
	}
	
	 // Return map of id counts
	 return idcount;

}

bool valCmp(pair<int, int>& a, pair<int, int>& b) {

	// Return true if b's value is smaller than a's
	return a.second > b.second;

}

vector<int> sortKeys(map<int, int>& idcount) {

	// Create vector of map pairs
	vector<pair<int, int>> idvector;
	for (auto& it : idcount)
		idvector.push_back(it);

	// Sort vector by value
	sort(idvector.begin(), idvector.end(), valCmp);

	// Put keys in vector in order
	vector<int> keys;
	for (pair<int, int> keypair : idvector)
		keys.push_back(keypair.first);

	// Return vector of keys in order
	return keys;

}

int main() {

	string input = "input/day1.txt";

	cout << "Getting input data from '" << input << "'..." << endl;
	string data = getData(input);
	cout << "Input found" << endl;

	cout << "Mapping IDs..." << endl;
	map<int, int> idcount = getIdCount(data);
	cout << idcount.size() << " unique IDs found" << endl;

	cout << "Sorting IDs by count..." << endl;
	vector<int> ids = sortKeys(idcount);

	cout << "Calculating answer..." << endl;
	int answer = ids[0] * ids[1] * ids[2];
	cout << "Three most common IDs: ";
	cout << ids[0] << ":" << idcount[ids[0]] << ", ";
	cout << ids[1] << ":" << idcount[ids[1]] << ", ";
	cout << ids[2] << ":" << idcount[ids[2]] << endl;
	cout << "Answer is: " << answer << endl;

	cout << "Program end" << endl;
	return 0;

}

