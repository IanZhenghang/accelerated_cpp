#include <iostream>
#include <string>

// The program is not valid.Variable x is declared inside the inner block,but cout is in the outer block, so for the statemnt: std::cout<<x<<std::endl; x is not declared
// int main()
// {
//     { std::string s = "a string";
//     { std::string x = s+ ", really";
//     std::cout<<s<<std::endl; }
//     std::cout<<x<<std::endl;
//     }
//     return 0;
// }

//corrected 
int main()
{
    { std::string s = "a string";
    { std::string x = s+ ", really";
    std::cout<<x<<std::endl; }
    std::cout<<s<<std::endl;
    }
    return 0;
}