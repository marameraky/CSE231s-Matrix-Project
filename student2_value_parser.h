// Maram Mohamed Eraky 2500906 - class ValueParser: reading numbers, operator and power
#pragma once
#include <string>
#include <sstream>
#include <cstdlib>
#include "student1_complex.h"
using namespace std;

class ValueParser {
public:
    // bte3mel check en el text da raqam wa7ed bas
    bool parseReal(string s, float& value) {
        stringstream ss(s);      // zy cin bas bye2ra men string
        if (!(ss >> value))      // msh rakam aslun
            return false;
        char extra;
        if (ss >> extra)         // fi 7aga zeyada ba3d el rakam, zy 5a
            return false;
        return true;
    }

    // momken yeb2a 5 aw 3i aw -i aw 2+3i
    bool parseComplex(string s, Complex& z) {
        if (s.size() == 0)
            return false;
        float re = 0, im = 0;

        // lw mafeesh i fe el akher yeb2a rakam 3ady
        if (s[s.size() - 1] != 'i') {
            if (!parseReal(s, re))
                return false;
            z = Complex(re, 0);
            return true;
        }

        s = s.substr(0, s.size() - 1);      // shelna el i

        // ndawar 3ala el + aw - ely fel nos
        int split = 0;
        for (int k = 1; k < (int)s.size(); k++) {   // mn 1 3ashan awel sign msh fasel
            if ((s[k] == '+' || s[k] == '-') && s[k - 1] != 'e' && s[k - 1] != 'E')
                split = k;
        }

        // law la2ena sign, ne2sem el rakam etnein
        if (split > 0) {
            if (!parseReal(s.substr(0, split), re))
                return false;
            s = s.substr(split);
        }

        // i lewa7daha ya3ny 1, w -i ya3ny -1
        if (s == "" || s == "+")
            im = 1;
        else if (s == "-")
            im = -1;
        else if (!parseReal(s, im))
            return false;

        z = Complex(re, im);
        return true;
    }

    // el satr lazem yeb2a fih kelma wa7da bas
    bool readWord(string line, string& word) {
        stringstream ss(line);
        if (!(ss >> word))       // satr fady
            return false;
        string extra;
        if (ss >> extra)         // fi kelma tanya
            return false;
        return true;
    }

    // el operator 7arf wa7ed men dol
    bool parseOperator(string line, char& op) {
        string word;
        if (!readWord(line, word) || word.size() != 1)
            return false;
        op = word[0];
        return op == '+' || op == '-' || op == '*' || op == '/' ||
            op == '^' || op == 'T' || op == 'D' || op == 'I';
    }

    // el power lazem raqam sa7ee7 akbar mn zero
    bool parsePower(string line, int& p) {
        string word;
        if (!readWord(line, word) || word.size() > 9)   // aktar mn 9 momken yefa2a3 el int
            return false;
        for (int i = 0; i < (int)word.size(); i++) {
            if (word[i] < '0' || word[i] > '9')         // digits bas
                return false;
        }
        p = atoi(word.c_str());   // string to int
        return p > 0;
    }
};
