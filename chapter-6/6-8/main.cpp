#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <numeric>
#include <iterator>

using std::cout;        using std::vector;
using std::cin;         using std::string;
using std::endl;        using std::istream;
using std::find;        using std::domain_error;
using std::accumulate;  using std::remove_copy;
using std::ostream;     using std::sort;
using std::transform;   using std::back_inserter;

struct Student_info {
    string name;
    double midterm, final;
    vector<double> homework;
};

istream& read_hw(istream& in, vector<double>& hw)
{
    if(in){
        hw.clear();
        double x;
        while(in>>x)
            hw.push_back(x);
        in.clear();
    }
    return in;
}

istream& read(istream& is, Student_info& s)
{
    is>>s.name>>s.midterm>>s.final;
    read_hw(is, s.homework);
    return is;
}

bool did_all_hw(const Student_info& s)
{
    return((find(s.homework.begin(), s.homework.end(), 0)==s.homework.end()));
}


double median(vector<double> vec)
{
    typedef vector<double>::size_type vec_sz;
    vec_sz size = vec.size();
    if(size==0)
        throw domain_error("median of an empty vector");
    sort(vec.begin(),vec.end());
    vec_sz mid = size/2;
    return size%2==0 ? (vec[mid]+vec[mid-1])/2 :vec[mid];
}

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

double grade_aux(const Student_info& s)
{
    try{
        return grade(s);
    }catch(domain_error){
        return grade(s.midterm, s.final, 0);
    }
}

// double median_analysis(const vector<Student_info>& students)
// {
//     vector<double> grades;
//     transform(students.begin(), students.end(), back_inserter(grades), grade_aux);
//     return median(grades);
// }

double average(const vector<double>& v)
{
    return accumulate(v.begin(), v.end(), 0.0)/v.size();
}

double average_grade(const Student_info& s)
{
    return grade(s.midterm, s.final, average(s.homework));
}

// double average_analysis(const vector<Student_info>& students)
// {
//     vector<double> grades;
//     transform(students.begin(), students.end(), back_inserter(grades), average_grade);
//     return median(grades);
// }

double optimistic_median(const Student_info& s)
{
    vector<double> nonzero;
    remove_copy(s.homework.begin(), s.homework.end(), back_inserter(nonzero), 0);
    if(nonzero.empty())
        return grade(s.midterm, s.final, 0);
    else 
        return grade(s.midterm, s.final, median(nonzero));
}

// double optimistic_median_analysis(const vector<Student_info>& students)
// {
//     vector<double> grades;
//     transform(students.begin(), students.end(), back_inserter(grades), optimistic_median);
//     return median(grades);
// }

double general_analysis(const vector<Student_info>& students, double f(const Student_info&))
{
    vector<double> grades;
    transform(students.begin(), students.end(), back_inserter(grades), f);
    return median(grades);
}

void write_analysis(ostream& out, const string& name, const vector<Student_info>& did, const vector<Student_info>& didnt, double f(const Student_info&))
{
    out<<name<<": median(did) = "<<general_analysis(did, f)<<
               ", median(didnt) = "<<general_analysis(didnt, f)<<endl;
}

vector<Student_info> extract(vector<Student_info>& students, bool f(const Student_info&))
{
    vector<Student_info> did;
    vector<Student_info>::iterator i=students.begin();

    while(i!=students.end()){
        if(f(*i)){
            did.push_back(*i);
            i=students.erase(i);
        }else{
            ++i;
        }
    }

    return did;
}

bool fgrade(const Student_info& s)
{
    return grade(s)<60;
}

int main()
{
    vector<Student_info> did, didnt, students;
    Student_info student;

    while(read(cin, student)){
        students.push_back(student);
    }
    // did = extract(students,did_all_hw);
    did = extract(students, fgrade);
    didnt = students;
    if(did.empty()){
        cout<<"No Student did all the homework!"<<endl;
        return 1;
    }
    if(didnt.empty()){
        cout<<"Every student did all the homework!"<<endl;
        return 1;
    }

    write_analysis(cout, "median", did, didnt, grade_aux);
    write_analysis(cout, "average", did, didnt, average_grade);
    write_analysis(cout, "median of homework turned in", did, didnt, optimistic_median);

    return 0;
}

// Alice 80 80 80 80
// Bob 50 50 50 50
// Carol 90 90 0 90
// Dave 40 40 0 40