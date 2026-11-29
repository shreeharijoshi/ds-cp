# Basic LRU Cache

## Design

`BasicLRU` uses the shared `CacheEntry` structure from `cacheEntry.hpp`.
It stores the Most Recently Used (MRU) entry at the head.
It stores the Least Recently Used (LRU) entry at the tail.
It uses a doubly linked list and linear search.
It does not use a map or hash table for key lookup.

`CacheEntry` stores an integer key and a string value.
Its `prev` and `next` links connect the LRU list.
Basic LRU does not use the frequency or timestamp fields.

## Functions

- `BasicLRU(int capacity)` creates a cache and rejects non-positive capacity.
- `get(int key)` returns the value or `"null"` when the key is missing.
- `put(int key, std::string& value)` inserts or updates an entry.
- `display()` prints entries from MRU to LRU.
- `showStats()` prints hits, misses, evictions, and rates.

The list search and pointer operations are private helpers.
The cache does not support copying.

The `put` function does not increase the miss count.
The `get` function updates hit and miss counts.

## Complexity

| Operation | Time |
|---|---:|
| `search` (internal) | O(n) |
| `get` | O(n) |
| `put` | O(n) |
| List insertion, movement, and eviction (internal) | O(1) |
| `display` | O(n) |
| `showStats` | O(1) |

The cache uses O(n) memory.

## Compile and run

Use a C++11 or later compiler from this folder:

```text
g++ -std=c++11 -Wall -Wextra -pedantic BasicLRU.cpp main.cpp -o basic_lru
```

Run `basic_lru` on Linux or `basic_lru.exe` on Windows.
