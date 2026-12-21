#include <memory>
#include "doctest.h"
#include "semestre.h"
#include "bcc.h"
#include "ueSimple.h"
#include "ueCompose.h"

TEST_CASE("[Semestre] Un semestre est bien construit"){

    int numero{3};
    Semestre semestre{numero};

    SUBCASE("Le numéro est celui donné à la construction"){
        REQUIRE_EQ(semestre.numeroSemestre(), numero);
    }
    SUBCASE("Un semestre nouvellement construit ne contient aucun BCC"){
        REQUIRE_EQ(semestre.nombreBcc(), 0);
    }
    SUBCASE("Un semestre nouvellement construit ne contient aucune UE"){
        REQUIRE_EQ(semestre.nombreUE(), 0);
    }
    SUBCASE("Un semestre vide n'a aucune heure"){
        REQUIRE_EQ(semestre.totalHeures(), Heures{});
    }
    SUBCASE("Un semestre vide n'a aucun crédit ECTS"){
        REQUIRE_EQ(semestre.totalECTS(), 0);
    }
}



TEST_CASE("[Semestre] Ajout et retrait de BCC"){

    Semestre semestre{1};
    std::string intitule1{"Développer des applications"};
    std::string intitule2{"Gérer des données"};

    SUBCASE("Ajouter un BCC augmente le nombre de BCC"){
        semestre.ajouteBcc(Bcc{intitule1});
        REQUIRE_EQ(semestre.nombreBcc(), 1);
    }
    SUBCASE("Un BCC ajouté est bien contenu dans le semestre"){
        semestre.ajouteBcc(Bcc{intitule1});
        REQUIRE(semestre.contientBcc(intitule1));
    }
    SUBCASE("Un BCC non ajouté n'est pas contenu dans le semestre"){
        semestre.ajouteBcc(Bcc{intitule1});
        REQUIRE_FALSE(semestre.contientBcc(intitule2));
    }
    SUBCASE("Le BCC demandé par sa position est celui ajouté à cette position"){
        semestre.ajouteBcc(Bcc{intitule1});
        semestre.ajouteBcc(Bcc{intitule2});
        REQUIRE_EQ(semestre.bcc(0).intitule(), intitule1);
        REQUIRE_EQ(semestre.bcc(1).intitule(), intitule2);
    }
    SUBCASE("Ajouter un BCC déjà présent ne l'ajoute pas une deuxième fois"){
        semestre.ajouteBcc(Bcc{intitule1});
        semestre.ajouteBcc(Bcc{intitule1});
        REQUIRE_EQ(semestre.nombreBcc(), 1);
    }
    SUBCASE("Retirer un BCC présent renvoie vrai et le retire"){
        semestre.ajouteBcc(Bcc{intitule1});
        semestre.ajouteBcc(Bcc{intitule2});
        REQUIRE(semestre.retireBcc(intitule1));
        REQUIRE_EQ(semestre.nombreBcc(), 1);
        REQUIRE_FALSE(semestre.contientBcc(intitule1));
        REQUIRE(semestre.contientBcc(intitule2));
    }
    SUBCASE("Retirer un BCC absent renvoie faux et ne change rien"){
        semestre.ajouteBcc(Bcc{intitule1});
        REQUIRE_FALSE(semestre.retireBcc(intitule2));
        REQUIRE_EQ(semestre.nombreBcc(), 1);
    }
}



TEST_CASE("[Semestre] Ajout et retrait d'UE"){

    Semestre semestre{1};
    std::string bccDev{"Développer des applications"};
    std::string bccDonnees{"Gérer des données"};
    semestre.ajouteBcc(Bcc{bccDev});
    semestre.ajouteBcc(Bcc{bccDonnees});

    std::string codeProg{"UE101"};
    std::string codeBdd{"UE102"};
    auto prog = std::make_unique<UeSimple>(codeProg, "Programmation", 6, 2.0, Heures{10,20,30,40});
    auto bdd  = std::make_unique<UeSimple>(codeBdd, "Bases de données", 3, 1.0, Heures{5,10,15,20});

    SUBCASE("Ajouter une UE dans un BCC existant renvoie vrai"){
        REQUIRE(semestre.ajouteUE(bccDev, std::move(prog)));
    }
    SUBCASE("Une UE ajoutée est bien contenue dans le semestre"){
        semestre.ajouteUE(bccDev, std::move(prog));
        REQUIRE(semestre.contientUE(codeProg));
        REQUIRE_FALSE(semestre.contientUE(codeBdd));
    }
    SUBCASE("Une UE ajoutée se trouve dans le BCC indiqué"){
        semestre.ajouteUE(bccDonnees, std::move(bdd));
        REQUIRE_EQ(semestre.bcc(0).nombreUE(), 0);
        REQUIRE_EQ(semestre.bcc(1).nombreUE(), 1);
        REQUIRE_EQ(semestre.bcc(1).ue(0).code(), codeBdd);
    }
    SUBCASE("Le nombre d'UE est la somme des UE de tous les BCC"){
        semestre.ajouteUE(bccDev, std::move(prog));
        semestre.ajouteUE(bccDonnees, std::move(bdd));
        REQUIRE_EQ(semestre.nombreUE(), 2);
    }
    SUBCASE("Ajouter une UE dans un BCC absent renvoie faux et ne l'ajoute pas"){
        REQUIRE_FALSE(semestre.ajouteUE("BCC inexistant", std::move(prog)));
        REQUIRE_EQ(semestre.nombreUE(), 0);
        REQUIRE_FALSE(semestre.contientUE(codeProg));
    }
    SUBCASE("Ajouter une UE vide renvoie faux"){
        REQUIRE_FALSE(semestre.ajouteUE(bccDev, nullptr));
        REQUIRE_EQ(semestre.nombreUE(), 0);
    }
    SUBCASE("Ajouter une UE dont le code est déjà présent renvoie faux, même dans un autre BCC"){
        semestre.ajouteUE(bccDev, std::move(prog));
        auto doublon = std::make_unique<UeSimple>(codeProg, "Autre intitulé", 3, 1.0, Heures{1,1,1,1});
        REQUIRE_FALSE(semestre.ajouteUE(bccDonnees, std::move(doublon)));
        REQUIRE_EQ(semestre.nombreUE(), 1);
    }
    SUBCASE("Retirer une UE présente renvoie vrai et la retire"){
        semestre.ajouteUE(bccDev, std::move(prog));
        semestre.ajouteUE(bccDonnees, std::move(bdd));
        REQUIRE(semestre.retireUE(codeBdd));
        REQUIRE_EQ(semestre.nombreUE(), 1);
        REQUIRE_FALSE(semestre.contientUE(codeBdd));
        REQUIRE(semestre.contientUE(codeProg));
    }
    SUBCASE("Retirer une UE absente renvoie faux et ne change rien"){
        semestre.ajouteUE(bccDev, std::move(prog));
        REQUIRE_FALSE(semestre.retireUE(codeBdd));
        REQUIRE_EQ(semestre.nombreUE(), 1);
    }
    SUBCASE("Retirer un BCC retire aussi ses UE"){
        semestre.ajouteUE(bccDev, std::move(prog));
        semestre.ajouteUE(bccDonnees, std::move(bdd));
        semestre.retireBcc(bccDev);
        REQUIRE_EQ(semestre.nombreUE(), 1);
        REQUIRE_FALSE(semestre.contientUE(codeProg));
    }
}



TEST_CASE("[Semestre] Totaux des heures et des crédits ECTS"){

    Semestre semestre{2};
    std::string bccDev{"Développer des applications"};
    std::string bccDonnees{"Gérer des données"};
    semestre.ajouteBcc(Bcc{bccDev});
    semestre.ajouteBcc(Bcc{bccDonnees});

    Heures heuresProg{10,20,30,40};
    Heures heuresBdd{5,10,15,20};
    int ectsProg{6};
    int ectsBdd{3};
    semestre.ajouteUE(bccDev, std::make_unique<UeSimple>("UE201", "Programmation", ectsProg, 2.0, heuresProg));
    semestre.ajouteUE(bccDonnees, std::make_unique<UeSimple>("UE202", "Bases de données", ectsBdd, 1.0, heuresBdd));

    std::vector<Ecue> ecues{Ecue{"anglais", Heures{16,0,0,0}, 1}, Ecue{"allemand", Heures{0,4,8,0}, 1}};
    int ectsLangues{2};
    semestre.ajouteUE(bccDev, std::make_unique<UeCompose>("UE203", "Langues vivantes", ectsLangues, 1.0, ecues));

    SUBCASE("Les heures du semestre sont la somme des heures de toutes ses UE"){
        Heures attendu{10+5+16, 20+10+4, 30+15+8, 40+20+0};
        REQUIRE_EQ(semestre.totalHeures(), attendu);
    }
    SUBCASE("Les crédits ECTS du semestre sont la somme des crédits de toutes ses UE"){
        REQUIRE_EQ(semestre.totalECTS(), ectsProg + ectsBdd + ectsLangues);
    }
    SUBCASE("Retirer une UE met à jour les totaux"){
        semestre.retireUE("UE202");
        Heures attendu{10+16, 20+4, 30+8, 40+0};
        REQUIRE_EQ(semestre.totalHeures(), attendu);
        REQUIRE_EQ(semestre.totalECTS(), ectsProg + ectsLangues);
    }
    SUBCASE("Une UE refusée ne compte pas dans les totaux"){
        semestre.ajouteUE("BCC inexistant", std::make_unique<UeSimple>("UE204", "Projet", 10, 1.0, Heures{1,1,1,1}));
        REQUIRE_EQ(semestre.totalECTS(), ectsProg + ectsBdd + ectsLangues);
    }
}
