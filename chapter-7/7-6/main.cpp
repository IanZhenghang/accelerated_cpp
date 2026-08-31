#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <map>

using std::cin;             using std::string;
using std::cout;            using std::vector;
using std::endl;            using std::istream;
using std::isspace;         using std::logic_error;
using std::domain_error;    using std::rand;
using std::map;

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

void gen_aux(const Grammar& g, const string& word, vector<string>& ret)
{
    Rule_collection stack;
    Grammar::const_iterator it=g.find(word);
    if(it==g.end())
        throw logic_error("empty rule");
    const Rule_collection& c=it->second;
    const Rule& r=c[nrand(c.size())];
    stack.push_back(Rule(r.rbegin(),r.rend()));

    while(!stack.empty()){
        
        if(stack.back().empty()){
            stack.pop_back();
            continue;
        }

        string s=stack.back().back();
        stack.back().pop_back();

        if(!bracketed(s)){
            ret.push_back(s);
        }else{
            Grammar::const_iterator it=g.find(s);
            if(it==g.end())
                throw logic_error("empty rule");
            const Rule_collection& c=it->second;
            const Rule& r=c[nrand(c.size())];
            stack.push_back(Rule(r.rbegin(), r.rend()));
        }

    }
    
}

vector<string> gen_sentence(const Grammar& g)
{
    vector<string> ret;
    gen_aux(g, "<sentence>", ret);
    return ret;
}

int main()
{
    vector<string> sentence=gen_sentence(read_grammar(cin));

    vector<string>::const_iterator it=sentence.begin();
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