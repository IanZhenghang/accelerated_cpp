#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::cout;        using std::vector;
using std::cin;         using std::isspace;
using std::endl;        using std::getline;
using std::string;
using std::cout;        using std::cin;
using std::endl;        using std::string;
using std::ostream;

struct Node{
    string data;
    Node* next;
    Node* prev;
};

class string_list
{
public:
    string_list(): head(0) {}

    bool empty() const;
    void push_back(const string&);
    void push_front(const string&);
    void pop_front();
    void print(ostream&) const;
    void clear();

    class iterator
    {
    public:
        iterator(Node* p): current(p) {}

        string& operator*() const;
        iterator& operator++() ;
        iterator& operator--() ;

        iterator operator++(int);
        iterator operator--(int);
        
        bool operator==(const iterator& right) const;
        bool operator!=(const iterator& right) const;

    private:
        Node* current;
    };

    iterator begin();
    iterator end();

private:
    Node* head;
};

string_list::iterator string_list::begin(){
    return iterator(head);
}

string_list::iterator string_list::end(){
    return iterator(0);
}

string& string_list::iterator::operator*() const{
    return current->data;
}

string_list::iterator& string_list::iterator::operator++() {
    current = current->next;
    return *this;
}

string_list::iterator& string_list::iterator::operator--() {
    current = current->prev;
    return *this;
}

string_list::iterator string_list::iterator::operator++(int) {
    iterator old = *this;
    ++(*this);
    return old;
}

string_list::iterator string_list::iterator::operator--(int) {
    iterator old = *this;
    --(*this);
    return old;
}

bool string_list::iterator::operator==(const iterator& right) const {
    return (*this).current == right.current;
}

bool string_list::iterator::operator!=(const iterator& right) const {
    return (*this).current != right.current;
}

bool string_list::empty() const{
    return head==0;
}

void string_list::push_front(const string& s){
    Node* p = new  Node;
    p->data = s;

    p->next = head;
    head = p;

    p->prev = 0;
    if(p->next != 0){
        p->next->prev = p;
    }
}

void string_list::push_back(const string& s){
    Node* p = new Node;
    p->data = s;
    p->next = 0;
    p->prev = 0;
    if(empty())
        head = p;
    else{
        Node* current = head;
        while (current->next != 0){
            current = current->next;
        }
        current->next = p;
        p->prev = current;
    }
}

void string_list::print(ostream& out) const{
    Node* current = head;
    while (current != 0){
        out<<current->data;
        current = current->next;
    }
    out<<endl;
}

void string_list::pop_front(){
    if(empty()){
        return ;
    }
    Node* current = head;
    head = current->next;
    if(!empty())
        head->prev = 0;
    delete current;
}

void string_list::clear(){
    while(head != 0)
        pop_front();
}

string_list split(const string& s)
{
    string_list ret;
    size_t i=0;

    while(i!=s.size()){
        while(i!=s.size() && isspace(s[i]))
            ++i;

        size_t j=i;
        while(j!=s.size() && !isspace(s[j])){
            ++j;
        }
        
        if(i!=j){
             ret.push_back(s.substr(i,j-i));
             i=j;
        }
    }
    return ret;
}

int main()
{
    // string_list a;
    // cout<<a.empty()<<endl;

    // a.push_back("B");
    // a.print(cout);
    // a.push_front("A");
    // a.print(cout);
    // a.pop_front();
    // a.print(cout);ß
    // a.clear();
    // a.print(cout);
    string s;
    while(getline(cin,s)){
        string_list v = split(s);

        for(string_list::iterator i=v.begin(); i!=v.end(); ++i){
            cout<<*i<<endl;
        }
    }
    return 0;
}
