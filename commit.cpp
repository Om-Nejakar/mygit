#include <fstream>
#include <ctime>  //for timestamp
#include "utils/find_repo_root.h"


void commit(const string& message) {
    cout << "Committing changes with message: " << message << endl;
    path repo_path = find_repo_root();
    path commit_file = repo_path / ".vs_store";
    ofstream file(commit_file / "commit.txt", ios::app); //open the file for append

    //for getting the current timestamp
    time_t timestamp = time(NULL);
    struct tm datetime = *localtime(&timestamp);

    if(file.is_open()) {
        //why ) is going next line? how to make it in same line? 
        file << message << " " << asctime(&datetime);
    }else {
        cerr << "Error: Could not open commit.txt file." << endl;
    }
}
