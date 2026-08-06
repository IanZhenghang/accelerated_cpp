#ifndef GUARD_grade_h
#define GUARD_grade_h

#include <list>
#include "Student_info.h"

using std::list;
using std::vector;
// typedef list<Student_info> Student;
typedef vector<Student_info> Student;

double grade(double, double, double);
double grade(double, double, const std::vector<double>&);
double grade(const Student_info&);
bool   fgrade(const Student_info&);
Student extract_fails(Student&);

#endif