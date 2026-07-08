#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void view_commit_history() {
    ifstream file("./.vs_store/commit.txt");
    if(file.is_open()) {
        string line;
        while(getline(file, line)) {
            cout << line << endl;
        }
    }
} 