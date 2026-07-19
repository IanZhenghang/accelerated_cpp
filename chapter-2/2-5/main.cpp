#include <iostream>
#include <string>

using std::cin; using std::endl;
using std::cout; using std::string;

int main()
{
    const int length = 5;
    const int width = 3;
    const int height = 4;
// Square
    cout<<"Print square frame: "<<endl;
    for(int r=0; r!= length;++r){
        int c = 0;
        while(c!=length){
            if(r==0||r==length-1||c==0||c==length-1){
                cout<<"*";
            }else{
                cout<<' ';
            }
            ++c;
        }
        cout<<endl;
    }
// Rectangle
    cout<<"Print rectangle frame: "<<endl;
    for(int r=0; r!= height;++r){
            int c = 0;
            while(c!=width){
                if(r==0||r==height-1||c==0||c==width-1){
                    cout<<"*";
                }else{
                    cout<<' ';
                }
                ++c;
            }
            cout<<endl;
        }
// Triangle
    cout<<"Print triangle frame: "<<endl;
    for(int r=0; r!= height;++r){
            int c = 0;
            while(c!=width+1){
                if(c==0||c==r||r==height-1){
                    cout<<"*";
                }else{
                    cout<<' ';
                }
                ++c;
            }
            cout<<endl;
        }
}