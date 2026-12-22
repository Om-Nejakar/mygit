#include <iostream>
#include <string>
using namespace std;

void init_repository();
void add(const string& file_name);
void commit(const string& message);
void view_commit_history();
void status();

int main(int argc, char* argv[]) {
    // cout << argc << endl;
    // for(int i = 0; i < argc; ++i) {
    //     cout << "argv[" << i << "] = " << argv[i] << endl;
    // }

    if(argc < 2) {
        cout << "Usage: my_vcs <command> [<args>]\n";
        return 1;
    }

    string command = argv[1];

    if(command == "init") {
        init_repository();
        cout << "the init has been run successfully creating a readme file" << endl;

    } else if(command == "add") {
        if(argc < 3) {
            cout << "Usage: my_vcs add <file>\n";
            return 1;
        }
        add(argv[2]);

    } else if(command == "commit") {
        if(argc < 4 || string(argv[2]) != "-m") {
            cout << "Usage: my_vcs commit -m <message>\n";
            return 1;
        }

        // join all args after -m into one string
        string commit_message;
        for(int i = 3; i < argc; i++) {
            if(i > 3) commit_message += " ";
            commit_message += argv[i];
        }

        commit(commit_message);
    } else if(command == "log") {
        view_commit_history();
    } else if(command == "status") {
        status();
    }
    else {
        cerr << "Unknown command: " << command << "\n";
        return 1;
    }

    return 0;
}