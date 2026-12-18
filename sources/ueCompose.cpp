#include "ueCompose.h"

UeCompose::UeCompose(int code, const std::string &intitule, int creditECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditECTs, coefficient}, d_ecues{ecues} {}

double UeCompose::heuresCm() const{
    double heuresCmTotal = 0;
    for (auto ecue : d_ecues){
        heuresCmTotal += ecue.heuresCm();
    }
    return heuresCmTotal;
}

double UeCompose::heures() const{
    double heuresCmTotal = 0;
    for (auto ecue : d_ecues){
        heuresCmTotal += ecue.heuresCm();
    }
    return heuresCmTotal;
}
