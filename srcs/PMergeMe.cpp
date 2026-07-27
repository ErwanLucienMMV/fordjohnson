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
bool compareValue(VElement* a, VElement* b)
{
    compA +=1;
    return *(a->value) < *(b->value);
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

std::vector<VElement> PmergeMe::Pairing(std::vector<VElement>& FirstChain, std::vector<VElement>& loosers)
{
    std::vector<VElement> winners;
	int insertIndex = -1;

    for (std::size_t i = 0; i + 1 < FirstChain.size(); i += 2)
    {
		insertIndex += 1;
        VElement& first = FirstChain[i];
        VElement& second = FirstChain[i + 1];

		compA +=1;
        if (*(first.value) >= *(second.value))
        {
			*(first.insertIndex) = insertIndex;
            first.Looser = &second;
            winners.push_back(first);
			loosers.push_back(second);
        }
        else
        {
            second.Looser = &first;
            winners.push_back(second);
			loosers.push_back(first);
        }
    }

    // Handle odd element
    if (FirstChain.size() % 2 != 0)
    {
        winners.push_back(FirstChain.back());
    }

    return winners;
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
		}
		std::cout << "Starting to back pedal, current res: " << res << std::endl;
        return res;
    }
	else
	{
		std::vector<VElement> loosers;
		loosers.reserve(FirstChain.size()/2);
		std::vector<VElement> winners = Pairing(FirstChain, loosers);
		std::cout << "After one recursive cycle: \n MainChain (that will keep getting sorted next times): " << winners << "Pending: (that we provide to the next cycle so it can compare its smallest against our smallest): " << loosers << std::endl;
		res = fordJohnson(winners, loosers);

	}
	(void) pending;
    return res;
}

std::vector <std::vector<int>::const_iterator> PmergeMe::reconstruct(std::vector<VElement> temp)
{
	std::vector<std::vector<int>::const_iterator> res;

    res.reserve(temp.size());

    for (std::vector<VElement>::const_iterator it = temp.begin();
         it != temp.end();
         ++it)
    {
        res.push_back(it->value);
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
    	element.insertIndex = &indexes[i];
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