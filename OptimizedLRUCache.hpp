#pragma once

#include "cacheEntry.hpp"

#include <string>
#include <unordered_map>

class OptimizedLRUCache {
private:
    int capacity;
    std::unordered_map<int, CacheEntry*> cacheMap;
    CacheEntry* head;
    CacheEntry* tail;
    long long hits;
    long long misses;
    long long evictions;

    void addToHead(CacheEntry* entry);
    void removeNode(CacheEntry* entry);
    void moveToHead(CacheEntry* entry);
    void evictLRU();

public:
    explicit OptimizedLRUCache(int capacity);
    ~OptimizedLRUCache();

    OptimizedLRUCache(const OptimizedLRUCache&) = delete;
    OptimizedLRUCache& operator=(const OptimizedLRUCache&) = delete;

    std::string get(int key);
    void put(int key, const std::string& value);
    void display() const;

    long long getHits() const;
    long long getMisses() const;
    long long getEvictions() const;
    double getHitRate() const;
    double getMissRate() const;
};
