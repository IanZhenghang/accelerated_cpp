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
    if(number==0)
        return 1;
    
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

    string::size_type length1=0;
    string::size_type length2=0;
    
    for(int i=0; i!=1000; ++i){
        numbers.push_back(i);
        squares.push_back(square(i));
        length1 = max(length1,LEN(squares[i]));
        length2 = max(length2,LEN(numbers[i]));
    }

     for(int i=1; i!=1000; ++i){
        cout<<setw(length2+1)<<numbers[i]<<setw(length1+1)<<squares[i]<<endl;
    }
}