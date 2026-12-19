#ifndef UECOMPOSE_H
#define UECOMPOSE_H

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

    private:
        std::vector<Ecue> d_ecues;
};

#endif