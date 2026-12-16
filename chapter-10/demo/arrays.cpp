#include <iostream>
#include <string>
using std::cin;             using std::cout;
using std::endl;            using std::string;

string letter_grade(double grade)
{
    static const double numbers[] = {
        97, 94, 90, 87, 84, 80, 77, 74, 70, 60, 0
    };

    static const char* const letters[] = {
        "A+", "A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D", "F"
    };

    static const size_t ngrades = sizeof(numbers)/sizeof(*numbers);

    for(size_t i=0; i<ngrades; ++i){
        if(grade >= numbers[i])
            return letters[i];
    }

    return "?\?\?";
}

int main(int argc, char** argv)
{
    if(argc > 1){
        int i;
        for(i=1; i<argc-1; ++i)
            cout<<argv[i]<<" ";
        cout<<argv[i]<<endl;
    }
    return 0;
}