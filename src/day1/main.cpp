#include <iostream>
#include <fstream> 
#include <map>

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

	/* TODO
	 *
	 * 	// Iterate through lines of data
	 * 	istringstream iss(data);
	 * 	for (string id; getline(iss, id); ) {
	 * 		if (!idcount[id]) {
	 * 			// Add new id with starting count of 1
	 * 			idcount.append(id, 1);
	 * 		} else {
	 *			// Iterate id count
	 * 			idcount[id]++;
	 * 		}
	 * 	}
	 *
	 */

	 // Return map of id counts
	 return idcount;

}

//int getAnswer(map<int, int> idcount) {

	// TODO: Sort the pairs by count, take top three and multiply keys

//}

int main() {

	string input = "input/day1.txt";

	cout << "Getting input data from '" << input << "'..." << endl;
	string data = getData(input);
	cout << "Input found" << endl;

	cout << "Program end" << endl;
	return 0;

}

