#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <utility>
#include <unordered_set>
#include <cmath>
#include <limits>

enum class op_type {
	AT,
	FROM,
	BETWEEN
};

struct instruction {
	op_type type;
	std::string point_name;

	int at_x;
	int at_y;

	int from_x;
	int from_y;
	std::string from_name;

	std::string between_name1;
	std::string between_name2;
};

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
	       std::vector<struct instruction> &instructions,
	       std::unordered_set<std::string> &nodes)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string token;
	while (file >> token) {
		struct instruction ins;

		ins.point_name = token;

		// ignore "is" token
		file >> token;

		file >> token;
		if (token == "at") {
			ins.type = op_type::AT;

			file>>token;

			std::string item;
			std::stringstream ss(token);

			std::getline(ss, item, ',');
			ins.at_x = std::stoi(item);

			std::getline(ss, item, ',');
			ins.at_y = std::stoi(item);

			nodes.insert(ins.point_name);

		}
		else if (token == "between") {
			ins.type = op_type::BETWEEN;

			file >> token;
			ins.between_name1 = token;

			// ignore "and" token
			file >> token;

			file >> token;
			ins.between_name2 = token;

			nodes.insert(ins.point_name);
			nodes.insert(ins.between_name1);
			nodes.insert(ins.between_name2);
		}
		else {
			ins.type = op_type::FROM;

			std::string item;
			std::stringstream ss(token);

			std::getline(ss, item, ',');
			ins.from_x = std::stoi(item);

			std::getline(ss, item, ',');
			ins.from_y = std::stoi(item);

			// ignore "from" token
			file >> token;

			file >> token;
			ins.from_name = token;

			nodes.insert(ins.point_name);
			nodes.insert(ins.from_name);
		}

		instructions.push_back(ins);
	}

	std::cout << "Parsing done!" << std::endl;
}

int main() {
	// read data
	std::vector<struct instruction> instructions;
	std::unordered_set<std::string> nodes;

	std::string data_file = "./adventofcode.com_2026_day_7_input.txt";
	read_data(data_file, instructions, nodes);

	// solution
	for (auto i : instructions) {
		struct instruction a = i;
		if (a.type == op_type::AT)
			std::cout << a.point_name << ": " << a.at_x << ", " << a.at_y << std::endl;
		else if (a.type == op_type::BETWEEN)
			std::cout << a.point_name << ": " << a.between_name1 << ", " << a.between_name2 << std::endl;
		else
			std::cout << a.point_name << ": " << a.from_x << ", " << a.from_y << ", " << a.from_name << std::endl;
	}

	std::unordered_map<std::string, int> col_names;
	int c = 0;
	for (const auto &n : nodes)
		col_names[n] = c++;

	std::cout << "Nodes count: " << nodes.size() << std::endl;

	// matrix
	std::vector<std::vector<float>> matrix;
	for (int i = 0; i < instructions.size(); ++i) {
		std::vector<float> temp;
		for (int j = 0; j < col_names.size() + 2; ++j)
			temp.push_back(0.0);
		matrix.push_back(temp);
	}

	int row = 0;
	for (const auto &i : instructions) {
		if (i.type == op_type::AT) {
			matrix[row][col_names.at(i.point_name)] = 1;
			matrix[row][col_names.size() + 0] = i.at_x;
			matrix[row][col_names.size() + 1] = i.at_y;
		}
		else if (i.type == op_type::FROM) {
			matrix[row][col_names.at(i.point_name)] = 1;
			matrix[row][col_names.at(i.from_name)] = -1;
			matrix[row][col_names.size() + 0] = i.from_x;
			matrix[row][col_names.size() + 1] = i.from_y;
		}
		else {
			matrix[row][col_names.at(i.point_name)] = 2;
			matrix[row][col_names.at(i.between_name1)] = -1;
			matrix[row][col_names.at(i.between_name2)] = -1;

			// x and y is zero
		}
		++row;
	}

	// guassian elimination
	int rows = matrix.size();
	int variable_count = col_names.size();
	int cols = variable_count + 2;

	int pivot_row = 0;
	std::vector<int> pivot_cols;

	const double EPS = 1e-10;

	for (int pivot_col = 0;
			pivot_col < variable_count && pivot_row < rows;
			++pivot_col)
	{
		int max_row = pivot_row;

		for (int k = pivot_row + 1; k < rows; ++k) {
			if (std::abs(matrix[k][pivot_col]) >
				std::abs(matrix[max_row][pivot_col])) {
				max_row = k;
			}
		}

		if (std::abs(matrix[max_row][pivot_col]) < EPS)
			continue;

		std::swap(matrix[pivot_row], matrix[max_row]);

		double pivot = matrix[pivot_row][pivot_col];

		for (int j = pivot_col; j < cols; ++j)
			matrix[pivot_row][j] /= pivot;

		for (int k = 0; k < rows; ++k) {
			if (k == pivot_row)
				continue;

		double factor = matrix[k][pivot_col];

		if (std::abs(factor) < EPS)
			continue;

		for (int j = pivot_col; j < cols; ++j)
			matrix[k][j] -= factor * matrix[pivot_row][j];
		}

	    pivot_cols.push_back(pivot_col);
	    ++pivot_row;
	}	

	// find X
	std::cout << "\n\n";
	for (const auto &r : matrix) {
		if (r[col_names["X"]] != 0)
			std::cout << "Result: " << r[col_names.size() + 0] << ", " <<
				r[col_names.size() + 1] << std::endl << std::endl;
	}

	return 0;
}
