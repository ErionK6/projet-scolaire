#include "maquette.h"

maquette::maquette(const std::string& nomFormation, int numeroPremierSemestre)
    : d_nomFormation(nomFormation) {
    for (int i = 0; i < nomFormation.size(); i++) {
        if (nomFormation[i] == '\n') {
            std::cout << "Le nom de la formation doit tenir sur une ligne" << std::endl;
            return;
        }
    }
    for (int i = 0; i < NB_SEMESTRES; i++) {
        d_semestre.push_back(Semestre(numeroPremierSemestre + i));
    }
}

const std::string& maquette::nomFormation() const {
    return d_nomFormation;
}

const std::vector<Semestre>& maquette::semestres() const {
    return d_semestre;
}

int maquette::indice(int numero) const {
    for (int i = 0; i < d_semestre.size(); i++) {
        if (d_semestre[i].numeroSemestre() == numero) {
            return static_cast<int>(i);
        }
    }
    std::cout << "Pas de semestre " << numero << " dans cette maquette" << std::endl;
    return -1; 
}

const Semestre& maquette::semestre(int numero) const {
    static const Semestre vide(0); 
    int i = indice(numero);
    if (i == -1) {
        return vide;
    }
    return d_semestre[i];
}

bool maquette::contientUE(const std::string& code) const {
    for (int i = 0; i < d_semestre.size(); i++) {
        if (d_semestre[i].contientUE(code)) {
            return true;
        }
    }
    return false;
}

void maquette::ajouterUE(int numeroSemestre, std::unique_ptr<UE> ue) {
    if (ue == nullptr) {
        std::cout << "UE invalide" << std::endl;
        return;
    }
    if (contientUE(ue->code())) {
        std::cout << "L'UE " << ue->code() << " existe deja" << std::endl;
        return;
    }
    int i = indice(numeroSemestre);
    if (i == -1) {
        return; 
    }
    d_semestre[i].ajouterUE(std::move(ue));
}

bool maquette::enleverUE(const std::string& code) {
    for (int i = 0; i < d_semestre.size(); i++) {
        if (d_semestre[i].enleverUE(code)) {
            return true;
        }
    }
    return false;
}