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