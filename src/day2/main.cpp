/*
 * https://adventofcode.com/2026/day/2
 */

#include <iostream>

using namespace std;

int main() {

	char waypoint_order[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

	cout << "[";
	for (char clr : waypoint_order)
		cout << " " << clr << (clr == waypoint_order[sizeof(waypoint_order) - 1]? " " : ", ");
	cout << "]";

	return 0;
}

