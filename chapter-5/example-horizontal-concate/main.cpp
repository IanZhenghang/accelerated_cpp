#include <string>
#include <vector>
#include <cctype>
#include <iostream>
#include "split.h"
#include "frame.h"
#include "concatenation.h"

using std::cout;        using std::vector;
using std::cin;         using std::isspace;
using std::endl;        using std::getline;
using std::string;


int main()
{
    string s1;
    string s2;
    vector<string> v1 ;
    vector<string> ret1 ;
    vector<string> v2 ;
    vector<string> ret2 ;
    vector<string> vmerge;

    cout << "请输入第一行：" << endl;
    getline(cin, s1);

    cout << "请输入第二行：" << endl;
    getline(cin, s2);

    v1 = split(s1);
    v2 = split(s2);

    ret1 = frame(v1);
    ret2 = frame(v2);

    vmerge=hcat(ret2, ret1);

    for(vector<string>::size_type i=0; i!=vmerge.size(); ++i){
        cout<<vmerge[i]<<endl;
    }
    return 0;
}