#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include "split.h"
#include "frame.h"

using std::cout;        using std::vector;
using std::cin;         using std::isspace;
using std::endl;        using std::getline;
using std::string;


int main()
{
    string s;

    while(getline(cin,s)){
        vector<string> v = split(s);
        vector<string> ret =  frame(v);

        for(vector<string>::size_type i=0; i!=ret.size(); ++i){
            cout<<ret[i]<<endl;
        }
    }

    return 0;
}