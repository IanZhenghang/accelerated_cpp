#include <string>
#include <vector>
#include <algorithm>

using std::string;
using std::vector;
using std::max;

struct Student_info {
    string name;
    double midterm, final;
    vector<double> homework;
};

// int main()
// {
//     int maxlen;
//     Student_info s;
//     max(s.name.size(), maxlen);

//     return 0;
// }
// the code won't work,
// main.cpp:19:8: error: no matching function for call to ‘max(std::__cxx11::basic_string<char>::size_type, int&)’
//    19 |     max(s.name.size(), maxlen);
//       |     ~~~^~~~~~~~~~~~~~~~~~~~~~~
// /usr/include/c++/11/bits/stl_algobase.h:300:5: note:   template argument deduction/substitution failed:
// main.cpp:19:8: note:   deduced conflicting types for parameter ‘const _Tp’ (‘long unsigned int’ and ‘int’)
//    19 |     max(s.name.size(), maxlen);
//       |     ~~~^~~~~~~~~~~~~~~~~~~~~~~
// The code will not work because the two arguments passed to max have different types. s.name.size() has type string::size_type, while maxlen has type int. The max function requires both arguments to have the same type.

int main()
{
    string::size_type maxlen;
    Student_info s;
    max(s.name.size(), maxlen);

    return 0;
}
// The max function requires both parameters to have the same type, so, to fix this problem, we can declare maxlen as string::size_type instead of int.