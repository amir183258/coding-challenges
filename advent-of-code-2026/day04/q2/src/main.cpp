#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_set>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
	       std::vector<std::string> &barcodes)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string line;
	while (file >> line)
		barcodes.push_back(line);
}

int compute_minimum_size(std::string barcode) {
	for (int size = 1; size < barcode.size() + 1; ++size) {
		bool found = true;
		for (int offset = 0; offset < size; ++offset) {
			std::unordered_set<char> char_set;
			for (int i = offset; i < barcode.size(); i += size)
				if (barcode[i] != '?')
					char_set.insert(barcode[i]);
			if (char_set.size() > 1) {
				found = false;
				break;
			}
		}
		if (found)
			return size;
	}

	return barcode.size();
}

int main() {
	// read data
	std::vector<std::string> barcodes;

	std::string data_file = "./adventofcode.com_2026_day_4_input.txt";
	read_data(data_file, barcodes);
	
	std::string big_barcode = "";
	for (const auto &b: barcodes)
		big_barcode += b;

	std::cout << big_barcode << std::endl;

	// solution
	std::cout << "Result: " << compute_minimum_size(big_barcode) << std::endl;

	return 0;
}
