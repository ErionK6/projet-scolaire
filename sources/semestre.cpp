#include "semestre.h"

Semestre::Semestre(int numeroSemestre): d_numeroSemestre{numeroSemestre}{}
int Semestre::numeroSemestre()const
{
    return d_numeroSemestre;
}
int Semestre::nombreUE()const
{
    return d_ues.size();
}
const Ue& Semestre::ue(int i)const
{
    return *d_ues[i];
}
bool Semestre::contienUE(std::string code) const
{
    for(const auto& ue : d_ues)
    {
        if(ue->code()==code)
            return true;
    }
    else
        return false;
}
int Semestre::totalHeurs()const
{
    Heures total;
    for(const auto& ue : d_ues )
    {
        total += ue->d_heures();
    }
    return total;
}
int Semestre::totalECTS()const
{
    int ECTS = 0;
    for(const auto& ue : d_ues)
    {
        ECTS += ue->ects();
    }
    return ECTS;
}
void Semestre::ajouteUE(std::unique_ptr<ue> ue)
{
    if(!ue)
    {
        std::cout<<"impossible d'ajouter une UE vide \n";
        return;
    }
    if( contienUE(ue->code()) )
    {
        std::cout<<"impossible d'ajouter une UE deja presente \n"
        return;
    }
    d_ues.push_back(std::move(ue));
}

bool Semestre::retireUE(const std::string& code) {
    for (int  i = 0; i < d_ues.size(); i++) {
        if (d_ues[i]->code() == code) {
            d_ues.erase(d_ues.begin() + i);
            return true;
        }
    }
    return false;
}
void Semestre::sauver(std::ostream& ost) const {
    ost << "SEMESTRE " << numero_ << ' ' <<" nombres d'ues "<< d_ues.size() << '\n';
    for (const auto& ue : d_ues) {
        ue->sauver(ost); 
    }
}
Semestre Semestre::lire(std::istream& ist) {
    std::string sem;
    int numero = 0;
    int nombre = 0;

    ist >> sem >> numero >> nombre;

    if (!ist || motCle != "SEMESTRE" || nombre < 0) {
        std::cout << "Fichier incorrect : ligne SEMESTRE attendue" << std::endl;
        return Semestre(0);
    }

    Semestre semestre(numero);
    for (int i = 0; i < nombre; ++i) {
        semestre.ajouterUE(ue::lire(ist)); 
    }
    return semestre;
}