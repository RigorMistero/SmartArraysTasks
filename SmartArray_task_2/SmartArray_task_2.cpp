//smart_array с корректным оператором присваивания и конструктором копирования :

#include <iostream>
#include <stdexcept>

class smart_array 
{
private:
    int* data;
    size_t size;
    size_t capacity;
    size_t count;

public:
    
    smart_array(size_t initial_capacity) : size(0), capacity(initial_capacity), count(0) 
    {
        data = new int[capacity];
    }

    
    smart_array(const smart_array& other): size(other.size), capacity(other.capacity), count(other.count) 
    {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) 
        {
            data[i] = other.data[i];
        }
    }

    ~smart_array() 
    {
        delete[] data;
    }

    
    smart_array& operator=(const smart_array& other) 
    {
        if (this != &other) 
        { 
          delete[] data;
                    
            size = other.size;
            capacity = other.capacity;
            count = other.count;

          
            data = new int[capacity];
            for (size_t i = 0; i < size; ++i) 
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    
    void add_element(int element) 
    {
        if (count >= capacity) 
        {
    
            capacity = capacity * 2 + 1;
            int* new_data = new int[capacity];

            for (size_t i = 0; i < size; ++i) 
            {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
        }

        data[count] = element;
        ++count;
        size = count;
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
        
    void print() const 
    {
        std::cout << "[";
        for (size_t i = 0; i < size; ++i) 
        {
            std::cout << data[i];
            if (i < size - 1) 
            {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;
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

        std::cout << "arr after adding elements: ";
        arr.print();
        std::cout << "arr size: " << arr.get_size()
            << ", capasity: " << arr.get_capacity() << std::endl;

        
        smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

        std::cout << "\nnew_array after adding elements: ";
        new_array.print();
        std::cout << "new_array size: " << new_array.get_size()
        << ", capacity: " << new_array.get_capacity() << std::endl;

        arr = new_array;

        std::cout << "\nAfter operation arr = new_array:" << std::endl;
        std::cout << "arr: ";
        arr.print();
        std::cout << "arr size: " << arr.get_size()
            << ", capacity: " << arr.get_capacity() << std::endl;

        std::cout << "new_array: ";
        new_array.print();
        std::cout << "new_array size: " << new_array.get_size()
            << ", capacity: " << new_array.get_capacity() << std::endl;
        
        arr.add_element(100);
        new_array.add_element(200);

        std::cout << "\nAfter adding some elements:" << std::endl;
        std::cout << "arr (100 elements added): ";
        arr.print();
        std::cout << "new_array (200 elements added): ";
        new_array.print();
                
        smart_array arr_copy = arr;
        std::cout << "\nCopying with copy-constructor:" << std::endl;
        std::cout << "arr_copy: ";
        arr_copy.print();

        arr_copy.add_element(999);
        std::cout << "After adding 999 to arr_copy:" << std::endl;
        std::cout << "arr: ";
        arr.print();
        std::cout << "arr_copy: ";
        arr_copy.print();

    }
    catch (const std::exception& e) 
    {
        std::cerr << "ERROR!: " << e.what() << std::endl;
        return 1;
    }

    return EXIT_SUCCESS;
}