#include <algorithm>
#include "editor_utils.hpp"

void runSketcher(Pattern p){
    AlternateScreen screen;
    std::cout << "\033[2J\033[3J\033[H" << std::flush; //clears the terminal screen
    std::cout << "Rhythm Sketcher active. (q to quit.)\r\n";

    Measure m;
    
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1){
        //add R note
        if (c == 82 || c == 114){
            m.addNote(Note(Fraction(1, 8), Sticking::R, NoteType::note));
            std::cout << "\r\033[2k" << renderMeasure(m) << std::flush;
        }

        //add L note
        else if (c == 76 || c == 108){
            m.addNote(Note(Fraction(1, 8), Sticking::L, NoteType::note));
            std::cout << "\r\033[2k" << renderMeasure(m) << std::flush;
        }

        //add double stop (B)
        else if (c == 66 || c == 98){
            m.addNote(Note(Fraction(1, 8), Sticking::B, NoteType::note));
            std::cout << "\r\033[2k" << renderMeasure(m) << std::flush;
        }

        //space (rest)
        else if (c == 32){
            m.addNote(Note(Fraction(1, 8), Sticking::none, NoteType::rest));
            std::cout << "\r\033[2k" << renderMeasure(m) << std::flush;
        }

        if (c == 'q' || m.isFull()){
            break;
        }
    }

    p.addMeasure(m);
    std::cout << "\r\033[2k" << renderPattern(p) << "\r" <<std::endl;
}

void prepareForNextChoice(){
    printOptions();
    std::cout << "What would you like to do? -> " << std::flush;
}

//converts a std::string var to lowercase *IN PLACE*
void stringToLower(std::string s){
    std::transform(s.begin(), s.end(), s.begin(),[](unsigned char c) { return std::tolower(c); });
}

//prints the options for the user to the terminal
void printOptions(){
    std::cout << "Options:\n";
    std::cout << "- Sketch\n";
    std::cout << "- Quit\n";
    std::cout << std::endl;
}