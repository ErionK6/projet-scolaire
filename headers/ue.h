#ifndef UE_H
#define UE_H

class Ue {
    public:
    //je met ces 4 methode la ici pour l'instant pour m'evité l'affichage d'erreur
    // yann je te laisse les changer si besoin ici et dans ueCompose.h/.cpp
        virtual double heuresCm() const;
        virtual double heuresTd() const;
        virtual double heuresCi() const;
        virtual double heuresTp() const;
    private:
};

#endif