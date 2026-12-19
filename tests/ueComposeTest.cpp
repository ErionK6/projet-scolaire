#include "doctest.h"
#include "ueCompose.h"


TEST_CASE("[UeCompose] Une UE composée est bien construite"){

    Ecue anglais{"anglais", Heures{16,0,0,0},1};
    Ecue allemand{"allemand", Heures{16,0,0,0},1};
    int nombreEcue{2};
    std::vector<Ecue> ecues{anglais, allemand};

    std::string code {"UE001"};
    std::string intitule {"UE Langues vivantes"};
    int creditsECTS {6};
    double coefficient {2.0};
    UeCompose langues{code, intitule, creditsECTS, coefficient, ecues};

    SUBCASE("Le code est celui donné à la construction"){
        REQUIRE_EQ(langues.code(), code);
    }
    SUBCASE("L'intitulé est celui donné à la construction"){
        REQUIRE_EQ(langues.intitule(), intitule);
    }
    SUBCASE("Les crédits ECTS sont ceux donnés à la construction"){
        REQUIRE_EQ(langues.creditsECTS(), creditsECTS);
    }
    SUBCASE("Le coefficient est celui donné à la construction"){
        REQUIRE(langues.coefficient() == doctest::Approx(coefficient));
    }
    SUBCASE("Une UE composée contient autant d'ECUE que données à la construction"){
        REQUIRE_EQ(langues.nombreEcue(), nombreEcue);
    }
    SUBCASE("L'ECUE demandée par sa position est celle donnée à cette position"){
        REQUIRE_EQ(langues.ecue(1).intitule(), ecues[1].intitule());
    }
    SUBCASE("Demander une ECUE hors limites lance une exception"){
        REQUIRE_THROWS_AS(langues.ecue(nombreEcue), std::out_of_range);
    }
    SUBCASE("Demander une ECUE avec indice négatif lance une exception"){
        REQUIRE_THROWS_AS(langues.ecue(-1), std::out_of_range);
    }
}



TEST_CASE("[UeCompose] Une UE composée contient au moins une ECUE"){

    Ecue anglais{"anglais", Heures{16,0,0,0},1};
    std::vector<Ecue> ecues;

    std::string code {"UE001"};
    std::string intitule {"UE Langues vivantes"};
    int creditsECTS {6};
    double coefficient {2.0};

    SUBCASE("Construire une UE composée sans ECUE lance une exception"){
        REQUIRE_THROWS_AS( UeCompose(code, intitule, creditsECTS, coefficient, ecues), std::invalid_argument );
    }
    SUBCASE("Construire une UE composée avec une ECUE ne lance pas d'exception"){
        ecues.push_back(anglais);
        REQUIRE_NOTHROW( UeCompose(code, intitule, creditsECTS, coefficient, ecues));

    }

}

TEST_CASE("[UeCompose]  Les heures sont la somme des heures des ECUE"){

    Ecue algo{"Algorithmique et structure récursive", Heures{24,12,16,8}, 3};
    Ecue poo{"Programmation orienté object", Heures{20,10,10,6}, 3};
    Ecue progweb{"Programation web", Heures{0,6,6,12}, 1.5};
    Ecue qualprog{"Qualité de programamtion", Heures{6,0,9,5}, 1.5};
    int nombreEcue{4};

    std::string code {"UE001"};
    std::string intitule {"UE Programmation avancée"};
    int creditsECTS {18};
    double coefficient {7.0};

    SUBCASE("Les heures d'une UE composée sont la somme des heures de ses ECUE"){
        std::vector<Ecue> ecues{algo, poo, progweb, qualprog};
        UeCompose programmation{code, intitule, creditsECTS, coefficient, ecues};
        Heures heureUeProgrammation{24+20+0+6, 12+10+6+0, 16+10+6+9, 8+6+12+5};
        REQUIRE_EQ(programmation.heures(), heureUeProgrammation);
    }
    SUBCASE("Une UE composée d'une seule ECUE a les heures de cette ECUE"){
        std::vector<Ecue> ecues{algo};
        UeCompose programmation{code, intitule, creditsECTS, coefficient, ecues};
        REQUIRE_EQ(programmation.heures(), algo.heures());
    }

}
