#ifndef UE_H
#define UE_H

#include <string>
#include "heures.h"


class Ue {
    public:

    virtual             ~Ue()          = default;

    std::string         code()         const;
    int                 creditsECTS()  const;
    double              coefficient()  const;
    const std::string&  intitule()     const;
    virtual Heures      heures()       const = 0;


    protected:

    Ue(const std::string &code, const std::string& intitule,
       int creditsECTS, double coefficient);


    private:

    std::string d_codeUe;
    int         d_creditsECTSUe;
    double      d_coefficientUe;
    std::string d_intituleUe;

};

#endif