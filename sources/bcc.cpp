Bcc::Bcc(const std::string &intitule, int coefficient=0) : d_intitule(intitule), d_coefficient(coefficient) 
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