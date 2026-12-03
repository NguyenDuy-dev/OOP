#include "DynamicArr.h"

void DynamicArray::PushBack(int value)
{
    if (_len + 1 > 300000)
    {
        return;
    }

    int newLen = _len + 1;
    int *newArr = new int[newLen];
    for (int i = 0; i < _len; ++i)
    {
        newArr[i] = _arr[i];
    }
    newArr[_len] = value;

    delete[] _arr;
    _arr = nullptr;

    _len = newLen;
    _arr = newArr;
}

int DynamicArray::GetAt(int index)
{
    if (index < 0 || index >= _len)
    {
        return -1e9 - 7;
    }

    return _arr[index];
}

DynamicArray::DynamicArray() : _arr(nullptr), _len(0) {}

DynamicArray::DynamicArray(int *arr, const int len) : _arr(arr), _len(len) {}

DynamicArray::DynamicArray(const DynamicArray &other) : _arr(nullptr), _len(0)
{
    if (other._len <= 0 || !other._arr)
        return;

    _len = other._len;
    _arr = new int[_len];
    for (int i = 0; i < _len; ++i)
        _arr[i] = other._arr[i];
}

DynamicArray::~DynamicArray()
{
    if (_arr)
    {
        for (int i = 0; i < _len; ++i)
            _arr[i] = 0;

        delete[] _arr;
        _arr = nullptr;
        _len = 0;
    }
}

std::string DynamicArray::ToString() const
{
    std::ostringstream oss;
    oss << '[';
    for (int i = 0; i < _len; ++i)
    {
        if (i < _len - 1)
            oss << _arr[i] << ", ";
        else
            oss << _arr[i];
    }
    oss << ']';

    return oss.str();
}

DynamicArray *DynamicArray::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, ", ");
    int len = tokens.size();
    int *arr = new int[len + 3];

    for (int i = 0; i < len; ++i)
    {
        arr[i] = stoi(tokens[i]);
    }

    DynamicArray *dA = new DynamicArray(arr, len);

    return dA;
}

std::istream &operator>>(std::istream &inp, DynamicArray &arr)
{
    int *newArr, newLen;

    if (inp >> newLen && newLen >= 0 && newLen <= 300000)
    {
        newArr = new int[newLen];

        for (int i = 0; i < newLen; ++i)
        {
            if (!(inp >> newArr[i]))
            {
                for (int j = 0; j < i; ++j)
                    newArr[j] = 0;

                delete[] newArr;
                newArr = nullptr;

                inp.setstate(std::ios::failbit);
                return inp;
            }
        }

        delete[] arr._arr;
        arr._arr = newArr;
        arr._len = newLen;
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const DynamicArray &arr)
{
    out << arr.ToString();
    return out;
}
