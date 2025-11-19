#include <iostream>
#include <string>
#include <limits>
#include "include/queue.hpp"
#include "include/memory_resource.hpp"

// Сложная структура для демонстрации
struct ComplexType {
    int id;
    std::string name;
    double value;
    
    ComplexType(int i = 0, const std::string& n = "", double v = 0.0) 
        : id(i), name(n), value(v) {}
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        os << "ComplexType{id=" << obj.id << ", name=\"" << obj.name 
           << "\", value=" << obj.value << "}";
        return os;
    }
    
    friend std::istream& operator>>(std::istream& is, ComplexType& obj) {
        std::cout << "Введите id: ";
        is >> obj.id;
        std::cout << "Введите name: ";
        is >> obj.name;
        std::cout << "Введите value: ";
        is >> obj.value;
        return is;
    }
};

// Шаблонная функция для очистки буфера ввода
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Шаблонная функция для ввода значения
template<typename T>
T getInput(const std::string& prompt) {
    T value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cout << "Ошибка ввода! Пожалуйста, введите корректное значение.\n";
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }
    return value;
}

// Специализация для ComplexType
template<>
ComplexType getInput<ComplexType>(const std::string& prompt) {
    std::cout << prompt << std::endl;
    ComplexType obj;
    std::cin >> obj;
    clearInputBuffer();
    return obj;
}

// Шаблонная функция для демонстрации работы с очередью
template<typename T>
void demonstrateQueue() {
    DynamicMemoryResource mr;
    Queue<T> queue(&mr);
    
    int choice;
    bool running = true;
    
    while (running) {
        std::cout << "\n=== Управление очередью ===" << std::endl;
        std::cout << "1. Добавить элемент (push)" << std::endl;
        std::cout << "2. Создать элемент на месте (emplace)" << std::endl;
        std::cout << "3. Удалить первый элемент (pop)" << std::endl;
        std::cout << "4. Показать первый элемент" << std::endl;
        std::cout << "5. Показать размер очереди" << std::endl;
        std::cout << "6. Показать все элементы" << std::endl;
        std::cout << "7. Очистить очередь" << std::endl;
        std::cout << "8. Проверить пустоту" << std::endl;
        std::cout << "0. Вернуться в главное меню" << std::endl;
        std::cout << "Выберите действие: ";
        
        std::cin >> choice;
        clearInputBuffer();
        
        try {
            switch (choice) {
                case 1: {
                    T value = getInput<T>("Введите значение для добавления: ");
                    queue.push(value);
                    std::cout << "Элемент добавлен в очередь." << std::endl;
                    break;
                }
                case 2: {
                    if constexpr (std::is_same_v<T, ComplexType>) {
                        ComplexType value = getInput<ComplexType>("Создание ComplexType:");
                        queue.emplace(value.id, value.name, value.value);
                    } else {
                        T value = getInput<T>("Введите значение для создания на месте: ");
                        queue.emplace(value);
                    }
                    std::cout << "Элемент создан на месте в очереди." << std::endl;
                    break;
                }
                case 3: {
                    if (queue.empty()) {
                        std::cout << "Очередь пуста! Нечего удалять." << std::endl;
                    } else {
                        std::cout << "Удален элемент: " << queue.front() << std::endl;
                        queue.pop();
                    }
                    break;
                }
                case 4: {
                    if (queue.empty()) {
                        std::cout << "Очередь пуста!" << std::endl;
                    } else {
                        std::cout << "Первый элемент: " << queue.front() << std::endl;
                    }
                    break;
                }
                case 5: {
                    std::cout << "Размер очереди: " << queue.size() << std::endl;
                    break;
                }
                case 6: {
                    if (queue.empty()) {
                        std::cout << "Очередь пуста!" << std::endl;
                    } else {
                        std::cout << "Содержимое очереди:" << std::endl;
                        int index = 1;
                        for (const auto& item : queue) {
                            std::cout << "  " << index++ << ". " << item << std::endl;
                        }
                    }
                    break;
                }
                case 7: {
                    queue.clear();
                    std::cout << "Очередь очищена." << std::endl;
                    break;
                }
                case 8: {
                    std::cout << "Очередь " << (queue.empty() ? "пуста" : "не пуста") << std::endl;
                    break;
                }
                case 0: {
                    running = false;
                    std::cout << "Возврат в главное меню..." << std::endl;
                    break;
                }
                default: {
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
                    break;
                }
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
}

// Функция для демонстрации автоматических тестов
void runAutomaticTests() {
    std::cout << "\n=== Автоматические тесты ===" << std::endl;
    
    // Тест с int
    std::cout << "1. Тестирование с int..." << std::endl;
    {
        DynamicMemoryResource mr;
        Queue<int> queue(&mr);
        
        for (int i = 1; i <= 5; ++i) {
            queue.push(i * 10);
        }
        
        std::cout << "   Размер: " << queue.size() << std::endl;
        std::cout << "   Содержимое: ";
        for (const auto& item : queue) {
            std::cout << item << " ";
        }
        std::cout << std::endl;
        
        while (!queue.empty()) {
            std::cout << "   Извлечен: " << queue.front() << std::endl;
            queue.pop();
        }
    }
    
    // Тест с ComplexType
    std::cout << "2. Тестирование с ComplexType..." << std::endl;
    {
        DynamicMemoryResource mr;
        Queue<ComplexType> queue(&mr);
        
        queue.push(ComplexType(1, "First", 1.1));
        queue.emplace(2, "Second", 2.2);
        queue.emplace(3, "Third", 3.3);
        
        std::cout << "   Размер: " << queue.size() << std::endl;
        std::cout << "   Содержимое:" << std::endl;
        for (const auto& item : queue) {
            std::cout << "     " << item << std::endl;
        }
    }
    
    // Тест повторного использования памяти
    std::cout << "3. Тестирование повторного использования памяти..." << std::endl;
    {
        DynamicMemoryResource mr;
        Queue<int> queue(&mr);
        
        for (int cycle = 0; cycle < 2; ++cycle) {
            std::cout << "   Цикл " << (cycle + 1) << ":" << std::endl;
            
            for (int i = 1; i <= 3; ++i) {
                queue.push(i);
                std::cout << "     Добавлен: " << i << std::endl;
            }
            
            std::cout << "     Извлечение: ";
            while (!queue.empty()) {
                std::cout << queue.front() << " ";
                queue.pop();
            }
            std::cout << std::endl;
        }
    }
    
    std::cout << "Автоматические тесты завершены!" << std::endl;
}

int main() {
    int mainChoice;
    bool mainRunning = true;
    
    std::cout << "=== Лабораторная работа: Полиморфный аллокатор и очередь ===" << std::endl;
    
    while (mainRunning) {
        std::cout << "\n=== Главное меню ===" << std::endl;
        std::cout << "1. Работа с очередью int" << std::endl;
        std::cout << "2. Работа с очередью ComplexType" << std::endl;
        std::cout << "3. Автоматические тесты" << std::endl;
        std::cout << "4. Демонстрация всех возможностей" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите действие: ";
        
        std::cin >> mainChoice;
        clearInputBuffer();
        
        switch (mainChoice) {
            case 1: {
                std::cout << "\n=== Работа с очередью int ===" << std::endl;
                demonstrateQueue<int>();
                break;
            }
            case 2: {
                std::cout << "\n=== Работа с очередью ComplexType ===" << std::endl;
                demonstrateQueue<ComplexType>();
                break;
            }
            case 3: {
                runAutomaticTests();
                break;
            }
            case 4: {
                std::cout << "\n=== Демонстрация всех возможностей ===" << std::endl;
                
                // Демонстрация с int
                std::cout << "1. Демонстрация с int:" << std::endl;
                demonstrateQueue<int>();
                
                // Демонстрация с ComplexType
                std::cout << "\n2. Демонстрация с ComplexType:" << std::endl;
                demonstrateQueue<ComplexType>();
                
                // Автоматические тесты
                std::cout << "\n3. Автоматические тесты:" << std::endl;
                runAutomaticTests();
                
                break;
            }
            case 0: {
                mainRunning = false;
                std::cout << "Выход из программы..." << std::endl;
                break;
            }
            default: {
                std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
                break;
            }
        }
    }
    return 0;
}