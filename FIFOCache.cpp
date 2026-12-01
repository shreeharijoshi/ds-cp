#include "FIFOCache.hpp"

FIFOCache::FIFOCache(int cap) {
    capacity = cap;
    hits = 0;
    misses = 0;
    evictions = 0;
}


string FIFOCache::get(int key) {

    
    auto it = cache.find(key);

   
    if (it != cache.end()) {
        hits++;
        return it->second.value;
    }

   
    misses++;
    return "";
}


void FIFOCache::put(int key, string &value) {

    
    if (capacity <= 0) {
        return;
    }

    
    auto it = cache.find(key);

    
    if (it != cache.end()) {
        it->second.value = value;
        return;
    }

    
    if (cache.size() >= capacity) {

        int oldestKey = order.front();

        order.pop();

        cache.erase(oldestKey);

        evictions++;
    }

    
    order.push(key);

   
    cache.emplace(key, CacheEntry(key, value));
}


void FIFOCache::display() const {
    cout << "\n--- FIFO Cache Contents ---\n";

   
    queue<int> temp = order;

    
    if (temp.empty()) {
        cout << "Cache is empty.\n";
        return;
    }

    
    while (!temp.empty()) {
        int key = temp.front();

        cout << "Key: " << key
             << " | Value: " << cache.at(key).value << endl;

        temp.pop();
    }
}


int FIFOCache::getHits() const {
    return hits;
}

int FIFOCache::getMisses() const {
    return misses;
}


int FIFOCache::getEvictions() const {
    return evictions;
}
