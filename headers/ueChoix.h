#ifndef UECHOIX_H
#define UECHOIX_H

#include <vector>
#include <memory>
#include <string>
#include "ue.h"

class UeChoix : public Ue
{
public:
    UeChoix(const std::string &code, const std::string &intitule,
            int creditsECTS, double coefficient,
            std::vector<std::unique_ptr<Ue>> ues,
            int numeroUeChoix);

    const Ue& ueChoisi() const;
    int numeroUeChoix() const;
    Heures heures() const override;

    const std::vector<std::unique_ptr<Ue>>& ues() const;

    void sauver(std::ostream& ost) const override;
    static std::unique_ptr<Ue> lireDonnees(std::istream& ist);

private:
    std::vector<std::unique_ptr<Ue>> d_ues;
    int d_numeroUeChoix;

    void verifNumero();
};

#endif // UECHOIX_H