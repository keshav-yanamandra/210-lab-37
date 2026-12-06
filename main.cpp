// Keshav Yanamandra
// COMSC-210-5293 Fall 2026
// Lab 38 Hash Tables 

#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
using namespace std;

int sum_ascii(string code);
int gen_hash_index(string code);

const int LIMIT = 100;

int main() {
    // char a = 'A';
    // cout << a << endl;
    // cout << (int) a << endl;
    // int b = 66;
    // cout << b << endl;
    // cout << (char) b << endl;
    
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
    //int total = 0;
    map<int, list<string>> hash_table;

    // read all lines from file
    while (getline(fin, code)) {
        i++;
        // // total = total + sum_ascii(code);
        // total = total + gen_hash_index(code);
        int index = gen_hash_index(code);
        hash_table[index].push_back(code);


    }

    fin.close();
    cout << "Codes loaded: " << i << endl;
    // cout << "Grand total: " << total << endl;
    cout << "Map entries: " << hash_table.size() << endl;

    int choice = 0;

    // menu for hash table
    while (choice != 6) {
        cout << endl;
        cout << "1. Print first 100 entries" << endl;
        cout << "2. Search for a key" << endl;
        cout << "3. Add a key" << endl;
        cout << "4. Remove a key" << endl;
        cout << "5. Modify a key" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            break;
        }

        // first display entries up to the limit
        if (choice == 1) {
            int c = 0;

            for (map<int, list<string>>::iterator it = hash_table.begin();
                it != hash_table.end() && c < LIMIT; it++) {

                cout << it->first << " (" << it->second.size() << " codes): ";

                for (list<string>::iterator lit = it->second.begin();
                    lit != it->second.end(); lit++) {

                    cout << *lit << " ";
                }

                cout << endl;
                c++;
            }
        }
        //search for a key (Milestone 2)
        else if (choice == 2) {
            cout << "Enter key to search: ";
            cin >> code;

            int index = gen_hash_index(code);
            bool f = false;

            map<int, list<string>>::iterator it = hash_table.find(index);

            if(it != hash_table.end()){
                for (list<string>::iterator lit = it->second.begin(); lit != it->second.end(); lit++) 
                {
                    if (*lit == code) {
                        f = true;
                        break;
                    }
                }
            }

            if(f){
                cout << "Key found" << endl;
            }
            else{
                cout << "Key not found" << endl;
            }
        }

        // add a key (Milestone 3)
        else if (choice == 3) {
            cout << "Enter key to add: ";
            cin >> code;

            int index = gen_hash_index(code);
            bool f = false;

            map<int, list<string>>::iterator it = hash_table.find(index);

            if (it != hash_table.end()) {
                for (list<string>::iterator lit = it->second.begin(); lit != it->second.end(); lit++) 
                {
                    if (*lit == code) {
                        f = true;
                        break;
                    }
                }
            }

            if(f) {
                cout << "Key already exists" << endl;
            }
            else {
                hash_table[index].push_back(code);
                cout << "Key added" << endl;
            }
        }

        // remove a key (Milestone 4)
        else if (choice == 4) {
            cout << "Enter key to remove: ";
            cin >> code;

            int index = gen_hash_index(code);
            bool f = false;

            map<int, list<string>>::iterator it = hash_table.find(index);

            if (it != hash_table.end()) {
                for (list<string>::iterator lit = it->second.begin(); lit != it->second.end(); lit++) {
                    if (*lit == code) {
                        f = true;
                        break;
                    }
                }
            }

            if(f) {
                it->second.remove(code);

                if (it->second.empty()) {
                    hash_table.erase(it);
                }

                cout << "Key removed" << endl;
            }
            else{
                cout << "Key not found" << endl;
            }
        }

        // modify a key (Milestone 5). this is just remove and then add
        else if (choice == 5) {
            cout << "Enter key to modify: ";
            cin >> code;

            int index = gen_hash_index(code);
            bool f = false;

            map<int, list<string>>::iterator it = hash_table.find(index);

            if (it != hash_table.end()) {
                for (list<string>::iterator lit = it->second.begin(); lit != it->second.end(); lit++) {
                    if (*lit == code) {
                        f = true;
                        break;
                    }
                }
            }

            if(f) {
                string newCode;
                cout << "Enter new key: ";
                cin >> newCode;

                int newIndex = gen_hash_index(newCode);
                bool exists = false;

                map<int, list<string>>::iterator newIt = hash_table.find(newIndex);

                if (newIt != hash_table.end()) {
                    for (list<string>::iterator lit = newIt->second.begin(); lit != newIt->second.end(); lit++) {
                        if (*lit == newCode) {
                            exists = true;
                            break;
                        }
                    }
                }

                if (exists) {
                    cout << "Key already exists" << endl;
                }
                else {
                    it->second.remove(code);
                    if (it->second.empty()) {
                        hash_table.erase(it);
                    }

                    hash_table[newIndex].push_back(newCode);
                    cout << "Key modified" << endl;
                }
            }
            else {
                cout << "Key not found" << endl;
            }
        }

        // exit (Milestone 6)
        else if (choice == 6) {
            cout << "Exiting" << endl;
            break;
        }
        
        else {
            cout << "Invalid choice" << endl;
        }

    }

    return 0;
}

// this function adds the ascii values 
int sum_ascii(string code) {
    int sum = 0;

    for (unsigned int i = 0; i < code.length(); i++) {
        sum = sum + (int) code[i];
    }

    return sum;
}

// adds up ascii values to get the hash index
int gen_hash_index(string code) {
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
