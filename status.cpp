#include "utils/find_repo_root.h"
#include "utils/hashing_fnx.h"
#include <iostream>
#include <fstream>
#include <map>
#include <typeinfo>
#include <vector>

void status() {
    map<string, string> head_hp;
    path find_repo_path = find_repo_root();
    ifstream head_file(find_repo_path / ".vs_store" / "HEAD");
    string current_branch;
    getline(head_file, current_branch); //file opened to read and text copied to current_branch which is string 
    head_file.close();

    
    string latest_commit_id;
    ifstream branch_file(find_repo_path / ".vs_store" / "branches" / current_branch);
    getline(branch_file, latest_commit_id);

    if(!latest_commit_id.empty()) {
        path latest_commit_path = find_repo_path / ".vs_store" / "objects" / latest_commit_id;
        ifstream latest_commit_file(latest_commit_path);
        string tree_id;
        string lines;

        // reading the tree and its id logic 
        string key, val;
        while(getline(latest_commit_file, lines)) {
            if(lines.find("Tree:") == 0) { // tree the pos of the tree 
                int pos1 = lines.find(":");
                
                key = lines.substr(0, pos1);
                val = lines.substr(pos1+2); //till last , space is ignored
                break; //break once we found the tree and its id

            }
        }

        ifstream tree_file(find_repo_path / ".vs_store" / "objects" / val);
        while(getline(tree_file, lines)) {
            int pos2 = lines.find(' ');
            string key1 = lines.substr(0, pos2);
            string val1 = lines.substr(pos2+1);

            head_hp[key1] = val1;
        }
    }
    

    map<string, string> staged_hp;
    path staged_dir = find_repo_path / ".vs_store" / "staged";
    for(auto& entry : recursive_directory_iterator(staged_dir)) {
        // cout << entry.path() << endl;
        if(is_regular_file(entry.path())) {

            ifstream src_file(entry.path());
            stringstream buffer;
            buffer << src_file.rdbuf(); //read the entire file into the buffer
            string content = buffer.str();
            src_file.close();

            string file_hash = hashing_fnx(content);

            string relative_path = relative(entry.path(), staged_dir).string();
            
            staged_hp[relative_path] = file_hash;
        }
    }
    
    
    // working directory 
    map<string, string> working_map;

    for(auto it = recursive_directory_iterator(find_repo_path); it != recursive_directory_iterator(); ++it) {
        if((it->path().filename() == ".vs_store" || it->path().filename() == ".git") && it->is_directory()) {
            it.disable_recursion_pending();
            continue;
        }
        

        if(!it->is_regular_file()) {
            continue;
        }

        ifstream file(it->path());
        stringstream buffer;
        buffer << file.rdbuf();
        string content = buffer.str();
        file.close();

        string rel_path = relative(it->path(), find_repo_path).string();
        working_map[rel_path] = hashing_fnx(content);
    }

    // to check changes to be commited compare the head and the stag
    vector<string> staged_new, staged_modified;
    for(auto& [file, staged_hash] : staged_hp) {
        if(head_hp.find(file) == head_hp.end()) { //it means its not commited
            staged_new.push_back(file);
        }else if(head_hp[file] != staged_hash) {
            staged_modified.push_back(file);
        }
    }

    vector<string> untracked, modified_unstaged, deleted;
    for(auto& [file, workhash] : working_map) {
        //check if this file is present in both stag and head
        bool in_staged = staged_hp.count(file);
        bool in_head = head_hp.count(file);

        if(!in_staged && !in_head) {
            untracked.push_back(file);
        }else if(in_staged && staged_hp[file] != workhash) {
            modified_unstaged.push_back(file);
        }else if(!in_staged && in_head && head_hp[file] != workhash) {
            modified_unstaged.push_back(file);
        }
    }

    // Check for files that were in the last commit but removed from disk
    for (auto& [file, head_hash] : head_hp) {
        if (!working_map.count(file)) {
            deleted.push_back(file);
        }
    }

    // printing everything now
    cout << "staged new changes" << endl;
    for(auto& ele : staged_new) {
        cout << string(8, ' ') << ele << endl;
    }
    cout << "staged modified changes" << endl;
    for(auto& ele : staged_modified) {
        cout << string(8, ' ') << ele << endl;
    }
    cout << "untracked changes" << endl;
    for(auto& ele : untracked) {
        cout << string(8, ' ') << ele << endl;
    }
    cout << "modified unstacked changes" << endl;
    for(auto& ele : modified_unstaged) {
        cout << string(8, ' ') << ele << endl;
    }
    cout << "deleted changes" << endl;
    for(auto& ele : deleted) {
        cout << string(8, ' ') << ele << endl;
    }
}
