#include <iomanip>
#include <ios>
#include <iostream>
#include <string>

using std::cin;     using std::setprecision;
using std::cout;    using std::string;
using std::endl;    using std::streamsize;

int main()
{
    cout<<"Please enter your first name: ";
    string name;
    cin>>name;
    cout<<"Hello, "<<name<<"!"<<endl;
    
    cout<<"Please enter your midterm and final exam grades: ";
    double midterm, final;
    cin>>midterm>>final;

    cout<<"Please enter all your homework grades, "
        "followed by end-of-file: ";
    
    int count=0;
    double sum=0;
    double x;

    while(cin>>x){
        ++count;
        sum+=x;
    }

    if(count==0){
        cout<<"Please enter at leasst one grade."<<endl;
        return 1;
    }
    
    streamsize prec = cout.precision();
    cout<<"Your final grade is: "<<setprecision(3)
        <<0.2*midterm+0.4*final+0.4*sum/count
        <<setprecision(prec)<<endl;

    return 0;
}

// ian@ian-virtual-machine:~/Desktop/Accelerated-C++/chapter-3/3-6$ ./main
// Please enter your first name: ian
// Hello, ian!
// Please enter your midterm and final exam grades: 100 100
// Please enter all your homework grades, followed by end-of-file: Your final grade is: -nan