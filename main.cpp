#include<iostream>
#include<vector>
#include<string>
#include<chrono>
#include"LFUcache.cpp"
#include"FIFOCache.cpp"
#include"BasicLRU.cpp"
#include"OptimizedLRUCache.hpp"
using namespace std;

int main(){
    int n;
    int key;
    string val;
    vector<vector<string>> operations;
    cout<<"Enter the cache capacity (number of elements the cache can store):";
    cin>>n;
    int choice;
    LFUCache LFU(n);
    FIFOCache FIFO(n);
    BasicLRU BLRU(n);
    OptimizedLRUCache OLRU(n);
    cout<<"\n===============CACHE SIMULATOR===============\n\n";
    cout<<"Choose the operation:\n";
    cout<<"1: GET (fetch details corresponding to a key from the cache)\n";
    cout<<"2: PUT (make a new cache entry or update the value of an existing entry)\n";
    cout<<"3: EXIT";
    cin>>choice;
    while(choice!=3){
        switch(choice){
            case 1: {
                cout<<"Enter the key to be fetched:";
                cin>>key;
                vector<string> get;
                get.push_back("1");
                get.push_back(to_string(key));
                operations.push_back(get);
                break; 
            }

            case 2: {
                cout<<"Enter the key and value:";
                cin>>key>>val;
                vector<string> put;
                put.push_back("2");
                put.push_back(to_string(key));
                put.push_back(val);
                operations.push_back(put);
                break;
            }

            case 3:
            break;

            default:
            cout<<"Enter valid number!!!\n\n";
        }
    }

    auto fifo_start = chrono::steady_clock::now();
    for(auto op : operations){
        if(op[0] == "1"){
            FIFO.get(stoi(op[1]));
        }
        else{
            FIFO.put(stoi(op[1]), op[2]);
        }
    }
    auto fifo_end = chrono::steady_clock::now();

    auto blru_start = chrono::steady_clock::now();
    for(auto op : operations){
        if(op[0] == "1"){
            BLRU.get(stoi(op[1]));
        }
        else{
            BLRU.put(stoi(op[1]), op[2]);
        }
    }
    auto blru_end = chrono::steady_clock::now();

    auto lfu_start = chrono::steady_clock::now();
    for(auto op : operations){
        if(op[0] == "1"){
            LFU.get(stoi(op[1]));
        }
        else{
            LFU.put(stoi(op[1]), op[2]);
        }
    }
    auto lfu_end = chrono::steady_clock::now();

    auto olru_start = chrono::steady_clock::now();
    for(auto op : operations){
        if(op[0] == "1"){
            OLRU.get(stoi(op[1]));
        }
        else{
            OLRU.put(stoi(op[1]), op[2]);
        }
    }
    auto olru_end = chrono::steady_clock::now();

    cout<<"\n===============PERFORMANCE RESULTS===============\n\n";
    cout<<"FIFO Cache:\n";
    FIFO.display();
    auto duration = chrono::duration_cast<std::chrono::milliseconds>(fifo_end - fifo_start);
    cout<<"Total time taken: "<<duration.count()<<"\n\n";

    cout<<"LFU Cache:\n";
    LFU.display();
    duration = chrono::duration_cast<std::chrono::milliseconds>(lfu_end - lfu_start);
    cout<<"Total time taken: "<<duration.count()<<"\n\n";

    /*
    cout<<"Basic LRU Cache:\n";
    BLRU.display();
    duration = chrono::duration_cast<std::chrono::milliseconds>(blru_end - blru_start);
    cout<<"Total time taken: "<<duration.count()<<"\n\n";

    cout<<"Optimised LRU Cache:\n";
    OLRU.display();
    duration = chrono::duration_cast<std::chrono::milliseconds>(olru_end - olru_start);
    cout<<"Total time taken: "<<duration.count()<<"\n\n";
    */
}