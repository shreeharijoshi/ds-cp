Cache simulator system

The system evaluates the number of hits, misses, evictions, hit rate, miss rate and total time taken for a number of get/put operations
on 4 types of cache implementations, namely:
1. FIFO (First In First Out)
2. Basic LRU (Least Recently Used)
3. Optimised LRU
4. LFU (Least Frequently Used)

Use the command g++ -std=c++17 -O2 main.cpp FIFOCache.cpp BasicLRU.cpp OptimizedLRUCache.cpp LFUcache.cpp WorkloadGenerator.cpp -o sim
to compile the project