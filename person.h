//Abstract base class — common identity fields for all people
#ifndef PERSON_H
#define PERSON_H

#include<iostream>
#include<string>
using namespace std;

class person {
private:
    string name;
    string phone;
public:
    person(const string&,const string&);
    virtual ~person();
    string get_name()  const;
    string get_phone() const;
    void   set_name(const string&);
    void   set_phone(const string&);
    virtual void show() const=0;
};

// initialises name and phone through the member initializer list
person::person(const string& n,const string& p) : name(n),phone(p) {}

// virtual destructor ensures safe deletion when accessed through a base pointer
person::~person() {}

// returns the stored name
string person::get_name() const { return name; }

// returns the stored phone number
string person::get_phone() const { return phone; }

// overwrites the stored name
void person::set_name(const string& n) { name=n; }

// overwrites the stored phone number
void person::set_phone(const string& p) { phone=p; }

#endif

