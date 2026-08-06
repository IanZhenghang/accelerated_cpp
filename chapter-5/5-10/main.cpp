#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout;    using std::vector;
using std::cin;     using std::string;
using std::endl;    using std::max;

vector<string> find_pali(const vector<string>& v)
{
    vector<string> pali;
    typedef vector<string>::size_type vec_size;
    vec_size i=0;

    while(i!=v.size()){
        string::size_type j=0;
        string s=v[i];
        bool flag = true;
        while(j!=s.size()/2){
            if(s[j]!=s[s.size()-1-j]){
                flag=false;
            }
            ++j;
        }
        if(flag==true){
            pali.push_back(v[i]);
        }
        ++i;
    }
    return pali;
}

int main()
{
    vector<string> v, pali;
    string x;
    while(cin>>x){
        v.push_back(x);
    }

    pali=find_pali(v);

    string::size_type maxlen=0;
    vector<string>::size_type i=0;
    while(i!=pali.size()){
        maxlen=max(maxlen,pali[i].size());
        ++i;
    }
    cout<<"THe maxlen is : "<<maxlen<<endl;
    for(vector<string>::size_type j=0; j!=pali.size(); ++j){
        if(pali[j].size()==maxlen){
            cout<<pali[j]<<endl;
        }
    }
}