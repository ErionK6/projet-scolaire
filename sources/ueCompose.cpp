#include "ueCompose.h"

UeCompose::UeCompose(const std::string &code, const std::string &intitule, int creditsECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditsECTs, coefficient}, d_ecues{ecues} {}

Heures UeCompose::heures() const{
    Heures heureTotal{};
    for(const auto &ecue : d_ecues){
        heureTotal += ecue.heures();
    }
    return heureTotal;
}