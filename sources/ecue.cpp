#include "ecue.h"

Ecue::Ecue(const std::string &intitule, const Heures &heures, const double coeffficient) 
        : d_intitule{intitule}, d_heures{heures}, d_coefficient{coeffficient} {}

std::string Ecue::intitule() const {
    return d_intitule;
}

double Ecue::heuresCm() const {
    return d_heures.cm;
}

double Ecue::heuresTd() const {
    return d_heures.td;
}

double Ecue::heuresCi() const {
    return d_heures.ci;
}

double Ecue::heuresTp() const {
    return d_heures.tp;
}