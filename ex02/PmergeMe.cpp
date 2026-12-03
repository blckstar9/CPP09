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
	};

	struct VectorPending
	{
		int value;
		std::size_t id;
		std::size_t partnerId;
		bool hasPartner;

		VectorPending(int pendingValue, std::size_t pendingId,
			std::size_t partnerIndex, bool paired)
			: value(pendingValue), id(pendingId), partnerId(partnerIndex),
				hasPartner(paired)
		{
		}
	};

	struct DequeResult
	{
		std::deque<int> values;
		std::deque<std::size_t> ids;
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
	};

	struct DequePending
	{
		int value;
		std::size_t id;
		std::size_t partnerId;
		bool hasPartner;

		DequePending(int pendingValue, std::size_t pendingId,
			std::size_t partnerIndex, bool paired)
			: value(pendingValue), id(pendingId), partnerId(partnerIndex),
				hasPartner(paired)
		{
		}
	};

	VectorPair vectorPairForId(const std::vector<VectorPair> &pairs,
		std::size_t id)
	{
		for (std::size_t i = 0; i < pairs.size(); ++i)
		{
			if (pairs[i].largeId == id)
				return pairs[i];
		}
		throw std::runtime_error("Error");
	}

	DequePair dequePairForId(const std::deque<DequePair> &pairs,
		std::size_t id)
	{
		for (std::size_t i = 0; i < pairs.size(); ++i)
		{
			if (pairs[i].largeId == id)
				return pairs[i];
		}
		throw std::runtime_error("Error");
	}

	std::size_t vectorPartnerPosition(const std::vector<std::size_t> &chainIds,
		std::size_t partnerId)
	{
		for (std::size_t i = 0; i < chainIds.size(); ++i)
		{
			if (chainIds[i] == partnerId)
				return i;
		}
		throw std::runtime_error("Error");
	}

	std::size_t dequePartnerPosition(const std::deque<std::size_t> &chainIds,
		std::size_t partnerId)
	{
		for (std::size_t i = 0; i < chainIds.size(); ++i)
		{
			if (chainIds[i] == partnerId)
				return i;
		}
		throw std::runtime_error("Error");
	}

	std::size_t vectorInsertionPosition(const std::vector<int> &chain,
		int value, std::size_t end)
	{
		std::size_t first = 0;
		std::size_t last = end;
		while (first < last)
		{
			std::size_t middle = first + (last - first) / 2;
			if (chain[middle] < value)
				first = middle + 1;
			else
				last = middle;
		}
		return first;
	}

	std::size_t dequeInsertionPosition(const std::deque<int> &chain,
		int value, std::size_t end)
	{
		std::size_t first = 0;
		std::size_t last = end;
		while (first < last)
		{
			std::size_t middle = first + (last - first) / 2;
			if (chain[middle] < value)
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
			pairs.push_back(VectorPair(small, large, smallId, largeId));
			maxima.push_back(large);
			maximaIds.push_back(largeId);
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
		std::vector<VectorPair> orderedPairs;
		orderedPairs.reserve(pairs.size());
		for (std::size_t i = 0; i < sortedMaxima.values.size(); ++i)
			orderedPairs.push_back(vectorPairForId(pairs, sortedMaxima.ids[i]));

		std::vector<int> chain;
		std::vector<std::size_t> chainIds;
		std::vector<VectorPending> pending;
		chain.reserve(items.size());
		chainIds.reserve(items.size());
		pending.reserve(items.size() / 2 + (hasStraggler ? 1 : 0));
		for (std::size_t i = 0; i < orderedPairs.size(); ++i)
		{
			pending.push_back(VectorPending(orderedPairs[i].small,
				orderedPairs[i].smallId, orderedPairs[i].largeId, true));
			if (i == 0)
			{
				chain.push_back(orderedPairs[i].small);
				chainIds.push_back(orderedPairs[i].smallId);
			}
			chain.push_back(orderedPairs[i].large);
			chainIds.push_back(orderedPairs[i].largeId);
		}
		if (hasStraggler)
			pending.push_back(VectorPending(straggler, stragglerId, 0, false));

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
				const VectorPending &current = pending[index - 1];
				std::size_t searchEnd = chain.size();
				if (current.hasPartner)
					searchEnd = vectorPartnerPosition(chainIds, current.partnerId);
				std::size_t position = vectorInsertionPosition(chain,
					current.value, searchEnd);
				chain.insert(chain.begin() + position, current.value);
				chainIds.insert(chainIds.begin() + position, current.id);
			}
			if (blockEnd == pending.size())
				break;
			std::size_t nextJacobsthal = upperJacobsthal
				+ 2 * lowerJacobsthal;
			lowerJacobsthal = upperJacobsthal;
			upperJacobsthal = nextJacobsthal;
		}

		VectorResult result;
		result.values.swap(chain);
		result.ids.swap(chainIds);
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
			pairs.push_back(DequePair(small, large, smallId, largeId));
			maxima.push_back(large);
			maximaIds.push_back(largeId);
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
		std::deque<DequePair> orderedPairs;
		for (std::size_t i = 0; i < sortedMaxima.values.size(); ++i)
			orderedPairs.push_back(dequePairForId(pairs, sortedMaxima.ids[i]));

		std::deque<int> chain;
		std::deque<std::size_t> chainIds;
		std::deque<DequePending> pending;
		for (std::size_t i = 0; i < orderedPairs.size(); ++i)
		{
			pending.push_back(DequePending(orderedPairs[i].small,
				orderedPairs[i].smallId, orderedPairs[i].largeId, true));
			if (i == 0)
			{
				chain.push_back(orderedPairs[i].small);
				chainIds.push_back(orderedPairs[i].smallId);
			}
			chain.push_back(orderedPairs[i].large);
			chainIds.push_back(orderedPairs[i].largeId);
		}
		if (hasStraggler)
			pending.push_back(DequePending(straggler, stragglerId, 0, false));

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
				const DequePending &current = pending[index - 1];
				std::size_t searchEnd = chain.size();
				if (current.hasPartner)
					searchEnd = dequePartnerPosition(chainIds, current.partnerId);
				std::size_t position = dequeInsertionPosition(chain,
					current.value, searchEnd);
				chain.insert(chain.begin() + position, current.value);
				chainIds.insert(chainIds.begin() + position, current.id);
			}
			if (blockEnd == pending.size())
				break;
			std::size_t nextJacobsthal = upperJacobsthal
				+ 2 * lowerJacobsthal;
			lowerJacobsthal = upperJacobsthal;
			upperJacobsthal = nextJacobsthal;
		}

		DequeResult result;
		result.values.swap(chain);
		result.ids.swap(chainIds);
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
	std::cout << "\nAfter: ";
	printVector(vectorResult.values);
	std::cout << "\nTime to process a range of " << input.size()
		<< " elements with std::vector : " << std::fixed
		<< std::setprecision(5) << vectorMicroseconds << " us\n";
	std::cout << "Time to process a range of " << input.size()
		<< " elements with std::deque : " << std::fixed
		<< std::setprecision(5) << dequeMicroseconds << " us\n";
}
