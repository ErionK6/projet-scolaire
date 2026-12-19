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

    static Heures heureMax(const Heures& heure1, const Heures& heure2){
        Heures HeureMax;
        heure1.ci > heure2.ci ? HeureMax.ci = heure1.ci : HeureMax.ci = heure2.ci;
        heure1.cm > heure2.ci ? HeureMax.cm = heure1.ci : HeureMax.cm = heure2.cm;
        heure1.td > heure2.td ? HeureMax.td = heure1.td : HeureMax.td = heure2.td;
        heure1.tp > heure2.tp ? HeureMax.tp = heure1.tp : HeureMax.tp = heure2.tp;
        return HeureMax;
    }
};

#endif
