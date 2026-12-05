#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <charconv>
#include <cmath>
#include <unordered_set>
#include <numeric>

template <class T>
void print_vector(const std::vector<T>& vec) {
	for (const T element : vec)
		std::cout << element << " ";
	std::cout << std::endl;
}

void read_data(const std::string &file_name,
	       std::vector<std::string> &raw_buttons)
{
	std::ifstream file {file_name};
	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		exit(1);
	}

	std::string button;
	while (file >> button)
		raw_buttons.push_back(button);
}

/* parse and run commands */
enum class Operation {
	APP,
	MUL,
	DIV,
	CHNG,
	OCT,
	BKSP,
	INVALID
};

struct Command {
	Operation op;
	int operand1;
	int operand2;
};

Command parse(const std::string &str) {
	Operation op = Operation::INVALID;
	int operand1;
	int operand2;

	int i = 1; // ignore first "["
	if (str[i] == 'o')
		return Command {Operation::OCT, 0, 0};
	if (str[i] == 'b')
		return Command {Operation::BKSP, 0, 0};
	if (str[i] == '*') {
		op = Operation::MUL;
		++i;
	}
	if (str[i] == '/') {
		op = Operation::DIV;
		++i;
	}

	auto [ptr, ec] = std::from_chars(str.data() + i, str.data() + str.size(), operand1);
	i = ptr - str.data();

	if (str[i] == ']') {
		if (op == Operation::INVALID)
			return Command {Operation::APP, operand1, 0};
		return Command {op, operand1, 0};
	}
	else if (str[i] == '-' && str[i+1] == '>') {
		i += 2; // skip "->"
		auto [ptr2, ec2] = std::from_chars(str.data() + i, str.data() + str.size(), operand2);
		return Command {Operation::CHNG, operand1, operand2};
	}

	return Command {Operation::INVALID, -1, -1};
}

int run(Command command, int value) {
	int result = -1;
	int i;
	switch (command.op) {
	case Operation::APP:
		if (value == 0)
			result = command.operand1;
		else
			result = value *
				(long long)std::pow(10, std::to_string(command.operand1).length()) + command.operand1;
		break;
	case Operation::MUL:
		result = value * command.operand1;
		break;
	case Operation::DIV:
		result = value / command.operand1;
		break;
	case Operation::CHNG:
		result = 0;
		if (value == 0 && command.operand1 == 0)
			result  = command.operand2;
		else {
			i = 1;
			while (value > 0) {
				int digit = (value % 10);
				if (digit == command.operand1)
					digit = command.operand2;
				result += i * digit;
				value /= 10;
				i *= 10;
			}
		}
		break;
	case Operation::OCT:
		result = 0;
		i = 1;
		while (value > 0) {
			int remainder = value % 8;
			result += remainder * i;
			i *= 10;
			value /= 8;
		}
		break;
	case Operation::BKSP:
		if (value < 10)
			result = 0;
		else result = value / 10;
		break;
	}

	return result;
}

int main() {
	// read data
	std::vector<std::string> raw_buttons;

	std::string data_file = "./adventofcode.com_2026_day_5_input.txt";
	read_data(data_file, raw_buttons);

	for (int i = 0; i < raw_buttons.size(); ++i)
		std::cout << raw_buttons[i] << std::endl;

	// solution
	std::vector<Command> buttons;
	for (int i = 0; i < raw_buttons.size(); ++i)
		buttons.push_back(parse(raw_buttons[i]));

	for (int i = 0; i < buttons.size(); ++i)
		std::cout << static_cast<int>(buttons[i].op) << ", " << buttons[i].operand1 << ", " << buttons[i].operand2 << std::endl;

	std::cout << run(buttons[2], run(buttons[4], run(buttons[0], 0))) << std::endl;

	std::unordered_set<int> numbers;
	numbers.insert(0); // no button

	// one button
	for (int i = 0; i < buttons.size(); ++i)
		numbers.insert(run(buttons[i], 0));

	// two buttons
	for (int i = 0; i < buttons.size(); ++i)
		for (int j = 0; j < buttons.size(); ++j)
			numbers.insert(run(buttons[j], run(buttons[i], 0)));

	// three buttons
	for (int i = 0; i < buttons.size(); ++i)
		for (int j = 0; j < buttons.size(); ++j)
			for (int k = 0; k < buttons.size(); ++k)
				numbers.insert(run(buttons[k], run(buttons[j], run(buttons[i], 0))));

	std::cout << "Result: " << std::accumulate(numbers.begin(), numbers.end(), 0) << std::endl;

	return 0;
}
