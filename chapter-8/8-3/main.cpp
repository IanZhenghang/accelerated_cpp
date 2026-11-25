#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <iterator>

using std::cin;         using std::domain_error;
using std::cout;        using std::vector;
using std::endl;        using std::iterator_traits;
using std::sort;

template<class RandomIterator>
typename iterator_traits<RandomIterator>::value_type my_median(RandomIterator b, RandomIterator e)
{
    if(b==e)
        throw domain_error("empty container");


    typedef typename iterator_traits<RandomIterator>::difference_type diff_t;

    const diff_t len = e-b;
    const diff_t mid = len/2;

    sort(b,e);

    if(len%2 != 0)
        return b[mid];
    return (b[mid-1]+b[mid])/2;
}

int main()
{
    double data[] = {8, 1, 3, 2};
    vector<double> nums(data, data + 4);

    // 只取后三个元素 {1, 3, 2}，排序后中间是 2
    cout << my_median(nums.begin() + 1, nums.end()) << endl;  // 2

    // 取全部四个元素，排序后中间两项是 2 和 3
    cout << my_median(nums.begin(), nums.end()) << endl;      // 2.5

    // 两个迭代器相等，传入的是空区间
    try {
        my_median(nums.end(), nums.end());
    } catch (const domain_error& err) {
        cout << err.what() << endl;                           // empty container
    }

    return 0;
}
