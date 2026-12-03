#include "RPN.hpp"

#include <climits>
#include <list>
#include <sstream>
#include <stack>
#include <stdexcept>

namespace
{
	bool isOperator(const std::string &token)
	{
		return token.length() == 1
			&& (token[0] == '+' || token[0] == '-' || token[0] == '*'
				|| token[0] == '/');
	}

	bool isNumber(const std::string &token)
	{
		return token.length() == 1 && token[0] >= '0' && token[0] <= '9';
	}

	int applyOperator(char operation, int left, int right)
	{
		if (operation == '+')
		{
			if ((right > 0 && left > INT_MAX - right)
				|| (right < 0 && left < INT_MIN - right))
				throw std::runtime_error("Error");
			return left + right;
		}
		if (operation == '-')
		{
			if ((right < 0 && left > INT_MAX + right)
				|| (right > 0 && left < INT_MIN + right))
				throw std::runtime_error("Error");
			return left - right;
		}
		if (operation == '*')
		{
			if (left > 0)
			{
				if ((right > 0 && left > INT_MAX / right)
					|| (right < 0 && right < INT_MIN / left))
					throw std::runtime_error("Error");
			}
			else if (left < 0)
			{
				if ((right > 0 && left < INT_MIN / right)
					|| (right < 0 && left < INT_MAX / right))
					throw std::runtime_error("Error");
			}
			return left * right;
		}
		if (right == 0 || (left == INT_MIN && right == -1))
			throw std::runtime_error("Error");
		return left / right;
	}
}

RPN::RPN()
{
}

RPN::RPN(const RPN &other)
{
	(void)other;
}

RPN &RPN::operator=(const RPN &other)
{
	(void)other;
	return *this;
}

RPN::~RPN()
{
}

int RPN::evaluate(const std::string &expression) const
{
	std::istringstream input(expression);
	std::stack<int, std::list<int> > values;
	std::string token;

	while (input >> token)
	{
		if (isNumber(token))
		{
			values.push(token[0] - '0');
			continue;
		}
		if (!isOperator(token) || values.size() < 2)
			throw std::runtime_error("Error");

		int right = values.top();
		values.pop();
		int left = values.top();
		values.pop();
		values.push(applyOperator(token[0], left, right));
	}
	if (values.size() != 1)
		throw std::runtime_error("Error");
	return values.top();
}
