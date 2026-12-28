#ifndef UECOMPOSE_H
#define UECOMPOSE_H

#include <memory>
#include <vector>
#include <string>
#include "ue.h"
#include "ecue.h"
#include "heures.h"

class UeCompose : public Ue {
    
    public:
        UeCompose(const std::string &code, const std::string &intitule, int creditsECTs, double coefficient,
                  const std::vector<Ecue>& ecues);
        Heures heures() const override;
        int nombreEcue() const;
        const Ecue& ecue(int i) const;

        void sauver(std::ostream& ost) const override;
        static std::unique_ptr<Ue> lireDonnees(std::istream& ist);

    private:
        std::vector<Ecue> d_ecues;
};

#endif