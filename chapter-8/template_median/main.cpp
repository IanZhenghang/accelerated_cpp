#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>

using std::cout;        using std::domain_error;
using std::cin;         using std::vector;
using std::endl;        using std::sort;

template<class T>
T my_median(vector<T> v)
{   
    typedef typename vector<T>::size_type vec_sz;

    vec_sz size = v.size();
    if(size==0)
        throw domain_error("median of empty vector");
    
    sort(v.begin(), v.end());

    vec_sz mid = size/2;

    return size%2==0 ? (v[mid]+v[mid-1])/2 : v[mid];

}

int main()
{
    vector<double> nums;
    double x,y;
    while(cin>>x)
        nums.push_back(x);
    y = my_median(nums);
    cout<<"median:"<<y<<endl;
    return 0;
}