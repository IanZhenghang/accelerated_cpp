#include <algorithm>
#include <iomanip>
#include <ios>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "grade.h"
#include "Student_info.h"
#include "median.h"

using std::cin;             using std::sort;
using std::cout;            using std::streamsize;
using std::endl;            using std::string;
using std::setprecision;    using std::vector;
using std::istream;         using std::domain_error;
using std::max;             using std::clock_t; 
using std::clock;

string gen_name(int num)
{
    string digits;
    if(num==0){
        digits="0";
    }

    while(num!=0){
        char digit = static_cast<char>('0'+num%10);
        digits.insert(digits.begin(),digit);
        num/=10;
    }

    for(string::size_type i=digits.size(); i!=6; ++i){
        digits.insert(digits.begin(),'0');
    }

    return "Students_"+digits;
}

vector<Student_info> gen_data(int num)
{
    vector<Student_info> students;

    for(int i=0; i!=num; ++i){
        
        struct Student_info s;
        
        if(i%2 == 0){
            s.name = gen_name(i);
            s.midterm = 70.0 + (i%21);
            s.final =  75.0 + (i%21);
            s.homework.push_back(70.0);
            s.homework.push_back(75.0);
            s.homework.push_back(80.0);
            s.homework.push_back(85.0);
            s.homework.push_back(90.0);
        }else{
            s.name = gen_name(i);
            s.midterm = 30.0 + (i%21);
            s.final =  35.0 + (i%21);
            s.homework.push_back(20.0);
            s.homework.push_back(25.0);
            s.homework.push_back(30.0);
            s.homework.push_back(35.0);
            s.homework.push_back(40.0);
        }
        
        students.push_back(s);
    }

    return students;
}

int main()
{
    int number=10000;
    vector<Student_info> students,fails;
    
    students = gen_data(number);

    clock_t start = clock();
    fails = extract_fails_1(students);
    clock_t end = clock();

    double total_ms = 1000.0 * static_cast<double>(end - start) / CLOCKS_PER_SEC;
    cout<<number<<" data is processed "<<total_ms<<" ms." <<endl;

    return 0;
}
// original
// 1000 data :11.177ms
// 10000 data 1135.83ms
// optimized
// 1000 data :0.33ms
// 10000 data 2.994ms
