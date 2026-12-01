
#include <algorithm>
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using std::cin;             using std::sort;
using std::cout;            using std::streamsize;
using std::endl;            using std::string;
using std::setprecision;    using std::vector;
using std::istream;         using std::domain_error;
using std::max;

class Student_info {
public:
    Student_info(): midterm(0), final(0) {}
    Student_info(std::istream& in) : Student_info() { read(in); };
    bool valid() const {return !homework.empty();}
    double grade() const;
    istream& read(istream&);
    string name() {return n;}
private:
    string n;
    double midterm, final;
    vector<double> homework;
};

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

istream& Student_info::read(istream& in)
{
    in >> n >> midterm >> final;
    read_hw(in, homework);
    return in;
}

double grade(double midterm, double final, double hw_median)
{
    return 0.2*midterm + 0.4*final + 0.4*hw_median;
}

double grade(double midterm, double final, const vector<double>& hw)
{
    if(hw.size()==0)
        throw domain_error("student has done no homework");
    return grade(midterm, final, median(hw));
}

double Student_info::grade() const
{
    return ::grade(midterm, final, homework);
}

bool compare(Student_info& x, Student_info& y)
{
    return x.name() < y.name();
}

int main()
{
    vector<Student_info> students;
    Student_info record;
    string::size_type maxlen=0;

    while(record.read(cin)){
        maxlen = max(maxlen, record.name().size());
        students.push_back(record);
    }

    sort(students.begin(),students.end(),compare);

    for(vector<Student_info>::size_type i=0; i!=students.size(); ++i){
        cout<<students[i].name()<<string(maxlen+1-students[i].name().size(),' ');
        try{
            double final_grade = students[i].grade();
            streamsize prec=cout.precision();
            cout<<setprecision(3)<<final_grade<<setprecision(prec)<<endl;
        } catch (domain_error e){
            cout<<e.what()<<endl;
        }
    }
}

// the compare function must change because const Student_info
// objects connot call non-const member functions