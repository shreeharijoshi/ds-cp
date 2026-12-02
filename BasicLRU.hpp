#ifndef BASIC_LRU_H
#define BASIC_LRU_H

#include "cacheEntry.hpp"

#include <string>

class BasicLRU {
private:
    CacheEntry* head;
    CacheEntry* tail;
    int capacity;
    int hits;
    int misses;
    int evictions;
    int size;

    CacheEntry* search(int key);
    void insertFront(CacheEntry* entry);
    void moveToFront(CacheEntry* entry);
    void evictLRU();

public:
    explicit BasicLRU(int capacity);
    ~BasicLRU();

    BasicLRU(const BasicLRU&) = delete;
    BasicLRU& operator=(const BasicLRU&) = delete;

    std::string get(int key);
    void put(int key, std::string& value);
    void display() const;
    void showStats() const;
};

#endif
