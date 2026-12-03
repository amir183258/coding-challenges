#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <set>
#include <utility>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
	       std::vector<std::string> &map)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string line;
	while (file >> line)
		map.push_back(line);
}

int main() {
	// read data
	std::vector<std::string> map;

	std::string data_file = "./adventofcode.com_2026_day_3_input.txt";
	read_data(data_file, map);

	std::cout << "The map is " << map.size() << "x" << map[0].size() << std::endl;

	// solution
	std::set<std::pair<int, int>> trees;
	for (int i = 0; i < map.size(); ++i)
		for (int j = 0; j < map[i].size(); ++j)
			if (map[i][j] == '#')
				trees.insert({i, j});
	std::cout << "The number of trees: " << trees.size() << std::endl;

	// search on trees
	int total_squares = 0;
	for (const auto &t1: trees) {
		for (const auto &t2: trees) {
			int delta_x = t2.first - t1.first;
			int delta_y = t2.second - t1.second;

			// no need for 0x0 squares
			if (delta_x == 0 && delta_y == 0)
				continue;

			// there are only 2 squares for a line
			if (trees.find({t1.first - delta_y, t1.second + delta_x}) != trees.end() &&
					trees.find({t2.first - delta_y, t2.second + delta_x}) != trees.end())
				++total_squares;
			if (trees.find({t1.first + delta_y, t1.second - delta_x}) != trees.end() &&
					trees.find({t2.first + delta_y, t2.second - delta_x}) != trees.end())
				++total_squares;
		}
	}

	std::cout << "Reslut: " << total_squares / 8 << std::endl;

	return 0;
}
