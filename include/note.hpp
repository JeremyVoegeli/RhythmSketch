#pragma once
#include "fraction.hpp"
#include <iostream>
#include <cmath>

enum class Sticking {
    R,
    L,
    B,
    none
};

constexpr std::string sticking_to_string(Sticking s){
    switch (s){
        case Sticking::R:
            return "R";
            break;
        case Sticking::L:
            return "L";
            break;
        case Sticking::B:
            return "B";
            break;
        case Sticking::none:
            return "/";
            break;
    }
}

inline std::ostream& operator<<(std::ostream& os, const Sticking& s){
    switch (s) {
        case Sticking::R:
            os << "R";
            break;
        case Sticking::L:
            os << "L";
            break;
        case Sticking::B:
            os << "B";
            break;
        case Sticking::none:
            os << " ";
            break;
    }
    
    return os;
}

enum class NoteType {
    rest,
    note,
    endOfMeasure
};

class Note {
public:
    Fraction duration;
    Sticking sticking;
    NoteType type;
    int depth;

    Note(Fraction d, Sticking s, NoteType t){
        duration = d;
        sticking = s;
        type = t;

        if (t == NoteType::rest) {
            sticking = Sticking::none;
        }

        depth = std::log2(d.denominator) - 2;
    }

    friend std::ostream& operator<<(std::ostream& os, const Note& n){
        os << n.duration << " note";
        if (n.type == NoteType::rest){
            os << " rest";
        } else {
            os << " (" << n.sticking << ")";
        }
        return os;
    }

    friend bool operator==(Note lhs, Note rhs){
        return (
            lhs.duration == rhs.duration &&
            lhs.sticking == rhs.sticking &&
            lhs.type == rhs.type
        );
    }

    std::string note_to_string() const {
        if (type == NoteType::note){
            return sticking_to_string(sticking);
        } else if (type == NoteType::endOfMeasure){
            return "";
        } else {
            return "_";
        }
    }
};