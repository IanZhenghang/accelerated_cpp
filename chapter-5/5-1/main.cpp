#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
#include <list>
#include <algorithm>

using std::cout;        using std::string;
using std::cin;         using std::vector;
using std::endl;        using std::isspace;
using std::list;        using std::setw;
using std::sort;        using std::max;
using std::left;        using std::right;

struct rotation_info {
    list<string> rotation;
    vector<string> left;
    vector<string> right;
    vector<string>::size_type separator;
};

list<string> split(const string& s)
{
    list<string> ret;
    typedef string::size_type str_size;
    str_size i=0;
    while(i!=s.size()){
        while(i!=s.size() && isspace(s[i]))
            ++i;

        str_size j=i;

        while(j!=s.size() && !isspace(s[j]))
            ++j;

        if(i!=j){
        ret.push_back(s.substr(i,j-i));
        i=j;
    }
    }

    return ret;

}

vector<rotation_info> rotate(const list<string>& sp)
{
    vector<rotation_info> rotations;
    list<string> words = sp;
    rotations.resize(sp.size());

    typedef list<string>::size_type list_size ;

    for(list_size i=0; i!=sp.size(); ++i){
        if(i==0){
            rotations[i].rotation=words;
            rotations[i].separator=i;
        }else{
        string first = *words.begin();
        words.erase(words.begin());
        words.push_back(first);
        rotations[i].rotation=words;
        rotations[i].separator=i;}
    }
    return rotations;
}

void unrotate(vector<rotation_info>& rotations)
{
    typedef vector<rotation_info>::size_type vec_size;
    typedef list<string>::size_type list_size;
    typedef list<string>::const_iterator const_iter;
    for(vec_size i=0; i!=rotations.size(); ++i){
        list_size r = rotations[i].rotation.size()-rotations[i].separator;
        list_size j=0;
        const_iter it = rotations[i].rotation.begin();
        while(j!=r){
            ++j;
            ++it;
        }    
        const_iter it1 = rotations[i].rotation.begin();
        while(it1!=it){
            rotations[i].right.push_back(*it1);
            ++it1;
        }
        while(it!=rotations[i].rotation.end()){
            rotations[i].left.push_back(*it);
            ++it;
        }
    }
}

string join(const vector<string>& words)
{
    string result;

    for (vector<string>::size_type i = 0; i!=words.size(); ++i) {
        if (i != 0)
            result += ' ';

        result += words[i];
    }

    return result;
}

void lower(string& str)
{
    for(string::size_type i=0; i!=str.size(); ++i){
        if(str[i]>='A' && str[i]<='Z'){
            str[i]=str[i]-'A'+'a';
        }
    }
}

bool compare(const rotation_info& x, const rotation_info& y)
{
    string w1 = join(x.right);
    string w2 = join(y.right);
    lower(w1);
    lower(w2);
    return w1<w2;
}

int main()
{
    string s1, s2;
    cout << "first" << endl;
    getline(cin, s1);
    cout << "second" << endl;
    getline(cin, s2);

    list<string> sp1 = split(s1);
    list<string> sp2 = split(s2);

    vector<rotation_info> rot1 = rotate(sp1);
    vector<rotation_info> rot2 = rotate(sp2);

    unrotate(rot1);
    unrotate(rot2);

    rot1.insert(rot1.end(),rot2.begin(),rot2.end());
    sort(rot1.begin(),rot1.end(),compare);
    
    string::size_type maxlen_l = 0;
    string::size_type maxlen_r = 0;

    for (vector<rotation_info>::size_type i = 0;
         i != rot1.size(); ++i) {
        string left_text = join(rot1[i].left);
        maxlen_l = max(maxlen_l, left_text.size());
    }
    for (vector<rotation_info>::size_type i = 0;
         i != rot1.size(); ++i) {
        string right_text = join(rot1[i].right);
        maxlen_r = max(maxlen_r, right_text.size());
    }

    cout<<endl;
    for(vector<rotation_info>::size_type i=0; i!=rot1.size(); ++i){
        string left_text = join(rot1[i].left);
        string right_text = join(rot1[i].right);
        cout<<right<<setw(maxlen_l)<<left_text
            <<string(5,' ')
            <<left<<setw(maxlen_r)<<right_text
            <<endl;
    }

    return 0;
}