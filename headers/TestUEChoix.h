#include "UEChoix.h"
#include "ueSimple.h"
#include <memory>
#include "doctest.h"

TEST_CASE("UE à choix valide")
{
    std::string code0 {"UE001"};
    std::string intitule0 {"UE Informatique"};
    int Nb_ECTS0 {6};
    double coef0 {2.0};

    std::string code1 {"UE002"};
    std::string intitule1 {"UE Mathématiques"};
    int Nb_ECTS1 {3};
    double coef1 {1.5};

    int NumeroUE {1};

    UeSimple UE0 {code0, intitule0, Nb_ECTS0, coef0, Heures{10, 12, 35, 55}};
    UeSimple UE1 {code1, intitule1, Nb_ECTS1, coef1, Heures{23, 45, 10, 0}};

    SUBCASE("Numéro de l'UE choisi valide")
    {
        SUBCASE("Numéro de l'UE indiqué est négatif")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T1 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), -1};

            REQUIRE_EQ(T1.NumeroUeChoix(), 0);
        }

        SUBCASE("Numéro de l'UE indiqué est positif et inférieur au nombre de choix")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T2 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

            REQUIRE_EQ(T2.NumeroUeChoix(), NumeroUE);
        }

        SUBCASE("Numéro de l'UE indiqué est supérieur ou égal au nombre de choix")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T3 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), 10};

            REQUIRE_EQ(T3.NumeroUeChoix(), 1);
        }
    }

    SUBCASE("UE choisie valide")
    {
        std::vector<std::unique_ptr<Ue>> TabUE;
        TabUE.push_back(std::make_unique<Ue>(UE0));
        TabUE.push_back(std::make_unique<Ue>(UE1));

        UeChoix T {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.UeChoisi().code(), T.TabUe()[NumeroUE]->code());
    }

    SUBCASE("Nombre d'heures de l'UE choisie correspond")
    {
        std::vector<std::unique_ptr<Ue>> TabUE;
        TabUE.push_back(std::make_unique<Ue>(UE0));
        TabUE.push_back(std::make_unique<Ue>(UE1));

        UeChoix T {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.heures(), T.UeChoisi().heures());
    }
}