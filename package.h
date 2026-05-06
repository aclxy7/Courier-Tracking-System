//Standalone entity — holds physical shipment details
#ifndef PACKAGE_H
#define PACKAGE_H

#include<iostream>
#include<string>
using namespace std;

class package {
private:
    string items;
    double wt;
    string dims;
public:
    package();
    package(const string&,double,const string&);
    string get_items() const;
    double get_wt()    const;
    string get_dims()  const;
    void   show()      const;
};

// sets all three fields to safe empty or zero defaults
package::package() : items(""),wt(0.0),dims("") {}

// assigns all package fields at construction time
package::package(const string& c,double w,const string& d)
    : items(c),wt(w),dims(d) {}

// returns the contents description
string package::get_items() const { return items; }

// returns the weight in kilograms
double package::get_wt() const { return wt; }

// returns the dimension string
string package::get_dims() const { return dims; }

// prints a compact one-line package summary
void package::show() const {
    cout<<" Package : "<<items<<" | "<<wt<<" kg | "<<dims<<"\n";
}

#endif


