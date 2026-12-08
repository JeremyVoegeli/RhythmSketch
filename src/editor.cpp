#include <iostream>
#include "terminal_utils.hpp"
#include "renderer.hpp"

int main(){
    AlternateScreen screen;

    Measure m;

    std::cout << "\033[2J\033[3J\033[H" << std::flush; //clears the terminal screen
    std::cout << "Raw mode active. (q or CMD + Q to quit.)\r\n";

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

        //space (note with no sticking attached)
        else if (c == 32){
            m.addNote(Note(Fraction(1, 8), Sticking::none, NoteType::note));
            std::cout << "\r\033[2k" << renderMeasure(m) << std::flush;
        }

        if (c == 'q' || c == 17 || m.isFull()){
            break;
        }
    }

    Pattern p;
    p.addMeasure(m);
    std::cout << "\r\033[2k" << renderPattern(p) << std::endl;

    return 0;
}