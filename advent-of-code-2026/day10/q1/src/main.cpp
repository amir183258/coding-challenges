#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <utility>
#include <queue>
#include <limits>
#include <array>

constexpr int INF = std::numeric_limits<int>::max();

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
		std::vector<std::vector<std::string>> &maps)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string line;
	std::vector<std::string> map;
	while (file >> line) {
		map.push_back(line);
		if (map.size() > 1)
			if (*(map.end() - 1) == *map.begin()) {
				maps.push_back(map);
				map = {};
			}
	}
}

int bfs(const std::vector<std::string> &map, int i, int j) {
	int rows = map.size();
	int cols = map[0].size();

	std::vector dist(rows, std::vector<int>(cols, INF));

	std::queue<std::pair<int, int>> q;
	q.push({i, j});
	dist[i][j] = 0;

	constexpr std::array<std::pair<int, int>, 4> dirs {{
		{-1, 0}, // Up
		{1, 0},  // Down
		{0, -1}, // Left
		{0, 1}   // Right
	}};

	while (!q.empty()) {
		auto [r, c] = q.front();
		q.pop();

		for (auto [dr, dc] : dirs) {
			int nr = r + dr;
			int nc = c + dc;

			// out of bounds
			if (nr < 0 || nr >= rows || nc < 0 || nc >= cols)
				continue;

			// wall or crystal
			if(map[nr][nc] == '#')
				continue;

			// already visited
			if (dist[nr][nc] != INF)
				continue;

			dist[nr][nc] = dist[r][c] + 1;

			if (map[nr][nc] == 'S')
				return dist[nr][nc];
			q.push({nr, nc});
		}
	}

	return -1;
}

int main() {
	// read data
	std::vector<std::vector<std::string>> maps;

	std::string data_file = "./adventofcode.com_2026_day_10_input.txt";
	read_data(data_file, maps);

	// solution
	long long unsigned int result = 1;
	for (const auto &m : maps) {
		int total = 0;
		for (int i = 0; i < m.size(); ++i) {
			for (int j = 0; j < m[i].size(); ++j)
				if (m[i][j] == '@')
					total += bfs(m, i, j);
		}

		result *= total;
	}

	std::cout << "Result: " << result << std::endl;

	return 0;
}
