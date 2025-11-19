#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <memory_resource>
#include <stdexcept>
#include <utility>
#include <memory>

template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename... Args>
        Node(Args&&... args) 
            : data(std::forward<Args>(args)...), next(nullptr) {}
    };
    
    Node* head = nullptr;
    Node* tail = nullptr;
    size_t size_ = 0;
    std::pmr::polymorphic_allocator<Node> alloc;
    
public:
    class Iterator {
    private:
        Node* current;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        Iterator(Node* node = nullptr) : current(node) {}
        
        reference operator*() const { return current->data; }
        pointer operator->() const { return &current->data; }
        
        Iterator& operator++() {
            current = current->next;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };
    
    explicit Queue(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : alloc(mr) {}
    
    ~Queue() { clear(); }
    
    void push(const T& value) {
        Node* new_node = alloc.allocate(1);
        try {
            std::allocator_traits<decltype(alloc)>::construct(alloc, new_node, value);
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }
        
        if (!tail) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
        size_++;
    }
    
    void push(T&& value) {
        Node* new_node = alloc.allocate(1);
        try {
            std::allocator_traits<decltype(alloc)>::construct(alloc, new_node, std::move(value));
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }
        
        if (!tail) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
        size_++;
    }
    
    template<typename... Args>
    void emplace(Args&&... args) {
        Node* new_node = alloc.allocate(1);
        try {
            std::allocator_traits<decltype(alloc)>::construct(alloc, new_node, std::forward<Args>(args)...);
        } catch (...) {
            alloc.deallocate(new_node, 1);
            throw;
        }
        
        if (!tail) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
        size_++;
    }
    
    void pop() {
        if (!head) return;
        
        Node* temp = head;
        head = head->next;
        
        if (!head) {
            tail = nullptr;
        }
        
        std::allocator_traits<decltype(alloc)>::destroy(alloc, temp);
        alloc.deallocate(temp, 1);
        size_--;
    }
    
    T& front() {
        if (!head) throw std::runtime_error("Queue is empty");
        return head->data;
    }
    
    const T& front() const {
        if (!head) throw std::runtime_error("Queue is empty");
        return head->data;
    }
    
    bool empty() const { return head == nullptr; }
    size_t size() const { return size_; }
    
    void clear() {
        while (!empty()) {
            pop();
        }
    }
    
    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    
    // Запрещаем копирование и перемещение
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    Queue(Queue&&) = delete;
    Queue& operator=(Queue&&) = delete;
};

#endif