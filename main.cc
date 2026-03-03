#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<vector>
#include<string>
#include<sstream>


int run_command(std::vector<char*> args){
        pid_t pid = fork();

    if (pid<0){
        return -1;
    }
    else if (pid==0){
        execvp(args[0], args.data());
        perror("Error");
        exit(1);
    }
    else{
        int status;
        waitpid(pid, &status, 0);
        return 1;
    }

}

std::vector<std::string> tokenizer(std::string input){
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string temp;

    while(ss >> temp) tokens.push_back(temp);

    return tokens;

}

int main(){
    std::string input;
    
    while(true){
        std::cout<<"#PROMPT$: "<<std::flush;
        
        if(!std::getline(std::cin, input)) break;
        if(input=="exit") break;
        if(input.empty()) continue;

        std::vector<std::string> args_vec = tokenizer(input);
        if(args_vec.empty()) continue;

        std::vector<char*> args;
        for(auto& s : args_vec) {
            args.push_back(&s[0]); 
        }
        args.push_back(nullptr);
        
        run_command(args);
    }

    return 0;
}