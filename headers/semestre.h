#ifndef SEMESTRE_H
#define SEMESTRE_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "bcc.h"
#include "heures.h"


class Semestre {
    public:
    explicit Semestre(int numeroSemestre);// j'ai mis explicite pour empecher la conversion automatique d'un int en semestre;
    int  numeroSemestre() const;

    int nombreBcc() const;
    const Bcc& bcc(int i) const;
    bool contientBcc(const std::string& intitule) const;
    void ajouteBcc(Bcc bcc);
    bool retireBcc(const std::string& intitule);

    int nombreUE() const;
    bool contientUE(const std::string& code) const;
    bool ajouteUE(const std::string& intituleBcc, std::unique_ptr<Ue> ue);
    bool retireUE(const std::string& code);

    Heures totalHeures() const;
    int totalECTS() const;

    void sauver(std::ostream& ost) const;
    static Semestre lire(std::istream& ist);


    private:
    int indiceBcc(const std::string& intitule) const;

    int d_numeroSemestre;
    std::vector<Bcc> d_bccs;
};

#endif
