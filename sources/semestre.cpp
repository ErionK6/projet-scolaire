#include "semestre.h"

Semestre::Semestre(int numeroSemestre): d_numeroSemestre{numeroSemestre}{}

int Semestre::numeroSemestre()const
{
    return d_numeroSemestre;
}

int Semestre::nombreBcc()const
{
    return static_cast<int>(d_bccs.size());
}

const Bcc& Semestre::bcc(int i)const
{
    return d_bccs[i];
}

int Semestre::indiceBcc(const std::string& intitule) const
{
    for(int i = 0; i < nombreBcc(); i++)
    {
        if(d_bccs[i].intitule()==intitule)
            return i;
    }
    return -1;
}

bool Semestre::contientBcc(const std::string& intitule) const
{
    return indiceBcc(intitule) != -1;
}

void Semestre::ajouteBcc(Bcc bcc)
{
    if( contientBcc(bcc.intitule()) )
    {
        std::cout<<"impossible d'ajouter un BCC deja present \n";
        return;
    }
    d_bccs.push_back(std::move(bcc));
}

bool Semestre::retireBcc(const std::string& intitule)
{
    int i = indiceBcc(intitule);
    if (i == -1)
        return false;
    d_bccs.erase(d_bccs.begin() + i);
    return true;
}

int Semestre::nombreUE()const
{
    int nombre = 0;
    for(const auto& bcc : d_bccs)
    {
        nombre += bcc.nombreUE();
    }
    return nombre;
}

bool Semestre::contientUE(const std::string& code) const
{
    for(const auto& bcc : d_bccs)
    {
        for(int i = 0; i < bcc.nombreUE(); i++)
        {
            if(bcc.ue(i).code()==code)
                return true;
        }
    }
    return false;
}

bool Semestre::ajouteUE(const std::string& intituleBcc, std::unique_ptr<Ue> ue)
{
    if(!ue)
    {
        std::cout<<"impossible d'ajouter une UE vide \n";
        return false;
    }
    if( contientUE(ue->code()) )
    {
        std::cout<<"impossible d'ajouter une UE deja presente \n";
        return false;
    }
    int i = indiceBcc(intituleBcc);
    if (i == -1)
    {
        std::cout<<"pas de BCC " << intituleBcc << " dans ce semestre \n";
        return false;
    }
    d_bccs[i].ajouteUe(std::move(ue));
    return true;
}

bool Semestre::retireUE(const std::string& code)
{
    for(auto& bcc : d_bccs)
    {
        if(bcc.retireUe(code))
            return true;
    }
    return false;
}

Heures Semestre::totalHeures()const
{
    Heures total;
    for(const auto& bcc : d_bccs)
    {
        for(int i = 0; i < bcc.nombreUE(); i++)
        {
            total += bcc.ue(i).heures();
        }
    }
    return total;
}

int Semestre::totalECTS()const
{
    int ECTS = 0;
    for(const auto& bcc : d_bccs)
    {
        for(int i = 0; i < bcc.nombreUE(); i++)
        {
            ECTS += bcc.ue(i).creditsECTS();
        }
    }
    return ECTS;
}
