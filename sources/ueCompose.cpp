#include <stdexcept>
#include "ueCompose.h"

UeCompose::UeCompose(const std::string &code, const std::string &intitule, int creditsECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditsECTs, coefficient}, d_ecues{ecues} {
      if(ecues.empty()) throw std::invalid_argument{"une UE composée ne peut pas être vide"};
    }

Heures UeCompose::heures() const{
    Heures heureTotal{};
    for(const auto &ecue : d_ecues){
        heureTotal += ecue.heures();
    }
    return heureTotal;
}

int UeCompose::nombreEcue() const{
    return d_ecues.size();
}

const Ecue& UeCompose::ecue(int i) const{
    if(i >= static_cast<int>(d_ecues.size()) || i < 0){
        throw std::out_of_range{"numéro d'ECUE invalide"};
    }
    return d_ecues[i];
}