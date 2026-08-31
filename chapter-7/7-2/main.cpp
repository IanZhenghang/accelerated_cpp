#include <algorithm>
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <map>
#include "grade.h"
#include "Student_info.h"
#include "median.h"

using std::cin;             using std::sort;
using std::cout;            using std::streamsize;
using std::endl;            using std::string;
using std::setprecision;    using std::vector;
using std::istream;         using std::domain_error;
using std::max;             using std::map;

int main()
{
    vector<Student_info> students;
    map<string, int> results;
    Student_info record;
    string::size_type maxlen=0;

    while(read(cin,record)){
        maxlen=max(maxlen,record.name.size());
        students.push_back(record);
    }

    sort(students.begin(),students.end(),compare);

    for(vector<Student_info>::size_type i=0; i!=students.size(); ++i){
        try{
            double final_grade=grade(students[i]);
            if(final_grade>=90 && final_grade<=100){
                ++results["A"];
            }else if(final_grade>=80 && final_grade<90){
                ++results["B"];
            }else if(final_grade>=70 && final_grade<80){
                ++results["C"];
            }else if(final_grade>=60 && final_grade<70){
                ++results["D"];
            }else{
                ++results["F"];
            }
        }catch (domain_error e){
            cout<<e.what();
        }
    }
    for(map<string, int>::const_iterator it=results.begin(); it!=results.end(); ++it){
            cout<<it->first<<'\t'<<it->second<<endl;
        }
    cout<<endl;
    return 0;
}

// Alice 95 95 95 95 95
// Bob 92 94 90 92 94
// Charlie 85 85 85 85 85
// David 75 75 75 75 75
// Eric 72 74 70 72 74
// Frank 78 76 75 77 79
// Grace 65 65 65 65 65
// Helen 62 64 60 62 64
// Ian 50 50 50 50 50
// Jack 45 55 50 50 50
// Kevin 30 40 35 40 45