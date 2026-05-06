#include<iostream>
#include<string>
#include<vector>
#include<limits>
#include<stdexcept>
#include "input_validator.h"
#include "courier_system.h"
using namespace std;

int main() {
    courier_system hub;
    bool running=true;

    while(running) {
        cout<<"\n"<<string(46,'=')<<"\n";
        cout<<" COURIER TRACKING SYSTEM\n";
        cout<<string(46,'=')<<"\n";
        cout<<" 1. Customer Portal\n";
        cout<<" 2. Admin Portal\n";
        cout<<" 0. Exit\n";
        cout<<string(46,'=')<<"\n";

        int role=input_validator::read_int("Select: ");

        switch(role) {
            case 1: {
                bool on=true;
                while(on) {
                    cout<<"\n--- CUSTOMER ---\n";
                    cout<<" 1. Book Courier\n";
                    cout<<" 2. Track Courier\n";
                    cout<<" 3. Pay for Courier\n";
                    cout<<" 0. Back\n";
                    int ch=input_validator::read_int("Choice: ");
                    switch(ch) {
                        case 1: hub.book();  break;
                        case 2: hub.track(); break;
                        case 3: hub.pay();   break;
                        case 0: on=false;    break;
                        default: cout<<"[!] Invalid option.\n";
                    }
                }
                break;
            }
            case 2: {
                string pwd=input_validator::read_str("Admin password: ");
                if(!hub.check_pass(pwd)) {
                    cout<<"[!] Wrong password. Access denied.\n";
                    break;
                }
                bool on=true;
                while(on) {
                    cout<<"\n--- ADMIN ---\n";
                    cout<<" 1. View All Couriers\n";
                    cout<<" 2. Verify Courier\n";
                    cout<<" 3. Update Status\n";
                    cout<<" 4. Account Balance\n";
                    cout<<" 0. Back\n";
                    int ch=input_validator::read_int("Choice: ");
                    switch(ch) {
                        case 1: hub.view_all();      break;
                        case 2: hub.verify();        break;
                        case 3: hub.change_status(); break;
                        case 4: hub.show_balance();  break;
                        case 0: on=false;            break;
                        default: cout<<"[!] Invalid option.\n";
                    }
                }
                break;
            }
            case 0:
                cout<<"Goodbye!\n";
                running=false;
                break;
            default:
                cout<<"[!] Enter 0, 1 or 2.\n";
        }
    }
    return 0;
}
