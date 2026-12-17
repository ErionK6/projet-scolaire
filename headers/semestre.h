#ifndef semestre_h
#define semestre_h

#include<iostream>
#include <string>
#include <vector>
#include "ue.h"
#include "heurs.h"


class semestre {
    public:
    explicit semestre(int numeroSemestre);// j'ai mis explicite pour empecher la conversion automatique d'un int en semestre;
    int  numeroSemestre() const;
    int nombreUE()const;
    const ue& ue(int i)const;
    bool contienUE(std::string code) const;
    heurs totalHeurs()const;
    int totalECTS() const;
    void ajouteUE(std::unique_ptr<ue> ue);
    bool retireUE(std::string code);
    void sauver(std::ostream& ost)const;
    static semestre lire(std::iostream& ist);


    private:
    int d_numeroSemestre;
    std::vector<std::unique_ptr<ue>> d_ues;
};

#endif