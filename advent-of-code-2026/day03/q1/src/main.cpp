#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>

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
	int total_squares = 0;
	for (int i = 0; i < map.size(); ++i) {
		for (int j = 0; j < map[i].size(); ++j) {
			int left_corner = -1;
			int right_corner = -1;
			if (map[i][j] == '#' && j < map[i].size() - 1) {
				left_corner = j;
				for (int k = j + 1; k < map[j].size(); ++k)
					if (map[i][k] == '#') {
						right_corner = k;
						int distance = right_corner - left_corner;
						if (i + distance < map.size() &&
								map[i + distance][left_corner] == '#' &&
								map[i + distance][right_corner] == '#')
							++total_squares;
					}
			}
		}
	}

	std::cout << "Result: " << total_squares << std::endl;

	return 0;
}
