#include <iostream>
#include <memory>
#include <cstddef>
#include <algorithm>

using std::cin;                 using std::cout;
using std::endl;                using std::max;                     
using std::ptrdiff_t;           using std::allocator;               
using std::uninitialized_copy;  using std::uninitialized_fill;      
using std::size_t;

template<class T>
struct Node
{
    T data;
    Node* prev;
    Node* next;
};

template<class T> class List
{
public:

   class iterator
    {
    friend class List<T>;
    public:
        iterator(Node<T>* p = 0) : current(p) {}

        T& operator*() const
        {
            return current->data;
        }

        iterator& operator++()
        {
            current = current->next;
            return *this;
        }

        iterator operator++(int)
        {
            iterator old = *this;
            ++(*this);
            return old;
        }

        bool operator==(const iterator& rhs) const
        {
            return current == rhs.current;
        }

        bool operator!=(const iterator& rhs) const
        {
            return current != rhs.current;
        }

    private:
        Node<T>* current;
    };

    class const_iterator
    {
    public:
        const_iterator(const Node<T>* p = 0) : current(p) {}

        const T& operator*() const
        {
            return current->data;
        }

        const_iterator& operator++()
        {
            current = current->next;
            return *this;
        }

        const_iterator operator++(int)
        {
            const_iterator old = *this;
            ++(*this);
            return old;
        }

        bool operator==(const const_iterator& rhs) const
        {
            return current == rhs.current;
        }

        bool operator!=(const const_iterator& rhs) const
        {
            return current != rhs.current;
        }

    private:
        const Node<T>* current;
    };

    typedef size_t size_type;
    typedef T value_type;

    List() {create();}
    explicit List(size_type n, const T& t = T()) : List() {create(n, t);}
    List(const List& l) : List() {create(l.begin(), l.end());}
    List& operator=(const List&);
    ~List() {uncreate();}

    iterator begin() {return iterator(head);}
    const_iterator begin() const {return const_iterator(head);}
    iterator end() {return iterator(0);}
    const_iterator end() const {return const_iterator(0);}
    void push_back(const T&);
    void clear() {uncreate();}
    iterator erase(iterator i);
    size_type size() const {return len;}
    bool empty() const {return len==0;}
private:
    Node<T>* head;
    Node<T>* tail;
    size_type len;

    void create();
    void create(size_type, const T&);
    void create(const_iterator, const_iterator);
    void uncreate();
};

template<class T>
void List<T>::create()
{
    head = tail = 0;
    len = 0;
}

template<class T>
void List<T>::push_back(const T& t)
{
    Node<T>*p = new Node<T>;

    if(head==0)
        head = p;
    else
        tail->next = p; 
    
    p->data = t;
    p->prev = tail;
    p->next = 0;
    tail = p;
    ++len;
}

template<class T>
void List<T>::create(size_type n, const T& t)
{
    create();
    size_type i = 0;
    while(i<n){
        push_back(t);
        ++i;
    }
}

template<class T>
void List<T>::create(const_iterator i, const_iterator j)
{
    create();
    while(i != j){
        push_back(*i);
        ++i;
    }
}

template<class T>
List<T>& List<T>::operator=(const List& rhs)
{
    if (&rhs != this){
        uncreate();
        create(rhs.begin(), rhs.end());
    }
    
    return *this;
}

template<class T>
void List<T>::uncreate()
{
    while (head != 0){
        Node<T>* i = head;
        head = head->next;
        delete(i);
    }

    tail = 0;
    len = 0;
}

template<class T>
typename List<T>::iterator List<T>::erase(iterator i)
{
    Node<T>* p = i.current;
    Node<T>* prev = p->prev;
    Node<T>* next = p->next;
    
    if(prev != 0)
        prev->next = next;
    else
        head = next;
    
    if(next != 0)
        next->prev = prev;
    else
        tail = prev;

    delete p;
    --len;

    return iterator(next);
}

int main()
{
    return 0;
}