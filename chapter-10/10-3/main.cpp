#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

using std::cout;        using std::domain_error;
using std::endl;        using std::sort;
using std::vector;      using std::copy;

template <class T>
double median(const T* begin, const T* end)
{
    if (begin == end)
        throw domain_error("median of empty range");

    size_t size = end-begin;

    T* temp = new T[size];
    copy(begin, end, temp);
    sort(temp, temp+size);

    T* mid = temp + size/2;
    
    return size%2==0 ? (*(mid-1)+*mid)/2.0 : *mid;
}

int main()
{
    int a[] = {7, 1, 3};
    double b[] = {1.1, 2.2, 3.3, 4.4};
    vector<int> c = {1, 2, 3, 4};
    vector<double> d = {1.1, 2.2, 3.3};
    size_t len_a = sizeof(a)/sizeof(*a);
    size_t len_b = sizeof(b)/sizeof(*b);
    size_t len_c = c.size();
    size_t len_d = d.size();
    double* p;
    try {
        p = new double(median(a, a + len_a));
        cout<<*p<<endl;
        delete p;
        p = new double(median(b, b + len_b));
        cout<<*p<<endl;
        delete p;
        p = new double(median(&c[0], &c[0] + len_c));
        cout<<*p<<endl;
        delete p;
        p = new double(median(&d[0], &d[0] + len_d));
        cout<<*p<<endl;
        delete p;
    } catch (const domain_error& e) {
        cout << e.what() << endl;      
    }

    return 0;
}
