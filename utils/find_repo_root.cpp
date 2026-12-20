#include "find_repo_root.h"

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