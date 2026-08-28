#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <iterator>

using std::cout;        using std::copy;
using std::cin;         using std::string;
using std::endl;        using std::vector;

int main()
{
    vector<int> u(10,100);
    vector<int> v;
    copy(u.begin(), u.end(), back_inserter(v));

    cout<<"u"<<endl;
    for(vector<int>::const_iterator iter=u.begin(); iter!=u.end(); ++iter){
        cout<<*iter<<endl;
    }
    cout<<endl;
    cout<<"v"<<endl;
    for(vector<int>::const_iterator iter=v.begin(); iter!=v.end(); ++iter){
        cout<<*iter<<endl;
    }
}

// advantages: more flexible, there is no need to know the exact size of u or v in advance;
// disadvantages: we need to reallocate its memory several times as elements are added.