// Implementation of LFU cache with FIFO tie breaking

#include<iostream>
#include<unordered_map>
#include"cacheEntry.hpp"
using namespace std;

struct freqList{
    CacheEntry *head;
    CacheEntry *tail;
};

class LFUCache{
    private:
    int size;
    unordered_map<int, CacheEntry *> keyMap;
    unordered_map<int, freqList> freqMap;
    int minFreq;

    void insert(CacheEntry *c, freqList &f){
        if(f.head == nullptr){
            f.head = f.tail = c;
        }
        else{
            f.tail->next = c;
            c->prev = f.tail;
            f.tail = c;
        }
    }

    void remove(CacheEntry *c, freqList &f){
        if(f.head == c){
            f.head = c->next;
        }
        else if(f.tail == c){
            f.tail = c->prev;
        }
        else{
            c->prev->next = c->next;
            c->next->prev = c->prev;
        }
        c->prev = nullptr;
        c->next = nullptr;
    }

    void increaseFreq(CacheEntry *c){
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

    void show(){
        for(auto el:keyMap){
            el.second->display();
        }
    }
    
    public:
    LFUCache(int n){
        size = n;
        minFreq = 0;
    }
    
    string get(int k){
        auto it = keyMap.find(k);
        if(it != keyMap.end()){ //found
            CacheEntry *c = it->second;
            string result = c->value;
            increaseFreq(c);
            return result;
        }
        else{
            return "null";
        }
    }

    void put(int k, string &v){
        auto it = keyMap.find(k);
        if(it != keyMap.end()){ //found
            it->second->value = v;
            increaseFreq(it->second);
        }
        else{
            if(keyMap.size() == size){
                auto rm = freqMap.find(minFreq);
                remove(rm->second.head, rm->second);
                keyMap.erase(rm->second.head->key);

                if(rm->second.head == nullptr){
                    freqMap.erase(rm);
                }
                delete rm->second.head;
            }
            CacheEntry* c = new CacheEntry(k, v);
            c->frequency = 1;
            keyMap[k] = c;
            insert(c, freqMap[1]);
            minFreq = 1;
        }
    }
};