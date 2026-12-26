// 第 5 章 5-0。输入两行文字，每行按单词拆分成一幅字符画。
#include "Vec.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

using std::cin;         using std::cout;
using std::getline;     using std::isspace;
using std::max;         using std::string;  

Vec<string> split(const string& s)
{
    Vec<string> ret;
    typedef string::size_type string_size;
    string_size i = 0;

    while (i != s.size()) {
        while (i != s.size() && isspace(static_cast<unsigned char>(s[i])))
            ++i;

        string_size j = i;
        while (j != s.size() && !isspace(static_cast<unsigned char>(s[j])))
            ++j;

        if (i != j) {
            ret.push_back(s.substr(i, j - i));
            i = j;
        }
    }
    return ret;
}

string::size_type width(const Vec<string>& v)
{
    string::size_type maxlen = 0;
    for (Vec<string>::size_type i = 0; i != v.size(); ++i)
        maxlen = max(maxlen, v[i].size());
    return maxlen;
}

Vec<string> frame(const Vec<string>& v)
{
    Vec<string> ret;
    string::size_type maxlen = width(v);
    string border(maxlen + 4, '*');

    ret.push_back(border);
    for (Vec<string>::size_type i = 0; i != v.size(); ++i)
        ret.push_back("* " + v[i] + string(maxlen - v[i].size(), ' ') + " *");
    ret.push_back(border);
    return ret;
}

Vec<string> vcat(const Vec<string>& top, const Vec<string>& bottom)
{
    Vec<string> ret = top;
    for (Vec<string>::const_iterator iter = bottom.begin(); iter != bottom.end(); ++iter)
        ret.push_back(*iter);
    return ret;
}

Vec<string> hcat(const Vec<string>& right, const Vec<string>& left)
{
    Vec<string> ret;
    string::size_type width1 = width(left) + 1;
    Vec<string>::size_type i = 0, j = 0;

    while (i != left.size() || j != right.size()) {
        string s;
        if (i != left.size())
            s = left[i++];

        s += string(width1 - s.size(), ' ');
        if (j != right.size())
            s += right[j++];

        ret.push_back(s);
    }
    return ret;
}

void print(const Vec<string>& picture)
{
    for (Vec<string>::size_type i = 0; i != picture.size(); ++i)
        cout << picture[i] << '\n';
}

int main()
{
    string s1, s2;
    cout << "请输入第一行：\n";
    if (!getline(cin, s1))
        return 0;
    cout << "请输入第二行：\n";
    if (!getline(cin, s2))
        return 0;

    Vec<string> v1 = split(s1);
    Vec<string> v2 = split(s2);
    Vec<string> ret1 = frame(v1);
    Vec<string> ret2 = frame(v2);

    cout << "\n上下拼接\n";
    print(vcat(ret1, ret2));
    cout << "\n左右拼接\n";
    print(hcat(ret2, ret1));
}
