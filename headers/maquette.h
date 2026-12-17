#ifndef MAQUETTE_H
#define MAQUETTE_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Semestre.h"
#include "UE.h"

class maquette {
public:
    static constexpr int NB_SEMESTRES = 2;
    maquette(const std::string& nomFormation, int numeroPremierSemestre);

    const std::string& nomFormation() const;
    const std::vector<Semestre>& semestres() const;
    const Semestre& semestre(int numero) const;
    bool contientUE(const std::string& code) const;
    void ajouterUE(int numeroSemestre, std::unique_ptr<UE> ue);
    bool enleverUE(const std::string& code);
    void sauver(std::ostream& ost) const;
    static maquette lire(std::istream& ist);

private:
    int indice(int numero) const;
    std::string d_nomFormation;
    std::vector<Semestre> d_semestre;
};

#endif