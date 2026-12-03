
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

    chrono::duration<double, milli> duration =
        end - start;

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

    cout << "Total time taken: "
         << executionTime << " ms\n";
}

// Manual workload generation
Workload manualWorkload() {

    Workload operations;

    int choice;
    int key;
    string value;

    while (true) {

        cout << "\nChoose the operation:\n";
        cout << "1. GET\n";
        cout << "2. PUT\n";
        cout << "3. Finish entering operations\n";

        if (!(cin >> choice)) {
            throw runtime_error("Invalid input.");
        }

        if (choice == 1) {

            cout << "Enter the key: ";

            if (!(cin >> key)) {
                throw runtime_error("Invalid key.");
            }

            operations.push_back({
                OperationType::GET,
                key,
                ""
            });
        }
        else if (choice == 2) {

            cout << "Enter the key and value: ";

            if (!(cin >> key >> value)) {
                throw runtime_error("Invalid entry.");
            }

            operations.push_back({
                OperationType::PUT,
                key,
                value
            });
        }
        else if (choice == 3) {

            break;
        }
        else {

            cout << "Invalid choice!\n";
        }
    }

    return operations;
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

        cout << "1. Manual input\n";
        cout << "2. Sequential workload\n";
        cout << "3. Repeated access workload\n";
        cout << "4. Locality of reference workload\n";
        cout << "5. Frequency-skewed workload\n";
        cout << "6. Random workload\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice) ||
            choice < 1 || choice > 6) {

            throw invalid_argument(
                "Invalid workload choice."
            );
        }

        Workload operations;

        WorkloadGenerator generator(42);

        string workloadName;

        if (choice == 1) {

            operations = manualWorkload();

            workloadName = "Manual";
        }
        else {

            cout << "Enter number of generated operations: ";

            if (!(cin >> count) || count <= 0) {

                throw invalid_argument(
                    "Invalid operation count."
                );
            }

            switch (choice) {

                case 2:
                    operations =
                        generator.sequential(
                            capacity, count
                        );

                    workloadName = "Sequential";
                    break;

                case 3:
                    operations =
                        generator.repeatedAccess(
                            capacity, count
                        );

                    workloadName = "Repeated Access";
                    break;

                case 4:
                    operations =
                        generator.localityOfReference(
                            capacity, count
                        );

                    workloadName = "Locality of Reference";
                    break;

                case 5:
                    operations =
                        generator.frequencySkewed(
                            capacity, count
                        );

                    workloadName = "Frequency-Skewed";
                    break;

                case 6:
                    operations =
                        generator.randomAccess(
                            capacity, count
                        );

                    workloadName = "Random";
                    break;
            }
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

        cout << "Cache capacity: "
             << capacity << "\n";

        cout << "Total operations: "
             << operations.size() << "\n";

        cout << "GET operations: "
             << getCount << "\n";

        cout << "PUT operations: "
             << putCount << "\n";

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
