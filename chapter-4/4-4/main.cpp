#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>

using std::cout;        using std::sort;
using std::cin;         using std::string;
using std::endl;        using std::vector;
using std::setw;        using std::max;
using std::fixed;       using std::streamsize;
using std::setprecision;

double square(double number)
{
    return number*number;
}

string::size_type LEN(double square)
{
    if(square<1)
        return 1;
    
    string::size_type length=0;
    while(square>=1){
        ++length;
        square /= 10;
    }
    return length;
}

int main()
{
    vector<double> numbers;
    vector<double> squares;

    string::size_type length1=0;
    string::size_type length2=0;
    
    for(int i=0; i!=1000; ++i){
        double number = i/10.0;
        numbers.push_back(number);
        squares.push_back(square(number));
        length1 = max(length1,LEN(squares[i]));
        length2 = max(length2,LEN(numbers[i]));
    }

     for(int i=1; i!=1000; ++i){
        streamsize prec = cout.precision();
        cout<<fixed<<setprecision(3)
            <<setw(length2+1+1+3)<<numbers[i]
            <<setw(length1+1+1+3)<<squares[i]<<endl;
    }

    return 0;
}