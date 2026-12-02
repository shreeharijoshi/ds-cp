#ifndef BASIC_LRU_H
#define BASIC_LRU_H

#include "cacheEntry.hpp"

#include <string>

class BasicLRUCache {
private:
    CacheEntry* head;
    CacheEntry* tail;
    int capacity;
    long long hits;
    long long misses;
    long long evictions;
    int size;

    CacheEntry* search(int key);
    void insertFront(CacheEntry* entry);
    void moveToFront(CacheEntry* entry);
    void evictLRU();

public:
    explicit BasicLRUCache(int capacity);
    ~BasicLRUCache();

    BasicLRUCache(const BasicLRUCache&) = delete;
    BasicLRUCache& operator=(const BasicLRUCache&) = delete;

    std::string get(int key);
    void put(int key, const std::string& value);
    void display() const;
    void showStats() const;

    long long getHits() const;
    long long getMisses() const;
    long long getEvictions() const;
    double getHitRate() const;
    double getMissRate() const;
};

#endif
