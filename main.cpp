#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <stdexcept>

#include "LFUcache.hpp"
#include "FIFOCache.hpp"
#include "BasicLRU.hpp"
#include "OptimizedLRUCache.hpp"
#include "WorkloadGenerator.hpp"

using namespace std;

// Common benchmarking function
template <typename Cache>
double benchmark(
    Cache& cache,
    const Workload& operations) {
    auto start = chrono::steady_clock::now();

    for (const auto& op : operations) {
        if (op.type == OperationType::GET) {
            cache.get(op.key);
        }
        else {
            cache.put(op.key, op.value);
        }
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> duration =end - start;
    return duration.count();
}

// Common result display function
template <typename Cache>
void displayResults(
    const string& name,
    const Cache& cache,
    double executionTime) {
        cout << "\n" << name << " Cache:\n\n";
        cache.display();
        cout << "Total time taken: "<< executionTime << " ms\n";
}

int main() {
    try {
        int capacity;
        int count;
        int choice;

        cout << "\n";
        cout << "========== CACHE SIMULATOR ==========\n";

        cout << "Enter cache capacity: ";

        if (!(cin >> capacity) || capacity <= 0) {
            throw invalid_argument(
                "Invalid cache capacity."
            );
        }

        cout << "\nSelect workload type:\n\n";
        cout << "1. Sequential workload\n";
        cout << "2. Repeated access workload\n";
        cout << "3. Locality of reference workload\n";
        cout << "4. Frequency-skewed workload\n";
        cout << "5. Random workload\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice) || choice > 6) {
            throw invalid_argument(
                "Invalid workload choice."
            );
        }

        Workload operations;
        WorkloadGenerator generator(42);
        string workloadName;

        cout << "Enter number of generated operations: ";

        if (!(cin >> count) || count <= 0) {

            throw invalid_argument(
                "Invalid operation count."
            );
        }

        switch (choice) {
            case 1:
                operations =
                    generator.sequential(
                        capacity, count
                    );

                workloadName = "Sequential";
                break;

            case 2:
                operations =
                    generator.repeatedAccess(
                        capacity, count
                    );

                workloadName = "Repeated Access";
                break;

            case 3:
                operations =
                    generator.localityOfReference(
                        capacity, count
                    );

                workloadName = "Locality of Reference";
                break;

            case 4:
                operations =
                    generator.frequencySkewed(
                        capacity, count
                    );

                workloadName = "Frequency-Skewed";
                break;

            case 5:
                operations =
                    generator.randomAccess(
                        capacity, count
                    );

                workloadName = "Random";
                break;
        }

        // Create fresh cache instances
        FIFOCache FIFO(capacity);
        BasicLRUCache BLRU(capacity);
        OptimizedLRUCache OLRU(capacity);
        LFUCache LFU(capacity);

        // Execute the same workload on every cache
        double fifoTime = benchmark(FIFO, operations);
        double blruTime = benchmark(BLRU, operations);
        double olruTime = benchmark(OLRU, operations);
        double lfuTime = benchmark(LFU, operations);

        // Count workload operations
        long long getCount = 0;
        long long putCount = 0;

        for (const auto& op : operations) {
            if (op.type == OperationType::GET) {
                getCount++;
            }
            else {
                putCount++;
            }
        }

        cout << "\n";
        cout << "========== WORKLOAD DETAILS ==========\n";
        cout << "Workload: " << workloadName << "\n";
        cout << "Cache capacity: "<< capacity << "\n";
        cout << "Total operations: "<< operations.size() << "\n";
        cout << "GET operations: "<< getCount << "\n";
        cout << "PUT operations: "<< putCount << "\n";

        cout << "\n";
        cout << "========== PERFORMANCE RESULTS ==========\n";

        cout << fixed << setprecision(6);
        displayResults("FIFO", FIFO, fifoTime);
        displayResults("LFU", LFU, lfuTime);
        displayResults("Basic LRU", BLRU, blruTime);
        displayResults("Optimized LRU", OLRU, olruTime);
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
