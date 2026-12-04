// Keshav Yanamandra
// COMSC-210-5293 Fall 2026
// Lab 37 Hash Tables 

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

int sum_ascii(string code);

int main() {
    char a = 'A';
    cout << a << endl;
    cout << (int) a << endl;
    int b = 66;
    cout << b << endl;
    cout << (char) b << endl;
    
    //string code = "536B9DFC93AF";
    //call the sum_ascii function
    //cout << sum_ascii(code) << endl;

    ifstream fin("data.txt");

    if (!fin) {
        cout << "Error opening file" << endl;
        return 1;
    }

    string code;
    int i = 0;
    int total = 0;

    // read all lines from file
    while (getline(fin, code)) {
        i++;
        total = total + sum_ascii(code);
    }

    fin.close();
    cout << "Codes loaded: " << i << endl;
    cout << "Grand total: " << total << endl;

    return 0;
}

// this function adds the ascii values 
int sum_ascii(string code) {
    int sum = 0;

    for (unsigned int i = 0; i < code.length(); i++) {
        sum += (int) code[i];
    }

    return sum;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
