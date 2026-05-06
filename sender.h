//Concrete person subclass — represents the dispatch side
#ifndef SENDER_H
#define SENDER_H

#include "person.h"

class sender : public person {
public:
    sender(const string&,const string&);
    void show() const override;
};

// passes both fields up to the person base constructor via initializer list
sender::sender(const string& n,const string& p) : person(n,p) {}

// prints sender label, name and phone on a single line
void sender::show() const {
    cout<<" Sender  : "<<get_name()<<" | Ph: "<<get_phone()<<"\n";
}

#endif






