#ifndef ECUE_H
#define ECUE_H

#include<iostream>
#include <string>
#include "heures.h"

class Ecue {
    public:
        std::string intitule() const;
        double heuresCm() const;
        double heuresTD() const;
        double heuresCI() const;
        double heuresTP() const;
        double cofficient() const;
    private:
        std::string d_intitule;
        Heures d_heures;
        double coefficient;

};

#endif