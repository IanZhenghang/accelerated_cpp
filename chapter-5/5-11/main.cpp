#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout;    using std::vector;
using std::cin;     using std::string;
using std::endl;    using std::max;

vector<string> find_no(const vector<string>& v)
{
    vector<string> no;

    vector<string>::size_type i=0;
    while(i!=v.size()){
        bool flag_a = true;
        bool flag_d = true;
        string s=v[i];
        string::size_type j=0;
        while(j!=s.size()){
            if(s[j]=='b' || s[j]=='d' || s[j]=='f' || s[j]=='h' || s[j]=='k' ||s[j]=='l' || s[j]=='t')
                flag_a=false;
            if(s[j]=='g' || s[j]=='j' || s[j]=='p' || s[j]=='q' || s[j]=='y')
                flag_d=false;
            ++j;
        }
        if(flag_a==true && flag_d==true)
            no.push_back(v[i]);
        ++i;
    }
    return no;
}

int main()
{   
    vector<string> v, no;
    string x;
    while(cin>>x){
        v.push_back(x);
    }

    no=find_no(v);

    string::size_type maxlen=0;
    for(vector<string>::size_type i=0; i!=no.size(); ++i)
        maxlen = max(maxlen,no[i].size());

    cout<<"The longest length is "<<maxlen<<endl;

    for(vector<string>::size_type j=0; j!=no.size(); ++j){
        if(no[j].size()==maxlen)
        cout<<no[j]<<endl;
    }

}