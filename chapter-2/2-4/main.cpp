#include <iostream>
#include <string>

using std::cin; using std::endl;
using std::cout; using std::string;

int main()
{
    cout<<"Please enter your first name: ";

    string name;
    cin>>name;

    const string greeting = "Hello, " + name + " !";
    const int pad = 1;

    const int rows = pad*2+3;
    const string::size_type cols = greeting.size()+pad*2+2;

    cout<<endl;

    for(int r=0;r!=rows;++r){
        if(r==0||r+1==rows){
            cout<<string(cols,'*');
        }else if(r==pad+1){
            cout<<"*"<<string(pad,' ')<<greeting<<string(pad,' ')<<"*";
        }else{
            cout<<"*"<<string(pad*2+greeting.size(),' ')<<"*";
        }
    cout<<endl;
    }
}