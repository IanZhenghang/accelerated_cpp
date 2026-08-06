#include <iostream>
#include <vector>
#include <string>
#include "frame.h"

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;


int main()
{
    vector<string> v,r;
    r=frame(v);
    for(vector<string>::size_type i=0; i!=r.size(); ++i){
        cout<<r[i]<<endl;
    }
    return 0;
}