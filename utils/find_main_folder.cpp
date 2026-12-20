#include "find_main_folder.h"

path find_main_folder(const string& main_folder) {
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