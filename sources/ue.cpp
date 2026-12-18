#include "ue.h"


Ue::Ue(const std::string &code, const std::string& intitule,
       int creditsECTS, double coefficient)
    : d_codeUe{code},
      d_creditsECTSUe{creditsECTS},
      d_coefficientUe{coefficient},
      d_intituleUe{intitule}
{}

std::string Ue::code() const
{
    return d_codeUe;
}

int Ue::creditsECTS() const
{
    return d_creditsECTSUe;
}

double Ue::coefficient() const
{
    return d_coefficientUe;
}

const std::string& Ue::intitule() const
{
    return d_intituleUe;
}