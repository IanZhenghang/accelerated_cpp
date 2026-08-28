#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using std::cout;        using std::copy;
using std::cin;         using std::string;
using std::endl;        using std::vector;

int main()
{
    vector<int> u(10,100);
    vector<int> v;
    copy(u.begin(), u.end(), v.begin());

    for(vector<int>::const_iterator iter=u.begin(); iter!=u.end(); ++iter){
        cout<<*iter<<endl;
    }

    for(vector<int>::const_iterator iter=v.begin(); iter!=v.end(); ++iter){
        cout<<*iter<<endl;
    }
}
// The fragment creates a vector<int> u that contains ten elements,
// each of which is 100. It then defines an empty vector<int> v,
// and tries to copy all the elements from u into v starting at v.begin().
//
// However, v is empty, so v does not contain enough elements to receive the copied values.
// Therefore, writing through v.begin() results in undefined behavior.
// 
// ian@ian-virtual-machine:~/Desktop/Accelerated-C++/chapter-6/6-3$ g++ -g main.cpp -o main
// ian@ian-virtual-machine:~/Desktop/Accelerated-C++/chapter-6/6-3$ ./main
// Segmentation fault (core dumped)