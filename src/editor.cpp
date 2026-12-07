#include <iostream>
#include "terminal_utils.hpp"
#include "renderer.hpp"

int main(){
    enableRawMode();

    Measure m;

    std::cout << "Raw mode active. (q or CMD + Q to quit.)\r\n";

    char c;
    while (read(STDIN_FILENO, &c, 1) == 1){
        //add R note
        if (c == 82 || c == 114){
            m.addNote(Note(Fraction(1, 8), Sticking::R, NoteType::note));
            std::cout << renderMeasure(m) << "\r" << std::endl;
        }

        //add L note
        else if (c == 76 || c == 108){
            m.addNote(Note(Fraction(1, 8), Sticking::L, NoteType::note));
            std::cout << renderMeasure(m) << "\r" << std::endl;
        }

        //space (note with no sticking attached)
        else if (c == 32){
            m.addNote(Note(Fraction(1, 8), Sticking::none, NoteType::note));
            std::cout << renderMeasure(m) << "\r" << std::endl;
        }

        if (c == 'q' || c == 17 || m.isFull()){
            disableRawMode();
            break;
        }
    }

    Pattern p;
    p.addMeasure(m);
    std::cout << "Final Pattern: " << renderPattern(p) << std::endl;

    return 0;
}