#pragma once

#include <vector>
#include <string>
#include <random>

enum class OperationType {
    GET,
    PUT
};

struct Operation {
    OperationType type;
    int key;
    std::string value;
};

using Workload = std::vector<Operation>;

class WorkloadGenerator {
private:
    std::mt19937 rng;

    int randomInt(int low, int high);

    void initializeCache(
        Workload& operations,
        int capacity
    );

    void addOperation(
        Workload& operations,
        int key
    );

public:
    explicit WorkloadGenerator(unsigned int seed = 42);

    Workload sequential(int capacity, int count);

    Workload repeatedAccess(int capacity, int count);

    Workload localityOfReference(int capacity, int count);

    Workload frequencySkewed(int capacity, int count);

    Workload randomAccess(int capacity, int count);
};
