#include <gtest/gtest.h>
#include <string>
#include "../include/queue.hpp"
#include "../include/memory_resource.hpp"

// Объявляем ComplexType для тестов
struct ComplexType {
    int id;
    std::string name;
    double value;
    
    ComplexType(int i, const std::string& n, double v) 
        : id(i), name(n), value(v) {}
};

class QueueTest : public ::testing::Test {
protected:
    void SetUp() override {
        mr = new DynamicMemoryResource();
    }
    
    void TearDown() override {
        delete mr;
    }
    
    DynamicMemoryResource* mr;
};

TEST_F(QueueTest, EmptyQueue) {
    Queue<int> queue(mr);
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST_F(QueueTest, PushAndFront) {
    Queue<int> queue(mr);
    queue.push(42);
    
    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 1);
    EXPECT_EQ(queue.front(), 42);
}

TEST_F(QueueTest, PushPopSequence) {
    Queue<int> queue(mr);
    
    for (int i = 1; i <= 5; ++i) {
        queue.push(i * 10);
    }
    
    EXPECT_EQ(queue.size(), 5);
    EXPECT_EQ(queue.front(), 10);
    
    queue.pop();
    EXPECT_EQ(queue.front(), 20);
    EXPECT_EQ(queue.size(), 4);
}

TEST_F(QueueTest, Emplace) {
    Queue<ComplexType> queue(mr);
    queue.emplace(1, "test", 3.14);
    
    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.front().id, 1);
    EXPECT_EQ(queue.front().name, "test");
    EXPECT_DOUBLE_EQ(queue.front().value, 3.14);
}

TEST_F(QueueTest, Iterator) {
    Queue<int> queue(mr);
    for (int i = 1; i <= 3; ++i) {
        queue.push(i);
    }
    
    auto it = queue.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, queue.end());
}

TEST_F(QueueTest, RangeBasedFor) {
    Queue<int> queue(mr);
    for (int i = 1; i <= 3; ++i) {
        queue.push(i);
    }
    
    int sum = 0;
    for (const auto& item : queue) {
        sum += item;
    }
    
    EXPECT_EQ(sum, 6);
}

TEST_F(QueueTest, Clear) {
    Queue<int> queue(mr);
    for (int i = 1; i <= 3; ++i) {
        queue.push(i);
    }
    
    queue.clear();
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST_F(QueueTest, MemoryReuse) {
    Queue<int> queue(mr);
    
    // Добавляем и удаляем несколько раз
    for (int cycle = 0; cycle < 3; ++cycle) {
        for (int i = 1; i <= 3; ++i) {
            queue.push(i);
        }
        
        EXPECT_EQ(queue.size(), 3);
        
        while (!queue.empty()) {
            queue.pop();
        }
        
        EXPECT_TRUE(queue.empty());
    }
}

TEST_F(QueueTest, MoveSemantics) {
    Queue<std::string> queue(mr);
    std::string str = "hello";
    
    queue.push(std::move(str));
    EXPECT_TRUE(str.empty()); // строка была перемещена
    
    EXPECT_EQ(queue.front(), "hello");
}

TEST_F(QueueTest, ComplexTypeOperations) {
    Queue<ComplexType> queue(mr);
    
    // Тестируем разные способы добавления
    ComplexType obj1(1, "first", 1.1);
    queue.push(obj1); // копирование
    queue.emplace(2, "second", 2.2); // создание на месте
    queue.push(ComplexType(3, "third", 3.3)); // перемещение
    
    EXPECT_EQ(queue.size(), 3);
    
    // Проверяем порядок элементов
    auto it = queue.begin();
    EXPECT_EQ(it->id, 1);
    EXPECT_EQ(it->name, "first");
    ++it;
    EXPECT_EQ(it->id, 2);
    EXPECT_EQ(it->name, "second");
    ++it;
    EXPECT_EQ(it->id, 3);
    EXPECT_EQ(it->name, "third");
    
    // Проверяем извлечение
    queue.pop();
    EXPECT_EQ(queue.front().id, 2);
    EXPECT_EQ(queue.size(), 2);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}