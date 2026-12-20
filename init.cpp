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
    file << "# .vs_store\n This is a simple version control system for personal projects.\n";
    file.close();
    
    //create an objects directory to store the commits .git/objects
    create_directories(".vs_store/objects");
    //create a branches directory to store the branches .git/branches
    create_directories(".vs_store/branches");

    //branching logic 
    path branch_file_path = ".vs_store/branches/main";
    ofstream branch_file(branch_file_path);
    branch_file << "main"; //write the default branch name to the file
    branch_file.close();

    path head_file_path = ".vs_store/HEAD"; // .git/HEAD
    ofstream head_file(head_file_path);
    head_file << "main"; //head is currently pointing to main branch
    head_file.close();
}