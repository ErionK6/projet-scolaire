#include "maquette.h"

Maquette::Maquette(const std::string& nomFormation, int numeroPremierSemestre)
    : d_nomFormation(nomFormation) {
    if (nomFormation.find('\n') != std::string::npos) {
        std::cout << "Le nom de la formation doit tenir sur une ligne" << std::endl;
        return;
    }
    for (int i = 0; i < NB_SEMESTRES; i++) {
        d_semestre.push_back(Semestre(numeroPremierSemestre + i));
    }
}

const std::string& Maquette::nomFormation() const {
    return d_nomFormation;
}

const std::vector<Semestre>& Maquette::semestres() const {
    return d_semestre;
}

int Maquette::indice(int numero) const {
    for (int i = 0; i < static_cast<int>(d_semestre.size()); i++) {
        if (d_semestre[i].numeroSemestre() == numero) {
            return i;
        }
    }
    std::cout << "Pas de semestre " << numero << " dans cette maquette" << std::endl;
    return -1;
}

const Semestre& Maquette::semestre(int numero) const {
    static const Semestre vide(0);
    int i = indice(numero);
    if (i == -1) {
        return vide;
    }
    return d_semestre[i];
}

void Maquette::ajouterBcc(int numeroSemestre, Bcc bcc) {
    int i = indice(numeroSemestre);
    if (i == -1) {
        return;
    }
    d_semestre[i].ajouteBcc(std::move(bcc));
}

bool Maquette::contientUE(const std::string& code) const {
    for (const auto& semestre : d_semestre) {
        if (semestre.contientUE(code)) {
            return true;
        }
    }
    return false;
}

void Maquette::ajouterUE(int numeroSemestre, const std::string& intituleBcc, std::unique_ptr<Ue> ue) {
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
    d_semestre[i].ajouteUE(intituleBcc, std::move(ue));
}

bool Maquette::enleverUE(const std::string& code) {
    for (auto& semestre : d_semestre) {
        if (semestre.retireUE(code)) {
            return true;
        }
    }
    return false;
}
