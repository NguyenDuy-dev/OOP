#include "Point.h"

class DynamicArray
{
private:
    int *_arr, _len;

public:
    void PushBack(int value);
    int GetAt(int index);
    int GetLength()
    {
        return _len;
    }

    DynamicArray();
    DynamicArray(int *arr, const int len);
    DynamicArray(const DynamicArray &);
    ~DynamicArray();

    std::string ToString() const;
    static DynamicArray *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, DynamicArray &arr);
    friend std::ostream &operator<<(std::ostream &out, const DynamicArray &arr);
};
