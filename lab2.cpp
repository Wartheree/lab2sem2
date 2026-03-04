#include <iostream>
#include<vector>
#include <stdexcept>
template <class T>
class vector {
private:
    size_t size;
    size_t capacity;
    T* data;
public:
    vector() {
        size = 0;
        capacity = 0;
    }
    vector(const vector& oth) {
        size = oth.size;
        capacity = oth.capacity;
        data = new T[capacity];
        std::copy(oth.data, oth.data + size, data);
    }
    vector(size_t length, const T& value) {
        size = length;
        capacity = length;
        data = new T[capacity];
        for (int i = 0; i < size; i++) data[i]=value;
    }
    vector(size_t length, const T* array) {
        size = length;
        capacity = length;
        data = new T[capacity];
        std::copy(array, array + size, data);
    }
    ~vector() {
        if (capacity>0) delete [] data;
    }
    vector& operator=(const vector& oth) {
        if (this != &oth) {
            size = oth.size;
            if (this->capacity <= oth.capacity) std::copy(oth.data,oth.data+size,data);
            else {
                delete[] data;
                capacity = oth.capacity;
                data = new T[capacity];
                std::copy(oth.data, oth.data + size, data);
            }
        }
        return *this;
    }
    T operator[] (size_t index) const {
        return data[index];
    }
    T& operator[](size_t index) {
        return data[index];
    }
    T at(size_t index) {
        if (index >= size) throw std::out_of_range("index out of range");
        return data[index];
    }
    T front() {
        if (size == 0) throw std::out_of_range("front out of range");
        return data[0];
    }
    T back() {
        if (size == 0) throw std::out_of_range("back out of range");
        return data[size - 1];
    }
    T* get_data() const {
        if (capacity == 0) throw std::out_of_range("data out of range");
        return data;
    }

    bool empty() const {
        return size == 0;
    }
    size_t get_size() const {
        return size;
    }
    void reserve(size_t new_capacity) {
        if (new_capacity <= capacity) return;
        T* new_data = new T[new_capacity];
        std::copy(data, data + size, new_data);
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }
    size_t get_capacity() const {
        return capacity;
    }
    void clear() {
        size=0;
    }
    void push_back(const T& value) {
        if (size < capacity) {data[size] = value; size++;}
        else {
            if (capacity==0) capacity = 1;
            else capacity *= 2;
            T* new_data = new T[capacity];
            std::copy(data, data + size, new_data);
            new_data[size] = value;
            size++;
            delete[] data;
            data = new_data;
        }
    }
    void pop_back() {
        if (size==0) throw std::out_of_range("pop_back out of range");
        size--;
    }
    void swap(vector& oth) {
        T* temp = data;
        size_t temp_size = size;
        size_t temp_capacity = capacity;
        data = oth.data;
        size = oth.size;
        capacity = oth.capacity;
        oth.data = temp;
        oth.size = temp_size;
        oth.capacity = temp_capacity;
    }
    friend std::ostream& operator<<(std::ostream& os, const vector& vec) {
        for (int i = 0; i < vec.size; i++) {os<<vec.data[i]<<" ";}
        os<<std::endl;
        return os;
    }

};
int main() {
    return 0;
}


