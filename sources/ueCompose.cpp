#include "ueCompose.h"

UeCompose::UeCompose(int code, const std::string &intitule, int creditECTs, double coefficient, const std::vector<Ecue>& ecues)
    : Ue{code, intitule, creditECTs, coefficient}, d_ecues{ecues} {}

double UeCompose::heuresCm() const{
    double heuresCmTotal = 0;
    for (const auto &ecue : d_ecues){
        heuresCmTotal += ecue.heuresCm();
    }
    return heuresCmTotal;
}

double UeCompose::heuresTd() const{
    double heuresTdTotal = 0;
    for (const auto &ecue : d_ecues){
        heuresTdTotal += ecue.heuresTd();
    }
    return heuresTdTotal;
}

double UeCompose::heuresCi() const{
    double heuresCiTotal = 0;
    for (const auto &ecue : d_ecues){
        heuresCiTotal += ecue.heuresCi();
    }
    return heuresCiTotal;
}

double UeCompose::heuresTp() const{
    double heuresTpTotal = 0;
    for (const auto &ecue : d_ecues){
        heuresTpTotal += ecue.heuresTp();
    }
    return heuresTpTotal;
}