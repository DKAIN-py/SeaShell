#include<iostream>
#include<string>
#include<vector>

#define WHITESPACE " \n\r\t\f\v"


std::string trim(const std::string& s) {  
    size_t start = s.find_first_not_of((std::string)WHITESPACE);
    if (start == std::string::npos) return ""; 

    size_t end = s.find_last_not_of((std::string)WHITESPACE);
    return s.substr(start, end - start + 1);
}

std::vector<std::string> get_tokens(std::string& s){

    std::vector<std::string> tokens;

    while(s.length()>0){
        size_t idx = s.find_first_of((std::string)WHITESPACE);
        tokens.push_back(s.substr(0,idx-1));
        s[idx] = '_';
    }

    return tokens;
    
}
