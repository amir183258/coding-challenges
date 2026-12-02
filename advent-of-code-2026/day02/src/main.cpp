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

void read_data(const std::string& file_name,
	       std::vector<int>& numbers)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	int num;
	while (file >> num)
		numbers.push_back(num);
}

int main() {
	// read data
	std::vector<int> numbers;

	std::string data_file = "./adventofcode.com_2026_day_1_input.txt";
	read_data(data_file, numbers);

	// solution
	std::unordered_map<int, int> counter_table;
	for (auto &x: numbers) {
		if (counter_table.find(x) == counter_table.end())
			counter_table[x] = 1;
		else
			counter_table[x] += 1;
	}

	// find top 3
	int minimums[3] {200, 200, 200}; // 200 is just a large number
	int idx[3] {};
	for (int i = 0; i < 3; ++i) {
		for (auto &x: counter_table)
			if (x.second < minimums[i]) {
				minimums[i] = x.second;
				idx[i] = x.first;
			}
		counter_table[idx[i]] = 200;
	}

	std::cout << "Result: " << idx[0] * idx[1] * idx[2] << std::endl;

	return 0;
}
