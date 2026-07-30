#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>

using std::cout;        using std::sort;
using std::cin;         using std::string;
using std::endl;        using std::vector;
using std::setw;        using std::max;

int square(int number)
{
    return number*number;
}

string::size_type LEN(int square)
{
    string::size_type length=0;
    while(square!=0){
        ++length;
        square /= 10;
    }
    return length;
}

int main()
{
    vector<int> numbers;
    vector<int> squares;

    string::size_type length=0;
    
    for(int i=0; i!=101; ++i){
        numbers.push_back(i);
        squares.push_back(square(i));
        length = max(length,LEN(squares[i]));
    }

     for(int i=1; i!=101; ++i){
        cout<<setw(4)<<numbers[i]<<setw(length+1)<<squares[i]<<endl;
    }
}