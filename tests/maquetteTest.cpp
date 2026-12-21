#include <memory>
#include "doctest.h"
#include "maquette.h"
#include "bcc.h"
#include "ueSimple.h"


TEST_CASE("[Maquette] Une maquette est bien construite"){

    std::string nom{"Licence Informatique"};
    int premierSemestre{3};
    Maquette maquette{nom, premierSemestre};

    SUBCASE("Le nom de la formation est celui donné à la construction"){
        REQUIRE_EQ(maquette.nomFormation(), nom);
    }
    SUBCASE("Une maquette contient NB_SEMESTRES semestres"){
        REQUIRE_EQ(static_cast<int>(maquette.semestres().size()), Maquette::NB_SEMESTRES);
    }
    SUBCASE("Les semestres se suivent à partir du premier numéro donné"){
        for(int i = 0; i < Maquette::NB_SEMESTRES; i++){
            REQUIRE_EQ(maquette.semestres()[i].numeroSemestre(), premierSemestre + i);
        }
    }
    SUBCASE("Les semestres d'une maquette nouvellement construite sont vides"){
        for(const auto& semestre : maquette.semestres()){
            REQUIRE_EQ(semestre.nombreBcc(), 0);
            REQUIRE_EQ(semestre.nombreUE(), 0);
        }
    }
}



TEST_CASE("[Maquette] Le nom de la formation doit tenir sur une ligne"){

    Maquette maquette{"Licence\nInformatique", 1};

    SUBCASE("Une maquette dont le nom contient un retour à la ligne n'a aucun semestre"){
        REQUIRE(maquette.semestres().empty());
    }
}



TEST_CASE("[Maquette] Accès à un semestre par son numéro"){

    Maquette maquette{"Licence Informatique", 5};

    SUBCASE("Le semestre demandé par son numéro a bien ce numéro"){
        REQUIRE_EQ(maquette.semestre(5).numeroSemestre(), 5);
        REQUIRE_EQ(maquette.semestre(6).numeroSemestre(), 6);
    }
    SUBCASE("Demander un semestre absent renvoie un semestre vide de numéro 0"){
        const Semestre& absent = maquette.semestre(1);
        REQUIRE_EQ(absent.numeroSemestre(), 0);
        REQUIRE_EQ(absent.nombreBcc(), 0);
        REQUIRE_EQ(absent.nombreUE(), 0);
    }
}



TEST_CASE("[Maquette] Ajout de BCC"){

    Maquette maquette{"Licence Informatique", 1};
    std::string intitule{"Développer des applications"};

    SUBCASE("Un BCC ajouté à un semestre se trouve dans ce semestre"){
        maquette.ajouterBcc(2, Bcc{intitule});
        REQUIRE(maquette.semestre(2).contientBcc(intitule));
    }
    SUBCASE("Un BCC ajouté à un semestre ne se trouve pas dans les autres semestres"){
        maquette.ajouterBcc(2, Bcc{intitule});
        REQUIRE_FALSE(maquette.semestre(1).contientBcc(intitule));
    }
    SUBCASE("Ajouter un BCC à un semestre absent ne l'ajoute nulle part"){
        maquette.ajouterBcc(9, Bcc{intitule});
        for(const auto& semestre : maquette.semestres()){
            REQUIRE_EQ(semestre.nombreBcc(), 0);
        }
    }
}



TEST_CASE("[Maquette] Ajout et retrait d'UE"){

    Maquette maquette{"Licence Informatique", 1};
    std::string bccS1{"Développer des applications"};
    std::string bccS2{"Gérer des données"};
    maquette.ajouterBcc(1, Bcc{bccS1});
    maquette.ajouterBcc(2, Bcc{bccS2});

    std::string codeProg{"UE101"};
    std::string codeBdd{"UE201"};
    auto prog = std::make_unique<UeSimple>(codeProg, "Programmation", 6, 2.0, Heures{10,20,30,40});
    auto bdd  = std::make_unique<UeSimple>(codeBdd, "Bases de données", 3, 1.0, Heures{5,10,15,20});

    SUBCASE("Une UE ajoutée est bien contenue dans la maquette"){
        maquette.ajouterUE(1, bccS1, std::move(prog));
        REQUIRE(maquette.contientUE(codeProg));
        REQUIRE_FALSE(maquette.contientUE(codeBdd));
    }
    SUBCASE("Une UE ajoutée se trouve dans le semestre indiqué"){
        maquette.ajouterUE(2, bccS2, std::move(bdd));
        REQUIRE(maquette.semestre(2).contientUE(codeBdd));
        REQUIRE_FALSE(maquette.semestre(1).contientUE(codeBdd));
    }
    SUBCASE("Ajouter une UE vide ne change rien"){
        maquette.ajouterUE(1, bccS1, nullptr);
        REQUIRE_EQ(maquette.semestre(1).nombreUE(), 0);
    }
    SUBCASE("Ajouter une UE à un semestre absent ne l'ajoute pas"){
        maquette.ajouterUE(9, bccS1, std::move(prog));
        REQUIRE_FALSE(maquette.contientUE(codeProg));
    }
    SUBCASE("Ajouter une UE à un BCC absent du semestre ne l'ajoute pas"){
        maquette.ajouterUE(1, bccS2, std::move(prog));
        REQUIRE_FALSE(maquette.contientUE(codeProg));
    }
    SUBCASE("Ajouter une UE dont le code existe déjà dans un autre semestre ne l'ajoute pas"){
        maquette.ajouterUE(1, bccS1, std::move(prog));
        auto doublon = std::make_unique<UeSimple>(codeProg, "Autre intitulé", 3, 1.0, Heures{1,1,1,1});
        maquette.ajouterUE(2, bccS2, std::move(doublon));
        REQUIRE_EQ(maquette.semestre(1).nombreUE(), 1);
        REQUIRE_EQ(maquette.semestre(2).nombreUE(), 0);
    }
    SUBCASE("Enlever une UE présente renvoie vrai et l'enlève"){
        maquette.ajouterUE(1, bccS1, std::move(prog));
        maquette.ajouterUE(2, bccS2, std::move(bdd));
        REQUIRE(maquette.enleverUE(codeBdd));
        REQUIRE_FALSE(maquette.contientUE(codeBdd));
        REQUIRE(maquette.contientUE(codeProg));
    }
    SUBCASE("Enlever une UE absente renvoie faux et ne change rien"){
        maquette.ajouterUE(1, bccS1, std::move(prog));
        REQUIRE_FALSE(maquette.enleverUE(codeBdd));
        REQUIRE(maquette.contientUE(codeProg));
    }
}
