#include <limits>
#include <stdexcept>
#include "ueCompose.h"

UeCompose::UeCompose(const std::string &code, const std::string &intitule, int creditsECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditsECTs, coefficient}, d_ecues{ecues} {
      if(ecues.empty()) throw std::invalid_argument{"une UE composée ne peut pas être vide"};
    }

Heures UeCompose::heures() const{
    Heures heureTotal{};
    for(const auto &ecue : d_ecues){
        heureTotal += ecue.heures();
    }
    return heureTotal;
}

int UeCompose::nombreEcue() const{
    return d_ecues.size();
}

const Ecue& UeCompose::ecue(int i) const{
    if(i >= static_cast<int>(d_ecues.size()) || i < 0){
        throw std::out_of_range{"numéro d'ECUE invalide"};
    }
    return d_ecues[i];
}

// Format :
// UECOMPOSE <code> <creditsECTS> <coefficient>
// <intitule>
// <nombre d'ECUE>
// puis pour chaque ECUE :
// <coefficient> <ci> <cm> <td> <tp>
// <intitule de l'ECUE>
void UeCompose::sauver(std::ostream& ost) const
{
    ost << "UECOMPOSE ";
    sauverCommun(ost);
    ost << d_ecues.size() << '\n';
    for (const auto& ecue : d_ecues)
    {
        ost << ecue.coefficient() << ' ';
        sauverHeures(ost, ecue.heures());
        ost << ecue.intitule() << '\n';
    }
}

// Lit tout ce qui suit le mot-cle UECOMPOSE
std::unique_ptr<Ue> UeCompose::lireDonnees(std::istream& ist)
{
    std::string code, intitule;
    int creditsECTS = 0;
    double coefficient = 0;
    int nombre = 0;

    if (!lireCommun(ist, code, intitule, creditsECTS, coefficient) || !(ist >> nombre) || nombre <= 0)
    {
        std::cout << "Fichier incorrect : UE composee illisible" << std::endl;
        ist.setstate(std::ios::failbit);
        return nullptr;
    }

    std::vector<Ecue> ecues;
    for (int i = 0; i < nombre; i++)
    {
        double coefficientEcue = 0;
        Heures heures;
        std::string intituleEcue;

        ist >> coefficientEcue;
        if (ist && lireHeures(ist, heures))
        {
            ist.ignore(std::numeric_limits<std::streamsize>::max(), '\n');   // fin de la ligne
            std::getline(ist, intituleEcue);
        }
        if (!ist)
        {
            std::cout << "Fichier incorrect : ECUE " << i + 1 << " de l'UE " << code << " illisible" << std::endl;
            return nullptr;
        }
        ecues.push_back(Ecue(intituleEcue, heures, coefficientEcue));
    }
    return std::make_unique<UeCompose>(code, intitule, creditsECTS, coefficient, ecues);
}
