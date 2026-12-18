#include "ueSimple.h"


UeSimple::UeSimple(string code, const std::string& intitule,
                   int creditsECTS, double coefficient,
                   const Heures& heures)
    : Ue{code, intitule, creditsECTS, coefficient},
      d_heuresUe{heures}
{}

Heures UeSimple::heures() const
{
    return d_heuresUe;
}