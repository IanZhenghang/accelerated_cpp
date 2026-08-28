#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iterator>
#include <algorithm>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::back_inserter;
using std::isspace;     using std::find_if;
using std::getline;

bool space(char c)
{
    return isspace(c);
}

bool not_space(char c)
{
    return !isspace(c);
}

vector<string> split(const string& str)
{
    typedef string::const_iterator iter;
    vector<string> ret;

    iter i=str.begin();
    while(i!=str.end()){
        i = find_if(i, str.end(), not_space);
        iter j = find_if(i, str.end(), space);

        if(i!=str.end())
            ret.push_back(string(i,j));
        i=j;
    }
    return ret;
}

int main()
{
    vector<string> ret;
    string s;
    while(getline(cin, s)){
        ret = split(s);
        cout<<endl;
        for(vector<string>::const_iterator iter = ret.begin(); iter!=ret.end(); ++iter)
            cout<<*iter<<endl;
    }
}