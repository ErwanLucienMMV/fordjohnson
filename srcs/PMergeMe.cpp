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

std::vector<VElement> PmergeMe::Pairing(std::vector<VElement>& FirstChain)
{
    std::vector<VElement> winners;

    for (std::size_t i = 0; i + 1 < FirstChain.size(); i += 2)
    {
        VElement& first = FirstChain[i];
        VElement& second = FirstChain[i + 1];

        if (*(first.value) >= *(second.value))
        {
            first.Looser = &second;
            winners.push_back(first);
        }
        else
        {
            second.Looser = &first;
            winners.push_back(second);
        }
    }

    // Handle odd element
    if (FirstChain.size() % 2 != 0)
    {
        winners.push_back(FirstChain.back());
    }

    return winners;
}

std::vector <std::vector<int>::const_iterator> PmergeMe::fordJohnson(std::vector <VElement>& FirstChain, std::vector <VElement>& pending)
{
    std::vector <std::vector<int>::const_iterator> res;

	std::vector<VElement> winners = Pairing(FirstChain);
    if (pending.size() < 1)
    {
        return res;
    }
    return res;
}

std::vector <std::vector<int>::const_iterator> PmergeMe::fordJohnsonVrapper()
{
    std::vector <VElement> FirstChain;
    std::vector <VElement> EmptyChain;
    FirstChain.reserve(1000);
    std::vector <std::vector<int>::const_iterator> res = fordJohnson(FirstChain, EmptyChain);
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
	



    clock_t end = clock();

	double elapsed = static_cast<double>(end - start) / CLOCKS_PER_SEC;
	std::cout << "Sorted result: " << resVec << std::endl;
	std::cout << "Time to sort with vector: " << elapsed * 1000000 << " us" << std::endl;
	}
	//deque sorting
	{
	
	clock_t start = clock();
	

	clock_t end = clock();

	double elapsed = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    unsigned long numberofcomp = expectedComparisons(Vec.size());
	float percentdiff = ((double)compA / numberofcomp - 1) * 100;
	std::cout << "Time to sort with deque: " << elapsed * 1000000 << " us" << "\n" << resdeq << std::endl;
    std::cout << "Number of comparison: " << compA << " expected at best: " << numberofcomp << std::endl;
	std::cout << "Actual diff with best possible result: " << percentdiff << "%" <<std::endl;
	}
}