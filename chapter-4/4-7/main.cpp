#include <iostream>
#include <vector>

using std::cout;        using std::vector;
using std::cin;        
using std::endl;

int main()
{
    double x;
    vector<double> numbers;
    while(cin>>x){
        numbers.push_back(x);
    }

    typedef vector<double>::size_type vec_size;
    double sum=0;
    vec_size size = numbers.size();
    for(vec_size i=0; i!=size; ++i){
        sum += numbers[i];
    }

    if(size==0){
        cout<<"You donnot enter any numbers!"<<endl;
    }else{
        cout<<"Average is "<<sum/size<<endl;}
}