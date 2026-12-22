#include <string>
#include <fstream>
#include <ctime>  //for timestamp
#include <sstream> //for stringstream 
#include <iomanip>
#include "utils/find_repo_root.h"
#include "utils/hashing_fnx.h"
using namespace std;
using namespace std::filesystem;

void commit(const string& message) {
    path repo_path = find_repo_root();
    path head_file_path = repo_path / ".vs_store" / "HEAD";
    ifstream head_file(head_file_path);
    string current_branch;
    getline(head_file, current_branch);
    head_file.close();

    //to get the prev commit for the parent to keep the track and history 
    string prev_commit_id;
    path branch_main_path = repo_path / ".vs_store" / "branches" /  current_branch;
    ifstream branch_file(branch_main_path);
    if (branch_file.is_open()) {
        getline(branch_file, prev_commit_id);
        branch_file.close();
    }
    //if its only the first commit - this is only the parent
    if (prev_commit_id.empty()) {
        prev_commit_id = "null";
    }

    
    path staged_dir = repo_path / ".vs_store" / "staged";
    string tree_list = ""; //for tracking each commit file
    create_directories(repo_path / ".vs_store/objects"); //anyhow it will be created in init process automatically 
    
    // this we iterate through the files and folder present in the stag area
    // for backend/testing first it check backend (not reg file) skip
    // next time backend/testing ok read the file
    for(auto& entry : recursive_directory_iterator(staged_dir)) {
        if(is_regular_file(entry.path())) {
            ifstream src_file(entry.path());
            stringstream buffer;
            buffer << src_file.rdbuf(); //read the entire file into the buffer
            string content = buffer.str();
            src_file.close();

            string file_hash = hashing_fnx(content);

            ofstream blob_file(path(repo_path / ".vs_store/objects") / file_hash);
            blob_file << content;
            blob_file.close();

            string relative_path = relative(entry.path(), staged_dir).string();
            tree_list += relative_path + " " + file_hash + "\n";
        }
    }
    
    string tree_hash = hashing_fnx(tree_list);
    ofstream tree_file(path(repo_path / ".vs_store/objects") / tree_hash);
    tree_file << tree_list;
    tree_file.close();

    //for getting the current timestamp
    time_t timestamp = time(NULL);
    struct tm datetime = *localtime(&timestamp);
    
    //branch logic to point to the latest commit id for that branch
    string commit_object = tree_hash + message  + to_string(timestamp);
    string commit_id = hashing_fnx(commit_object); //using tree hash as commit id
    ofstream branch_file_out(branch_main_path);
    branch_file_out << commit_id << endl;
    branch_file_out.close();
 
    
    cout << "Committing changes with message: " << message << endl;
    path commit_file = repo_path / ".vs_store" / "objects";
    path commit_text_file = repo_path / ".vs_store" / "commit.txt";
    ofstream file(commit_file / commit_id);


    // write the commit message and timestamp to the commit.txt file
    file << "Parent: " << prev_commit_id << "\n";
    file << "Tree: " << tree_hash << "\n";
    file << "Message: " << message << "\n";
    file << "Timestamp: " << asctime(&datetime);
    file.close();

    file.open(commit_text_file, ios::app);
    file << message << " " << timestamp << " " << put_time(&datetime, "%Y-%m-%d %H:%M:%S") << "\n";
    file.close();
}
