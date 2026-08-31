#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <map>

using std::cout;            using std::vector;
using std::cin;             using std::string;
using std::endl;            using std::isspace;
using std::map;             using std::istream;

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

map<string, vector<int> > xref(istream& in, vector<string> find_words(const string&)=split)
{
    string line;
    int line_number=0;
    map<string, vector<int> > ret;

    while(getline(in, line)){
        ++line_number;
        
        vector<string> words=find_words(line);

        for(vector<string>::const_iterator it=words.begin(); it!=words.end(); ++it){
            if(ret[*it].empty() || ret[*it].back()!=line_number)
                ret[*it].push_back(line_number);
        }
    }

    return ret;
}

int main()
{
    map<string, vector<int> > ret=xref(cin);

    for(map<string, vector<int> >::const_iterator it=ret.begin(); it!=ret.end(); ++it){

        cout<<it->first<<" occurs on line(s): ";

        vector<int>::const_iterator line_it=it->second.begin();
        cout<<*line_it;
        ++line_it;

        while(line_it!=it->second.end()){
            int count=0;
            while(count!=5 && line_it!=it->second.end()){
                cout<<", "<<*line_it;
                ++line_it;
                ++count;
            }
            cout<<endl;
        }

        cout<<endl;
    }

    return 0;
}