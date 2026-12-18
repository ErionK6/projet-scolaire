#include "ueCompose.h"

UeCompose::UeCompose(const std::string &code, const std::string &intitule, int creditECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditECTs, coefficient}, d_ecues{ecues} {}

Heures UeCompose::heuresTotal() const{
    Heures heureTotal{};
    for(const auto &ecue : d_ecues){
        heureTotal += ecue.heures();
    }
    return heureTotal;
}