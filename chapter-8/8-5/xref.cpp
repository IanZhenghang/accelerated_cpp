#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iterator>
#include <algorithm>
#include <list>
#include <map>

using std::cout;            using std::vector;
using std::cin;             using std::string;
using std::endl;            using std::isspace;
using std::map;             using std::istream;
using std::reverse;         using std::ostream_iterator;
using std::back_inserter;   using std::list;

vector<string> split(const string& str)
{
    vector<string> ret;
    string::const_iterator i=str.begin();

    while(i!=str.end()){
        while(i!=str.end() && isspace(*i))
            ++i;

        string::const_iterator j=i;
        while(j!=str.end() && !isspace(*j))
            ++j;

        if(i!=j){
            ret.push_back(string(i,j));
            i=j;
        }
    }

    return ret;
}

template<class Out>
void xref(istream& in, Out out, vector<string> find_words(const string&)=split)
{
    string line;
    int line_number=0;
    map<string, vector<int> > ret;

    while(getline(in, line)){
        ++line_number;
        
        vector<string> words=find_words(line);

        for(vector<string>::const_iterator it=words.begin(); it!=words.end(); ++it){
            ret[*it].push_back(line_number);
        }
    }

    for(map<string, vector<int> >::const_iterator iter = ret.begin(); iter != ret.end(); ++iter){

        *out = iter->first;
        ++out;
        *out = " occurs on line(s): ";
        ++out;

        const vector<int>& lines = iter->second;
        for(vector<int>::const_iterator it=lines.begin(); it!=lines.end(); ++it){
            if(it != lines.begin()){
                *out = ",";
                ++out;
            }
            *out = std::to_string(*it);
            ++out;
        }

        *out = "\n";
    }
}

int main()
{

    // vector<string> vec ;
    // xref(cin, std::back_inserter(vec));
    // for(vector<string>::const_iterator iter = vec.begin(); iter != vec.end(); ++iter){
    //     cout<<*iter<<" ";
    // }
    // cout<<endl;

    list<string> lis ;
    xref(cin, std::back_inserter(lis));
    for(list<string>::const_iterator iter = lis.begin(); iter != lis.end(); ++iter){
        cout<<*iter<<" ";
    }
    cout<<endl;

    // xref(cin, ostream_iterator<string>(cout," "));
    // cout<<endl;
    // return 0;
}
