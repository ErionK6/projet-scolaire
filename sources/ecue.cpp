#include "ecue.h"

Ecue::Ecue(const std::string &intitule, const Heures &heures, const double coeffficient) 
        : d_intitule{intitule}, d_heures{heures}, d_coefficient{coeffficient} {}

std::string Ecue::intitule() const {
    return d_intitule;
}

Heures Ecue::heures() const {
    return d_heures;
}

double Ecue::coefficient() const{
    return d_coefficient;
}