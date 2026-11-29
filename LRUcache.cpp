// Implementation of an LRU cache using a hash map and doubly linked list.
// The front of the list is most recently used; the back is least recently used.

#include<iostream>
#include<memory>
#include<unordered_map>
#include"cacheEntry.hpp"
using namespace std;

class OptimizedLRUCache{
    private:
    int capacity;
    // The map contains cache entries only; sentinels are never indexed.
    unordered_map<int, CacheEntry *> cacheMap;
    CacheEntry *head;
    CacheEntry *tail;
    int hits;
    int misses;
    int evictions;
    long long accessCounter;

    // Insert a node immediately after the head sentinel.
    void addToHead(CacheEntry *c){
        c->prev = head;
        c->next = head->next;
        head->next->prev = c;
        head->next = c;
    }

    // Detach a node from its current position in the list.
    void removeNode(CacheEntry *c){
        c->prev->next = c->next;
        c->next->prev = c->prev;
        c->prev = nullptr;
        c->next = nullptr;
    }

    // Mark a node as the most recently used entry.
    void moveToHead(CacheEntry *c){
        removeNode(c);
        addToHead(c);
    }

    // Remove and free the least recently used entry.
    void evictLRU(){
        CacheEntry *c = tail->prev;
        if(c == head){
            return;
        }

        removeNode(c);
        cacheMap.erase(c->key);
        delete c;
        evictions++;
    }

    public:
    // Keep the list non-empty by linking the two sentinels at construction.
    // Real entries are always inserted between them.
    OptimizedLRUCache(int n)
        : capacity(n > 0 ? n : 0),
          head(nullptr),
          tail(nullptr),
          hits(0),
          misses(0),
          evictions(0),
          accessCounter(0){
        unique_ptr<CacheEntry> newHead(new CacheEntry(-1, ""));
        unique_ptr<CacheEntry> newTail(new CacheEntry(-1, ""));
        newHead->next = newTail.get();
        newTail->prev = newHead.get();
        head = newHead.release();
        tail = newTail.release();
    }

    // Raw-node ownership is unique; copying would double-delete list nodes.
    OptimizedLRUCache(const OptimizedLRUCache &) = delete;
    OptimizedLRUCache &operator=(const OptimizedLRUCache &) = delete;

    // The cache owns every node in the list, including its sentinels.
    // Walking the links frees entries and sentinels exactly once.
    ~OptimizedLRUCache(){
        CacheEntry *c = head;
        while(c != nullptr){
            CacheEntry *next = c->next;
            delete c;
            c = next;
        }
    }

    // Return the stored value and promote a hit to most recently used.
    // A missing key follows LFUCache's existing "null" convention.
    string get(int key){
        auto it = cacheMap.find(key);
        if(it == cacheMap.end()){
            misses++;
            return "null";
        }

        CacheEntry *c = it->second;
        hits++;
        c->frequency++;
        c->lastAccessTime = ++accessCounter;
        moveToHead(c);
        return c->value;
    }

    // Update and promote an existing key, or insert a new most-recent entry.
    // A zero-capacity cache intentionally ignores insertions.
    void put(int key, const string &value){
        auto it = cacheMap.find(key);
        if(it != cacheMap.end()){
            CacheEntry *c = it->second;
            c->value = value;
            c->frequency++;
            c->lastAccessTime = ++accessCounter;
            moveToHead(it->second);
            return;
        }

        if(capacity == 0){
            return;
        }

        unique_ptr<CacheEntry> c(new CacheEntry(key, value));
        c->frequency = 1;
        c->lastAccessTime = ++accessCounter;
        if(!cacheMap.emplace(key, c.get()).second){
            return;
        }
        if(cacheMap.size() > static_cast<size_t>(capacity)){
            evictLRU();
        }
        addToHead(c.get());
        c.release();
    }

    void displayCache() const{
        CacheEntry *c = head->next;
        while(c != tail){
            c->display();
            c = c->next;
        }
    }

    int getHits() const{
        return hits;
    }
    int getMisses() const{
        return misses;
    }
    int getEvictions() const{
        return evictions;
    }
    double getHitRate() const{
        int requests = hits + misses;
        if(requests == 0){
            return 0.0;
        }
        return static_cast<double>(hits) / requests;
    }
    double getMissRate() const{
        int requests = hits + misses;
        if(requests == 0){
            return 0.0;
        }
        return static_cast<double>(misses) / requests;
    }
};
