#ifndef IN_OUT_H
#define IN_OUT_H

#include<QDebug>

#include "polynom.h"

bool check_with_DFA(const string& s) {
    enum state {
        PLUS,
        MINUS,
        POWER_SYMBOL,
        DOT,
        LETTER,
        INTEGER,
        POWER,
        DOUBLE,
        START
    };


    state st = START;
    for (auto c : s) {
        switch (st) {
        case START: {
            if (c == '+') {
                st = PLUS;
            } else if (c == '-') {
                st = MINUS;
            } else if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else if (c >= '0' && c <= '9') {
                st = INTEGER;
            } else {
                return false;
            }
            break;
        }
        case PLUS: {
            if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else if (c >= '0' && c <= '9') {
                st = INTEGER;
            } else {
                return false;
            }
            break;
        }
        case MINUS: {
            if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else if (c >= '0' && c <= '9') {
                st = INTEGER;
            } else {
                return false;
            }
            break;
        }
        case POWER_SYMBOL: {
            if (c >= '0' && c <= '9') {
                st = POWER;
            } else {
                return false;
            }
            break;
        }
        case DOT: {
            if (c >= '0' && c <= '9') {
                st = DOUBLE;
            } else {
                return false;
            }
            break;
        }
        case LETTER: {
            if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else if (c == '^') {
                st = POWER_SYMBOL;
            } else if (c == '+') {
                st = PLUS;
            } else if (c == '-') {
                st = MINUS;
            } else {
                return false;
            }
            break;
        }
        case INTEGER: {
            if (c >= '0' && c <= '9') {
                st = INTEGER;
            } else if (c == '.') {
                st = DOT;
            } else if (c == '+') {
                st = PLUS;
            } else if (c == '-') {
                st = MINUS;
            } else if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else {
                return false;
            }
            break;
        }
        case POWER: {
            if (c >= '0' && c <= '9') {
                st = POWER;
            } else if (c == '-') {
                st = MINUS;
            } else if (c == '+') {
                st = PLUS;
            } else if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else {
                return false;
            }
            break;
        }
        case DOUBLE: {
            if (c >= '0' && c <= '9') {
                st = DOUBLE;
            } else if (c == '-') {
                st = MINUS;
            } else if (c == '+') {
                st = PLUS;
            } else if (c >= 'a' && c <= 'z') {
                st = LETTER;
            } else {
                return false;
            }
            break;
        }
        }
    }
    switch (st) {
    case INTEGER: {
        return true;
    }
    case POWER: {
        return true;
    }
    case DOUBLE: {
        return true;
    }
    case LETTER: {
        return true;
    }
    }

    return false;
}

string del_spaces(string s) {
    string res = "";
    for (int i = 0; i < s.size(); i++) {
        if (i > 0 && s[i] == ' ' && s[i - 1] == ' ')
            continue;
        res += s[i];
    }
    for (int i = 1; i < res.size() - 1; i++) {
        if (res[i] == ' ' && res[i - 1] >= '0' && res[i - 1] <= '9' && res[i + 1] >= '0' && res[i + 1] <= '9')
            return "!";
    }
    string ans = "";
    if (res.size() > 0) {
        for (auto c : res) {
            if (c != ' ')
                ans += c;
        }
    }
    return ans;
}

polynom string_to_polynom(string s) {
    polynom res;
    string coefficient_string = "";
    int variable;
    string power_string = "";
    monomial new_monomial;
    new_monomial.powers_of_variables = vector<int>(26);
    enum states {
        COEFFICIENT,
        POWER,
        LETTER,
        START
    };
    states st = START;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '+' || s[i] == '-') {
            if (st == COEFFICIENT) {
                new_monomial.coefficient = stod(coefficient_string);
                res.add(new_monomial);
                new_monomial = monomial();
                new_monomial.powers_of_variables = vector<int>(26);
                coefficient_string = "";
                coefficient_string += s[i];

            } else if (st == POWER) {
                new_monomial.powers_of_variables[variable] += stoi(power_string);
                power_string = "";
                res.add(new_monomial);
                new_monomial = monomial();
                new_monomial.powers_of_variables = vector<int>(26);
                coefficient_string = "";
                coefficient_string += s[i];
            } else if (st == LETTER) {
                new_monomial.powers_of_variables[variable]++;
                res.add(new_monomial);
                new_monomial = monomial();
                new_monomial.powers_of_variables = vector<int>(26);
                coefficient_string = "";
                coefficient_string += s[i];
            } else if (st == START) {
                coefficient_string = "";
                coefficient_string += s[i];
            }
            st = COEFFICIENT;
        } else if (s[i] >= '0' && s[i] <= '9') {
            if (st == START) {
                coefficient_string += s[i];
                st = COEFFICIENT;
            } else if (st == COEFFICIENT) {
                coefficient_string += s[i];
                st = COEFFICIENT;
            } else if (st == POWER) {
                power_string += s[i];
            }
        } else if (s[i] >= 'a' && s[i] <= 'z') {
            if (st == START) {
                new_monomial.coefficient = 1;
                st = LETTER;
            } else if (st == COEFFICIENT) {
                if (coefficient_string == "+") {
                    new_monomial.coefficient = 1;
                } else if (coefficient_string == "-") {
                    new_monomial.coefficient = -1;
                } else {
                    new_monomial.coefficient = stod(coefficient_string);
                }
                coefficient_string = "";
            } else if (st == POWER) {
                new_monomial.powers_of_variables[variable] += stoi(power_string);
                power_string = "";
            } else if (st == LETTER) {
                new_monomial.powers_of_variables[variable]++;
            }
            variable = (s[i] - 'a');
            st = LETTER;
        } else if (s[i] == '.') {
            coefficient_string += s[i];
        } else if (s[i] == '^') {
            st = POWER;
            power_string = "";
        }
    }

    if (st == POWER) {
        new_monomial.powers_of_variables[variable] += stoi(power_string);
    } else if (st == COEFFICIENT) {
        new_monomial.coefficient = stod(coefficient_string);
    } else if (st == LETTER) {
        new_monomial.powers_of_variables[variable]++;
    }

    res.add(new_monomial);
    return res;
}


#endif // IN_OUT_H
