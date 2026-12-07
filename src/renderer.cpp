#include "renderer.hpp"

std::string renderPattern(Pattern p){
    std::string output = "";

    //iterates through every measure in the pattern
    for (const auto& measure : p.measures){
        output += renderMeasure(measure);
    }

    return output + " |";
}

std::string renderMeasure(Measure m){
    std::string output = "| ";
    int curDepth = 0; //0 represents quarter notes

    //iterates through every note in the current measure
    for(const auto& note : m.notes){
        
        //base cases for half and whole notes hardcoded
        if (note.duration == Fraction(1, 1)){
            output += "((" + sticking_to_string(note.sticking) + "))";
        }
        else if (note.duration == Fraction(1, 2)) {
            output += "(" + sticking_to_string(note.sticking) + ")";
        }
        else {
            while(curDepth < note.depth){
                output += "[";
                curDepth++;
            }

            while(curDepth > note.depth){
                output += "]";
                curDepth--;
            }
            
            output += note.note_to_string();

            //output += " ";
        }
    }

    return output;
}