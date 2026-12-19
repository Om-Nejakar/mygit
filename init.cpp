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

path find_main_folder(string main_folder) {
    path curr_path = current_path();
    while(true) {
        if(curr_path.filename() == main_folder) {
            return curr_path;
        }
        
        cout << curr_path.root_path() << endl;
        if(curr_path == curr_path.root_path()) {
            return "";
        }

        curr_path = curr_path.parent_path();
    }
}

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
    ofstream file(vs_store / "README.md");

    //check if the file is open.
    if(file.is_open()) {
        file << "# .vs_store\n This is a simple version control system for personal projects.\n";
        file.close();
    }else {
        //unbuffered error, directly to stderr 
        cerr << "Error: Could not create README.md file." << endl;
    }
}