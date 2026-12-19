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
