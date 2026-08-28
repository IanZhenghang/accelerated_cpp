#include <vector>
#include <string>
#include "concatenation.h"
#include "frame.h"

using std::vector;
using std::string;

vector<string> vcat(const vector<string>& top, const vector<string>& bottom)
{
    vector<string> ret=top;

    for(vector<string>::const_iterator iter=bottom.begin(); iter!=bottom.end(); ++iter){
        ret.push_back(*iter);
    }
    //ret.insert(ret.end(), bottom.begin(), bottom.end()); 

    return ret;
}

vector<string> hcat(const vector<string>& right, const vector<string>& left)
{
    vector<string> ret;

    string::size_type width1=width(left)+1;
    vector<string>::const_iterator i=left.begin(), j=right.begin();

    while(i!=left.end()||j!=right.end()){
        string s;
        if(i!=left.end()){
            s=*i;
            ++i;
        }

        s += string(width1-s.size(),' ');

        if(j!=right.end()){
            s+=*j;
            ++j;
        }
        
        ret.push_back(s);
    }
    return ret;
}