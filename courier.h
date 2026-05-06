//Composite entity — owns a sender, receiver and package
#ifndef COURIER_H
#define COURIER_H

#include<iostream>
#include<string>
#include "sender.h"
#include "receiver.h"
#include "package.h"
using namespace std;

class courier {
private:
    string   track_no;
    sender   sndr;
    receiver rcvr;
    package  pkg;
    string   status;
    bool     ok;     // admin verification flag
    double   fee;    // outstanding amount
    bool     done;   // payment completion flag
public:
    courier(const string&,sender,receiver,package,double);
    string get_track()  const;
    string get_status() const;
    bool   is_ok()      const;
    double get_fee()    const;
    bool   is_done()    const;
    void   set_ok(bool);
    void   set_status(const string&);
    void   set_fee(double);
    void   set_done(bool);
    void   show() const;
};

// assembles the full courier record; defaults to BOOKED, unverified, unpaid
courier::courier(const string& tn,sender s,receiver r,package p,double amt)
    : track_no(tn),sndr(s),rcvr(r),pkg(p),
      status("BOOKED"),ok(false),fee(amt),done(false) {}

// returns the unique tracking code
string courier::get_track() const { return track_no; }

// returns the current progression status string
string courier::get_status() const { return status; }

// returns true when the admin has approved this courier
bool courier::is_ok() const { return ok; }

// returns the current outstanding shipping fee
double courier::get_fee() const { return fee; }

// returns true when the customer has fully settled the payment
bool courier::is_done() const { return done; }

// sets or clears the admin-verified flag
void courier::set_ok(bool v) { ok=v; }

// replaces the current status string
void courier::set_status(const string& s) { status=s; }

// updates the outstanding fee amount
void courier::set_fee(double a) { fee=a; }

// marks payment as complete or reverses it
void courier::set_done(bool d) { done=d; }

// renders a bordered summary block with all courier fields to stdout
void courier::show() const {
    cout<<"\n "<<string(44,'-')<<"\n";
    cout<<" Track No : "<<track_no<<"\n";
    cout<<" Verified : "<<(ok?"YES":"PENDING")<<"\n";
    cout<<" Status   : "<<status<<"\n";
    cout<<" Fee      : Rs."<<fee<<(done?" [PAID]":" [UNPAID]")<<"\n";
    cout<<" "<<string(44,'-')<<"\n";
    sndr.show();   // polymorphic call — dispatches to sender::show()
    rcvr.show();   // polymorphic call — dispatches to receiver::show()
    pkg.show();
    cout<<" "<<string(44,'-')<<"\n";
}

#endif


