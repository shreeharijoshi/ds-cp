#include<cassert>
#include<iostream>
#include<random>
#include<set>
#include<sstream>
#include<stdexcept>
#include<string>
#include<vector>
#include"OptimizedLRUCache.hpp"
using namespace std;

string captureCache(OptimizedLRUCache &cache){
    ostringstream output;
    streambuf *original = cout.rdbuf(output.rdbuf());
    cache.display();
    cout.rdbuf(original);
    return output.str();
}

vector<int> cacheKeys(OptimizedLRUCache &cache){
    const string output = captureCache(cache);
    const string prefix = "The key of the entry is: ";
    vector<int> keys;
    size_t position = 0;

    while((position = output.find(prefix, position)) != string::npos){
        position += prefix.size();
        size_t end = output.find('\n', position);
        keys.push_back(stoi(output.substr(position, end - position)));
        if(end == string::npos){
            break;
        }
        position = end + 1;
    }

    return keys;
}

bool rejectsCapacity(int capacity){
    try{
        OptimizedLRUCache cache(capacity);
    }
    catch(const invalid_argument&){
        return true;
    }
    return false;
}

void testInvalidCapacity(){
    assert(rejectsCapacity(0));
    assert(rejectsCapacity(-1));
}

void testEmptyCache(){
    OptimizedLRUCache cache(3);
    assert(cache.getHitRate() == 0.0);
    assert(cache.getMissRate() == 0.0);
    assert(cache.getHits() == 0);
    assert(cache.getMisses() == 0);

    assert(cache.get(99) == "null");
    assert(cache.getMisses() == 1);
    assert(cache.getMissRate() == 1.0);
}

void testStatistics(){
    OptimizedLRUCache cache(2);
    cache.put(1, "one");
    cache.put(1, "updated");
    cache.put(2, "two");

    assert(cache.getHits() == 0);
    assert(cache.getMisses() == 0);
    assert(cache.getEvictions() == 0);

    assert(cache.get(1) == "updated");
    assert(cache.get(99) == "null");
    assert(cache.getHits() == 1);
    assert(cache.getMisses() == 1);
    assert(cache.getHitRate() == 0.5);
    assert(cache.getMissRate() == 0.5);

    cache.put(3, "three");
    assert(cache.getHits() == 1);
    assert(cache.getMisses() == 1);
    assert(cache.getEvictions() == 1);
    assert(cache.getHitRate() >= 0.0 && cache.getHitRate() <= 1.0);
    assert(cache.getMissRate() >= 0.0 && cache.getMissRate() <= 1.0);
}

void testEvictionOrder(){
    OptimizedLRUCache cache(3);
    cache.put(1, "A");
    cache.put(2, "B");
    cache.put(3, "C");
    assert((cacheKeys(cache) == vector<int>{3, 2, 1}));

    assert(cache.get(1) == "A");
    assert((cacheKeys(cache) == vector<int>{1, 3, 2}));

    cache.put(4, "D");
    assert(cache.getEvictions() == 1);
    assert((cacheKeys(cache) == vector<int>{4, 1, 3}));
    assert(cache.get(2) == "null");
    assert((cacheKeys(cache) == vector<int>{4, 1, 3}));
    assert(cache.getHits() == 1);
    assert(cache.getMisses() == 1);
    assert(cache.getEvictions() == 1);
    assert(cache.getHitRate() == 0.5);
    assert(cache.getMissRate() == 0.5);
}

void testUpdateAtCapacity(){
    OptimizedLRUCache cache(3);
    string one = "one", two = "two", three = "three", replacement = "updated";
    cache.put(1, one);
    cache.put(2, two);
    cache.put(3, three);
    cache.put(1, replacement);

    assert(cache.getEvictions() == 0);
    assert((cacheKeys(cache) == vector<int>{3, 2, 1}));
    assert(captureCache(cache).find("The value of the entry is: updated") != string::npos);

    string four = "four";
    cache.put(4, four);
    assert(cache.getEvictions() == 1);
    assert((cacheKeys(cache) == vector<int>{4, 3, 2}));
    assert(cache.get(1) == "null");
}

void testCapacityOne(){
    OptimizedLRUCache cache(1);
    cache.put(1, "one");
    cache.put(1, "updated");

    assert((cacheKeys(cache) == vector<int>{1}));
    assert(cache.getEvictions() == 0);
    assert(captureCache(cache).find("The value of the entry is: updated") != string::npos);

    cache.put(2, "two");
    assert((cacheKeys(cache) == vector<int>{2}));
    assert(cache.getEvictions() == 1);
    assert(cache.get(1) == "null");
    assert(cache.get(2) == "two");
}

void testRandomStress(){
    const int capacity = 32;
    OptimizedLRUCache cache(capacity);
    mt19937 random(42);
    uniform_int_distribution<int> keyDistribution(0, 127);
    uniform_int_distribution<int> operationDistribution(0, 1);

    for(int request = 0; request < 10000; request++){
        int key = keyDistribution(random);
        if(operationDistribution(random) == 0){
            string value = "value-" + to_string(request);
            cache.put(key, value);
        }
        else{
            cache.get(key);
        }

        vector<int> keys = cacheKeys(cache);
        assert(keys.size() <= static_cast<size_t>(capacity));
        set<int> uniqueKeys(keys.begin(), keys.end());
        assert(uniqueKeys.size() == keys.size());
    }
}

int main(){
    testInvalidCapacity();
    testEmptyCache();
    testStatistics();
    testEvictionOrder();
    testUpdateAtCapacity();
    testCapacityOne();
    testRandomStress();
    cout << "All OptimizedLRUCache tests passed.\n";
    return 0;
}
