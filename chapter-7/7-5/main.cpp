#include <iostream>
#include <stdexcept>
#include <string>
#include <list>
#include <cctype>
#include <cstdlib>
#include <map>
#include <iterator>

using std::cin;             using std::string;
using std::cout;            using std::list;
using std::endl;            using std::istream;
using std::isspace;         using std::logic_error;
using std::domain_error;    using std::rand;
using std::map;             using std::advance;

typedef list<string> Rule;
typedef list<Rule> Rule_collection;
typedef map<string, Rule_collection> Grammar;

list<string> split(const string& s)
{
    list<string> ret;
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
        list<string> entry=split(line);
        if(!entry.empty()){
            list<string>::iterator it=entry.begin();
            ++it;
            ret[*entry.begin()].push_back(Rule(it, entry.end()));
    }}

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

void gen_aux(const Grammar& g, const string& word, list<string>& ret)
{
    if(!bracketed(word)){
        ret.push_back(word);
    } else{
        Grammar::const_iterator it = g.find(word);

        if(it==g.end())
            throw logic_error("empty rule");

        const Rule_collection& c=it->second;

        Rule_collection::const_iterator i=c.begin();
        advance(i,nrand(c.size()));
        const Rule& r=*i;

        for(Rule::const_iterator i=r.begin(); i!=r.end(); ++i)
            gen_aux(g, *i, ret);

    }
}

list<string> gen_sentence(const Grammar& g)
{
    list<string> ret;
    gen_aux(g, "<sentence>", ret);
    return ret;
}

int main()
{
    list<string> sentence=gen_sentence(read_grammar(cin));

    list<string>::const_iterator it=sentence.begin();
    if(!sentence.empty()){
        cout<<*it;
        ++it;
    }

    while(it!=sentence.end()){
        cout<<" "<<*it;
        ++it;
    }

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