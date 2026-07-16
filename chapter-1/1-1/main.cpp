#include <iostream>
#include <string>

// definitions are valid ,because hello is std::string, ", world" and "!" are string literal, and + is left operand ,so that we get message(std::string)

int main()
{
    const std::string hello = "Hello";
    const std::string message = hello + ", world" + "!";

    std::cout<<hello<<std::endl;
    std::cout<<message<<std::endl;
    return 0;
}