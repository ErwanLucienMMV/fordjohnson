#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <list>
#include <vector>
#include <iostream>
#include <deque>
#include <algorithm>

struct VElement
{
    std::vector<int>::const_iterator value;
	int *insertIndex;
	VElement *Looser;
	std::vector<std::size_t> looserIndexes;
};

struct QElement
{
	std::deque<int>::const_iterator value;
	QElement* winner;
	QElement* looser;
    std::deque<QElement*> defeated;
} ;

class PmergeMe {
public:
    PmergeMe();
    PmergeMe(const std::vector<int>& vec, const std::deque<int>& lis);
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void sort();

private:

    const std::vector<int> Vec;
	std::vector<int> indexes;
    const std::deque<int> deq;
	std::deque<int> Qindexes;
    std::vector<int> resVec;
    std::deque<int> resdeq;

    //bordel du tri
	std::vector<VElement> Pairing(std::vector<VElement>& FirstChain, std::vector<VElement>& loosers);
	std::vector<VElement> fordJohnson(std::vector <VElement>& FirstChain, std::vector <VElement>& pending);
	std::vector <std::vector<int>::const_iterator> reconstruct(std::vector<VElement>& temp);
    std::vector <std::vector<int>::const_iterator> fordJohnsonVrapper();
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec)
{
    for (typename std::vector<T>::const_iterator it = vec.begin();
         it != vec.end();
         ++it)
    {
        if (it != vec.begin())
            os << " ";

        os << *it;
    }
	os << "\nNombre d'elements: " << vec.size();
    return os;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::deque<T>& vec)
{
    for (typename std::deque<T>::const_iterator it = vec.begin();
         it != vec.end();
         ++it)
    {
        if (it != vec.begin())
            os << " ";

        os << *it;
    }
	os << "\nNombre d'elements: " << vec.size();
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const std::vector<VElement>& vec)
{
    for (std::vector<VElement>::const_iterator it = vec.begin();
         it != vec.end();
         ++it)
    {
        if (it != vec.begin())
            os << " ";

        os << *(it->value);

        if (it->insertIndex != NULL)
            os << "Index: " << *(it->insertIndex) << " | ";
    }

    return os;
}

inline std::ostream& operator<<(std::ostream& os,
                                const std::vector<std::vector<int>::const_iterator>& vec)
{
    for (std::vector<std::vector<int>::const_iterator>::const_iterator it = vec.begin();
         it != vec.end();
         ++it)
    {
        if (it != vec.begin())
            os << " ";

        os << **it;
    }

    return os;
}

#endif
