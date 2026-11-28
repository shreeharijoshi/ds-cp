#pragma once
#include<iostream>
using namespace std;

struct CacheEntry {
    int key;
    string value;

    // Used by LFU and optionally for performance analysis
    int frequency;
    long long lastAccessTime;

    // Used by LRU and optimized LRU
    CacheEntry* prev;
    CacheEntry* next;

    CacheEntry(int k, const string& v){
        key = k;
        value = v;
        frequency = 0;
        lastAccessTime = 0;
        prev = nullptr;
        next = nullptr;
    }
    void display(){
        cout<<"The key of the entry is: "<<key<<"\n";
        cout<<"The value of the entry is: "<<value<<"\n";
        cout<<"The frequency of the entry is: "<<frequency<<"\n\n";
    }
};