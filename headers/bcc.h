#ifndef BCC_H
#define BCC_H

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include "ue.h"
class Bcc {
    public:
        Bcc(const std::string &intitule, int coefficient=0);
        std::string intitule() const;
        int coefficient() const;
        void ajouteUe(std::unique_ptr<Ue> ue);
        int nombreUE() const;
        const Ue& ue(int i) const;
        bool retireUe(const std::string& code);
        double moyenne() const;
        bool valide() const;
        void sauver(std::ostream& ost) const;
        static Bcc lire(std::istream& ist);

    private:
        std::vector<std::unique_ptr<Ue>> d_ue;
        std::string d_intitule;
        int d_coefficient;
};

#endif