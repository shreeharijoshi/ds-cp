#include "BasicLRU.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

BasicLRU::BasicLRU(int capacity)
    : head(nullptr), tail(nullptr), capacity(capacity), hits(0),
      misses(0), evictions(0), size(0) {
    if (capacity <= 0) {
        throw std::invalid_argument("Cache capacity must be greater than zero.");
    }
}

BasicLRU::~BasicLRU() {
    CacheEntry* current = head;
    while (current != nullptr) {
        CacheEntry* next = current->next;
        delete current;
        current = next;
    }
}

CacheEntry* BasicLRU::search(int key) {
    CacheEntry* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void BasicLRU::insertFront(CacheEntry* entry) {
    if (entry == nullptr) {
        return;
    }

    entry->prev = nullptr;
    entry->next = head;
    if (head != nullptr) {
        head->prev = entry;
    } else {
        tail = entry;
    }
    head = entry;
    ++size;
}

void BasicLRU::moveToFront(CacheEntry* entry) {
    if (entry == nullptr || entry == head) {
        return;
    }

    if (entry == tail) {
        tail = entry->prev;
    }
    entry->prev->next = entry->next;
    if (entry->next != nullptr) {
        entry->next->prev = entry->prev;
    }

    entry->prev = nullptr;
    entry->next = head;
    head->prev = entry;
    head = entry;
}

void BasicLRU::evictLRU() {
    if (tail == nullptr) {
        return;
    }

    CacheEntry* removed = tail;
    tail = removed->prev;
    if (tail == nullptr) {
        head = nullptr;
    } else {
        tail->next = nullptr;
    }
    delete removed;
    --size;
    ++evictions;
}

std::string BasicLRU::get(int key) {
    CacheEntry* entry = search(key);
    if (entry == nullptr) {
        ++misses;
        return "null";
    }

    ++hits;
    moveToFront(entry);
    return entry->value;
}

void BasicLRU::put(int key, std::string& value) {
    CacheEntry* entry = search(key);
    if (entry != nullptr) {
        entry->value = value;
        moveToFront(entry);
        return;
    }

    if (size == capacity) {
        evictLRU();
    }
    insertFront(new CacheEntry(key, value));
}

void BasicLRU::display() const {
    std::cout << "Cache (MRU -> LRU):";
    CacheEntry* current = head;
    if (current == nullptr) {
        std::cout << " empty\n";
        return;
    }

    while (current != nullptr) {
        std::cout << " [" << current->key << ": " << current->value << "]";
        current = current->next;
        if (current != nullptr) {
            std::cout << " ->";
        }
    }
    std::cout << '\n';
}

void BasicLRU::showStats() const {
    const int accesses = hits + misses;
    const double hitRate = accesses == 0
        ? 0.0
        : static_cast<double>(hits) / accesses * 100.0;
    const double missRate = accesses == 0
        ? 0.0
        : static_cast<double>(misses) / accesses * 100.0;

    std::cout << "Total hits: " << hits << '\n'
              << "Total misses: " << misses << '\n'
              << "Total evictions: " << evictions << '\n'
              << std::fixed << std::setprecision(2)
              << "Hit rate: " << hitRate << "%\n"
              << "Miss rate: " << missRate << "%\n";
}
