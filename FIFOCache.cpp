
#include "FIFOCache.hpp"

#include <iostream>
#include <stdexcept>
#include <cstddef>

// Constructor
FIFOCache::FIFOCache(int cap)
    : capacity(cap), hits(0), misses(0), evictions(0) {

    if (capacity <= 0) {
        throw std::invalid_argument(
            "Cache capacity must be greater than zero."
        );
    }
}

// GET operation
std::string FIFOCache::get(int key) {

    auto it = cache.find(key);

    if (it != cache.end()) {
        hits++;
        return it->second.value;
    }

    misses++;
    return "null";
}

// PUT operation
void FIFOCache::put(int key, const std::string& value) {

    auto it = cache.find(key);

    // Update existing value without changing FIFO order
    if (it != cache.end()) {
        it->second.value = value;
        return;
    }

    // Remove oldest entry if cache is full
    if (cache.size() >= static_cast<std::size_t>(capacity)) {

        int oldestKey = order.front();
        order.pop();

        cache.erase(oldestKey);
        evictions++;
    }

    // Insert new entry
    order.push(key);
    cache.emplace(key, CacheEntry(key, value));
}

// Display cache contents
void FIFOCache::display() const {

    std::cout << "\n--- FIFO Cache Contents ---\n";

    std::queue<int> temp = order;

    if (temp.empty()) {
        std::cout << "Cache is empty.\n";
        return;
    }

    while (!temp.empty()) {

        int key = temp.front();

        std::cout << "Key: " << key
                  << " | Value: " << cache.at(key).value
                  << std::endl;

        temp.pop();
    }
}

// Statistics getters
long long FIFOCache::getHits() const {
    return hits;
}

long long FIFOCache::getMisses() const {
    return misses;
}

long long FIFOCache::getEvictions() const {
    return evictions;
}

// Hit rate
double FIFOCache::getHitRate() const {

    long long totalRequests = hits + misses;

    if (totalRequests == 0) {
        return 0.0;
    }

    return static_cast<double>(hits) / totalRequests;
}

// Miss rate
double FIFOCache::getMissRate() const {

    long long totalRequests = hits + misses;

    if (totalRequests == 0) {
        return 0.0;
    }

    return static_cast<double>(misses) / totalRequests;
}
