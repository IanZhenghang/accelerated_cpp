#include "grade.h"
#include <vector>
#include <stdexcept>
#include "median.h"
#include "Student_info.h"

using std::vector;
using std::domain_error;

double grade(double midterm, double final, double homework)
{
    return 0.2*midterm+0.4*final+0.4*homework;
}

double grade(double midterm, double final, const vector<double>& hw)
{
    if(hw.size()==0)
        throw domain_error("student has done no homework");
    return grade(midterm, final, median(hw));
}

double grade(const Student_info& s)
{
    return grade(s.midterm, s.final, s.homework);
}

bool fgrade(const Student_info& s)
{
    return grade(s)<60;
}

vector<Student_info> extract_fails(vector<Student_info>& students)
{
    vector<Student_info> fail;
    vector<Student_info>::size_type i=0;

    while(i!=students.size()){
        if(fgrade(students[i])){
            fail.push_back(students[i]);
            students.erase(students.begin()+i);//index i will point to next element, so else is nececssary
        }else
            ++i;
    }

    return fail;
}

vector<Student_info> extract_fails_1(vector<Student_info>& students)
{
    vector<Student_info> fail;
    vector<Student_info>::size_type i=0;
    vector<Student_info>::size_type j=0;
    while(i!=students.size()){
        if(fgrade(students[i])){
            fail.push_back(students[i]);
        }else{
            students[j]=students[i];
            ++j;
        }
        ++i;
    }

    students.resize(j);
    return fail;
}