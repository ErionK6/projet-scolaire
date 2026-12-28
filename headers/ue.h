#ifndef UE_H
#define UE_H

#include <iostream>
#include <memory>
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

    virtual void               sauver(std::ostream& ost) const = 0;
    static std::unique_ptr<Ue> lire(std::istream& ist);


    protected:

    Ue(const std::string &code, const std::string& intitule,
       int creditsECTS, double coefficient);

    // outils de sauvegarde/lecture communs aux classes filles
    void        sauverCommun(std::ostream& ost) const;
    static bool lireCommun(std::istream& ist, std::string& code, std::string& intitule,
                           int& creditsECTS, double& coefficient);
    static void sauverHeures(std::ostream& ost, const Heures& heures);
    static bool lireHeures(std::istream& ist, Heures& heures);


    private:

    std::string d_codeUe;
    int         d_creditsECTSUe;
    double      d_coefficientUe;
    std::string d_intituleUe;

};

#endif