#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include "split.h"

using std::cout;        using std::vector;
using std::cin;         using std::isspace;
using std::endl;        using std::getline;
using std::string;


int main()
{
    string s;
    while(getline(cin,s)){
        vector<string> v = split(s);

        for(vector<string>::size_type i=0; i!=v.size(); ++i){
            cout<<v[i]<<endl;
        }
    }
    return 0;
}