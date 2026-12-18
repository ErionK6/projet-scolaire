#ifndef UECHOIX_H
#define UECHOIX_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>

#include "ue.h"

class UEChoix : public UE
{
public:
    UEChoix(const std::string &code, const std::string &intitule,
            int Nb_ECTS, double coef,
            const std::vector<ECUE> &Matieres,
            std::vector<std::unique_ptr<UE>> UEContenue,
            int NumeroUEChoix);

    const UE& UEChoisi() const;
    int NumeroUEChoix() const;
    int NbHeuresUE() const override;

    const std::vector<std::unique_ptr<UE>>& TabUE() const;

private:
    std::vector<std::unique_ptr<UE>> d_UEContenue;
    int d_NumeroUEChoix;

    void VerifNumero();
};

#endif // UECHOIX_H