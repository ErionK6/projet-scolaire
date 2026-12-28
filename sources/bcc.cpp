#include "bcc.h"

Bcc::Bcc(const std::string &intitule, int coefficient) : d_intitule(intitule), d_coefficient(coefficient) 
{}

std::string Bcc::intitule() const 
{
    return d_intitule;
}

int Bcc::coefficient() const 
{
    return d_coefficient;
}

void Bcc::ajouteUe(std::unique_ptr<Ue> ue) 
{
    d_ue.push_back(std::move(ue));
}

int Bcc::nombreUE() const
{
    return static_cast<int>(d_ue.size());
}

const Ue& Bcc::ue(int i) const
{
    return *d_ue[i];
}

bool Bcc::retireUe(const std::string& code)
{
    for (int i = 0; i < nombreUE(); i++)
    {
        if (d_ue[i]->code() == code)
        {
            d_ue.erase(d_ue.begin() + i);
            return true;
        }
    }
    return false;
}
double Bcc::moyenne() const
{
    double somme = 0.0;
    for (const auto& ue : d_ue)
    {
        somme += ue->coefficient() * ue->moyenne();

    }
    return somme;   
}

bool Bcc::valide() const
{
    if (moyenne() >= 10.0)
    {
        return true;
    }
    return false;
}

void Bcc::sauver(std::ostream& ost) const
{
    ost << "BCC " << d_coefficient << ' ' << d_ue.size() << '\n';
    ost << d_intitule << '\n';
    for (const auto& ue : d_ue)
    {
        ue->sauver(ost);
    }
}

Bcc Bcc::lire(std::istream& ist)
{
    std::string motCle;
    int coefficient = 0;
    int nombre = 0;

    ist >> motCle >> coefficient >> nombre;

    if (!ist || motCle != "BCC" || nombre < 0)
    {
        std::cout << "Fichier incorrect : ligne BCC attendue" << std::endl;
        ist.setstate(std::ios::failbit);
        return Bcc("", 0);
    }

    std::string intitule;
    ist >> std::ws;          // saute la fin de la ligne BCC
    std::getline(ist, intitule);

    Bcc bcc(intitule, coefficient);
    for (int i = 0; i < nombre; i++)
    {
        std::unique_ptr<Ue> ue = Ue::lire(ist);
        if (!ist || !ue)
        {
            std::cout << "Fichier incorrect : UE " << i + 1 << " du BCC " << intitule << " illisible" << std::endl;
            ist.setstate(std::ios::failbit);
            return bcc;
        }
        bcc.ajouteUe(std::move(ue));
    }
    return bcc;
}
