#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <list>
#include <map>

using std::cin;             using std::string;
using std::cout;            using std::vector;
using std::endl;            using std::istream;
using std::isspace;         using std::logic_error;
using std::domain_error;    using std::rand;
using std::map;             using std::ostream_iterator;
using std::list;

typedef vector<string> Rule;
typedef vector<Rule> Rule_collection;
typedef map<string, Rule_collection> Grammar;

vector<string> split(const string& s)
{
    vector<string> ret;
    string::const_iterator i=s.begin();

    while(i!=s.end()){

        while(i!=s.end() && isspace(*i))
            ++i;

        string::const_iterator j=i;
        while(j!=s.end() && !isspace(*j))
            ++j;

        if(i!=j){
            ret.push_back(string(i,j));
            i=j;
        }
    }

    return ret;
}

Grammar read_grammar(istream& in)
{
    Grammar ret;
    string line;

    while(getline(in,line)){
        vector<string> entry=split(line);
        if(!entry.empty())
            ret[entry[0]].push_back(Rule(entry.begin()+1, entry.end()));
    }

    return ret;
}

bool bracketed(const string& s)
{
    return s.size()>1 && s[0]=='<' && s[s.size()-1]=='>';
}

int nrand(int n)
{
    if(n<=0 || n>RAND_MAX)
        throw domain_error("Argument to nrand is out of range");

    const int bucket_size=RAND_MAX/n;
    int r;

    do r=rand()/bucket_size;
    while(r>=n);

    return r;
}

template<class Out>
void gen_aux(const Grammar& g, const string& word, Out& out)
{
    if(!bracketed(word)){
            *out =  word;
            ++out;
    } else{
        Grammar::const_iterator it = g.find(word);

        if(it==g.end())
            throw logic_error("empty rule");

        const Rule_collection& c=it->second;

        const Rule& r=c[nrand(c.size())];

        for(Rule::const_iterator i=r.begin(); i!=r.end(); ++i)
            gen_aux(g, *i, out);

    }
}

template<class Out>
void gen_sentence(const Grammar& g, Out out)
{
    gen_aux(g, "<sentence>", out);
}

int main()
{
    const Grammar gram = read_grammar(cin);

    vector<string> vec ;
    gen_sentence(gram, std::back_inserter(vec));
    for(vector<string>::const_iterator iter = vec.begin(); iter != vec.end(); ++iter){
        cout<<*iter<<" ";
    }
    cout<<endl;

    list<string> lis ;
    gen_sentence(gram, std::back_inserter(lis));
    for(list<string>::const_iterator iter = lis.begin(); iter != lis.end(); ++iter){
        cout<<*iter<<" ";
    }
    cout<<endl;

    gen_sentence(gram, ostream_iterator<string>(cout," "));
    cout<<endl;
    
    return 0;
}

// <noun> cat
// <noun> dog
// <noun> table
// <noun-phrase> <noun>
// <noun-phrase> <adjective> <noun-phrase>
// <adjective> large
// <adjective> brown
// <adjective> absurd
// <verb> jumps
// <verb> sits
// <location> on the stairs
// <location> under the sky
// <location> wherever it wants
// <sentence> the <noun-phrase> <verb> <location>