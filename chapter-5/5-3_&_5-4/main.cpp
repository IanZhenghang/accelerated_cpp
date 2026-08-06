#include <algorithm>
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "grade.h"
#include "Student_info.h"
#include "median.h"
#include <list>

using std::cin;             using std::sort;
using std::cout;            using std::streamsize;
using std::endl;            using std::string;
using std::setprecision;    using std::vector;
using std::istream;         using std::domain_error;
using std::max;             using std::list;
using std::setw;

void student_compare(list<Student_info>& s)
{
    s.sort(compare);
}

void student_compare(vector<Student_info>& s)
{
    sort(s.begin(),s.end(),compare);
}

int main()
{
    Student students,fails;
    Student_info record;
    string::size_type maxlen=0;

    while(read(cin,record)){
        maxlen=max(maxlen,record.name.size());
        students.push_back(record);
    }

    // sort(students.begin(),students.end(),compare);
    // students.sort(compare);
    student_compare(students);

    fails = extract_fails(students);

    cout<<endl;

    for(Student::iterator iter=fails.begin(); iter!=fails.end(); ++iter){
        cout <<setw(maxlen)<< iter->name << " fails, and the score is "<< grade(*iter)<<endl;
    }

    cout<<endl;

    for(Student::iterator iter=students.begin(); iter!=students.end(); ++iter){
        cout <<setw(maxlen)<< iter->name << " passes, and the score is "<< grade(*iter)<<endl;
    }
    return 0;
}

// Smith 93 91 47 90 92 73 100 87
// Carpenter 75 90 87 92 93 60 0 98
// Brown 45 50 60 55 50 40 45 50
// Jones 70 55 40 45 50 55 60 50
// Taylor 30 80 20 25 30 35 40 30
// Wilson 90 40 30 35 40 45 50 40
// Miller 65 60 45 50 55 60 65 55
// Garcia 40 70 20 30 40 50 30 40