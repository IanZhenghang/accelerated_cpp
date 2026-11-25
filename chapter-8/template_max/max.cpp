#include <iostream>

using std::cin;
using std::cout;
using std::endl;

template<class T>
T my_max(const T& left, const T& right)
{
    return  left>right ? left : right;
}

int main()
{
    int a,b;

    cin>>a>>b;

    cout<<my_max(a,b)<<endl;
}