#include "ueSimple.h"


UeSimple::UeSimple(const std::string &code, const std::string& intitule,
                   int creditsECTS, double coefficient,
                   const Heures& heures)
    : Ue{code, intitule, creditsECTS, coefficient},
      d_heuresUe{heures}
{}

Heures UeSimple::heures() const
{
    return d_heuresUe;
}

// Format :
// UESIMPLE <code> <creditsECTS> <coefficient>
// <intitule>
// <ci> <cm> <td> <tp>
void UeSimple::sauver(std::ostream& ost) const
{
    ost << "UESIMPLE ";
    sauverCommun(ost);
    sauverHeures(ost, d_heuresUe);
}

// Lit tout ce qui suit le mot-cle UESIMPLE
std::unique_ptr<Ue> UeSimple::lireDonnees(std::istream& ist)
{
    std::string code, intitule;
    int creditsECTS = 0;
    double coefficient = 0;
    Heures heures;

    if (!lireCommun(ist, code, intitule, creditsECTS, coefficient) || !lireHeures(ist, heures))
    {
        std::cout << "Fichier incorrect : UE simple illisible" << std::endl;
        ist.setstate(std::ios::failbit);
        return nullptr;
    }
    return std::make_unique<UeSimple>(code, intitule, creditsECTS, coefficient, heures);
}
