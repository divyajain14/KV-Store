# Mini Redis — In-Memory Key-Value Store (C++)

A Redis-inspired in-memory key-value database engine 
built from scratch in C++.

## Features
- SET / GET / DEL — basic operations with O(1) average time
- SETEX — TTL based auto expiry (like OTP expiry)
- LRU Eviction — auto removes least recently used key 
  when capacity is full

## How to Run
```bash
g++ kvstore.cpp -o kvstore
./kvstore

## EXAMPLE
> SET name Divya
OK
> GET name
Divya
> SETEX otp 5 482910
OK (expires in 5s)
> DEL name
DELETED
> GET name
NULL

## Tech Stack
Language: C++
Data Structures: unordered_map, std::list
Concepts: Hash maps, LRU Cache, TTL, Memory management
