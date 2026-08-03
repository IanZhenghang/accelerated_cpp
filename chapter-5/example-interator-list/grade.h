#ifndef GUARD_grade_h
#define GUARD_grade_h

#include <list>
#include "Student_info.h"

using std::list;

double grade(double, double, double);
double grade(double, double, const std::vector<double>&);
double grade(const Student_info&);
bool   fgrade(const Student_info&);
list<Student_info> extract_fails(list<Student_info>&);

#endif