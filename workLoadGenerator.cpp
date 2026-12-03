
#include "WorkloadGenerator.hpp"

#include <algorithm>
#include <stdexcept>
#include <limits>

using namespace std;

// Constructor
WorkloadGenerator::WorkloadGenerator(unsigned int seed)
    : rng(seed) {}

// Generate a random integer in the given range
int WorkloadGenerator::randomInt(int low, int high) {
    uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

// Populate the cache before generating the workload
void WorkloadGenerator::initializeCache(
    Workload& operations,
    int capacity) {

    for (int key = 1; key <= capacity; key++) {
        operations.push_back({
            OperationType::PUT,
            key,
            "Value_" + to_string(key)
        });
    }
}

// Generate either a GET or a PUT operation
void WorkloadGenerator::addOperation(
    Workload& operations,
    int key) {

    int choice = randomInt(1, 100);

    if (choice <= 80) {
        operations.push_back({
            OperationType::GET,
            key,
            ""
        });
    }
    else {
        operations.push_back({
            OperationType::PUT,
            key,
            "Value_" + to_string(key)
        });
    }
}

// Validate workload parameters
static void validateParameters(int capacity, int count) {
    if (capacity <= 0 ||
        capacity > numeric_limits<int>::max() / 4 ||
        count <= 0) {

        throw invalid_argument(
            "Invalid cache capacity or operation count."
        );
    }
}

Workload WorkloadGenerator::sequential(
    int capacity,
    int count) {

    validateParameters(capacity, count);

    Workload operations;

    initializeCache(operations, capacity);

    int keyRange = capacity * 4;

    for (int i = 0; i < count; i++) {

        int key = (i % keyRange) + 1;

        addOperation(operations, key);
    }

    return operations;
}

Workload WorkloadGenerator::repeatedAccess(
    int capacity,
    int count) {

    validateParameters(capacity, count);

    Workload operations;

    initializeCache(operations, capacity);

    int hotSetSize = max(1, capacity / 5);

    for (int i = 0; i < count; i++) {

        int key = (i % hotSetSize) + 1;

        addOperation(operations, key);
    }

    return operations;
}

Workload WorkloadGenerator::localityOfReference(
    int capacity,
    int count) {

    validateParameters(capacity, count);

    Workload operations;

    initializeCache(operations, capacity);

    int groupSize = max(1, capacity / 2);

    int numberOfGroups = 4;

    int phaseLength = max(100, capacity * 4);

    for (int i = 0; i < count; i++) {

        int currentGroup =
            (i / phaseLength) % numberOfGroups;

        int startKey =
            currentGroup * groupSize + 1;

        int endKey =
            startKey + groupSize - 1;

        int key = randomInt(startKey, endKey);

        addOperation(operations, key);
    }

    return operations;
}

Workload WorkloadGenerator::frequencySkewed(
    int capacity,
    int count) {

    validateParameters(capacity, count);

    Workload operations;

    initializeCache(operations, capacity);

    int keyRange = capacity * 4;

    vector<double> weights;

    for (int key = 1; key <= keyRange; key++) {

        weights.push_back(1.0 / key);
    }

    discrete_distribution<int> distribution(
        weights.begin(),
        weights.end()
    );

    for (int i = 0; i < count; i++) {

        int key = distribution(rng) + 1;

        addOperation(operations, key);
    }

    return operations;
}

Workload WorkloadGenerator::randomAccess(
    int capacity,
    int count) {

    validateParameters(capacity, count);

    Workload operations;

    initializeCache(operations, capacity);

    int keyRange = capacity * 4;

    for (int i = 0; i < count; i++) {

        int key = randomInt(1, keyRange);

        addOperation(operations, key);
    }

    return operations;
}
