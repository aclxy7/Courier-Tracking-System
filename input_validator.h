//Stateless utility — crash-proof input with try/catch
#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include<iostream>
#include<string>
#include<limits>
#include<stdexcept>
using namespace std;

class input_validator {
public:
    static int    read_int(const string&);
    static double read_dbl(const string&);
    static string read_str(const string&);
};

// reads a valid integer; on bad input clears the stream and throws
int input_validator::read_int(const string& prompt) {
    int val;
    while(true) {
        try {
            cout<<prompt;
            if(!(cin>>val)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                throw invalid_argument("not an integer.");
            }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            return val;
        } catch(const invalid_argument& e) {
            cout<<"[ERROR] "<<e.what()<<" Try a whole number.\n";
        }
    }
}

// reads a valid double; on bad input clears the stream and throws
double input_validator::read_dbl(const string& prompt) {
    double val;
    while(true) {
        try {
            cout<<prompt;
            if(!(cin>>val)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                throw invalid_argument("not a number.");
            }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            return val;
        } catch(const invalid_argument& e) {
            cout<<"[ERROR] "<<e.what()<<" Try e.g. 2.5.\n";
        }
    }
}

// reads a non-empty line; throws and re-prompts when the user submits blank input
string input_validator::read_str(const string& prompt) {
    string val;
    while(true) {
        try {
            cout<<prompt;
            getline(cin,val);
            if(val.empty()) throw invalid_argument("field cannot be empty.");
            return val;
        } catch(const invalid_argument& e) {
            cout<<"[ERROR] "<<e.what()<<"\n";
        }
    }
}

#endif


