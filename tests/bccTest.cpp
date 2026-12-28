#include "doctest.h"
#include "bcc.h"
#include <string>
#include <memory>

TEST_CASE("construction du Bcc")
{
    std::string intitule{"Algorithmique"};
    int coefficient{3};
    Bcc bcc{intitule, coefficient};

    SUBCASE("L'intitulé est celui donné à la construction"){
        REQUIRE_EQ(bcc.intitule(), intitule);
    }
    SUBCASE("Le coefficient est celui donné à la construction"){
        REQUIRE_EQ(bcc.coefficient(), coefficient);
    }
}

TEST_CASE("ajout d'une UE au Bcc")
{
    std::string intitule{"Algorithmique"};
    int coefficient{3};
    Bcc bcc{intitule, coefficient};

    SUBCASE("Le nombre d'UE est initialement 0"){
        REQUIRE_EQ(bcc.nombreUE(), 0);
    }

    SUBCASE("Après ajout d'une UE, le nombre d'UE est 1"){
        std::unique_ptr<Ue> ue = std::make_unique<Ue>("UE1", Heures{10, 5, 2, 0}, 2.0);
        bcc.ajouteUe(std::move(ue));
        REQUIRE_EQ(bcc.nombreUE(), 1);
    }
}

