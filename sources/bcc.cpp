#include "bcc.h"

Bcc::Bcc(const std::string &intitule, int coefficient = 0) : d_intitule(intitule), d_coefficient(coefficient) 
{}

std::string Bcc::intitule() const 
{
    return d_intitule;
}

int Bcc::coefficient() const 
{
    return d_coefficient;
}

void Bcc::ajouteUe(std::unique_ptr<Ue> ue) 
{
    d_ue.push_back(std::move(ue));
}

int Bcc::nombreUE() const
{
    return static_cast<int>(d_ue.size());
}

const Ue& Bcc::ue(int i) const
{
    return *d_ue[i];
}

bool Bcc::retireUe(const std::string& code)
{
    for (int i = 0; i < nombreUE(); i++)
    {
        if (d_ue[i]->code() == code)
        {
            d_ue.erase(d_ue.begin() + i);
            return true;
        }
    }
    return false;
}
