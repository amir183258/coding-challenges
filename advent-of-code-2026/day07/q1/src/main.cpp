#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <utility>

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
	       std::unordered_map<std::string, struct instruction> &instructions)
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

		}
		else if (token == "between") {
			ins.type = op_type::BETWEEN;

			file >> token;
			ins.between_name1 = token;

			// ignore "and" token
			file >> token;

			file >> token;
			ins.between_name2 = token;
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
		}

		instructions[ins.point_name] = ins;
	}

	std::cout << "Parsing done!" << std::endl;
}


int main() {
	// read data
	std::unordered_map<std::string, struct instruction> instructions;

	std::string data_file = "./adventofcode.com_2026_day_7_input.txt";
	read_data(data_file, instructions);

	// solution
	for (auto i : instructions) {
		struct instruction a = i.second;
		if (a.type == op_type::AT)
			std::cout << a.point_name << ": " << a.at_x << ", " << a.at_y << std::endl;
		else if (a.type == op_type::BETWEEN)
			std::cout << a.point_name << ": " << a.between_name1 << ", " << a.between_name2 << std::endl;
		else
			std::cout << a.point_name << ": " << a.from_x << ", " << a.from_y << ", " << a.from_name << std::endl;
	}

	std::unordered_map<std::string, std::pair<int, int>> pos;
	while (pos.find("SHOVEL") == pos.end()) {
		for (const auto &i : instructions) {
			struct instruction ins = i.second;
			if (ins.type == op_type::AT)
				pos[ins.point_name] = {ins.at_x, ins.at_y};
			else if (ins.type == op_type::BETWEEN) {
				if (pos.find(ins.between_name1) != pos.end() &&
						pos.find(ins.between_name2) != pos.end()) {
					pos[ins.point_name].first = (pos[ins.between_name1].first +
						pos[ins.between_name2].first) / 2;

					pos[ins.point_name].second = (pos[ins.between_name1].second +
						pos[ins.between_name2].second) / 2;
				}
			}
			else
				if (pos.find(ins.from_name) != pos.end()) {
					pos[ins.point_name].first = pos[ins.from_name].first + ins.from_x;
					pos[ins.point_name].second = pos[ins.from_name].second + ins.from_y;
				}
		}
	}

	std::cout << "Result: " << pos["SHOVEL"].first << "," << pos["SHOVEL"].second << std::endl;

	return 0;
}
