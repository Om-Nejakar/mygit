#include <iostream>
#include <fstream>
#include <filesystem>
using namespace std;

/* 
Without namespaces, if two libraries define a function or variable 
with the same name, the compiler/linker won’t know which one to use — 
this is called a naming collision.
*/

using namespace std::filesystem;

void init_repository() {
    create_directories(".vs_store"); //same as .git in real 

    //open the file for writing only 
    ofstream file(".vs_store/README.md");

    //check if the file is open.
    if(file.is_open()) {
        file << "# .vs_store\n This is a simple version control system for personal projects.\n";
        file.close();
    }else {
        //unbuffered error, directly to stderr 
        cerr << "Error: Could not create README.md file." << endl;
    }
}