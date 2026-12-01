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
    char credit() const ;
    std::istream& read(std::istream&);
    std::string name() const {return n;}
private:
    std::string n;
    double midterm, final;
};

std::istream& Student_info::read(std::istream& in){
    in >> n >> midterm >> final;
    return in;
}

char Student_info::credit() const{
    return (midterm+final)/2.0 > 60.0 ? 'P' : 'F';
}

bool compare(const Student_info& x, const Student_info& y)
{
    return x.credit() > y.credit();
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
            char credit = students[i].credit();
            std::cout<<credit<<std::endl;
        } catch (std::domain_error e){
            std::cout<<e.what()<<std::endl;
        }
    }
}