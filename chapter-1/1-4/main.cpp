#include <iostream>
#include <string>

// The original progra is valid, the inner pair of braces define a local const(shadowing), when the inner block ends ,the inner const s is destoryed 
// After changed to };} just add an empty statement
int main()
{
    {   const std::string s = "a string";
        std::cout<<s<<std::endl;
    {   const std::string s = "another string";
        std::cout<<s<<std::endl;};}
    return 0;
}