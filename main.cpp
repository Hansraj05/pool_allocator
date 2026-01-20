#include "Allocator.hpp"
#include <chrono>
#include <iostream>
#include <iomanip>

volatile char preventOptimization;

void benchmark() {
    const int iterations = 10000000; // Increase to 10 Million
    const size_t blockSize = 64;
    
    // 64 byte blocks in a 50MB pool
    MemoryAllocator pool(1024 * 1024 * 50, blockSize); 

    std::cout << "Starting Pool Allocator Benchmark..." << std::endl;

    // --- 1. TEST POOL ALLOCATOR ---
    auto startCustom = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) {
        char* p = (char*)pool.allocate();
        if (p) {
            p[0] = (char)(i % 256);
            preventOptimization = p[0];
            pool.deallocate(p);
        }
    }
    auto endCustom = std::chrono::high_resolution_clock::now();

    // --- 2. TEST STANDARD MALLOC ---
    auto startMalloc = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) {
        char* p = (char*)malloc(blockSize);
        if (p) {
            p[0] = (char)(i % 256);
            preventOptimization = p[0];
            free(p);
        }
    }
    auto endMalloc = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> customDiff = endCustom - startCustom;
    std::chrono::duration<double> mallocDiff = endMalloc - startMalloc;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "Custom Pool Allocator: " << customDiff.count() << " seconds" << std::endl;
    std::cout << "Standard Malloc:       " << mallocDiff.count() << " seconds" << std::endl;
    std::cout << "-----------------------------------" << std::endl;
}

int main() {
    benchmark();
    return 0;
}