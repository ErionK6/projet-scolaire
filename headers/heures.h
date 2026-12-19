#ifndef HEURES_H
#define HEURES_H

#include <algorithm>

struct Heures {
    double ci = 0; // cours intégrés
    double cm = 0; // cours magistraux
    double td = 0; // travaux dirigés
    double tp = 0; 

    Heures& operator+=(const Heures& autre) {
        ci += autre.ci;
        cm += autre.cm;
        td += autre.td;
        tp += autre.tp;
        return *this;
    }

    bool operator==(const Heures& autre) const{
        return ci == autre.ci && cm == autre.cm && tp == autre.tp && td == autre.td;
    }

    static Heures heureMax(const Heures& heure1, const Heures& heure2){
        Heures maximum;
        maximum.ci = std::max(heure1.ci, heure2.ci);
        maximum.cm = std::max(heure1.cm, heure2.cm);
        maximum.td = std::max(heure1.td, heure2.td);
        maximum.tp = std::max(heure1.tp, heure2.tp);
        return maximum;
    }
};

#endif
