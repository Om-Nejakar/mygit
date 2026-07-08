#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <sstream>
using namespace std;
using namespace std::filesystem; //can directly use its funx 

void add(const string& file_name) {
    ifstream src_file(file_name);

    if(!src_file.is_open()) {
        cerr << "Error: Could not open source file: " << file_name << endl;
        return;
    }

    stringstream buffer;
    buffer << src_file.rdbuf(); //read the entire file into the buffer

    string content = buffer.str(); //convert buffer to string

    src_file.close(); //close the source file

    path stage_dir = ".vs_store/staged";
    create_directories(stage_dir);

    path target_path = stage_dir / file_name; //create the target path in the staged directory

    if(target_path.has_parent_path()) {
        create_directories(target_path.parent_path()); //create parent directories if they don't exist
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