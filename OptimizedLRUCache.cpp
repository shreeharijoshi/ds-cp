#include "OptimizedLRUCache.hpp"

#include <memory>
#include <stdexcept>

void OptimizedLRUCache::addToHead(CacheEntry* entry) {
    entry->prev = head;
    entry->next = head->next;
    head->next->prev = entry;
    head->next = entry;
}

void OptimizedLRUCache::removeNode(CacheEntry* entry) {
    entry->prev->next = entry->next;
    entry->next->prev = entry->prev;
    entry->prev = nullptr;
    entry->next = nullptr;
}

void OptimizedLRUCache::moveToHead(CacheEntry* entry) {
    removeNode(entry);
    addToHead(entry);
}

void OptimizedLRUCache::evictLRU() {
    CacheEntry* entry = tail->prev;
    if (entry == head) {
        return;
    }

    removeNode(entry);
    cacheMap.erase(entry->key);
    delete entry;
    evictions++;
}

OptimizedLRUCache::OptimizedLRUCache(int n)
    : capacity(n),
      head(nullptr),
      tail(nullptr),
      hits(0),
      misses(0),
      evictions(0) {
    if (capacity <= 0) {
        throw std::invalid_argument("Cache capacity must be greater than zero.");
    }

    std::unique_ptr<CacheEntry> newHead(new CacheEntry(-1, ""));
    std::unique_ptr<CacheEntry> newTail(new CacheEntry(-1, ""));
    newHead->next = newTail.get();
    newTail->prev = newHead.get();
    head = newHead.release();
    tail = newTail.release();
}

OptimizedLRUCache::~OptimizedLRUCache() {
    cacheMap.clear();
    CacheEntry* entry = head;
    head = nullptr;
    tail = nullptr;
    while (entry != nullptr) {
        CacheEntry* next = entry->next;
        if (next != nullptr) {
            next->prev = nullptr;
        }
        delete entry;
        entry = next;
    }
}

std::string OptimizedLRUCache::get(int key) {
    auto it = cacheMap.find(key);
    if (it == cacheMap.end()) {
        misses++;
        return "null";
    }

    CacheEntry* entry = it->second;
    hits++;
    moveToHead(entry);
    return entry->value;
}

void OptimizedLRUCache::put(int key, const std::string& value) {
    auto it = cacheMap.find(key);
    if (it != cacheMap.end()) {
        CacheEntry* entry = it->second;
        entry->value = value;
        return;
    }

    if (capacity == 0) {
        return;
    }

    std::unique_ptr<CacheEntry> entry(new CacheEntry(key, value));
    if (cacheMap.size() >= static_cast<size_t>(capacity)) {
        evictLRU();
    }

    if (!cacheMap.emplace(key, entry.get()).second) {
        return;
    }
    addToHead(entry.get());
    entry.release();
}

void OptimizedLRUCache::display() const {
    cout<<"Number of hits: "<<getHits()<<"\n";
    cout<<"Number of misses: "<<getMisses()<<"\n";
    cout<<"Number of evictions: "<<getEvictions()<<"\n";
    cout<<"Hit rate: "<<getHitRate()<<"\n";
    cout<<"Miss rate: "<<getMissRate()<<"\n";
}

long long OptimizedLRUCache::getHits() const {
    return hits;
}

long long OptimizedLRUCache::getMisses() const {
    return misses;
}

long long OptimizedLRUCache::getEvictions() const {
    return evictions;
}

double OptimizedLRUCache::getHitRate() const {
    const long double requests =
        static_cast<long double>(hits) + static_cast<long double>(misses);
    if (requests == 0) {
        return 0.0;
    }
    return static_cast<double>(static_cast<long double>(hits) / requests);
}

double OptimizedLRUCache::getMissRate() const {
    const long double requests =
        static_cast<long double>(hits) + static_cast<long double>(misses);
    if (requests == 0) {
        return 0.0;
    }
    return static_cast<double>(static_cast<long double>(misses) / requests);
}
