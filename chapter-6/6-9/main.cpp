#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <numeric>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::accumulate;

int main()
{
    vector<string> letters;
    string s;
    while(cin>>s){
        letters.push_back(s);
    }

    string x = accumulate(letters.begin(), letters.end(), string());

    cout<<x<<endl;
}