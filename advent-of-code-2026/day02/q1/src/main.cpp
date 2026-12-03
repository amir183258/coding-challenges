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
	std::string pattern = "roygbv";

	int pos = 0;
	int sum = 0;
	for (auto &c: program) {
		bool found = false;
		while (!found) {
			pos = (pos + 1) % pattern.size();
			++sum;
			if (pattern[pos] == c)
				found = true;
		}
	}

	std::cout << "Result: " << sum << std::endl;

	return 0;
}
