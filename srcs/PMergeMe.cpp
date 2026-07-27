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

std::vector<std::size_t> PmergeMe::jacobsthalOrder(std::size_t size)
{
    std::vector<std::size_t> order;

    if (size == 0)
        return order;
    order.push_back(0);
	
    std::vector<std::size_t> jacob;

    jacob.push_back(1);
    jacob.push_back(3);

    while (jacob.back() < size)
    {
        std::size_t n = jacob.size();
        jacob.push_back(jacob[n - 1] + 2 * jacob[n - 2]);
    }


    std::size_t previous = 1;

    for (std::size_t i = 1; i < jacob.size(); ++i)
    {
        std::size_t current = jacob[i];

        if (current > size)
            current = size;

        // insérer en descendant dans le groupe
        for (std::size_t j = current; j > previous; --j)
        {
            order.push_back(j - 1);
        }

        previous = current;

        if (previous == size)
            break;
    }

	//les elements qui disparaissaient
    for (std::size_t i = 0; i < size; ++i)
    {
        bool found = false;

        for (std::size_t j = 0; j < order.size(); ++j)
        {
            if (order[j] == i)
            {
                found = true;
                break;
            }
        }

        if (!found)
            order.push_back(i);
    }


    return order;
}

bool compareValue(VElement* a, VElement* b)
{
    compA +=1;
    return *(a->value) < *(b->value);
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