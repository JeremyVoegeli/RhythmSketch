#include <iostream>
#include <string>
#include <cctype>
#include "editor_utils.hpp"

int main(){
    std::cout << "---------- RHYTHM SKETCHER ----------\n\n";

    prepareForNextChoice();

    std::string choice;
    stringToLower(choice);
    while(std::getline(std::cin, choice)){
        std::cout << "\n";

        if (choice == "sketch"){
            Pattern p;
            std::cout << std::flush;
            runSketcher(p);
            prepareForNextChoice();
        }

        else if (choice == "quit" || choice == "exit"){
            break;
        }

        else{
            std::cout << "Invalid choice.\n";
            prepareForNextChoice();
        }
    }

    return 0;
}