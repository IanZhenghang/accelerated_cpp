#include <iostream>
#include <vector>
#include <string>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::istream;

struct word_info {
    vector<string>::size_type len;
    vector<string> uni_word;
    vector<int> counts;
};

vector<string> find_uni(const vector<string>& words)
{
    vector<string> uni_word;
    vector<bool> flags (words.size(),false);
    for(vector<string>::size_type i=0; i!=words.size(); ++i){
        if(flags[i]){
            continue;
        }
        for(vector<string>::size_type j=i; j!=words.size(); ++j){
            if(words[i]==words[j]){
                flags[j]=true;
            }
        }
        uni_word.push_back(words[i]);
    }
    return uni_word;
}

vector<int> count_uni(const vector<string>& uni_word, const vector<string>& words)
{
    vector<int> counts;
    for(vector<string>::size_type i=0; i!=uni_word.size(); ++i){
        int count = 0;
        for(vector<string>::size_type j=0; j!=words.size(); ++j){
            if(uni_word[i]==words[j]){
                ++count;
            }
        }
        counts.push_back(count);
    }
    return counts;
}

word_info read_and_count(istream& in, vector<string>& words)
{
    word_info w;

    if(in){
        words.clear();
        string word;
        while(in>>word){
            words.push_back(word);
        }
        in.clear();
    }

    w.len = words.size();
    w.uni_word = find_uni(words);
    w.counts = count_uni(w.uni_word, words);

    return w;
}

int main()
{
    cout<<"Please enter several words"<<endl;
    vector<string> words;
    word_info w;
    w = read_and_count(cin, words);
    cout<<w.len<<" words appear in the input."<<endl;
    for(vector<string>::size_type i=0; i!=w.uni_word.size(); ++i){
        cout<<w.uni_word[i]<<" appears "<<w.counts[i]<<" times."<<endl;
    }

}