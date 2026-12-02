// Header file for LFU cache implementation

#include<unordered_map>
#include"cacheEntry.hpp"
using namespace std;

struct freqList{
    CacheEntry *head = nullptr;
    CacheEntry *tail = nullptr;
};

class LFUCache{
    private:
    int capacity;
    unordered_map<int, CacheEntry *> keyMap;
    unordered_map<int, freqList> freqMap;
    int minFreq;
    long long hits;
    long long misses;
    long long evictions;

    void insert(CacheEntry *c, freqList &f);
    void remove(CacheEntry *c, freqList &f);
    void increaseFreq(CacheEntry *c);
    void evict();

    public:
    LFUCache(int n);
    string get(int k);
    void put(int k, const string &v);
    void display() const;

    long long getHits() const;
    long long getMisses() const;
    long long getEvictions() const;
    double getHitRate() const;
    double getMissRate() const;
    ~LFUCache();
};