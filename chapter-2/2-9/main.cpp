#include <iostream>

int main()
{
    int m,n;
    std::cout<<"Please enter 2 differernt numbers:"<<std::endl;;
    std::cin>>m>>n;
    if(m>n){
        std::cout<<m<<"is largger than"<<n<<std::endl;
    }else{
        std::cout<<n<<" is largger than "<<m<<std::endl;
    }
    return 0;
}