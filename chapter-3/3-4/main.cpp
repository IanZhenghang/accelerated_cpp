#include <string>
#include <iostream>
#include <vector>

using std::cout;        using std::string;
using std::cin;         using std::vector;
using std::endl;

int main()
{
    vector<string> words;
    string word;
    while(cin>>word){
        words.push_back(word);
    }

    typedef vector<string>::size_type vec_sz;
    typedef string::size_type str_sz;
    vector<str_sz> length;
    vec_sz size = words.size();

    for(int i=0;i!=size;++i){
        str_sz str_size = words[i].size();
        length.push_back(str_size);
    }

    str_sz L=length[0];
    str_sz S=length[0];

    for(int i=0;i!=size;++i){
        if (length[i]>L){
            L=length[i];
        }
        else if(length[i]<S){
            S=length[i];
        }
    }

    cout<<L<<endl<<S<<endl;

    return 0;
}