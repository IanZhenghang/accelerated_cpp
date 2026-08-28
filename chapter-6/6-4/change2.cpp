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
    vector<int> v(10);
    copy(u.begin(), u.end(), v.begin());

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

// advantages: easy, the whole process is simple;
// disadantages: the size of v should be specified in advance, and the initial value of each element of v is 0 and then 0 is covered by 100, so1we need to make sure the size of v is large enough to hold all the elemnts form u.