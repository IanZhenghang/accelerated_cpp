#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using std::cout;        using std::string;
using std::cin;         using std::vector;
using std::endl;

int main()
{

vector<string> words;
string word;
typedef vector<string>::size_type vec_sz;

while(cin>>word){
    words.push_back(word);
}

vec_sz size=words.size();
// vector<int> counts;
vector<bool> flags(size,false);

for(int i=0;i!=size;++i){

    if(flags[i]){
        continue;
    }

    int count=0;
    for(int j=0;j!=size;++j){
        if(words[i]==words[j]){
            ++count;
            flags[j]=true;
        }
    }
    // counts.push_back(count);
    cout<<endl<<"The word: "<<words[i]<<" appears "<<count<<" times."<<endl;
}


// for(int k=0;k!=size;++k){
//     cout<<endl<<"The word: "<<words[k]<<" appears "<<counts[k]<<" times."<<endl;
// }

return 0;
}