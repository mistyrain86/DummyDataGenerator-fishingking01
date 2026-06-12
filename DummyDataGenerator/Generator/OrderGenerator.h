#pragma once
#include <vector>
#include <random>
#include "../Model/Order.h"
#include "../Model/Sample.h"

class OrderGenerator {
public:
    explicit OrderGenerator(unsigned int seed = 1234);

    // count 개의 Order 를 samples 를 참조해 무작위로 생성
    std::vector<Order> generate(int count, const std::vector<Sample>& samples);

private:
    std::mt19937 rng_;

    std::string makeTimestamp(int daysAgo);
};
