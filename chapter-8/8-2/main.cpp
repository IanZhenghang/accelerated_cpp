#include <iostream>

using std::cout;
using std::cin;
using std::endl;

template<class InputIterator, class T>
InputIterator my_find( InputIterator b, InputIterator e, const T& t)
{
    while (b!=e){
        if (*b==t)
            return b;
        ++b;    
    }

    return e;
    
}

bool is_even(int x)
{
    
    return x%2==0;

}

template<class InputIterator, class PreficateFunciton>
InputIterator my_find_if(InputIterator b, InputIterator e, PreficateFunciton& f)
{
    while (b!=e){
        if(f(*b))
            return b;
        ++b;
    }

    return e;
    
}

template<class InputIterator, class I>//用两种iterator可以比较不同container
bool my_equal(InputIterator b, InputIterator e, I d)
{
    while(b!=e){
        if(!(*b == *d))//防止有的类型不支持!=
            return false;
        ++b;
        ++d;
    }

    return true;
}

template<class T>
T my_double(T& t)
{
    return t*2;
}

template<class InputIterator, class OutputIterator, class TransFunction>
OutputIterator my_transform(InputIterator b, InputIterator e, OutputIterator d, TransFunction f)
{
    while(b!=e){
        *d = f(*b);
        ++b;
        ++d;
    }

    return d;
}

template<class InputIterator, class OutputIterator, class T>
OutputIterator my_remove_copy(InputIterator b, InputIterator e, OutputIterator d, const T& t)
{
    while(b!=e){
        if (*b!=t){
            *d = *b;
            ++d;
        }
        ++b;
    }
    return d;
}

template<class InputIterator, class OutputIterator, class PredictFunction>
OutputIterator my_remove_copy_if(InputIterator b, InputIterator e, OutputIterator d, PredictFunction p)
{
    while(b!=e){
        if(!p(*b)){
            *d = *b;
            ++d;
        }
        ++b;
    }
    return d;
}

template<class InputIterator, class T>
T my_accumulate(InputIterator b, InputIterator e, T t)//t 要按值传递不然没法放临时变量也会直接修改我们传入的值
{
    while(b!=e){
        t = t + *b;
        ++b;
    }
    return t;
}

template<class ForwardIterator1, class ForwardIterator2>
ForwardIterator1 my_search(ForwardIterator1 b, ForwardIterator1 e, ForwardIterator2 b2, ForwardIterator2 e2)
{
    if(b2==e2)
        return b;
    while(b!=e){
        ForwardIterator1 current = b;
        ForwardIterator2 searching = b2;

        while(current != e && searching != e2 && *current == *searching){
            ++current;
            ++searching;
        }

        if(searching==e2)
            return b;
        
        ++b;
    }
    return e;
}

template<class ForwardIterator, class T>
ForwardIterator my_remove(ForwardIterator b, ForwardIterator e, T t)
{
    ForwardIterator temp=b;
    while(b!=e){
        if (*b != t){
            *temp = *b;
            ++temp;
        }
        ++b;
    }
    return temp;
}

template<class T>
void my_swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

template<class ForwardIterator, class Predicate>
ForwardIterator my_partition(ForwardIterator b, ForwardIterator e,
                             Predicate p)
{
    ForwardIterator boundary = b;

    while (b != e) {
        if (p(*b)) {
            my_swap(*b, *boundary);
            ++boundary;
        }
        ++b;
    }

    return boundary;
}

int main()
{
    return 0;
}