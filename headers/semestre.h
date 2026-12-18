#ifndef SEMESTRE_H
#define SEMESTRE_H

#include<iostream>
#include <string>
#include <vector>
#include "ue.h"
#include "heures.h"


class Semestre {
    public:
    explicit Semestre(int numeroSemestre);// j'ai mis explicite pour empecher la conversion automatique d'un int en semestre;
    int  numeroSemestre() const;
    int nombreUE()const;
    const Ue& ue(int i)const;
    bool contienUE(std::string code) const;
    Heures totalHeurs()const;
    int totalECTS() const;
    void ajouteUE(std::unique_ptr<Ue> ue);
    bool retireUE(std::string code);
    void sauver(std::ostream& ost)const;
    static Semestre lire(std::iostream& ist);


    private:
    int d_numeroSemestre;
    std::vector<std::unique_ptr<Ue>> d_ues;
};

#endif