#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <utility>
#include <cmath>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
	       std::vector<std::string> &manual)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string instruction;
	while (file >> instruction)
		manual.push_back(instruction);
}

std::vector<std::vector<int>> parse(const std::vector<std::string>& input) {
	std::vector<std::vector<int>> result;
	for (const auto& line : input) {
		std::vector<int> row;
		std::string current_num;
		for (char c : line) {
			if (std::isdigit(c)) {
				current_num += c;
			}
			else if (!current_num.empty()) {
				row.push_back(std::stoi(current_num));
				current_num.clear();
			}
		}
		if (!current_num.empty()) row.push_back(std::stoi(current_num));
		if (!row.empty()) result.push_back(row);
	}
	return result;
}

int main() {
	// read data
	std::vector<std::string> raw_manual;

	std::string data_file = "./adventofcode.com_2026_day_6_input.txt";
	read_data(data_file, raw_manual);

	// solution
	std::vector<std::vector<int>> manual = parse(raw_manual);

	std::unordered_map<int, std::vector<int>> adj;
	std::unordered_set<int> nodes;
	for (const auto &m : manual) {
		nodes.insert(m[0]);
		for (int i = 1; i < m.size(); ++i) {
			nodes.insert(m[i]);

			adj[m[0]].push_back(m[i]);
			adj[m[i]].push_back(m[0]);
		}
	}
	int nodes_count = nodes.size();
	std::cout << "Nodes count: " << nodes_count << std::endl;

	// find one corner
	int corner_id;
	for (const auto &a : adj) {
		if (a.second.size() == 2)
			corner_id = a.first;
	}

	int row_size = (int)std::sqrt(nodes_count);
	int one = corner_id;
	std::vector<int> vec {0, 0};
	std::unordered_set<int> seen;
	for (int i = 0; i < row_size - 1; ++i) {
		if (one != -1) {
			int k = 0;
			for (int j = 0; j < adj[one].size(); ++j)
				if (seen.find(adj[one][j]) == seen.end()) {
					vec[k] = adj[one][j];
					++k;
				}
			seen.insert(one);
			one = -1;

			for (int l = 0; l < 2; ++l)
				std::cout << vec[l] << " ";
			std::cout << std::endl;
		}
		else {
			std::unordered_map<int, int> neighbors;

			for (int j = 0; j < adj[vec[0]].size(); ++j)
				++neighbors[adj[vec[0]][j]];
			for (int j = 0; j < adj[vec[1]].size(); ++j)
				++neighbors[adj[vec[1]][j]];

			for (const auto &n : neighbors)
				if (n.second == 2 && seen.find(n.first) == seen.end())
					one = n.first;

			std::cout << "One: " << one << std::endl;
			seen.insert(vec[0]);
			seen.insert(vec[1]);
		}
	}
	std::cout << "Result: " << one << std::endl;

	return 0;
}
