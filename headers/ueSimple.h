#ifndef UESIMPLE_H
#define UESIMPLE_H

#include <memory>
#include <string>
#include "ue.h"


class UeSimple : public Ue {

    public:

    UeSimple(const std::string &code, const std::string& intitule,
             int creditsECTS, double coefficient,
             const Heures& heures);

    Heures heures() const override;

    void sauver(std::ostream& ost) const override;
    static std::unique_ptr<Ue> lireDonnees(std::istream& ist);


    private:

    Heures d_heuresUe;

};

#endif