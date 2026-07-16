#include <iostream>
#include <string>
// #include <thread>
// #include <chrono>

int main()
{
    std::cout << "Please enter your first name: ";
    std::string name;
    std::cin >> name;
    std::cout << "Hello, " << name << "!" << std::endl;
    // std::this_thread::sleep_for(std::chrono::seconds(5));
    // std::cout << std::flush;
    return 0;
}