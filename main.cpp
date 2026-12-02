#include "BasicLRU.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

bool check(bool condition, const char* message) {
    std::cout << (condition ? "PASS: " : "FAIL: ") << message << '\n';
    return condition;
}

std::string captureDisplay(const BasicLRUCache& cache) {
    std::ostringstream output;
    std::streambuf* previousBuffer = std::cout.rdbuf(output.rdbuf());
    cache.display();
    std::cout.rdbuf(previousBuffer);
    return output.str();
}

std::string captureStats(const BasicLRUCache& cache) {
    std::ostringstream output;
    std::streambuf* previousBuffer = std::cout.rdbuf(output.rdbuf());
    const std::ios::fmtflags previousFlags = std::cout.flags();
    const std::streamsize previousPrecision = std::cout.precision();
    cache.showStats();
    std::cout.rdbuf(previousBuffer);
    std::cout.flags(previousFlags);
    std::cout.precision(previousPrecision);
    return output.str();
}

int main() {
    bool passed = true;

    passed = check(!std::is_copy_constructible<BasicLRUCache>::value,
                   "BasicLRUCache cannot be copied.") && passed;
    passed = check(!std::is_copy_assignable<BasicLRUCache>::value,
                   "BasicLRUCache cannot be copy-assigned.") && passed;

    using PutSignature = void (BasicLRUCache::*)(int, const std::string&);
    passed = check(std::is_same<decltype(&BasicLRUCache::put), PutSignature>::value,
                   "PUT accepts a const string reference.") && passed;

    BasicLRUCache cache(3);
    std::string one = "one";
    std::string two = "two";
    std::string three = "three";
    std::string four = "four";
    cache.put(1, one);
    cache.put(2, two);
    cache.put(3, three);
    passed = check(cache.get(1) == "one", "Get returns an existing value.") && passed;
    cache.put(4, four);
    cache.display();
    passed = check(cache.get(2) == "null", "A full cache evicts the LRU entry.") && passed;
    passed = check(cache.get(4) == "four", "The new entry can be retrieved.") && passed;
    passed = check(cache.get(3) == "three", "An entry not evicted remains available.") && passed;
    cache.display();
    cache.showStats();

    BasicLRUCache updateTest(2);
    std::string oldValue = "old";
    std::string newValue = "new";
    std::string newestValue = "newest";
    updateTest.put(5, oldValue);
    updateTest.put(5, newValue);
    updateTest.put(5, newestValue);
    passed = check(updateTest.get(5) == "newest", "Repeated updates replace the value.") && passed;
    passed = check(captureStats(updateTest) ==
                       "Total hits: 1\n"
                       "Total misses: 0\n"
                       "Total evictions: 0\n"
                       "Hit rate: 1.00\n"
                       "Miss rate: 0.00\n",
                   "Updates do not change GET statistics.") && passed;

    BasicLRUCache updateRecencyTest(2);
    std::string recencyOne = "one";
    std::string recencyTwo = "two";
    std::string recencyOneUpdated = "one updated";
    std::string recencyThree = "three";
    updateRecencyTest.put(1, recencyOne);
    updateRecencyTest.put(2, recencyTwo);
    updateRecencyTest.put(1, recencyOneUpdated);
    passed = check(captureDisplay(updateRecencyTest) ==
                       "Cache (MRU -> LRU): [2: two] -> [1: one updated]\n",
                   "Updating a value preserves recency.") && passed;
    passed = check(updateRecencyTest.getHits() == 0 &&
                       updateRecencyTest.getMisses() == 0 &&
                       updateRecencyTest.getEvictions() == 0,
                   "PUT updates do not change request or eviction counters.") && passed;
    updateRecencyTest.put(3, recencyThree);
    passed = check(updateRecencyTest.get(1) == "null",
                   "An updated LRU entry remains the next eviction.") && passed;
    passed = check(updateRecencyTest.get(2) == "two",
                   "The non-updated entry remains in the cache.") && passed;

    BasicLRUCache recencyTest(2);
    std::string first = "first";
    std::string second = "second";
    std::string third = "third";
    recencyTest.put(1, first);
    recencyTest.put(2, second);
    passed = check(recencyTest.get(1) == "first", "Access succeeds before the eviction test.") && passed;
    recencyTest.put(3, third);
    recencyTest.display();
    passed = check(recencyTest.get(2) == "null", "Access moves an entry to MRU before eviction.") && passed;

    BasicLRUCache oneEntry(1);
    std::string seven = "seven";
    std::string eight = "eight";
    std::string updatedEight = "updated eight";
    oneEntry.put(7, seven);
    passed = check(oneEntry.get(7) == "seven", "Capacity one stores an entry.") && passed;
    oneEntry.put(8, eight);
    passed = check(oneEntry.get(7) == "null", "Capacity one evicts its old entry.") && passed;
    oneEntry.put(8, updatedEight);
    passed = check(oneEntry.get(8) == "updated eight", "Capacity one supports updates.") && passed;
    oneEntry.display();

    BasicLRUCache emptyTest(2);
    passed = check(emptyTest.get(99) == "null", "An empty cache reports a miss.") && passed;
    emptyTest.display();
    emptyTest.showStats();

    BasicLRUCache orderTest(3);
    std::string orderOne = "one";
    std::string orderTwo = "two";
    std::string orderThree = "three";
    std::string orderFour = "four";
    orderTest.put(1, orderOne);
    orderTest.put(2, orderTwo);
    orderTest.put(3, orderThree);
    passed = check(captureDisplay(orderTest) ==
                       "Cache (MRU -> LRU): [3: three] -> [2: two] -> [1: one]\n",
                   "Insertion sets the MRU and LRU order.") && passed;
    passed = check(orderTest.get(3) == "three",
                   "Getting the head entry succeeds.") && passed;
    passed = check(captureDisplay(orderTest) ==
                       "Cache (MRU -> LRU): [3: three] -> [2: two] -> [1: one]\n",
                   "Getting the head keeps it at MRU.") && passed;
    passed = check(orderTest.get(2) == "two",
                   "Getting a middle entry succeeds.") && passed;
    passed = check(captureDisplay(orderTest) ==
                       "Cache (MRU -> LRU): [2: two] -> [3: three] -> [1: one]\n",
                   "Getting a middle entry moves it to MRU.") && passed;
    passed = check(orderTest.get(1) == "one",
                   "Getting the tail entry succeeds.") && passed;
    passed = check(captureDisplay(orderTest) ==
                       "Cache (MRU -> LRU): [1: one] -> [2: two] -> [3: three]\n",
                   "Getting the tail moves it to MRU.") && passed;
    orderTest.put(4, orderFour);
    passed = check(captureDisplay(orderTest) ==
                       "Cache (MRU -> LRU): [4: four] -> [1: one] -> [2: two]\n",
                   "A full cache inserts at MRU and evicts LRU.") && passed;
    passed = check(orderTest.get(3) == "null",
                   "The least-recently-used entry was evicted.") && passed;
    passed = check(captureStats(orderTest) ==
                       "Total hits: 3\n"
                       "Total misses: 1\n"
                       "Total evictions: 1\n"
                       "Hit rate: 0.75\n"
                       "Miss rate: 0.25\n",
                   "Statistics match the cache operations.") && passed;

    passed = check(orderTest.getHits() == 3 &&
                       orderTest.getMisses() == 1 &&
                       orderTest.getEvictions() == 1,
                   "Statistics getters return the correct counts.") && passed;
    passed = check(orderTest.getHitRate() == 0.75 &&
                       orderTest.getMissRate() == 0.25,
                   "Statistics getters return ratios from zero to one.") && passed;

    BasicLRUCache noGetsTest(2);
    passed = check(noGetsTest.getHits() == 0 &&
                       noGetsTest.getMisses() == 0 &&
                       noGetsTest.getEvictions() == 0,
                   "Empty-cache statistics start at zero.") && passed;
    passed = check(noGetsTest.getHitRate() == 0.0 &&
                       noGetsTest.getMissRate() == 0.0,
                   "Rates are zero when there are no GET requests.") && passed;
    passed = check(captureStats(noGetsTest) ==
                       "Total hits: 0\n"
                       "Total misses: 0\n"
                       "Total evictions: 0\n"
                       "Hit rate: 0.00\n"
                       "Miss rate: 0.00\n",
                   "Statistics handle zero GET operations.") && passed;

    BasicLRUCache repeatedEvictionTest(2);
    std::string five = "five";
    std::string six = "six";
    std::string nine = "nine";
    std::string ten = "ten";
    repeatedEvictionTest.put(5, five);
    repeatedEvictionTest.put(6, six);
    repeatedEvictionTest.put(9, nine);
    repeatedEvictionTest.put(10, ten);
    passed = check(captureDisplay(repeatedEvictionTest) ==
                       "Cache (MRU -> LRU): [10: ten] -> [9: nine]\n",
                   "Repeated insertions keep the newest entries in order.") && passed;
    passed = check(repeatedEvictionTest.get(5) == "null",
                   "The first old entry was evicted.") && passed;
    passed = check(repeatedEvictionTest.get(6) == "null",
                   "The second old entry was evicted.") && passed;
    passed = check(repeatedEvictionTest.get(9) == "nine",
                   "The first new entry remains available.") && passed;
    passed = check(repeatedEvictionTest.get(10) == "ten",
                   "The newest entry remains available.") && passed;
    passed = check(captureStats(repeatedEvictionTest) ==
                       "Total hits: 2\n"
                       "Total misses: 2\n"
                       "Total evictions: 2\n"
                       "Hit rate: 0.50\n"
                       "Miss rate: 0.50\n",
                   "Repeated-eviction statistics are correct.") && passed;
    passed = check(repeatedEvictionTest.getHits() == 2 &&
                       repeatedEvictionTest.getMisses() == 2 &&
                       repeatedEvictionTest.getEvictions() == 2,
                   "Repeated operations update all statistics getters.") && passed;

    try {
        BasicLRUCache invalid(0);
        (void)invalid;
        passed = check(false, "Zero capacity must be rejected.") && passed;
    } catch (const std::invalid_argument&) {
        passed = check(true, "Zero capacity is rejected.") && passed;
    }

    try {
        BasicLRUCache invalid(-1);
        (void)invalid;
        passed = check(false, "Negative capacity is rejected.") && passed;
    } catch (const std::invalid_argument&) {
        passed = check(true, "Negative capacity is rejected.") && passed;
    }

    std::cout << (passed ? "All tests passed.\n" : "Some tests failed.\n");
    return passed ? 0 : 1;
}
