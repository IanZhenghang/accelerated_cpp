#include <iostream>
#include <string>

// The program is valid, there are two pair of braces which means there are 2 different blocks, and the local variables declared whithin different braces are independent
// The first const s is destoryed before the second s initialized (no redeclearation)
int main()
{
    {
        const std::string s = "a string";
        std::cout<<s<<std::endl;
    }

    {
        const std::string s = "another string";
        std::cout<<s<<std::endl;
    }

    return 0;
}