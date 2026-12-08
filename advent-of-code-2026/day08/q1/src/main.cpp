#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>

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

void crypt_alg(std::string &seed, int n) {
	int pos = n - 1;
	
	std::string sub = seed.substr(pos, n);
	std::reverse(sub.begin(), sub.end());

	seed += sub;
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
	--pass_start;
	int N = 1;
	while (seed.size() < pass_start + pass_length + 1) {
		crypt_alg(seed, N);
		++N;
	}

	std::string password = seed.substr(pass_start, pass_length);

	std::cout << "Result: " << password << std::endl;

	return 0;
}
