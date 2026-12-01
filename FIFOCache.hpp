
#pragma once

#include <queue>
#include <unordered_map>
#include <string>
#include "cacheEntry.hpp"

class FIFOCache {
private:

    int capacity;

    std::queue<int> order;

    std::unordered_map<int, CacheEntry> cache;

    long long hits;
    long long misses;
    long long evictions;

public:

    explicit FIFOCache(int cap);

    std::string get(int key);
    void put(int key, const std::string& value);

    void display() const;

    long long getHits() const;
    long long getMisses() const;
    long long getEvictions() const;

    double getHitRate() const;
    double getMissRate() const;
};
