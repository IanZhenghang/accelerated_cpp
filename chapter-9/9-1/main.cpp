#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

class Student_info
{
public:
    Student_info(): midterm(0), final(0) {}
    Student_info(std::istream& in) : Student_info() { read(in); };
    bool valid() const {return !homework.empty();}
    double grade() const {return final_grade; };
    std::istream& read(std::istream&);
    std::string name() const {return n;}
private:
    std::string n;
    double midterm, final, final_grade;
    std::vector<double> homework;
};

template<class T>
T my_median(std::vector<T> v)
{
    typedef typename std::vector<T>::size_type vec_size;
    vec_size len= v.size();

    if(len==0)
        throw std::domain_error("median of empty vector");
    
    std::sort(v.begin(),v.end());
    vec_size mid = len/2;

    return len%2==0 ? (v[mid]+v[mid-1])/2 : v[mid];
}

std::istream& read_hw(std::istream& in, std::vector<double>& hw ){
    if(in){
        hw.clear();
        double x;
        while(in>>x){
            hw.push_back(x);
        }
        in.clear();
    }

    return in;
}

std::istream& Student_info::read(std::istream& in){
    in >> n >> midterm >> final;
    read_hw(in, homework);
    final_grade = 0.2*midterm + 0.4*final + 0.4* ::my_median(homework);
    return in;
}

bool compare(const Student_info& x, const Student_info& y)
{
    return x.name() < y.name();
}

int main()
{
    std::vector<Student_info> students;
    Student_info record;
    std::string::size_type maxlen=0;

    while(record.read(std::cin)){
        maxlen = std::max(maxlen, record.name().size());
        students.push_back(record);
    }

    sort(students.begin(),students.end(),compare);

    for(std::vector<Student_info>::size_type i=0; i!=students.size(); ++i){
        std::cout<<students[i].name()<<std::string(maxlen+1-students[i].name().size(),' ');
        try{
            double final_grade = students[i].grade();
            std::streamsize prec=std::cout.precision();
            std::cout<<std::setprecision(3)<<final_grade<<std::setprecision(prec)<<std::endl;
        } catch (std::domain_error e){
            std::cout<<e.what()<<std::endl;
        }
    }
}