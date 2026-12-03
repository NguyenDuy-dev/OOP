#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
class Array
{
private:
    T *_data;
    int _size;

public:
    Array();
    explicit Array(int size);
    Array(const Array &other);
    ~Array();

    Array &operator=(const Array &other);

    T &operator[](int index);
    const T &operator[](int index) const;

    operator T *();
    operator const T *() const;

    int size() const;

    friend std::istream &operator>>(std::istream &input, Array<T> &value)
    {
        for (int i = 0; i < value._size; ++i)
        {
            input >> value._data[i];
        }
        return input;
    }

    friend std::ostream &operator<<(std::ostream &output, const Array<T> &value)
    {
        for (int i = 0; i < value._size; ++i)
        {
            output << value._data[i] << ' ';
        }
        return output;
    }
};

template <typename T>
Array<T>::Array() : _data(nullptr), _size(0) {}

template <typename T>
Array<T>::Array(int size) : _data(nullptr), _size(size)
{
    if (_size < 0)
    {
        throw std::invalid_argument("Array size cannot be negative.");
    }
    if (_size > 0)
    {
        _data = new T[_size]{};
    }
}

template <typename T>
Array<T>::Array(const Array &other) : _data(nullptr), _size(other._size)
{
    if (_size > 0)
    {
        _data = new T[_size];
        for (int i = 0; i < _size; ++i)
        {
            _data[i] = other._data[i];
        }
    }
}

template <typename T>
Array<T>::~Array()
{
    delete[] _data;
}

template <typename T>
Array<T> &Array<T>::operator=(const Array &other)
{
    if (this != &other)
    {
        delete[] _data;
        _size = other._size;
        _data = nullptr;

        if (_size > 0)
        {
            _data = new T[_size];
            for (int i = 0; i < _size; ++i)
            {
                _data[i] = other._data[i];
            }
        }
    }
    return *this;
}

template <typename T>
T &Array<T>::operator[](int index)
{
    if (index < 0 || index >= _size)
    {
        throw std::out_of_range("Array index out of range.");
    }
    return _data[index];
}

template <typename T>
const T &Array<T>::operator[](int index) const
{
    if (index < 0 || index >= _size)
    {
        throw std::out_of_range("Array index out of range.");
    }
    return _data[index];
}

template <typename T>
Array<T>::operator T *()
{
    return _data;
}

template <typename T>
Array<T>::operator const T *() const
{
    return _data;
}

template <typename T>
int Array<T>::size() const
{
    return _size;
}
