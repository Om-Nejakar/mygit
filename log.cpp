#include <fstream>
#include <string>
#include "utils/find_repo_root.h"

using namespace std;

void view_commit_history() {
    path repo_root_path = find_repo_root();
    ifstream file(repo_root_path / "vs_store" / "commit.txt");
    if(file.is_open()) {
        string line;
        while(getline(file, line)) {
            cout << line << endl;
        }
    }
} 