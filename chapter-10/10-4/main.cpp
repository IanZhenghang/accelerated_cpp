#include <iostream>

using std::cout;        using std::cin;
using std::endl;        using std::string;
using std::ostream;

struct Node{
    string data;
    Node* next;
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

private:
    Node* head;
};

bool string_list::empty() const{
    return head==0;
}

void string_list::push_front(const string& s){
    Node* p = new  Node;
    p->data = s;
    p->next = head;
    head = p;
}

void string_list::push_back(const string& s){
    Node* p = new Node;
    p->data = s;
    p->next = 0;

    if(empty())
        head = p;
    else{
        Node* current = head;
        while (current->next != 0){
            current = current->next;
        }
        current->next = p;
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
    delete current;
}

void string_list::clear(){
    while(head != 0)
        pop_front();
}

int main()
{
    string_list a;
    cout<<a.empty()<<endl;

    a.push_back("B");
    a.print(cout);
    a.push_front("A");
    a.print(cout);
    a.pop_front();
    a.print(cout);
    a.clear();
    a.print(cout);

    cout<<a.empty()<<endl;

    return 0;
}
