#ifndef MEMORY_RESOURCE_HPP
#define MEMORY_RESOURCE_HPP

#include <memory_resource>
#include <vector>
#include <cstddef>

class DynamicMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        size_t size;
    };
    
    // Используем pmr вектор для consistency
    std::pmr::vector<BlockInfo> allocated_blocks;
    
protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;
    
public:
    DynamicMemoryResource() : allocated_blocks(std::pmr::get_default_resource()) {}
    ~DynamicMemoryResource();
    
    // Запрещаем копирование и перемещение
    DynamicMemoryResource(const DynamicMemoryResource&) = delete;
    DynamicMemoryResource& operator=(const DynamicMemoryResource&) = delete;
};

#endif