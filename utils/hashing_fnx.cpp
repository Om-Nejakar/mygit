#include "hashing_fnx.h"
#include <string>
#include <functional>

std::string hashing_fnx(const std::string& input) {
    std::hash<std::string> hashFn; 
    std::size_t hashValue = hashFn(input);
    return std::to_string(hashValue);
}
