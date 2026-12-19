#ifndef UESIMPLE_H
#define UESIMPLE_H

#include <string>
#include "ue.h"


class UeSimple : public Ue {

    public:

    UeSimple(const std::string &code, const std::string& intitule,
             int creditsECTS, double coefficient,
             const Heures& heures);

    Heures heures() const override;


    private:

    Heures d_heuresUe;

};

#endif