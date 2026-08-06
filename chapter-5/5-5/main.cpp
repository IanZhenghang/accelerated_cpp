#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::isspace;
using std::max;

vector<string> split(const string& s)
{
    vector<string> words;

    string::size_type i=0;
    while(i!=s.size()){
        while(i!=s.size() && isspace(s[i]))
            ++i;

        string::size_type j=i;
        while(j!=s.size() && !isspace(s[j]))
            ++j;

        if(i!=j){
            words.push_back(s.substr(i,j-i));
            i=j;
        }
    }

    return words;
}

vector<string> center(const vector<string>& words)
{
    vector<string> centered;
    string::size_type maxlen=0;

    typedef vector<string>::size_type vec_size;
    for(vec_size i=0; i!=words.size(); ++i){
        maxlen = max(words[i].size(), maxlen);
    }

    string edge=string(maxlen+4,'*');
    centered.push_back(edge);

    for(vec_size i=0; i!=words.size(); ++i){
        string::size_type blanks=maxlen-words[i].size();
        string left_pad = string(blanks/2, ' ');
        string right_pad = string(blanks-left_pad.size(),' ');
        string this_line = "* "+left_pad+words[i]+right_pad+" *";
        centered.push_back(this_line);
    }

    centered.push_back(edge);

    return centered; 
}

int main()
{
    string s;
    vector<string> words,centered;
    while(getline(cin,s)){
        // words=split(s);
        words.push_back(s);
    }

    centered = center(words);
    for(vector<string>::size_type i=0; i!=centered.size(); ++i){
        cout<<centered[i]<<endl;
    }
}
