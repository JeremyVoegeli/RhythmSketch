#include <iostream>
#include "terminal_utils.hpp"
#include "renderer.hpp"
#include "editor_utils.hpp"

int main(){
    AlternateScreen screen;

    std::cout << "\033[2J\033[3J\033[H" << std::flush; //clears the terminal screen
    std::cout << "Rhythm Sketcher active. (q to quit.)\r\n";

    Pattern p;
    runSketcher(p);

    return 0;
}