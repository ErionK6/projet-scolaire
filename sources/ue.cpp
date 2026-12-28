#include <limits>
#include "ue.h"
#include "ueSimple.h"
#include "ueCompose.h"
#include "ueChoix.h"


Ue::Ue(const std::string &code, const std::string& intitule,
       int creditsECTS, double coefficient)
    : d_codeUe{code},
      d_creditsECTSUe{creditsECTS},
      d_coefficientUe{coefficient},
      d_intituleUe{intitule}
{}

std::string Ue::code() const
{
    return d_codeUe;
}

int Ue::creditsECTS() const
{
    return d_creditsECTSUe;
}

double Ue::coefficient() const
{
    return d_coefficientUe;
}

const std::string& Ue::intitule() const
{
    return d_intituleUe;
}
// Partie commune a toutes les UE, ecrite juste apres le mot-cle du type :
// <code> <creditsECTS> <coefficient>
// <intitule>                     (sur sa propre ligne : il peut contenir des espaces)
void Ue::sauverCommun(std::ostream& ost) const
{
    ost << d_codeUe << ' ' << d_creditsECTSUe << ' ' << d_coefficientUe << '\n';
    ost << d_intituleUe << '\n';
}

bool Ue::lireCommun(std::istream& ist, std::string& code, std::string& intitule,
                    int& creditsECTS, double& coefficient)
{
    ist >> code >> creditsECTS >> coefficient;
    if (!ist)
        return false;
    ist.ignore(std::numeric_limits<std::streamsize>::max(), '\n');   // fin de la ligne
    std::getline(ist, intitule);
    return static_cast<bool>(ist);
}

// <ci> <cm> <td> <tp>
void Ue::sauverHeures(std::ostream& ost, const Heures& heures)
{
    ost << heures.ci << ' ' << heures.cm << ' ' << heures.td << ' ' << heures.tp << '\n';
}

bool Ue::lireHeures(std::istream& ist, Heures& heures)
{
    ist >> heures.ci >> heures.cm >> heures.td >> heures.tp;
    return static_cast<bool>(ist);
}

// Lit le mot-cle du type puis laisse la bonne classe fille lire la suite
std::unique_ptr<Ue> Ue::lire(std::istream& ist)
{
    std::string motCle;
    ist >> motCle;

    if (motCle == "UESIMPLE")
        return UeSimple::lireDonnees(ist);
    if (motCle == "UECOMPOSE")
        return UeCompose::lireDonnees(ist);
    if (motCle == "UECHOIX")
        return UeChoix::lireDonnees(ist);

    std::cout << "Fichier incorrect : type d'UE inconnu \"" << motCle << "\"" << std::endl;
    ist.setstate(std::ios::failbit);
    return nullptr;
}
