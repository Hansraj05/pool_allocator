#ifndef ALLOCATOR_HPP
#define ALLOCATOR_HPP

#include <iostream>

struct Node {
    Node* next;
};

class MemoryAllocator {
private:
    void* startNode = nullptr;
    size_t totalSize;
    size_t blockSize;
    Node* freeList;

public:
    MemoryAllocator(size_t totalSize, size_t blockSize);
    ~MemoryAllocator();

    void* allocate();
    void deallocate(void* ptr);
};

#endif