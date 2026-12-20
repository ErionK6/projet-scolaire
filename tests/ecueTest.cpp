#include "doctest.h"
#include "heures.h"
#include "ecue.h"

TEST_CASE("[Ecue] Une ECUE est bien construite"){

    std::string intitule{"anglais"};
    Heures heures{12,10,5,0};
    double coefficient{1};
    Ecue matiere{intitule, heures, coefficient};

    SUBCASE("L'intitulé est celui donné à la construction"){
        REQUIRE_EQ(matiere.intitule(), intitule);
    }
    SUBCASE("Les heures sont celles donné à la construction"){
        REQUIRE_EQ(matiere.heures(), heures);
    }
    SUBCASE("Le coefficient est celui donné à la construction"){
        REQUIRE(matiere.coefficient() == doctest::Approx(coefficient));
    }
}