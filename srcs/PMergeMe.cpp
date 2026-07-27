#include "PMergeMe.hpp"

#include <ctime>
#include <iostream>
#include <cmath>

long compA = 0;

//Orthodox canonical form part

PmergeMe::PmergeMe()
    : Vec(), deq(), resVec(), resdeq() {}

PmergeMe::PmergeMe(const std::vector<int>& vec, const std::deque<int>& lis)
    : Vec(vec), deq(lis), resVec(), resdeq() {
		indexes.reserve(Vec.size());

    	for (std::size_t i = 0; i < Vec.size(); ++i)
    	{
        	indexes.push_back(-1);
    	}

    	for (std::size_t i = 0; i < deq.size(); ++i)
    	{
        	Qindexes.push_back(-1);
    	}
    }

PmergeMe::PmergeMe(const PmergeMe& other)
    : Vec(other.Vec), deq(other.deq), resVec(other.resVec), resdeq(other.resdeq) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        resVec = other.resVec;
        resdeq = other.resdeq;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

//Sorting part
bool compareValue(VElement a, VElement b)
{
    compA +=1;
    return *(a.value) < *(b.value);
}

std::vector<std::size_t> jacobsthalOrder(std::size_t size)
{
    std::vector<std::size_t> order;

    if (size == 0)
        return order;

    std::vector<std::size_t> jacobsthal;
    jacobsthal.push_back(0);
    jacobsthal.push_back(1);

    while (jacobsthal.back() < size)
    {
        std::size_t next = jacobsthal[jacobsthal.size() - 1]
                         + 2 * jacobsthal[jacobsthal.size() - 2];

        jacobsthal.push_back(next);
    }

    std::size_t previous = 1;

    for (std::size_t i = 2; i < jacobsthal.size(); ++i)
    {
        std::size_t current = jacobsthal[i];

        if (current > size)
            current = size;

        // Groupe Jacobsthal en sens inverse
        for (std::size_t j = current; j > previous; --j)
        {
            order.push_back(j - 1);
        }

        previous = jacobsthal[i];

        if (previous >= size)
            break;
    }

    return order;
}

std::vector<VElement> PmergeMe::Pairing(
    std::vector<VElement>& FirstChain,
    std::vector<VElement>& loosers)
{
    std::vector<VElement> winners;

    for (std::size_t i = 0; i + 1 < FirstChain.size(); i += 2)
    {
        VElement& first = FirstChain[i];
        VElement& second = FirstChain[i + 1];

        compA++;

        if (*(first.value) >= *(second.value))
        {
            first.looserIndexes.push_back(loosers.size());
            first.Looser = &second;

			std::cout
    << "winner " << *(first.value) << "looser: " << *(second.value)
    << " history before push = ";

for (std::size_t k = 0; k < first.looserIndexes.size(); ++k)
    std::cout << first.looserIndexes[k] << ' ';

std::cout << " adding " << loosers.size() << std::endl;
            winners.push_back(first);
            loosers.push_back(second);
        }
        else
        {
            second.looserIndexes.push_back(loosers.size());
            second.Looser = &first;

			std::cout
    << "winner " << *(first.value) << "looser: " << *(first.value)
    << " history before push = ";
			for (std::size_t k = 0; k < first.looserIndexes.size(); ++k)
    std::cout << first.looserIndexes[k] << ' ';

std::cout << " adding " << loosers.size() << std::endl;
            winners.push_back(second);
            loosers.push_back(first);
        }
    }

    if (FirstChain.size() % 2 != 0)
        winners.push_back(FirstChain.back());

    return winners;
}

void displayLooserIndexes(const std::vector<VElement>& vec)
{
    for (std::size_t i = 0; i < vec.size(); ++i)
    {
        std::cout << "Winner " << *(vec[i].value) << " lost indexes: ";

        if (vec[i].looserIndexes.empty())
        {
            std::cout << "none";
        }
        else
        {
            for (std::size_t j = 0; j < vec[i].looserIndexes.size(); ++j)
            {
                std::cout << vec[i].looserIndexes[j];

                if (j + 1 < vec[i].looserIndexes.size())
                    std::cout << ", ";
            }
        }

        std::cout << std::endl;
    }
}

void printVectorValues(const std::vector<VElement>& vec)
{
    std::cout << "Values: ";

    for (std::size_t i = 0; i < vec.size(); ++i)
    {
        std::cout << *(vec[i].value);

        if (i + 1 < vec.size())
            std::cout << " ";
    }
	std::cout << " Size :" << vec.size();
    std::cout << std::endl;

}

std::vector<VElement> PmergeMe::fordJohnson(std::vector <VElement>& FirstChain, std::vector <VElement>& pending)
{
    std::vector<VElement> res;

    if (FirstChain.size() <= 1)
    {
		if (FirstChain.size() == 1)
		{
			res.push_back(FirstChain[0]);
			FirstChain[0].insertIndex = 0;
			displayLooserIndexes(FirstChain);
		}
        return res;
    }
	else
	{
		std::vector<VElement> loosers;
		loosers.reserve(FirstChain.size()/2);
		std::vector<VElement> winners;
		winners.reserve(FirstChain.size()/2 + 1);
		winners = Pairing(FirstChain, loosers);
		std::cout << "After one recursive cycle: \n MainChain : " << winners << "\nPending: " << loosers << std::endl;
		res = fordJohnson(winners, loosers);
		std::vector<VElement> temp;
		printVectorValues(winners);
		printVectorValues(loosers);
		for (unsigned long i = 0; i < res.size(); i++)
		{
			VElement el = res[i];
			if (el.looserIndexes.size() > 0)
				el.looserIndexes.pop_back();
			el.insertIndex = i;
			temp.push_back(el);
		}
		for (unsigned long i = 0; i < res.size(); i++)
		{
			res[i].insertIndex = i;
		}
		for (unsigned long i = 0; i < res.size(); i ++)
		{
			VElement el = res[i];
			//pop the current index in case it won this round
			if (el.looserIndexes.size() > 0)
				el.looserIndexes.pop_back();
			//add his looser
			if (el.looserIndexes.size() > 0)
			{
				VElement e = loosers[res[i].looserIndexes.back()];
				std::vector<VElement>::iterator pos;

				pos = std::lower_bound(
				temp.begin(),
				temp.begin() + res[i].insertIndex,
				e,
				compareValue
				);

				pos = temp.insert(pos, e);
				for (unsigned long j = i; j < res.size(); j++)
				{
					res[j].insertIndex +=1;
				}
			}
		}
		displayLooserIndexes(temp);
		printVectorValues(temp);
		if (pending.size() == 0)
		{
			for (unsigned long i = 0; i < loosers.size(); i++)
			{
				VElement e = loosers[i];
				std::vector<VElement>::iterator pos;

				pos = std::lower_bound(
				temp.begin(),
				temp.end(),
				e,
				compareValue
				);

				pos = temp.insert(pos, e);
			}
		}
		return temp;
	}
	(void) pending;
}

std::vector <std::vector<int>::const_iterator> PmergeMe::reconstruct(std::vector<VElement>& temp)
{
	std::vector<std::vector<int>::const_iterator> res;

    res.reserve(temp.size());

    for (std::vector<VElement>::const_iterator it = temp.begin();
         it != temp.end();
         ++it)
    {
        res.push_back(it->value);
		resVec.push_back(*(it->value));
    }

    return res;
}

std::vector <std::vector<int>::const_iterator> PmergeMe::fordJohnsonVrapper()
{
    std::vector <VElement> FirstChain;
    std::vector <VElement> EmptyChain;
    FirstChain.reserve(Vec.size());
	int i = 0;
	for (std::vector<int>::const_iterator it = Vec.begin(); it != Vec.end(); ++it)
	{
    	VElement element;

    	element.value = it;
    	element.insertIndex = indexes[i];
		element.insertIndex = -1;
    	element.Looser = NULL;

    	FirstChain.push_back(element);
		i++;
	}
    std::vector<VElement> temp = fordJohnson(FirstChain, EmptyChain);
	std::vector <std::vector<int>::const_iterator> res = reconstruct(temp);
    return res;
} 



bool isSorted(const std::vector<int>& vec)
{
    if (vec.size() < 2)
        return true;

    for (std::size_t i = 0; i + 1 < vec.size(); i++)
    {
        if (vec[i] > vec[i + 1])
        {
            std::cout << "BROKEN AT INDEX "
                      << i
                      << ": "
                      << vec[i]
                      << " > "
                      << vec[i + 1]
                      << std::endl;

            return false;
        }
    }

    return true;
}

//deque sorting


unsigned long expectedComparisons(unsigned int n)
{
    unsigned long comparisons = 0;

    for (unsigned int k = 1; k <= n; ++k)
        comparisons += (unsigned long)std::ceil(std::log((3 * k) / 4.0) / std::log(2));

    return comparisons;
}

void PmergeMe::sort()
{
    std::cout << "Before: ";
    std::cout << Vec << std::endl;
	
	//Vec sorting
	{
	clock_t start = clock();
	
	fordJohnsonVrapper();


    clock_t end = clock();

	double elapsed = static_cast<double>(end - start) / CLOCKS_PER_SEC;
	std::cout << "Sorted result: " << resVec << std::endl;
	std::cout << "Time to sort with vector: " << elapsed * 1000000 << " us" << std::endl;
	}
	//deque sorting
	/*{
	
	clock_t start = clock();
	

	clock_t end = clock();

	double elapsed = static_cast<double>(end - start) / CLOCKS_PER_SEC;

	std::cout << "Time to sort with deque: " << elapsed * 1000000 << " us" << "\n" << resdeq << std::endl;
	}*/
	unsigned long numberofcomp = expectedComparisons(Vec.size());
	float percentdiff = ((double)compA / numberofcomp - 1) * 100;
	std::cout << "Number of comparison: " << compA << " expected at best: " << numberofcomp << std::endl;
	std::cout << "Actual diff with best possible result: " << percentdiff << "%" <<std::endl;
}