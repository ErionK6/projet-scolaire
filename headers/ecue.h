#ifndef ECUE_H
#define ECUE_H

#include<iostream>
#include <string>
#include "heures.h"

class Ecue {

    public:
        Ecue(const std::string &intitule, const Heures &heures, double coefficient);

        std::string  intitule()   const;
        Heures       heures()     const;
        double       coefficient() const;

    private:
        std::string d_intitule;
        Heures      d_heures;
        double      d_coefficient;

};

#endif