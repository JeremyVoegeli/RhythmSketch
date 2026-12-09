#include <iostream>
#include "editor_utils.hpp"

int main(){
    std::cout << "---------- RHYTHM SKETCHER ----------\n\n";
    std::cout << "Options:\n";
    std::cout << "1 - Sketcher\n";
    std::cout << "2 - Quit\n";

    char i;
    while(read(STDIN_FILENO, &i, 1) == 1){
        if (i == '1'){
            Pattern p;
            std::cout << std::flush;
            runSketcher(p);
        }

        else if (i == '2'){
            break;
        }
    }

    return 0;
}