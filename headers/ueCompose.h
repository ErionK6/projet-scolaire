#ifndef UECOMPOSE_H
#define UECOMPOSE_H

#include <vector>
#include <string>
#include "ue.h"
#include "ecue.h"

class UeCompose : public Ue {
    public:
        UeCompose(int code, const std::string &intitule, int creditECTs, double coefficient, const std::vector<Ecue>& ecues);
        double heuresCm() const override;
        double heuresTd() const override;
        double heuresCi() const override;
        double heuresTp() const override;
    private:
    std::vector<Ecue> d_ecues;
};

#endif