#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::isspace;

vector<string> split(const string& s)
{
    vector<string> words;
    string::size_type i=0;
    while(i!=s.size()){
        while(i!=s.size() && isspace(s[i])){
            ++i;
        }

        string::size_type j=i;
        while(j!=s.size() && !isspace(s[j])){
            ++j;
        }

        if(i!=j){
            words.push_back(s.substr(i,j-i));
            i=j;
        }
    }
    return words;
}

vector<string> extract_upper(vector<string>& v)
{
    vector<string> upper;
    vector<string>::size_type i=0, j=0;
    while(i!=v.size()){
        string s = v[i];
        bool flag=false;
        for(string::size_type k=0; k!=s.size(); ++k){
            if(s[k]>='A' && s[k]<='Z'){
                flag = true;
                break;
            }
        }
         if(flag){
            upper.push_back(v[i]);
        }else{
            v[j]=v[i];
            ++j;
            }
        ++i;
    }
    v.resize(j);
    return upper;
}
int main()
{   string s;
    vector<string> v, upper;
    while(getline(cin,s)){
        v=split(s);
        upper=extract_upper(v);
    }

    for(vector<string>::size_type i=0; i!=v.size(); ++i){
        cout<<"lowercase: "<<v[i]<<endl;
    }
    for(vector<string>::size_type i=0; i!=upper.size(); ++i){
        cout<<"uppercase: "<<upper[i]<<endl;
    }
}