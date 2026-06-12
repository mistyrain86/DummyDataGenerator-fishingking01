#pragma once
#include <vector>
#include <random>
#include "../Model/Sample.h"

class SampleGenerator {
public:
    explicit SampleGenerator(unsigned int seed = 42);

    // count 개의 Sample 을 무작위로 생성
    std::vector<Sample> generate(int count);

private:
    std::mt19937 rng_;

    std::string makeName(int index);
    std::string makeTimestamp(int daysAgo);
};
