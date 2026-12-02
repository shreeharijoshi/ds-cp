// Implementation of LFU cache with FIFO tie breaking

#include<unordered_map>
#include<string>
#include<stdexcept>
#include"cacheEntry.hpp"
#include"LFUcache.hpp"
using namespace std;

void LFUCache::insert(CacheEntry *c, freqList &f){
    c->next = nullptr;
    c->prev = f.tail;
    if(f.head == nullptr){
        f.head = f.tail = c;
    }
    else{
        f.tail->next = c;
        f.tail = c;
    }
}

void LFUCache::remove(CacheEntry *c, freqList &f){
    if (c->prev != nullptr){
        c->prev->next = c->next;
    }
    else{
        f.head = c->next;
    }
    if (c->next != nullptr){
        c->next->prev = c->prev;
    }
    else{
        f.tail = c->prev;
    }
    c->prev = nullptr;
    c->next = nullptr;
}

void LFUCache::increaseFreq(CacheEntry *c){
    auto it = freqMap.find(c->frequency);
    remove(c, it->second);
    if(it->second.head == nullptr){
        freqMap.erase(it);
        if(minFreq == c->frequency){
            minFreq++;
        }
    }
    c->frequency++;
    insert(c, freqMap[c->frequency]);
}

void LFUCache::evict() {
    auto rm = freqMap.find(minFreq);
    CacheEntry *victim = rm->second.head;
    remove(victim, rm->second);
    keyMap.erase(victim->key);
    if (rm->second.head == nullptr) {
        freqMap.erase(rm);
    }
    delete victim;
    evictions++;
}

LFUCache::LFUCache(int n){
    capacity = n;
    minFreq = 0;
    hits = 0;
    misses = 0;
    evictions = 0;
    if(capacity <= 0){
        throw invalid_argument("Cache capacity must be greater than 0");
    }
}

string LFUCache::get(int k){
    auto it = keyMap.find(k);
    if(it != keyMap.end()){ //found
        CacheEntry *c = it->second;
        string result = c->value;
        increaseFreq(c);
        hits++;
        return result;
    }
    else{
        misses++;
        return "null";
    }
}

void LFUCache::put(int k, const string &v){
    auto it = keyMap.find(k);
    if(it != keyMap.end()){ //found
        it->second->value = v;
        return;
    }
    if(keyMap.size() >= capacity){
        evict();
    }
    CacheEntry* c = new CacheEntry(k, v);
    c->frequency = 1;
    keyMap[k] = c;
    insert(c, freqMap[1]);
    minFreq = 1;
}

void LFUCache::display() const {
    cout << "\n--- LFU Cache Contents ---\n";

    if (keyMap.empty()) {
        cout << "Cache is empty.\n";
        return;
    }

    for (const auto &entry : freqMap) {
        cout << "Frequency: " << entry.first << "\n";

        CacheEntry *c = entry.second.head;

        while (c != nullptr) {
            cout << "[Key: " << c->key
                 << ", Value: " << c->value
                 << "] ";

            c = c->next;
        }

        cout << "\n";
    }

    cout << "Minimum frequency: " << minFreq << "\n";
}

long long LFUCache::getHits() const {
    return hits;
}

long long LFUCache::getMisses() const {
    return misses;
}

long long LFUCache::getEvictions() const {
    return evictions;
}

double LFUCache::getHitRate() const {
    if (hits + misses == 0) {
        return 0.0;
    }

    return static_cast<double>(hits)/(hits + misses);
}

double LFUCache::getMissRate() const {
    if (hits + misses == 0) {
        return 0.0;
    }

    return static_cast<double>(misses)/(hits + misses);
}

LFUCache::~LFUCache(){
    for (auto &entry : keyMap) {
        delete entry.second;
    }
}