#include <iostream>
#include <string>

// The definition of message is not valid and the definition of exclam is valid. "Hello" and ", world" are string literals , and string literals cannot + each other.
int main()
{
    const std::string exclam = "!";
    const std::string message = "Hello"+", world"+exclam;

    std::cout<<exclam<<std::endl;
    std::cout<<message<<std::endl;
}