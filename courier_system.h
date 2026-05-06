//Controller — owns the courier batch and all business logic
#ifndef COURIER_SYSTEM_H
#define COURIER_SYSTEM_H

#include<iostream>
#include<string>
#include<vector>
#include "courier.h"
#include "input_validator.h"
using namespace std;

class courier_system {
private:
    vector<courier> batch;
    double balance;
    int    id_count;
    string pass;
    string new_id();
    double calc_fee(double) const;
    int    lookup(const string&) const;
public:
    courier_system();
    bool check_pass(const string&) const;
    void book();
    void track()        const;
    void pay();
    void view_all()     const;
    void verify();
    void change_status();
    void show_balance() const;
};

// initialises balance to zero, id counter to 1, and sets default admin password
courier_system::courier_system()
    : balance(0.0),id_count(1),pass("admin123") {}

// returns true if the supplied string exactly matches the stored password
bool courier_system::check_pass(const string& p) const { return p==pass; }

// builds the next tracking code by appending an auto-incrementing suffix
string courier_system::new_id() {
    return "CTS"+to_string(1000+id_count++);
}

// computes the shipping fee: flat Rs.50 base plus Rs.20 per kilogram
double courier_system::calc_fee(double wt) const { return 50.0+(wt*20.0); }

// walks batch linearly and returns the index on match, or -1 when absent
int courier_system::lookup(const string& tn) const {
    for(int i=0;i<(int)batch.size();i++)
        if(batch[i].get_track()==tn) return i;
    return -1;
}

// collects all booking fields, constructs entity objects, appends new courier to batch
void courier_system::book() {
    cout<<"\n"<<string(46,'=')<<"\n BOOK A COURIER\n"<<string(46,'=')<<"\n";
    string sn=input_validator::read_str("Sender name   : ");
    string sp=input_validator::read_str("Sender phone  : ");
    string rn=input_validator::read_str("Receiver name : ");
    string rp=input_validator::read_str("Receiver phone: ");
    string ra=input_validator::read_str("Delivery addr : ");
    string ct=input_validator::read_str("Contents      : ");
    double wt=input_validator::read_dbl("Weight (kg)   : ");
    string dm=input_validator::read_str("Dimensions    : ");

    sender   s(sn,sp);
    receiver r(rn,rp,ra);
    package  p(ct,wt,dm);
    string   tn=new_id();
    double   amt=calc_fee(wt);

    batch.push_back(courier(tn,s,r,p,amt));
    cout<<"[+] Booked! Track: "<<tn<<" | Fee: Rs."<<amt<<"\n";
    cout<<"[i] Awaiting admin verification before payment is accepted.\n";
}

// finds courier by tracking number and prints full details; reports if absent
void courier_system::track() const {
    string tn=input_validator::read_str("Tracking no: ");
    int idx=lookup(tn);
    if(idx==-1) { cout<<"[ERROR] Tracking number not found.\n"; return; }
    batch[idx].show();
}

// validates courier state, accepts payment amount and credits admin balance
void courier_system::pay() {
    string tn=input_validator::read_str("Tracking no: ");
    int idx=lookup(tn);
    if(idx==-1)              { cout<<"[ERROR] Not found.\n"; return; }
    if(!batch[idx].is_ok())  { cout<<"[ERROR] Not yet verified by admin.\n"; return; }
    if(batch[idx].is_done()) { cout<<"[i] Already paid.\n"; return; }

    double due=batch[idx].get_fee();
    double paid=input_validator::read_dbl("Amount (Rs.): ");
    if(paid<due) { cout<<"[ERROR] Insufficient amount. Transaction cancelled.\n"; return; }

    balance+=due;
    batch[idx].set_done(true);
    batch[idx].set_fee(0.0);
    cout<<"[+] Payment complete!";
    if(paid>due) cout<<" Change: Rs."<<(paid-due);
    cout<<"\n";
}

// iterates over all couriers and prints each one; notifies if batch is empty
void courier_system::view_all() const {
    if(batch.empty()) { cout<<"[i] No couriers in the system yet.\n"; return; }
    for(const auto& c:batch) c.show();
    cout<<" Total: "<<batch.size()<<" courier(s).\n";
}

// marks a courier as verified and enables payment; guards against double-verification
void courier_system::verify() {
    string tn=input_validator::read_str("Tracking no: ");
    int idx=lookup(tn);
    if(idx==-1)            { cout<<"[ERROR] Not found.\n"; return; }
    if(batch[idx].is_ok()) { cout<<"[i] Already verified.\n"; return; }
    batch[idx].set_ok(true);
    cout<<"[+] "<<tn<<" verified. Customer may now proceed to payment.\n";
}

// presents a status menu and applies the chosen state to the target courier
void courier_system::change_status() {
    string tn=input_validator::read_str("Tracking no: ");
    int idx=lookup(tn);
    if(idx==-1) { cout<<"[ERROR] Not found.\n"; return; }
    cout<<" Current: "<<batch[idx].get_status()<<"\n";
    cout<<" 1.BOOKED  2.SHIPPED  3.IN_TRANSIT  4.DELIVERED\n";
    int ch=input_validator::read_int("Choice: ");
    if     (ch==1) batch[idx].set_status("BOOKED");
    else if(ch==2) batch[idx].set_status("SHIPPED");
    else if(ch==3) batch[idx].set_status("IN_TRANSIT");
    else if(ch==4) batch[idx].set_status("DELIVERED");
    else { cout<<"[!] Invalid choice. Status unchanged.\n"; return; }
    cout<<"[+] Status updated to "<<batch[idx].get_status()<<".\n";
}

// prints the cumulative total received across all completed payments
void courier_system::show_balance() const {
    cout<<" Admin Balance: Rs."<<balance<<"\n";
}

#endif








