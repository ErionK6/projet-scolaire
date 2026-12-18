#include "UEChoix.h"

UEChoix::UEChoix(const std::string &code, const std::string &intitule, int Nb_ECTS, double coef,
                 const std::vector<ECUE> &Matieres, std::vector<std::unique_ptr<UE>> UEContenue, int NumeroUEChoix): 
    UE(code, intitule, Nb_ECTS, coef, Matieres), d_UEContenue{std::move(UEContenue)}, d_NumeroUEChoix{NumeroUEChoix}
{
    VerifNumero();
}

const UE& UEChoix::UEChoisi() const
{
    return *d_UEContenue[d_NumeroUEChoix];
}

int UEChoix::NumeroUEChoix() const
{
    return d_NumeroUEChoix;
}

int UEChoix::NbHeuresUE() const
{
    int max = 0;
    for(const auto &UE : d_UEContenue)
        max = (max > UE->NbHeuresUE() ? max : UE->NbHeuresUE());
    return max;
}

const std::vector<std::unique_ptr<UE>>& UEChoix::TabUE() const
{
    return d_UEContenue;
}

void UEChoix::VerifNumero()
{
    if(d_UEContenue.empty())
        return;

    if(d_NumeroUEChoix >= d_UEContenue.size())
        d_NumeroUEChoix = d_UEContenue.size()-1;

    if(d_NumeroUEChoix < 0)
        d_NumeroUEChoix = 0;
}