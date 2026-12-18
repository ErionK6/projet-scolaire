#ifndef HEURES_H
#define HEURES_H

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
};

#endif
