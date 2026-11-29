
#pragma once

#include <iostream>
#include <queue>
#include <unordered_map>
#include <string>
#include "cacheEntry.hpp"

using namespace std;

class FIFOCache {
private:

   
    int capacity;

   
    queue<int> order;

    
    unordered_map<int, CacheEntry> cache;

   
    int hits;
    int misses;
    int evictions;

public:

   
    FIFOCache(int cap);

    
    string get(int key);
    void put(int key, string &value);

    
    void display() const;

  
    int getHits() const;
    int getMisses() const;
    int getEvictions() const;
};
