#include <iostream>
#include <fstream>
#include "utils/find_main_folder.h"
// using namespace std;

/* 
Without namespaces, if two libraries define a function or variable 
with the same name, the compiler/linker won’t know which one to use — 
this is called a naming collision.
*/

// using namespace std::filesystem;

//present in the utils folder for reusability 
// path find_main_folder(string main_folder);

void init_repository() {
    //same as .git in real
    // create_directories(".vs_store");  
    // but this is relative path and if i am inside the nested and do git init inside that folder only a new .vs_store will be created 
    //making a centralized .vs_store directory 
    path cwd = current_path();
    path root_path = find_main_folder("mygit");
    cout << "this is current working directory" << root_path  << endl;
    path vs_store = root_path / ".vs_store";
    create_directories(vs_store);

    //open the file for writing only 
    ofstream file( vs_store / "README.md");
    file << "# .vs_store\n This is a simple version control system for personal projects.\n";
    file.close();
    
    //create an objects directory to store the commits .git/objects
    create_directories(vs_store / "objects");
    //create a branches directory to store the branches .git/branches
    create_directories(vs_store / "branches");

    //branching logic 
    path branch_file_path = vs_store / "branches/main";
    ofstream branch_file(branch_file_path);
    branch_file << "main"; //write the default branch name to the file
    branch_file.close();

    path head_file_path = vs_store / "HEAD"; // .git/HEAD
    ofstream head_file(head_file_path);
    head_file << "main"; //head is currently pointing to main branch
    head_file.close();
}