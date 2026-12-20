#include <string>
#include <iostream>
#include <functional>

using namespace std;

string hashing_fnx(const string& input) {
    hash<string> hashFn;
    size_t hashValue = hashFn(input);
    return to_string(hashValue);
}