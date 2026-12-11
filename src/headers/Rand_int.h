#ifndef RAND_INT_H
#define RAND_INT_H

#include <random>

class Rand_int 
{
    // Unsigned int so it doesn't use negatives in seed potentially.
    public:
        Rand_int(int low, int high) :dist{low,high} { } 
        int operator()() { return dist(re); }
        void seed(unsigned s) { re.seed(s); }
    private:
        std::default_random_engine re;
        std::uniform_int_distribution<> dist;
};

#endif
