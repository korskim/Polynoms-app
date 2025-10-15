#ifndef POLYNOM_H
#define POLYNOM_H

#include <utility>
#include<vector>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<string>
#include<set>
#include<map>
#include<algorithm>
#include<QDebug>
using namespace std;

template<typename T>
ostream &operator<<(ostream &out, vector<T> &a) {
    for (auto &el: a) out << el << ' ';
    return out;
}

double binpow(double a, int k) {
    if (k == 0) {
        return 1;
    } else if (k % 2 == 0) {
        return binpow(a * a, k / 2);
    } else {
        return a * binpow(a, k - 1);
    }
}

int alphabet_size = 26;

bool cmp(vector<int> v1, vector<int> v2) {
    int i = 0;
    while (i < min(v1.size(), v2.size())) {
        if (v1[i] == v2[i]) {
            i++;
            continue;
        } else if (v1[i] > v2[i]) {
            return 1;
        } else {
            return 0;
        }
    }
    return 1;
}

struct monomial {
    monomial *prev = nullptr;
    monomial *next = nullptr;
    double coefficient;
    int num = 0;
    vector<int> powers_of_variables;

    monomial() {
        powers_of_variables.resize(alphabet_size);
    }

    monomial(double new_coefficient, vector<int> new_powers_of_variables) {
        coefficient = new_coefficient;
        powers_of_variables = std::move(new_powers_of_variables);
        prev = nullptr;
        next = nullptr;
    };

    bool operator==(monomial other) {
        if (abs(coefficient - other.coefficient) > 1e-8)
            return false;
        for (int i = 0; i < alphabet_size; i++) {
            if (abs(powers_of_variables[i] - other.powers_of_variables[i]) > 1e-8) {
                return false;
            }
        }
        return true;
    }

    bool operator<(const monomial& other) {
        return cmp(powers_of_variables, other.powers_of_variables);
    }

    monomial operator* (monomial other) {
        monomial res;
        res.coefficient = coefficient * other.coefficient;
        for (int i = 0; i < alphabet_size; i++)
            res.powers_of_variables[i] = powers_of_variables[i] + other.powers_of_variables[i];
        return res;
    }
};

struct polynom {
    monomial *start_monomial = nullptr;
    monomial *end_monomial = nullptr;

    void add(double new_coefficient, vector<int> new_powers_of_variables) {
        auto *new_monomial = new monomial(new_coefficient, new_powers_of_variables);
        if (start_monomial == nullptr) {
            start_monomial = new_monomial;
        }
        if (end_monomial != nullptr) {
            int new_num = end_monomial->num + 1;
            new_monomial->num = new_num;
            end_monomial->next = new_monomial;
        }
        new_monomial->prev = end_monomial;
        new_monomial->next = nullptr;
        end_monomial = new_monomial;
    }

    void add(const monomial& new_monomial) {
        add(new_monomial.coefficient, new_monomial.powers_of_variables);
    }

    bool operator <(polynom other) {
        monomial *p = start_monomial;
        monomial *q = other.start_monomial;
        while (p != nullptr && q != nullptr) {
            if (p > q) {
                return false;
            } else if (p < q) {
                return true;
            } else {
                p = p->next;
                q = q->next;
            }
        }
        if (p == nullptr)
            return true;
        else
            return false;
    }

    void polynom_sort() {
        monomial* i = start_monomial;
        while (i != nullptr) {
            monomial *now = start_monomial->next;
            monomial *last = start_monomial;
            while (now != nullptr) {
                if ((last->powers_of_variables < now->powers_of_variables)) {
                    double swap_coefficient = now->coefficient;
                    vector<int> swap_powers = now->powers_of_variables;

                    now->coefficient = last->coefficient;
                    now->powers_of_variables = last->powers_of_variables;

                    last->coefficient = swap_coefficient;
                    last->powers_of_variables = swap_powers;
                }
                now = now->next;
                last = last->next;
            }
            i = i->next;
        }
    }


    bool operator==(const polynom& other) const {
        monomial *p = start_monomial;
        monomial *q = other.start_monomial;
        while (p != nullptr) {
            if (q == nullptr || q != p)
                return false;
            q = q->next;
            p = p->next;
        }
        return true;
    }

    double get_point(vector<double> values) {
        map<int, int> has_variable;
        monomial *p = start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if (p->powers_of_variables[i] > 0)
                    has_variable[i] = 1;
            }
            p = p -> next;
        }
        p = start_monomial;
        double ans = 0;

        while (p != nullptr) {
            double res = p->coefficient;
            int j = 0;
            for (int i = 0; i < alphabet_size; i++) {
                if (!has_variable[i]) {
                    continue;
                }
                res *= binpow(values[j], (p->powers_of_variables)[i]);
                j++;
            }
            ans += res;
            p = p->next;
        }
        return ans;
    }

    int get_variable_count() {
        set<int> st;
        monomial *p = start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if ((p->powers_of_variables)[i] > 0)
                    st.insert(i);
            }
            p = p->next;
        }
        return st.size();
    }

    void renum() {
        int index = 0;
        monomial *p = start_monomial;
        while (p != nullptr) {
            p->num = index;
            index++;
            p = p->next;
        }
    }

    void del(int index) {
        if (index == 0) {
            monomial *p = start_monomial;
            start_monomial = start_monomial->next;
            delete p;
            return;
        }
        int i = 0;
        monomial *p = start_monomial;
        while (i != index) {
            i++;
            p = p->next;
        }
        if (p->next == nullptr) {
            monomial *tmp = end_monomial;
            end_monomial = end_monomial->prev;
            end_monomial->next = nullptr;
            delete p;
        } else {
            monomial *tmp = p;
            p->prev->next = p->next;
            p->next->prev = p->prev;
            delete tmp;
        }
        renum();
    }


    void simplify() {
        if (start_monomial == nullptr)
            return;
        polynom_sort();
        monomial *last = nullptr;
        monomial *now = start_monomial->next;
        while (now != nullptr) {
            last = now->prev;
            if (now->powers_of_variables == last->powers_of_variables) {
                double new_coefficient = now->coefficient + last->coefficient;
                last->coefficient = new_coefficient;
                if (now == end_monomial) {
                    monomial* tmp = now;
                    end_monomial = now -> prev;
                    if (now -> prev != nullptr)
                        now -> prev -> next = nullptr;
                    delete tmp;
                    break;
                } else {
                    monomial* tmp = now;
                    now -> prev -> next = now -> next;
                    now -> next -> prev = now -> prev;
                    now = now -> next;
                    delete tmp;
                }
            } else {
                now = now -> next;
            }
        }

        monomial* p = start_monomial;
        while (p != nullptr) {
            if (p -> coefficient == 0) {
                if (p == start_monomial) {
                    monomial* tmp = p;
                    start_monomial = p -> next;
                    if (p -> next != nullptr)
                        p -> next -> prev = nullptr;
                    delete tmp;
                    p = start_monomial;
                } else if (p == end_monomial) {
                    monomial* tmp = p;
                    end_monomial = p -> prev;
                    if (p -> prev != nullptr)
                        p -> prev -> next = nullptr;
                    delete tmp;
                    break;
                } else {
                    monomial* tmp = p;
                    p -> prev -> next = p -> next;
                    p -> next -> prev = p -> prev;
                    p = p -> next;
                    delete tmp;
                }
            } else {
                p = p -> next;
            }
        }
        polynom_sort();
    }

    string to_str() {
        simplify();
        monomial *p = start_monomial;
        string res = "";
        while (p != nullptr) {
            if (abs(p->coefficient + 1.0) <= 1e-8) {
                if (*max_element(p->powers_of_variables.begin(), p->powers_of_variables.end()) > 0) {
                    res += '-';
                } else {
                    res += "-1";
                }
            } else if (abs(p->coefficient - 1.0) <= 1e-8) {
                if (*max_element(p->powers_of_variables.begin(), p->powers_of_variables.end()) > 0) {
                    if (p != start_monomial) {
                        res += "+";
                    }
                } else {
                    if (p != start_monomial)
                        res += "+1";
                    else
                        res += "1";
                }
            } else {
                if (p->coefficient > 0 && p != start_monomial)
                    res += "+";
                if (abs(p->coefficient - (int)p->coefficient) <= 1e-8)
                    res += to_string((int)p->coefficient);
                else
                    res += to_string(p->coefficient);
            }

            for (int i = 0; i < alphabet_size; i++) {
                if ((p->powers_of_variables)[i] != 0) {
                    res += ('a' + i);
                    if ((p->powers_of_variables)[i] != 1)
                        res += "^" + to_string((p->powers_of_variables)[i]);
                }
            }
            p = p->next;
        }

        return res;
    }


    polynom operator + (polynom other) {
        polynom res;
        monomial *p = start_monomial;
        while (p != nullptr) {
            res.add(p->coefficient, p->powers_of_variables);
            p = p->next;
        }

        p = other.start_monomial;
        while (p != nullptr) {
            res.add(p->coefficient, p->powers_of_variables);
            p = p->next;
        }
        res.simplify();
        res.renum();
        return res;
    }

    polynom operator - (polynom other) {
        polynom new_other;
        monomial* p = other.start_monomial;
        while (p != nullptr) {
            new_other.add(-(p->coefficient), p -> powers_of_variables);
            p = p -> next;
        }
        polynom first;
        p = start_monomial;
        while (p != nullptr) {
            first.add(*p);
            p = p -> next;
        }
        return first + new_other;
    }

    polynom operator * (polynom other) {
        polynom res;
        monomial* p = start_monomial;
        while (p != nullptr) {
            monomial* q = other.start_monomial;
            while (q != nullptr) {
                res.add((*p) * (*q));
                q = q->next;
            }
            p = p->next;
        }
        res.simplify();
        res.renum();
        return res;
    }

    polynom derivative(int n, int variable) {
        polynom res;
        monomial *p = start_monomial;
        int added = 0;

        while (p != nullptr) {
            if (n <= (p->powers_of_variables)[variable]) {
                res.add(p -> coefficient, p -> powers_of_variables);
                added++;
            }
            p = p -> next;
        }

        if (added == 0) {
            monomial* new_m = new monomial();
            new_m->coefficient = 0;
            res.add(*new_m);
            return res;
        }
        p = res.start_monomial;
        while (p != nullptr) {
            int power = (p -> powers_of_variables)[variable];
            for (int i = power; i > power - n; i--) {
                p -> coefficient *= i;
                (p -> powers_of_variables)[variable]--;
            }
            p = p -> next;
        }
        return res;
    }


    bool is_one_variable() {
        set<int> st;
        monomial* p = start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if ((p -> powers_of_variables)[i] != 0) {
                    st.insert(i);
                }
            }
            p = p -> next;
        }
        return (st.size() <= 1);
    }

    bool is_zero_variable() {
        set<int> st;
        monomial* p = start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if ((p -> powers_of_variables)[i] != 0) {
                    st.insert(i);
                }
            }
            p = p -> next;
        }
        return (st.size() == 0);
    }

    bool has_same_variable(polynom other) {
        if (!is_one_variable() || !other.is_one_variable())
            return false;
        set<int> st, st_other;
        monomial* p = start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if ((p -> powers_of_variables)[i] != 0) {
                    st.insert(i);
                }
            }
            p = p -> next;
        }

        p = other.start_monomial;
        while (p != nullptr) {
            for (int i = 0; i < alphabet_size; i++) {
                if ((p -> powers_of_variables)[i] != 0) {
                    st_other.insert(i);
                }
            }
            p = p -> next;
        }

        if (st.size() == 0 || st_other.size() == 0)
            return true;

        if (*st.begin() == *st_other.begin())
            return true;
        return false;
    }



    pair<polynom, polynom> operator / (polynom other) {
        simplify();
        other.simplify();
        polynom res;
        polynom divident;
        monomial* p = start_monomial;
        while (p != nullptr) {
            divident.add(*p);
            p = p-> next;
        }
        while (true) {
            if (divident.start_monomial == nullptr)
                break;
            int senior_power = 0, senior_power_other = 0;
            int variable = 0;
            cout << divident.to_str() << '\n';
            for (int i = 0; i < alphabet_size; i++) {
                if (((divident.start_monomial)->powers_of_variables)[i] != 0) {
                    senior_power = ((divident.start_monomial)->powers_of_variables)[i];
                    variable = i;
                    break;
                }
            }

            for (int i = 0; i < alphabet_size; i++) {
                if (((other.start_monomial)->powers_of_variables)[i] != 0) {
                    senior_power_other = ((other.start_monomial)->powers_of_variables)[i];
                    variable = i;
                    break;
                }
            }
            if (senior_power_other > senior_power)
                break;

            vector<int> new_powers(alphabet_size);
            new_powers[variable] = senior_power - senior_power_other;
            auto* new_monomial = new monomial(divident.start_monomial -> coefficient / other.start_monomial->coefficient, new_powers);
            res.add(*new_monomial);
            polynom tmp;
            tmp.add(*new_monomial);
            divident = divident - (tmp * other);
        }
        return {res, divident};
    }

    vector<int> slow_find_roots() {
        vector<int> res;

        for (int i = 0; i < 10000; i++) {
            vector<double> tmp = {(double)i};
            if (get_point(tmp) == 0) {
                res.push_back(i);
            }

            if (i != 0) {
                tmp = {(double)-i};
                if (get_point(tmp) == 0) {
                    res.push_back(-i);
                }
            }
        }
        return res;
    }

    //    vector<int> find_roots() {
    //        simplify();
    //        vector<int> res;
    //        polynom divident;
    //        monomial *p = start_monomial;
    //        while (p != nullptr) {
    //            divident.add(*p);
    //            p = p->next;
    //        }
    //
    //        int variable = 0;
    //        for (int i = 0; i < alphabet_size; i++) {
    //            if ((divident.start_monomial -> powers_of_variables)[i] > 0) {
    //                variable = i;
    //                break;
    //            }
    //        }
    //
    //        while (true) {
    //            if (divident.start_monomial == nullptr)
    //                break;
    //
    //            if (*max_element((divident.end_monomial->powers_of_variables).begin(),   (divident.end_monomial->powers_of_variables).end()) == 0) {
    //                res.push_back(0);
    //                vector<int> tmp(alphabet_size);
    //                tmp[variable] = *max_element((divident.end_monomial->powers_of_variables).begin(),   (divident.end_monomial->powers_of_variables).end());
    //                polynom new_polynom;
    //                new_polynom.add(1, tmp);
    //                divident = (divident / new_polynom).first;
    //            } else {
    //                for (int i = 1; i < 1'000'001; i++) {
    //
    //                }
    //            }
    //        }
    //    }

};



#endif // POLYNOM_H
