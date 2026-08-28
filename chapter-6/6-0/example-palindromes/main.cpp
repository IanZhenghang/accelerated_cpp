#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cin;         using std::vector;
using std::cout;        using std::string;
using std::endl;        using std::equal;

bool is_palidrome (const string& s)
{
    return equal(s.begin(), s.end(), s.rbegin());
}

int main()
{
    string s;
    bool flag=false;
    while(cin>>s){
        flag=is_palidrome(s);
        if(flag==true){
            cout<<s<<" is a palindrome."<<endl;
        }else
            cout<<s<<" is not a palindrome."<<endl;
    }
}