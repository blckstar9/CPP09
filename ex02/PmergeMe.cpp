#include "PmergeMe.hpp"

#include <cstddef>
#include <ctime>
#include <deque>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace
{
	struct VectorResult
	{
		std::vector<int> values;
		std::vector<std::size_t> ids;

		VectorResult()
			: values(), ids()
		{
		}

		VectorResult(const VectorResult &other)
			: values(other.values), ids(other.ids)
		{
		}

		VectorResult &operator=(const VectorResult &other)
		{
			if (this != &other)
			{
				values = other.values;
				ids = other.ids;
			}
			return *this;
		}

		~VectorResult()
		{
		}
	};

	struct VectorPair
	{
		int small;
		int large;
		std::size_t smallId;
		std::size_t largeId;

		VectorPair(int smallValue, int largeValue, std::size_t smallIndex,
			std::size_t largeIndex)
			: small(smallValue), large(largeValue), smallId(smallIndex),
				largeId(largeIndex)
		{
		}

		VectorPair()
			: small(0), large(0), smallId(0), largeId(0)
		{
		}

		VectorPair(const VectorPair &other)
			: small(other.small), large(other.large), smallId(other.smallId),
				largeId(other.largeId)
		{
		}

		VectorPair &operator=(const VectorPair &other)
		{
			if (this != &other)
			{
				small = other.small;
				large = other.large;
				smallId = other.smallId;
				largeId = other.largeId;
			}
			return *this;
		}

		~VectorPair()
		{
		}
	};

	struct VectorNode
	{
		int value;
		std::size_t id;
		std::size_t nextWinner;

		VectorNode(int nodeValue, std::size_t nodeId, std::size_t winnerIndex)
			: value(nodeValue), id(nodeId), nextWinner(winnerIndex)
		{
		}

		VectorNode()
			: value(0), id(0), nextWinner(0)
		{
		}

		VectorNode(const VectorNode &other)
			: value(other.value), id(other.id), nextWinner(other.nextWinner)
		{
		}

		VectorNode &operator=(const VectorNode &other)
		{
			if (this != &other)
			{
				value = other.value;
				id = other.id;
				nextWinner = other.nextWinner;
			}
			return *this;
		}

		~VectorNode()
		{
		}
	};

	struct VectorPending
	{
		int value;
		std::size_t id;

		VectorPending(int pendingValue, std::size_t pendingId)
			: value(pendingValue), id(pendingId)
		{
		}

		VectorPending()
			: value(0), id(0)
		{
		}

		VectorPending(const VectorPending &other)
			: value(other.value), id(other.id)
		{
		}

		VectorPending &operator=(const VectorPending &other)
		{
			if (this != &other)
			{
				value = other.value;
				id = other.id;
			}
			return *this;
		}

		~VectorPending()
		{
		}
	};

	struct DequeResult
	{
		std::deque<int> values;
		std::deque<std::size_t> ids;

		DequeResult()
			: values(), ids()
		{
		}

		DequeResult(const DequeResult &other)
			: values(other.values), ids(other.ids)
		{
		}

		DequeResult &operator=(const DequeResult &other)
		{
			if (this != &other)
			{
				values = other.values;
				ids = other.ids;
			}
			return *this;
		}

		~DequeResult()
		{
		}
	};

	struct DequePair
	{
		int small;
		int large;
		std::size_t smallId;
		std::size_t largeId;

		DequePair(int smallValue, int largeValue, std::size_t smallIndex,
			std::size_t largeIndex)
			: small(smallValue), large(largeValue), smallId(smallIndex),
				largeId(largeIndex)
		{
		}

		DequePair()
			: small(0), large(0), smallId(0), largeId(0)
		{
		}

		DequePair(const DequePair &other)
			: small(other.small), large(other.large), smallId(other.smallId),
				largeId(other.largeId)
		{
		}

		DequePair &operator=(const DequePair &other)
		{
			if (this != &other)
			{
				small = other.small;
				large = other.large;
				smallId = other.smallId;
				largeId = other.largeId;
			}
			return *this;
		}

		~DequePair()
		{
		}
	};

	struct DequeNode
	{
		int value;
		std::size_t id;
		std::size_t nextWinner;

		DequeNode(int nodeValue, std::size_t nodeId, std::size_t winnerIndex)
			: value(nodeValue), id(nodeId), nextWinner(winnerIndex)
		{
		}

		DequeNode()
			: value(0), id(0), nextWinner(0)
		{
		}

		DequeNode(const DequeNode &other)
			: value(other.value), id(other.id), nextWinner(other.nextWinner)
		{
		}

		DequeNode &operator=(const DequeNode &other)
		{
			if (this != &other)
			{
				value = other.value;
				id = other.id;
				nextWinner = other.nextWinner;
			}
			return *this;
		}

		~DequeNode()
		{
		}
	};

	struct DequePending
	{
		int value;
		std::size_t id;

		DequePending(int pendingValue, std::size_t pendingId)
			: value(pendingValue), id(pendingId)
		{
		}

		DequePending()
			: value(0), id(0)
		{
		}

		DequePending(const DequePending &other)
			: value(other.value), id(other.id)
		{
		}

		DequePending &operator=(const DequePending &other)
		{
			if (this != &other)
			{
				value = other.value;
				id = other.id;
			}
			return *this;
		}

		~DequePending()
		{
		}
	};

	void vectorFenwickAdd(std::vector<std::size_t> &bit, std::size_t index)
	{
		for (std::size_t i = index + 1; i < bit.size(); i += i & (~i + 1))
			++bit[i];
	}

	std::size_t vectorFenwickSum(const std::vector<std::size_t> &bit,
		std::size_t index)
	{
		std::size_t sum = 0;
		for (std::size_t i = index + 1; i > 0; i -= i & (~i + 1))
			sum += bit[i];
		return sum;
	}

	void dequeFenwickAdd(std::deque<std::size_t> &bit, std::size_t index)
	{
		for (std::size_t i = index + 1; i < bit.size(); i += i & (~i + 1))
			++bit[i];
	}

	std::size_t dequeFenwickSum(const std::deque<std::size_t> &bit,
		std::size_t index)
	{
		std::size_t sum = 0;
		for (std::size_t i = index + 1; i > 0; i -= i & (~i + 1))
			sum += bit[i];
		return sum;
	}

	std::size_t vectorInsertionPosition(const std::vector<VectorNode> &chain,
		int value, std::size_t end)
	{
		std::size_t first = 0;
		std::size_t last = end;
		while (first < last)
		{
			std::size_t middle = first + (last - first) / 2;
			if (chain[middle].value < value)
				first = middle + 1;
			else
				last = middle;
		}
		return first;
	}

	std::size_t dequeInsertionPosition(const std::deque<DequeNode> &chain,
		int value, std::size_t end)
	{
		std::size_t first = 0;
		std::size_t last = end;
		while (first < last)
		{
			std::size_t middle = first + (last - first) / 2;
			if (chain[middle].value < value)
				first = middle + 1;
			else
				last = middle;
		}
		return first;
	}

	VectorResult fordJohnsonVector(const std::vector<int> &items,
		const std::vector<std::size_t> &ids)
	{
		if (items.size() < 2)
		{
			VectorResult result;
			result.values = items;
			result.ids = ids;
			return result;
		}

		std::vector<VectorPair> pairs;
		std::vector<int> maxima;
		std::vector<std::size_t> maximaIds;
		pairs.reserve(items.size() / 2);
		maxima.reserve(items.size() / 2);
		maximaIds.reserve(items.size() / 2);
		for (std::size_t i = 0; i + 1 < items.size(); i += 2)
		{
			int small = items[i];
			int large = items[i + 1];
			std::size_t smallId = ids[i];
			std::size_t largeId = ids[i + 1];
			if (small > large)
			{
				int temporaryValue = small;
				small = large;
				large = temporaryValue;
				std::size_t temporaryId = smallId;
				smallId = largeId;
				largeId = temporaryId;
			}
			maximaIds.push_back(pairs.size());
			pairs.push_back(VectorPair(small, large, smallId, largeId));
			maxima.push_back(large);
		}

		bool hasStraggler = items.size() % 2 != 0;
		int straggler = 0;
		std::size_t stragglerId = 0;
		if (hasStraggler)
		{
			straggler = items.back();
			stragglerId = ids.back();
		}

		VectorResult sortedMaxima = fordJohnsonVector(maxima, maximaIds);
		std::size_t pairedCount = sortedMaxima.ids.size();

		std::vector<VectorNode> chain;
		std::vector<VectorPending> pending;
		chain.reserve(items.size());
		pending.reserve(pairedCount + (hasStraggler ? 1 : 0));
		for (std::size_t i = 0; i < pairedCount; ++i)
		{
			const VectorPair &pair = pairs[sortedMaxima.ids[i]];
			pending.push_back(VectorPending(pair.small, pair.smallId));
			if (i == 0)
				chain.push_back(VectorNode(pair.small, pair.smallId, 0));
			chain.push_back(VectorNode(pair.large, pair.largeId, i));
		}
		if (hasStraggler)
			pending.push_back(VectorPending(straggler, stragglerId));

		std::vector<std::size_t> shifts(pairedCount + 1, 0);

		// Insert pending values in descending Jacobsthal blocks: 3,2; 5,4; 11...6.
		std::size_t lowerJacobsthal = 1;
		std::size_t upperJacobsthal = 3;
		while (lowerJacobsthal < pending.size())
		{
			std::size_t blockEnd = upperJacobsthal;
			if (blockEnd > pending.size())
				blockEnd = pending.size();
			for (std::size_t index = blockEnd; index > lowerJacobsthal; --index)
			{
				std::size_t pendingIndex = index - 1;
				const VectorPending &current = pending[pendingIndex];
				std::size_t searchEnd = chain.size();
				if (pendingIndex < pairedCount)
					searchEnd = pendingIndex + 1
						+ vectorFenwickSum(shifts, pendingIndex);
				std::size_t position = vectorInsertionPosition(chain,
					current.value, searchEnd);
				std::size_t nextWinner = (position < chain.size())
					? chain[position].nextWinner : pairedCount;
				chain.insert(chain.begin() + position,
					VectorNode(current.value, current.id, nextWinner));
				if (nextWinner < pairedCount)
					vectorFenwickAdd(shifts, nextWinner);
			}
			if (blockEnd == pending.size())
				break;
			std::size_t nextJacobsthal = upperJacobsthal
				+ 2 * lowerJacobsthal;
			lowerJacobsthal = upperJacobsthal;
			upperJacobsthal = nextJacobsthal;
		}

		VectorResult result;
		result.values.reserve(chain.size());
		result.ids.reserve(chain.size());
		for (std::size_t i = 0; i < chain.size(); ++i)
		{
			result.values.push_back(chain[i].value);
			result.ids.push_back(chain[i].id);
		}
		return result;
	}

	DequeResult fordJohnsonDeque(const std::deque<int> &items,
		const std::deque<std::size_t> &ids)
	{
		if (items.size() < 2)
		{
			DequeResult result;
			result.values = items;
			result.ids = ids;
			return result;
		}

		std::deque<DequePair> pairs;
		std::deque<int> maxima;
		std::deque<std::size_t> maximaIds;
		for (std::size_t i = 0; i + 1 < items.size(); i += 2)
		{
			int small = items[i];
			int large = items[i + 1];
			std::size_t smallId = ids[i];
			std::size_t largeId = ids[i + 1];
			if (small > large)
			{
				int temporaryValue = small;
				small = large;
				large = temporaryValue;
				std::size_t temporaryId = smallId;
				smallId = largeId;
				largeId = temporaryId;
			}
			maximaIds.push_back(pairs.size());
			pairs.push_back(DequePair(small, large, smallId, largeId));
			maxima.push_back(large);
		}

		bool hasStraggler = items.size() % 2 != 0;
		int straggler = 0;
		std::size_t stragglerId = 0;
		if (hasStraggler)
		{
			straggler = items.back();
			stragglerId = ids.back();
		}

		DequeResult sortedMaxima = fordJohnsonDeque(maxima, maximaIds);
		std::size_t pairedCount = sortedMaxima.ids.size();

		std::deque<DequeNode> chain;
		std::deque<DequePending> pending;
		for (std::size_t i = 0; i < pairedCount; ++i)
		{
			const DequePair &pair = pairs[sortedMaxima.ids[i]];
			pending.push_back(DequePending(pair.small, pair.smallId));
			if (i == 0)
				chain.push_back(DequeNode(pair.small, pair.smallId, 0));
			chain.push_back(DequeNode(pair.large, pair.largeId, i));
		}
		if (hasStraggler)
			pending.push_back(DequePending(straggler, stragglerId));

		std::deque<std::size_t> shifts(pairedCount + 1, 0);

		// Keep the deque path's Jacobsthal schedule explicit and independent.
		std::size_t lowerJacobsthal = 1;
		std::size_t upperJacobsthal = 3;
		while (lowerJacobsthal < pending.size())
		{
			std::size_t blockEnd = upperJacobsthal;
			if (blockEnd > pending.size())
				blockEnd = pending.size();
			for (std::size_t index = blockEnd; index > lowerJacobsthal; --index)
			{
				std::size_t pendingIndex = index - 1;
				const DequePending &current = pending[pendingIndex];
				std::size_t searchEnd = chain.size();
				if (pendingIndex < pairedCount)
					searchEnd = pendingIndex + 1
						+ dequeFenwickSum(shifts, pendingIndex);
				std::size_t position = dequeInsertionPosition(chain,
					current.value, searchEnd);
				std::size_t nextWinner = (position < chain.size())
					? chain[position].nextWinner : pairedCount;
				chain.insert(chain.begin() + position,
					DequeNode(current.value, current.id, nextWinner));
				if (nextWinner < pairedCount)
					dequeFenwickAdd(shifts, nextWinner);
			}
			if (blockEnd == pending.size())
				break;
			std::size_t nextJacobsthal = upperJacobsthal
				+ 2 * lowerJacobsthal;
			lowerJacobsthal = upperJacobsthal;
			upperJacobsthal = nextJacobsthal;
		}

		DequeResult result;
		for (std::size_t i = 0; i < chain.size(); ++i)
		{
			result.values.push_back(chain[i].value);
			result.ids.push_back(chain[i].id);
		}
		return result;
	}

	bool sameValues(const std::vector<int> &vectorResult,
		const std::deque<int> &dequeResult)
	{
		if (vectorResult.size() != dequeResult.size())
			return false;
		for (std::size_t i = 0; i < vectorResult.size(); ++i)
		{
			if (vectorResult[i] != dequeResult[i])
				return false;
			if (i > 0 && vectorResult[i - 1] > vectorResult[i])
				return false;
		}
		return true;
	}

	void printInput(const std::vector<int> &input)
	{
		for (std::size_t i = 0; i < input.size(); ++i)
			std::cout << ' ' << input[i];
	}

	void printVector(const std::vector<int> &items)
	{
		for (std::size_t i = 0; i < items.size(); ++i)
			std::cout << ' ' << items[i];
	}
}

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe &)
{
}

PmergeMe &PmergeMe::operator=(const PmergeMe &)
{
	return *this;
}

PmergeMe::~PmergeMe()
{
}

void PmergeMe::process(const std::vector<int> &input) const
{
	std::clock_t vectorStart = std::clock();
	if (vectorStart == static_cast<std::clock_t>(-1))
		throw std::runtime_error("Error");
	std::vector<int> vectorItems;
	std::vector<std::size_t> vectorIds;
	vectorItems.reserve(input.size());
	vectorIds.reserve(input.size());
	for (std::size_t i = 0; i < input.size(); ++i)
	{
		vectorItems.push_back(input[i]);
		vectorIds.push_back(i);
	}
	VectorResult vectorResult = fordJohnsonVector(vectorItems, vectorIds);
	std::clock_t vectorEnd = std::clock();
	if (vectorEnd == static_cast<std::clock_t>(-1))
		throw std::runtime_error("Error");

	std::clock_t dequeStart = std::clock();
	if (dequeStart == static_cast<std::clock_t>(-1))
		throw std::runtime_error("Error");
	std::deque<int> dequeItems;
	std::deque<std::size_t> dequeIds;
	for (std::size_t i = 0; i < input.size(); ++i)
	{
		dequeItems.push_back(input[i]);
		dequeIds.push_back(i);
	}
	DequeResult dequeResult = fordJohnsonDeque(dequeItems, dequeIds);
	std::clock_t dequeEnd = std::clock();
	if (dequeEnd == static_cast<std::clock_t>(-1))
		throw std::runtime_error("Error");

	if (!sameValues(vectorResult.values, dequeResult.values))
		throw std::runtime_error("Error");

	double vectorMicroseconds = 1000000.0
		* static_cast<double>(vectorEnd - vectorStart) / CLOCKS_PER_SEC;
	double dequeMicroseconds = 1000000.0
		* static_cast<double>(dequeEnd - dequeStart) / CLOCKS_PER_SEC;

	std::cout << "Before:";
	printInput(input);
	std::cout << "\nAfter:";
	printVector(vectorResult.values);
	std::cout << "\nTime to process a range of " << input.size()
		<< " elements with std::vector : " << std::fixed
		<< std::setprecision(5) << vectorMicroseconds << " us\n";
	std::cout << "Time to process a range of " << input.size()
		<< " elements with std::deque : " << std::fixed
		<< std::setprecision(5) << dequeMicroseconds << " us\n";
}
