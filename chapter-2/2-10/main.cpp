#include <iostream>

int main()
{
    int k=0;
    while(k!=n){
        // the using-declaration appears within braces,replace cout with std::cout in the while scope
        using std::cout
        cout<<"*";
        ++k;
    }
    // out of the while scope ,there is no using-declaration ,so std::cout is still needed
    std::cout<<std<<endl;
    return 0;
}