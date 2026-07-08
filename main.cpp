#include <iostream>
#include <string>
using namespace std;

void init_repository();
void add(const string& file_name);

int main(int argc, char* argv[]) {
    cout << argc << endl;
    for(int i = 0; i < argc; ++i) {
        cout << "argv[" << i << "] = " << argv[i] << endl;
    }

    if(argc < 2) {
        cout << "Usage: my_vcs <command> [<args>]\n";
        return 1;
    }

    string command = argv[1];

    if(command == "init") {
        init_repository();
    } else if(command == "add") {
        if(argc < 3) {
            cout << "Usage: my_vcs add <file>\n";
            return 1;
        }
        add(argv[2]);
    } else {
        cerr << "Unknown command: " << command << "\n";
        return 1;
    }

    return 0;
}