#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(std::string file_name, std::vector<std::string> &instructions) {
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string line;
	while (std::getline(file, line))
		instructions.push_back(line);
}

long long int parse(std::string code, long long int acc) {
	long long int n;
	bool has_cond = false;
	long long int cond_n;
	bool op; // true: + and false: -
	char cond_op; // true: < and false: >
	bool flip = false;

	std::stringstream stream {code};
	std::string token;
	// ignore "acc" and "=" tokens
	stream >> token;
	stream >> token;

	stream >> token;
	if (token != "acc") {
		n = std::stoll(token);
		flip = true;
	}

	stream >> token;
	if (token == "+")
		op = true;
	else
		op = false;

	stream >> token;
	if (token != "acc")
		n = std::stoll(token);

	stream >> token;
	if (token == "if") {
		has_cond = true;
		// ignore acc
		stream >> token;

		stream >> token;
		if (token == "<")
			cond_op = true;
		else
			cond_op = false;

		stream >> token;
		cond_n = std::stoll(token);
	}

	// compute
	bool is_cond_ok = true;
	if (has_cond) {
		is_cond_ok = false;
		if (cond_op) {
			if (acc < cond_n)
				is_cond_ok = true;
		}
		else {
			if (acc > cond_n)
				is_cond_ok = true;
		}
	}

	if (is_cond_ok) {
		if (op)
			acc += n;
		else {
			if (flip)
				acc = n - acc;
			else
				acc -= n;
		}
	}

	return acc;
}

int main() {
	// read data
	std::vector<std::string> instructions;

	std::string data_file = "./adventofcode.com_2026_day_11_input.txt";

	read_data(data_file, instructions);
	// solution
	long long int acc = 2026;
	for (const auto &i : instructions) {
		acc = parse(i, acc);
	}

	std::cout << "Result: " << acc << std::endl;

	return 0;
}
