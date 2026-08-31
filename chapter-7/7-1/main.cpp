#include <iostream>
#include <string>
#include <map>
#include <iterator>
#include <vector>

using std::cout;        using std::map;
using std::cin;         using std::string;
using std::endl;        using std::vector;       

int main()
{
    string s;
    map<string, int> counters_0;
    map<int, vector<string> > counters_1;

    while(cin>>s)
        ++counters_0[s];

    
    for(map<string, int>::const_iterator it=counters_0.begin(); it!=counters_0.end(); ++it){
        counters_1[it->second].push_back(it->first);
    }

    for(map<int, vector<string> >::const_iterator it=counters_1.begin(); it!=counters_1.end(); ++it){
        cout<<it->first<<'\t';
        vector<string> v = it->second;
        vector<string>::const_iterator i=v.begin();
        if(!v.empty()){
            cout<<*i;
            ++i;
        }
        while(i!=v.end()){
            cout<<" "<<*i;
            ++i;
        }
        cout<<endl;
    }

    return 0;
}