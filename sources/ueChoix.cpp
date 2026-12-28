#include "ueChoix.h"
#include "heures.h"

UeChoix::UeChoix(const std::string &code, const std::string &intitule, int creditsECTS, double coefficient,
                 std::vector<std::unique_ptr<Ue>> ues, int numeroUeChoix): 
    Ue(code, intitule, creditsECTS, coefficient), d_ues{std::move(ues)}, d_numeroUeChoix{numeroUeChoix}
{
    verifNumero();
}

const Ue& UeChoix::ueChoisi() const
{
    return *d_ues[d_numeroUeChoix];
}

int UeChoix::numeroUeChoix() const
{
    return d_numeroUeChoix;
}

Heures UeChoix::heures() const
{
    Heures max;
    for(const auto &ue : d_ues )
        max = Heures::heureMax(max, ue->heures());
    return max;
}

const std::vector<std::unique_ptr<Ue>>& UeChoix::ues() const
{
    return d_ues;
}

void UeChoix::verifNumero()
{
    if(d_ues.empty())
        return;

    if(d_numeroUeChoix >= d_ues.size())
        d_numeroUeChoix = d_ues.size()-1;

    if(d_numeroUeChoix < 0)
        d_numeroUeChoix = 0;
}

// Format :
// UECHOIX <code> <creditsECTS> <coefficient>
// <intitule>
// <numero de l'UE choisie> <nombre d'UE possibles>
// puis chaque UE possible (ecrite par son propre sauver)
void UeChoix::sauver(std::ostream& ost) const
{
    ost << "UECHOIX ";
    sauverCommun(ost);
    ost << d_numeroUeChoix << ' ' << d_ues.size() << '\n';
    for (const auto& ue : d_ues)
    {
        ue->sauver(ost);
    }
}

// Lit tout ce qui suit le mot-cle UECHOIX
std::unique_ptr<Ue> UeChoix::lireDonnees(std::istream& ist)
{
    std::string code, intitule;
    int creditsECTS = 0;
    double coefficient = 0;
    int numero = 0;
    int nombre = 0;

    if (!lireCommun(ist, code, intitule, creditsECTS, coefficient) || !(ist >> numero >> nombre) || nombre < 0)
    {
        std::cout << "Fichier incorrect : UE a choix illisible" << std::endl;
        ist.setstate(std::ios::failbit);
        return nullptr;
    }

    std::vector<std::unique_ptr<Ue>> ues;
    for (int i = 0; i < nombre; i++)
    {
        std::unique_ptr<Ue> ue = Ue::lire(ist);
        if (!ist || !ue)
        {
            std::cout << "Fichier incorrect : UE possible " << i + 1 << " de l'UE " << code << " illisible" << std::endl;
            ist.setstate(std::ios::failbit);
            return nullptr;
        }
        ues.push_back(std::move(ue));
    }
    return std::make_unique<UeChoix>(code, intitule, creditsECTS, coefficient, std::move(ues), numero);
}
