#include <iostream>

// print 1-10, one line one number
int main()
{
    int i=0;
    int j=1;
    while(i<9){
        i+=1;
        j=i*j;
    }
    std::cout<<j<<std::endl;
    return 0;
}