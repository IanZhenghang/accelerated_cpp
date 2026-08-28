#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::copy;
using std::back_inserter;

int main()
{
    vector<string> bottom, ret;
    string s;
    while(cin>>s){
        bottom.push_back(s);
        ret.push_back(s);
    }

    copy(bottom.begin(), bottom.end(), back_inserter(ret));
    cout<<endl;
    for(vector<string>::const_iterator iter=ret.begin(); iter!=ret.end(); ++iter){
        cout<<*iter<<endl;
    }
}