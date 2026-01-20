#include "Allocator.hpp"
#include <cstdlib>

MemoryAllocator::MemoryAllocator(size_t total, size_t block) 
    : totalSize(total), blockSize(block) {
    
    // Allocate the giant chunk
    startNode = malloc(totalSize);
    freeList = nullptr;

    // Calculate how many blocks fit (including the size of our Node pointer)
    size_t slotSize = blockSize + sizeof(Node);
    int numBlocks = totalSize / slotSize;

    // Pre-slice and link them all together
    for (int i = 0; i < numBlocks; i++) {
        Node* newNode = (Node*)((char*)startNode + (i * slotSize));
        newNode->next = freeList;
        freeList = newNode;
    }
}

MemoryAllocator::~MemoryAllocator() {
    free(startNode);
}

void* MemoryAllocator::allocate() {
    // Instant O(1) allocation: just take the top of the list
    if (freeList == nullptr) return nullptr;

    Node* block = freeList;
    freeList = freeList->next;

    // Return the memory address right after the Node pointer
    return (void*)((char*)block + sizeof(Node));
}

void MemoryAllocator::deallocate(void* ptr) {
    // Instant O(1) deallocation: just push back to the top
    Node* nodeToReturn = (Node*)((char*)ptr - sizeof(Node));
    nodeToReturn->next = freeList;
    freeList = nodeToReturn;
}