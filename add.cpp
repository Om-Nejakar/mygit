#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <sstream>
using namespace std;
using namespace std::filesystem; //can directly use its funx 


path find_repo_root() {
    path dir = current_path();
    // cout << dir << endl;

    while(true) {
        if(exists(dir / ".vs_store")) {
            return dir;
        }
        if(dir == dir.root_path()) {
            return "";
        }

        dir = dir.parent_path();
        // cout << dir << endl;
    }
}
void add(const string& file_name) {
    path repo_root = find_repo_root();
    if(repo_root.empty()) {
        cout << "not in mygit repo \n";
        return;
    }
    path abs_file = absolute(file_name);

    cout << "Repo root: " << repo_root << endl;
    cout << "File path: " << abs_file << endl;
    cout << "Relative : " << relative(abs_file, repo_root) << endl;

    ifstream src_file(file_name);

    if(!src_file.is_open()) {
        cerr << "Error: Could not open source file: " << file_name << endl;
        return;
    }

    stringstream buffer;
    buffer << src_file.rdbuf(); //read the entire file into the buffer

    string content = buffer.str(); //convert buffer to string

    src_file.close(); //close the source file

    path stage_dir = repo_root / ".vs_store" / "staged";
    create_directories(stage_dir);

    // we have a repo root which is main folder for .vs_store
    // we have absolute path -path till current file
    path full_file_path = absolute(file_name);
    // cout << "absolute path" << absolute(file_name) << endl;
    // now we want an relative path so subtract absolute - repo
    path rel_path = relative(full_file_path, repo_root);

    //now the target_path can hold the nested files 
    path target_path = stage_dir / rel_path; //create the target path in the staged directory
    // cout << "this is my target path" << target_path << endl;
    
    if(target_path.has_parent_path()) {
        create_directories(target_path.parent_path()); //create parent directories if they don't exist
        cout << "target parent path " << target_path.parent_path() << endl;
    }

    ofstream dest_file(target_path);
    if(dest_file.is_open()) {
        dest_file << content; //write the content to the destination file
        dest_file.close(); //close the destination file
        cout << "File '" << file_name << "' added to staging area." << endl;
    } else {
        cerr << "Error: Could not create destination file: " << target_path << endl;
    }

}