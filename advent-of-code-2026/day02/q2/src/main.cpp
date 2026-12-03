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
	       std::string &program)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	file >> program;
}

int main() {
	// read data
	std::string program;

	std::string data_file = "./adventofcode.com_2026_day_2_input.txt";
	read_data(data_file, program);

	// solution
	std::string map = "roygbv";
	std::unordered_map<char, int> colors;

	// create number of colors
	for (const auto &p: program)
		++colors[p];

	std::cout << "Moves: " << std::endl;
	for (const auto &c: colors)
		std::cout << c.first << ", " << c.second << std::endl;

	int total_moves = 0;
	for (const auto &c: colors)
		total_moves += c.second;

	std::cout << "Total moves: " << total_moves << std::endl;

	// move in the farm
	int total_distance = 0;
	int cur = 0;
	while (total_moves) {
		for (int j = map.size(); j > 0; --j) {
			int next = (cur + j) % map.size();
			if (colors[map[next]] > 0) {
				total_distance += j;
				--colors[map[next]];
				cur = next;
				break;
			}
		}

		--total_moves;
	}

	std::cout << "Result: " << total_distance << std::endl;

	return 0;
}
