#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

using std::cin;     using std::setprecision;
using std::cout;    using std::string;
using std::endl;    using std::streamsize;
using std::vector;  

int main()
{
    int student_count,homework_count;
    vector<string> names;
    vector<double> total_scores;

    cout<<"Please enter the number of students."<<endl;
    cin>>student_count;
    cout<<"Please enter the number of homework."<<endl;
    cin>>homework_count;

    for(int i=0;i!=student_count;++i){
        cout<<"Please enter the "<<i+1<<"th student's name"<<endl;
        string name;
        cin>>name;
        names.push_back(name);

        cout<<"Please enter the "<<i+1<<"th student's midterm and final scores"<<endl;
        double midterm,final;
        cin>>midterm>>final;

        cout<<"Please enter the "<<i+1<<"th student's homework scores"<<endl;
        int count=0;
        double sum=0;
        double x;

        for (int j = 0; j < homework_count; ++j) {
        cin >> x;
        sum += x;
        ++count;
    }   
        double total_score=0.0;
        total_score = 0.2*midterm+0.4*final+0.4*sum/count;
        total_scores.push_back(total_score);

    }

    typedef vector<string>::size_type vec_sz;
    vec_sz size = names.size();
    streamsize prec = cout.precision();
    for(int i=0;i!=size;++i){
        cout<<setprecision(3)<<names[i]<<"'s total_score is "<<total_scores[i]<<setprecision(prec)<<endl;
    }

    return 0;
}