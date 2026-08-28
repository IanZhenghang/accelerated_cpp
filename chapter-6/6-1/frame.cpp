#include "frame.h"
#include <string>
#include <vector>
#include <algorithm>

using std::string;
using std::vector;
using std::max;

string::size_type width(const vector<string>& v)
{
    string::size_type maxlen=0;

    for(vector<string>::size_type i=0; i!=v.size(); ++i){
        maxlen = max(maxlen,v[i].size());
    }

    return maxlen;
}

vector<string> frame(const vector<string>& v)
{
    vector<string> ret;
    string::size_type maxlen=width(v);
    string border (maxlen+4, '*');

    ret.push_back(border);

    for(vector<string>::const_iterator iter=v.begin(); iter!=v.end(); ++iter){
        ret.push_back("* "+ *iter + string(maxlen-iter->size(),' ')+ " *");
    }

    ret.push_back(border);
    return ret;
}