#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <utility>
#include <complex>

using namespace std::complex_literals;

struct complex_hash {
	template<class T>
	std::size_t operator()(const std::complex<T> &c) const {
		auto h1 = std::hash<T>{}(c.real());
		auto h2 = std::hash<T>{}(c.imag());

		return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
	}
};

std::unordered_set<std::complex<int>, complex_hash> moves = {1, -1, 1i, -1i};
std::unordered_map<char, std::unordered_set<std::complex<int>, complex_hash>> traces = {
	{'#', {}},
	{'.', moves},
	{'|', {1i, -1i}},
	{'-', {1, -1}},
	{'F', {1, 1i}},
	{'7', {-1, 1i}},
	{'L', {1, -1i}},
	{'J', {-1, -1i}}
};
std::vector<std::pair<std::unordered_set<std::complex<int>, complex_hash>, int>> costs = {
	{{1i, -1i}, 2},
	{{1, -1}, 3},
	{{1, 1i}, 5},
	{{-1, 1i}, 7},
	{{1, -1i}, 11},
	{{-1, -1i}, 13},
};

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name, std::vector<std::string> &board) {
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string line;
	while (file >> line)
		board.push_back(line);
}

int main() {
	// read data
	std::vector<std::string> board;

	std::string data_file = "./adventofcode.com_2026_day_9_input.txt";
	read_data(data_file, board);

	// solution
	std::unordered_map<std::complex<int>, std::unordered_set<std::complex<int>, complex_hash>, complex_hash> grid;
	for (int i = 0; i < board.size(); ++i)
		for (int j = 0; j < board[i].size(); ++j) {
			std::complex<int> index = {j, i}; // i is row and its change is delta y
			grid[index] = traces[board[i][j]];
		}

	bool grid_changed = true;
	while (grid_changed) {
		grid_changed = false;
		for (const auto &[p, ds] : grid) {
			// it is solved
			if (ds.size() <= 2)
				continue;

			std::unordered_set<std::complex<int>, complex_hash> np;
			for (const auto &d : ds)
				if (grid.find(p + d) != grid.end() && grid[p + d].find(-d) != grid[p + d].end())
					np.insert(d);

			std::unordered_set<std::complex<int>, complex_hash> nk;
			for (const auto &d : np)
				if (grid[p + d].size() == 2)
					nk.insert(d);

			if (nk.size() == 2)
				np = nk;
			else if (nk.size() == 1 && np.size() > 2) {
				std::complex<int> f, b;
				f = p + *nk.begin(); // the only member of nk
				b = p;
				while (grid[f].size() == 2) {
					for (const auto& d : grid[f])
						if (d != b - f) {
							b = f;
							f += d;
							break;
						}
				}
				np.erase(f - p);
			}

			if (np != ds) {
				grid[p] = np;
				grid_changed = true;
			}
		}
	}

	long long unsigned sum = 0;
	for (const auto &[p, ds] : grid)
		for (const auto &[dirs, cost] : costs)
			if (ds == dirs)
				sum += cost * (1 + 1000LL * p.real() + p.imag());

	std::cout << "Result: " << sum << std::endl;

	return 0;
}
