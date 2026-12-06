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

void diag_compute(int one, int previous, int x, int y, std::unordered_map<int, std::pair<int, int>> &pos,
		std::unordered_map<int, std::vector<int>> &adj, int n)
{
	pos[one].first = x;
	pos[one].second = y;

	std::vector<int> vec {0, 0};
	std::unordered_set<int> seen;
	for (int i = 0; i < 2 * n - 1; ++i) {
		if (one != -1) {
			int k = 0;
			for (int j = 0; j < adj[one].size(); ++j)
				if (seen.find(adj[one][j]) == seen.end() && adj[one][j] != previous) {
					vec[k] = adj[one][j];
					++k;
				}
			seen.insert(one);
			one = -1;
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

			pos[one].first = ++x;
			pos[one].second = ++y;

			seen.insert(vec[0]);
			seen.insert(vec[1]);
		}
	}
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
		if (a.second.size() == 2) {
			std::cout << "corner: " << a.first << std::endl;
			//corner_id = a.first;

		}
	}
	corner_id = 455;

	int row_size = (int)std::sqrt(nodes_count);
	std::unordered_map<int, std::pair<int, int>> pos;
	diag_compute(corner_id, -1, 0, 0, pos, adj, row_size);

	int right = adj[corner_id][0];
	int right_previous = corner_id;
	int right_x = 1;
	int right_y = 0;

	int down = adj[corner_id][1];
	int down_previous = corner_id;
	int down_x = 0;
	int down_y = 1;
	--row_size;
	while (row_size > 0) {
		diag_compute(right, right_previous, right_x, right_y, pos, adj, row_size);
		right_previous = right;
		for (const auto &r : adj[right])
			if (pos.find(r) == pos.end())
				right = r;
		++right_x;

		diag_compute(down, down_previous, down_x, down_y, pos, adj, row_size);
		down_previous = down;
		for (const auto &d : adj[down])
			if (pos.find(d) == pos.end())
				down = d;
		++down_y;

		--row_size;
	}

	std::cout << "Poin 1: " << pos[1].first << ", " << pos[1].second << 
	       ": " << 47 - pos[1].first << ", " << 30 - pos[1].second << std::endl;
	std::cout << "Poin 2: " << pos[2].first << ", " << pos[2].second <<
	       ": " << 29 - pos[2].first << ", " << 59 - pos[2].second << std::endl;
	std::cout << "Poin 3: " << pos[3].first << ", " << pos[3].second <<
	       ": " << 56 - pos[3].first << ", " << 35 - pos[3].second << std::endl;

	std::cout << "Result: " << pos[2026].first + 20 << ", " << pos[2026].second + 26 <<
		std::endl;

	std::cout << "P12: " << pos[2].first - pos[1].first << ", " << pos[2].second -
		pos[1].second << std::endl;
	std::cout << "P13: " << pos[3].first - pos[1].first << ", " << pos[3].second -
		pos[1].second << std::endl;

	std::cout << "T12: " << 29 - 47 << ", " << 59 - 30 << std::endl;
	std::cout << "T13: " << 56 - 47 << ", " << 35 - 30 << std::endl;

	return 0;
}
