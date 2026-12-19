#include "UEChoix.h"
#include "heures.h"

UeChoix::UeChoix(const std::string &code, const std::string &intitule, int Nb_ECTS, double coef,
                 std::vector<std::unique_ptr<Ue>> UeContenue, int NumeroUeChoix): 
    Ue(code, intitule, Nb_ECTS, coef), d_UeContenue{std::move(UeContenue)}, d_NumeroUeChoix{NumeroUeChoix}
{
    VerifNumero();
}

const Ue& UeChoix::UeChoisi() const
{
    return *d_UeContenue[d_NumeroUeChoix];
}

int UeChoix::NumeroUeChoix() const
{
    return d_NumeroUeChoix;
}

Heures UeChoix::heures() const
{
    Heures max;
    for(const auto &ue : d_UeContenue )
        max = Heures::heureMax(max, ue->heures());
    return max;
}

const std::vector<std::unique_ptr<Ue>>& UeChoix::TabUe() const
{
    return d_UeContenue;
}

void UeChoix::VerifNumero()
{
    if(d_UeContenue.empty())
        return;

    if(d_NumeroUeChoix >= d_UeContenue.size())
        d_NumeroUeChoix = d_UeContenue.size()-1;

    if(d_NumeroUeChoix < 0)
        d_NumeroUeChoix = 0;
}