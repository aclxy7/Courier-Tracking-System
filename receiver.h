//Concrete person subclass — adds a delivery address field
#ifndef RECEIVER_H
#define RECEIVER_H

#include "person.h"

class receiver : public person {
private:
    string radr;
public:
    receiver(const string&,const string&,const string&);
    string get_addr() const;
    void   set_addr(const string&);
    void   show() const override;
};

// delegates name and phone to person; stores the delivery address in radr
receiver::receiver(const string& n,const string& p,const string& a)
    : person(n,p),radr(a) {}

// returns the delivery address
string receiver::get_addr() const { return radr; }

// overwrites the delivery address
void receiver::set_addr(const string& a) { radr=a; }

// prints receiver label, name, phone and delivery address on one line
void receiver::show() const {
    cout<<" Receiver: "<<get_name()<<" | Ph: "<<get_phone()
        <<" | Addr: "<<radr<<"\n";
}

#endif


