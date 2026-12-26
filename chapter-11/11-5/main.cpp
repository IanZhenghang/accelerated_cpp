#include <algorithm>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::istream;
using std::string;
using std::vector;
using std::endl;

class Student_info {
public:
    Student_info() : midterm(0), final(0) {++create_count;}
    Student_info(istream& in) : Student_info() { read(in);}
    Student_info(const Student_info& rhs) : n(rhs.n), midterm(rhs.midterm), final(rhs.final),
    homework(rhs.homework) {++copy_count;}
    ~Student_info() {++destory_count;}

    const string& name() const { return n; }
    bool valid() const { return !homework.empty(); }
    istream& read(istream&);
    double grade() const;

    Student_info& operator = (const Student_info& rhs) 
    {
        n = rhs.n;
        midterm = rhs.midterm;
        final = rhs.final;
        homework = rhs.homework;
        ++assign_count;

        return *this;
    }

    static void reset_count()
    {
        create_count = 0; 
        destory_count = 0; 
        assign_count = 0;
        copy_count = 0;
    }

    static void print_count()
    {
        cout<<"create:"<<create_count<<endl;
        cout<<"destory"<<destory_count<<endl;
        cout<<"assign"<<assign_count<<endl;
        cout<<"copy"<<copy_count<<endl;
    }
private:
    string n;
    double midterm, final;
    vector<double> homework;
    inline static int create_count = 0; 
    inline static int destory_count = 0; 
    inline static int assign_count = 0;
    inline static int copy_count = 0;
};

using Students = vector<Student_info>;

istream& Student_info::read(istream& in)
{
    if (in >> n >> midterm >> final) {
        homework.clear();
        double score;
        while (in >> score)
            homework.push_back(score);
        in.clear();
    }
    return in;
}

double median(vector<double> scores)
{
    if (scores.empty())
        throw std::domain_error("median of an empty vector");

    std::sort(scores.begin(), scores.end());
    const auto mid = scores.size() / 2;
    return scores.size() % 2 == 0
        ? (scores[mid - 1] + scores[mid]) / 2
        : scores[mid];
}

double Student_info::grade() const
{
    return 0.2 * midterm + 0.4 * final + 0.4 * median(homework);
}

bool compare(const Student_info& a, const Student_info& b)
{
    return a.name() < b.name();
}

bool fgrade(const Student_info& s)
{
    return s.grade() < 60;
}

bool pgrade(const Student_info& s)
{
    return !fgrade(s);
}

Students extract_fails_two_pass(Students& students)
{
    Students failed;
    std::remove_copy_if(students.begin(), students.end(),
                        std::back_inserter(failed), pgrade);
    students.erase(std::remove_if(students.begin(), students.end(), fgrade),
                   students.end());
    return failed;
}

Students extract_fails_single_pass(Students& students)
{
    auto first_fail = std::stable_partition(students.begin(), students.end(), pgrade);
    Students failed(first_fail, students.end());
    students.erase(first_fail, students.end());
    return failed;
}

void print_group(const string& label, const Students& group)
{
    cout << label << " (" << group.size() << ")\n";
    for (const Student_info& s : group)
        cout << s.name() << ' ' << s.grade() << '\n';
}

int main()
{
    Students students;
    Student_info record;
    while (record.read(cin)) {
        if (!record.valid()) {
            std::cerr << record.name() << " has no homework\n";
            return 1;
        }
        students.push_back(record);
    }
    std::sort(students.begin(), students.end(), compare);

    Students two_pass = students;
    Students single_pass = students;
    Student_info::reset_count();

    Students failed_two = extract_fails_two_pass(two_pass);
    Student_info::print_count();
    Student_info::reset_count();

    Students failed_single = extract_fails_single_pass(single_pass);
    Student_info::print_count();
    Student_info::reset_count();
    
    cout << "Two-pass\n";
    print_group("Failed", failed_two);
    print_group("Passed", two_pass);

    cout << "\nSingle-pass\n";
    print_group("Failed", failed_single);
    print_group("Passed", single_pass);
}
