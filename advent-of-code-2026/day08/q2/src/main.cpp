#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include <cmath>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name, std::string &seed,
		int &pass_start, int &pass_length)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string token;

	// ignore "Seed:" token
	file >> token;

	file >> seed;

	// ignore "Password" token
	file >> token;
	// ignore "start:" token
	file >> token;

	file >> pass_start;

	// ignore "Password" token
	file >> token;
	// ignore "length:" token
	file >> token;

	file >> pass_length;
}

int find_original_index(long long unsigned idx, std::string seed) {
	long long unsigned int produced_round =
		std::ceil((-1 + std::sqrt(1 + 8 * (idx - seed.size() + 1))) / 2);
	idx = produced_round - (idx -
			(produced_round * (produced_round + 1) / 2 + seed.size() -1)) - 1;

	if (idx >= seed.size())
		return find_original_index(idx, seed);
	return idx;
}

int main() {
	// read data
	std::string seed;
	int pass_start;
	int pass_length;

	std::string data_file = "./adventofcode.com_2026_day_8_input.txt";
	read_data(data_file, seed, pass_start, pass_length);

	std::cout << "Seed: " << seed << std::endl;
	std::cout << "Pass start: " << pass_start << std::endl;
	std::cout << "Pass length: " << pass_length << std::endl;

	// solution
	long long unsigned int new_pass_start = 100000000000000LL + pass_start;

	std::string password = "";
	for (int i = 0; i < pass_length; ++i)
		password += seed[find_original_index(new_pass_start +
				i - 1, seed)];

	std::cout << "Result: " << password << std::endl;

	return 0;
}
