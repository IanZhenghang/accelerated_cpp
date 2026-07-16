#include <iostream>
#include <string>

// The input is Samuel Beckett\n(input buffer),the first cin statement reads Samuel from buffer util the first blank; then when it comes to the second cin statment ,the program will read Beckettn util \n .
// The program will not stop at the second cin statement ,because cin only stop whtn buffer is blank ,while at that point buffer is not blank.
int main()
{
    std::cout<<"What is your name?";
    std::string name;
    std::cin>>name;
    std::cout<<"Hello, "<<name
            <<std::endl<<"And what is yours? ";
    std::cin>>name;
    std::cout<<"Hello, "<<name
            <<";nice to meet you too!"<<std::endl;
    return 0;
}