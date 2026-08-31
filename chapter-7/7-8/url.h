#ifndef GUARD_url_h
#define GUARD_url_h

using std::string;              using std::vector;

bool not_url_char(char);
string::const_iterator url_end(string::const_iterator, string::const_iterator);
string::const_iterator url_beg(string::const_iterator, string::const_iterator);
vector<string> find_urls(const string&);

#endif