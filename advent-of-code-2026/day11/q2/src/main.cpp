#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdint>

using i128 = __int128_t;

struct Instruction {
    long long n = 0;

    // true: acc + n
    // false: n - acc
    bool op = true;

    bool flip = false;

    bool has_cond = false;
    long long cond_n = 0;

    // true: <
    // false: >
    bool cond_op = true;
};

struct Interval {
    i128 low;
    i128 high;
};

const i128 INF = (i128)1 << 120;

// --------------------------------------------------
// Read input
// --------------------------------------------------

void read_data(
	const std::string& file_name,
	std::vector<std::string>& instructions)
{
	std::ifstream file{file_name};

	if (!file.is_open()) {
		std::cerr << "Error: cannot open file!\n";
		std::exit(1);
	}

	std::string line;

	while (std::getline(file, line)) {
		if (!line.empty())
			instructions.push_back(line);
	}
}

// --------------------------------------------------
// Parse instruction
// --------------------------------------------------

Instruction parse(const std::string& code) {
	Instruction ins{};

	std::stringstream stream{code};
	std::string token;

	// acc =
	stream >> token >> token;

	// First operand
	stream >> token;

	if (token != "acc") {
		ins.n = std::stoll(token);
		ins.flip = true;
	}

	// Operator
	stream >> token;
	ins.op = (token == "+");

	// Second operand
	stream >> token;

	if (token != "acc")
		ins.n = std::stoll(token);

	// Optional condition
	stream >> token;

	if (token == "if") {
		ins.has_cond = true;

		stream >> token; // acc
		stream >> token; // < or >

		ins.cond_op = (token == "<");

		stream >> token;
		ins.cond_n = std::stoll(token);
	}

	return ins;
}

// --------------------------------------------------
// Reverse arithmetic operation
// --------------------------------------------------

Interval reverse_interval(
	const Instruction& ins,
	const Interval& x)
{
	if (!ins.flip) {
		// acc = acc + n

		return {
			x.low - ins.n,
			x.high - ins.n
		};
	}

	// acc = n - acc

	return {
		ins.n - x.high,
		ins.n - x.low
	};
}

// --------------------------------------------------
// Add intersection of two intervals
// --------------------------------------------------

void add_clipped(
	std::vector<Interval>& result,
	Interval x,
	i128 low,
	i128 high)
{
	x.low = std::max(x.low, low);
	x.high = std::min(x.high, high);

	if (x.low <= x.high)
		result.push_back(x);
}

// --------------------------------------------------
// Merge overlapping or adjacent intervals
// --------------------------------------------------

void merge_intervals(std::vector<Interval>& v) {
	if (v.empty())
		return;

	std::sort(
		v.begin(),
		v.end(),
		[](const Interval& a, const Interval& b) {
			return a.low < b.low;
		}
	);

	std::vector<Interval> merged;

	merged.push_back(v[0]);

	for (size_t i = 1; i < v.size(); ++i) {
		auto& last = merged.back();

		if (v[i].low <= last.high + 1) {
			last.high = std::max(
				last.high,
				v[i].high
			);
		}
		else {
			merged.push_back(v[i]);
		}
	}

	v = std::move(merged);
}

// --------------------------------------------------
// Reverse one instruction
// --------------------------------------------------

std::vector<Interval> reverse_step(
	const Instruction& ins,
	const std::vector<Interval>& current)
{
	std::vector<Interval> next;

	for (const auto& interval : current) {

		Interval pre = reverse_interval(ins, interval);

		if (!ins.has_cond) {
			next.push_back(pre);
			continue;
		}

		if (ins.cond_op) {
			// Condition: acc < cond_n

			// Instruction executed
			add_clipped(
				next,
				pre,
				-INF,
				(i128)ins.cond_n - 1
			);

			// Instruction NOT executed
			add_clipped(
				next,
				interval,
				ins.cond_n,
				INF
			);
		}
		else {
			// Condition: acc > cond_n

			// Instruction executed
			add_clipped(
				next,
				pre,
				(i128)ins.cond_n + 1,
				INF
			);

			// Instruction NOT executed
			add_clipped(
				next,
				interval,
				-INF,
				ins.cond_n
			);
		}
	}

	merge_intervals(next);

	return next;
}

// --------------------------------------------------
// Print __int128
// --------------------------------------------------

std::string to_string(i128 value) {
	if (value == 0)
		return "0";

	bool negative = value < 0;

	if (negative)
		value = -value;

	std::string result;

	while (value > 0) {
		result += char('0' + value % 10);
		value /= 10;
	}

	if (negative)
		result += '-';

	std::reverse(result.begin(), result.end());

	return result;
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main() {

	// Read input
	std::vector<std::string> instructions;

	std::string data_file =
		"./adventofcode.com_2026_day_11_input.txt";

	read_data(data_file, instructions);

	// Parse instructions
	std::vector<Instruction> ins;

	for (const auto& line : instructions)
		ins.push_back(parse(line));

	// Reverse instruction order
	std::reverse(ins.begin(), ins.end());

	// Initial target value
	std::vector<Interval> intervals = {
		{2026, 2026}
	};

	// Reverse the entire program
	for (size_t i = 0; i < ins.size(); ++i) {

		intervals = reverse_step(ins[i], intervals);

		std::cout
			<< "Step " << i + 1
			<< ": " << intervals.size()
			<< " intervals\n";
	}

	// Count all possible location IDs
	i128 total = 0;

	for (const auto& interval : intervals) {
	total += interval.high - interval.low + 1;
	}

	std::cout << "\nTotal: "
		<< to_string(total)
		<< '\n';

	return 0;
}

