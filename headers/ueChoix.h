#ifndef UECHOIX_H
#define UECHOIX_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "ue.h"

class UeChoix : public Ue
{
public:
    UeChoix(const std::string &code, const std::string &intitule,
            int Nb_ECTS, double coef,
            std::vector<std::unique_ptr<Ue>> UeContenue,
            int NumeroUeChoix);

    const Ue& UeChoisi() const;
    int NumeroUeChoix() const;
    Heures heures() const override;

    const std::vector<std::unique_ptr<Ue>>& TabUe() const;

private:
    std::vector<std::unique_ptr<Ue>> d_UeContenue;
    int d_NumeroUeChoix;

    void VerifNumero();
};

#endif // UECHOIX_H