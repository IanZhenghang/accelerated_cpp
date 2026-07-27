#include <algorithm>
#include <iostream>
#include <string>

using std::cout;        using std::sort;
using std::cin;         using std::string;
using std::endl;        using std::vector;

int main()
{
    cout<<"Please enter a set of integers: "<<endl;
    vector<int> integers;
    int x;
    while(cin>>x){
        integers.push_back(x);
    }

    typedef vector<int>::size_type vec_sz;
    vec_sz size = integers.size();

    if(size<4){
        cout<<endl<<"You must enter at least four integers, "
                    "please try again."<<endl;
        return 1;
    }

    int n1=size/4,n2=size/2,n3=3*size/4;
    int count=0;
    sort(integers.begin(),integers.end());
    reverse(integers.begin(), integers.end());
    
    while(count!=size){
        if (count==0){
            cout<<endl<<"first quarter: "<<endl;
        }
        else if (count==n1){
            cout<<"second quarter: "<<endl;
        }
        else if (count==n2){
            cout<<"third quarter: "<<endl;
        }
        else if (count==n3){
            cout<<"forth quarter: "<<endl;
        }
        cout<<integers[count]<<endl;
        ++count;
    }

    return 0;
}