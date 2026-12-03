#include <bits/stdc++.h>

using namespace std;

struct Fraction
{
    int numerator, denominator;

    void simplify()
    {
        if (denominator < 0)
        {
            numerator = -numerator;
            denominator = -denominator;
        }

        int g = gcd(abs(numerator), abs(denominator));
        if (g > 0)
        {
            numerator /= g;
            denominator /= g;
        }
    }
};

ostream &operator<<(ostream &out, const Fraction &fraction)
{
    return out << fraction.numerator << '/' << fraction.denominator;
}

const int MAX_FRACTIONS = 10000;

template <typename T>
void readValue(const string &line, T &value)
{
    stringstream input(line);

    char extra;
    if (!(input >> value) || (input >> extra))
        throw invalid_argument("Gia tri khong hop le.");
}

void readValue(const string &line, Fraction &value)
{
    string fractionInput = line;
    replace(fractionInput.begin(), fractionInput.end(), '/', ' ');

    stringstream input(fractionInput);
    string numerator, denominator, extra;

    if (!(input >> numerator >> denominator) || (input >> extra))
        throw invalid_argument("Phai nhap dung tu so va mau so.");

    size_t numeratorEnd = 0, denominatorEnd = 0;

    Fraction parsed = {
        stoi(numerator, &numeratorEnd),
        stoi(denominator, &denominatorEnd)};

    if (numeratorEnd != numerator.length() || denominatorEnd != denominator.length())
        throw invalid_argument("Tu so va mau so phai la so nguyen.");
    if (parsed.denominator == 0)
        throw domain_error("Mau so khong duoc bang 0.");

    value = parsed;
}

template <typename T>
void readArray(int &n, T arr[])
{
    while (true)
    {
        string rawN;
        size_t idx;

        cout << "Moi thay nhap so luong " << (is_same<T, Fraction>::value ? "phan so" : "phan tu") << ": ";
        getline(cin, rawN);

        try
        {
            if (rawN.empty())
                throw invalid_argument("Khong duoc de trong.");

            n = stoi(rawN, &idx);
            if (idx != rawN.length())
                throw invalid_argument("So luong phai la so nguyen.");
            if (n <= 0)
                throw out_of_range("So luong phai lon hon 0.");
            if (n > MAX_FRACTIONS)
                throw out_of_range("So luong phai nam trong khoang tu 1 den " + to_string(MAX_FRACTIONS) + ".");

            break;
        }
        catch (const invalid_argument &e)
        {
            cerr << "[Loi nhap lieu]: " << e.what() << " Vui long thu lai.\n";
        }
        catch (const out_of_range &e)
        {
            cerr << "[Loi gia tri]: " << e.what() << " Vui long thu lai.\n";
        }
    }

    for (int i = 0; i < n; ++i)
    {
        while (true)
        {
            string line;
            if (is_same<T, Fraction>::value)
                cout << "Moi thay nhap phan so thu " << i + 1 << " (a/b hoac a b): ";
            else
                cout << "Moi thay nhap phan tu thu " << i + 1 << ": ";
            if (!getline(cin, line))
                throw runtime_error("Khong the doc du lieu tu input.");

            try
            {
                if (line.empty())
                    throw invalid_argument("Du lieu khong duoc de trong.");

                readValue(line, arr[i]);
                break;
            }
            catch (const invalid_argument &e)
            {
                cerr << "[Loi nhap lieu]: " << e.what() << " Vui long thu lai.\n";
            }
            catch (const out_of_range &)
            {
                cerr << "[Loi tran so]: Gia tri vuot qua gioi han cho phep.\n";
            }
            catch (const domain_error &e)
            {
                cerr << "[Loi toan hoc]: " << e.what() << "\n";
            }
        }
    }
}

template <typename T>
int compare(const T &a, const T &b)
{
    if (a < b)
        return -1;
    if (b < a)
        return 1;
    return 0;
}

int compare(const Fraction &A, const Fraction &B)
{
    long long left = 1ll * A.numerator * B.denominator;
    long long right = 1ll * B.numerator * A.denominator;

    if (left == right)
        return 0;
    if (left < right)
        return -1;
    return 1;
}

template <typename T>
bool ascending(const T &a, const T &b)
{
    return compare(a, b) < 0;
}

template <typename T>
bool descending(const T &a, const T &b)
{
    return compare(a, b) > 0;
}

template <typename T, typename Compare>
void Sort(T *arr, int size, Compare criteria)
{
    for (int i = 0; i < size; ++i)
    {
        int minIdx = i;

        for (int j = i + 1; j < size; ++j)
            if (criteria(arr[j], arr[minIdx]))
                minIdx = j;

        if (minIdx != i)
            swap(arr[i], arr[minIdx]);
    }
}

template <typename T>
void sortAndPrint(T arr[], int size)
{
    int order;
    cout << "Moi thay chon thu tu sap xep (1: tang dan, 2: giam dan): ";
    if (!(cin >> order) || (order != 1 && order != 2))
    {
        cerr << "Lua chon khong hop le.\n";
        return;
    }

    if (order == 1)
        Sort(arr, size, ascending<T>);
    else
        Sort(arr, size, descending<T>);

    cout << "Mang sau khi sap xep:\n";
    for (int i = 0; i < size; ++i)
        cout << arr[i] << '\n';
}

int main()
{
    int type;
    cout << "Chon kieu du lieu (1: int, 2: float, 3: long long, 4: double, 5: Fraction): ";
    if (!(cin >> type) || type < 1 || type > 5)
    {
        cerr << "Lua chon kieu du lieu khong hop le.\n";
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (type == 1)
    {
        int values[MAX_FRACTIONS];
        int n;
        readArray(n, values);
        sortAndPrint(values, n);
    }
    else if (type == 2)
    {
        float values[MAX_FRACTIONS];
        int n;
        readArray(n, values);
        sortAndPrint(values, n);
    }
    else if (type == 3)
    {
        long long values[MAX_FRACTIONS];
        int n;
        readArray(n, values);
        sortAndPrint(values, n);
    }
    else if (type == 4)
    {
        double values[MAX_FRACTIONS];
        int n;
        readArray(n, values);
        sortAndPrint(values, n);
    }
    else
    {
        Fraction fraction[MAX_FRACTIONS];
        int n;
        readArray(n, fraction);
        sortAndPrint(fraction, n);
    }

    return 0;
}