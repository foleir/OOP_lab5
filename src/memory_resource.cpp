#include "../include/memory_resource.hpp"
#include <cstdlib>
#include <algorithm>

void* DynamicMemoryResource::do_allocate(size_t bytes, size_t /*alignment*/) {
    void* ptr = std::malloc(bytes);
    if (!ptr) {
        throw std::bad_alloc();
    }
    allocated_blocks.push_back({ptr, bytes});
    return ptr;
}

void DynamicMemoryResource::do_deallocate(void* p, size_t /*bytes*/, size_t /*alignment*/) {
    auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
        [p](const BlockInfo& info) { return info.ptr == p; });
    
    if (it != allocated_blocks.end()) {
        std::free(p);
        allocated_blocks.erase(it);
    }
}

bool DynamicMemoryResource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}

DynamicMemoryResource::~DynamicMemoryResource() {
    for (const auto& block : allocated_blocks) {
        std::free(block.ptr);
    }
    allocated_blocks.clear();
}