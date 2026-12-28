#ifndef MAQUETTE_H
#define MAQUETTE_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "semestre.h"
#include "bcc.h"
#include "ue.h"

class Maquette {
public:
    static constexpr int NB_SEMESTRES = 2;
    Maquette(const std::string& nomFormation, int numeroPremierSemestre);

    const std::string& nomFormation() const;
    const std::vector<Semestre>& semestres() const;
    const Semestre& semestre(int numero) const;

    void ajouterBcc(int numeroSemestre, Bcc bcc);
    bool contientUE(const std::string& code) const;
    void ajouterUE(int numeroSemestre, const std::string& intituleBcc, std::unique_ptr<Ue> ue);
    bool enleverUE(const std::string& code);

    void sauver(std::ostream& ost) const;
    static Maquette lire(std::istream& ist);

private:
    int indice(int numero) const;
    std::string d_nomFormation;
    std::vector<Semestre> d_semestre;
};

#endif
