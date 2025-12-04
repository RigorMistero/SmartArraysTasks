#include <iostream>
#include <stdexcept>
#include <cstring>

class smart_array 
{
private:
    int* data;
    size_t size;
    size_t capacity;

    void resize() 
    {
        size_t new_capacity = (capacity == 0) ? 1 : capacity * 2;
        int* new_data = new int[new_capacity];

        for (size_t i = 0; i < size; ++i) 
        {
            new_data[i] = data[i];
        }

        delete[] data;

        data = new_data;
        capacity = new_capacity;
    }

public:

    smart_array(size_t initial_capacity) : data(nullptr), size(0), capacity(initial_capacity) 
    {
        if (initial_capacity > 0) 
        {
            data = new int[initial_capacity];
        }
        else 
        {
            throw std::invalid_argument("Initial capacity must be greater than 0");
        }
    }


    smart_array(const smart_array& other): data(nullptr), size(other.size), capacity(other.capacity) 
    {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) 
        {
            data[i] = other.data[i];
        }
    }


    smart_array& operator=(const smart_array& other) 
    {
        if (this != &other) 
        {
            delete[] data;

            size = other.size;
            capacity = other.capacity;
            data = new int[capacity];

            for (size_t i = 0; i < size; ++i) 
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    void add_element(int value) 
    {
        if (size >= capacity) 
        {
            resize();
        }
        data[size] = value;
        ++size;
    }

    int get_element(size_t index) const 
    {
        if (index >= size) 
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    size_t get_size() const 
    {
        return size;
    }

    size_t get_capacity() const 
    {
        return capacity;
    }

    ~smart_array() 
    {
        delete[] data;
    }
};

int main(int argc, char** argv) 
{
    try 
    {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);

        arr.add_element(100);

        std::cout << "Element at index 1: " << arr.get_element(1) << std::endl;
        std::cout << "Total elements: " << arr.get_size() << std::endl;
        std::cout << "Current capacity: " << arr.get_capacity() << std::endl;

        // std::cout << arr.get_element(10) << std::endl; // Выбросит исключение

    }
    catch (const std::exception& ex) 
    {
        std::cout << "Exception: " << ex.what() << std::endl;
    }

    return EXIT_SUCCESS;
}

