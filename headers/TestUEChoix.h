#include "ueChoix.h"
#include "ueSimple.h"
#include "ueCompose.h"
#include "ecue.h"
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
    int Nb_ECTS1 {6};
    double coef1 {1.5};
    std::vector<Ecue> ecues{Ecue{"Algèbre Linéaire", Heures{30,30,0,0}, 2}, Ecue{"Géometrie", Heures{20,20,0,0}, 1}};

    int NumeroUE {1};

    UeSimple UE0 {code0, intitule0, Nb_ECTS0, coef0, Heures{10, 12, 35, 55}};
    UeCompose UE1 {code1, intitule1, Nb_ECTS1, coef1, ecues};

    SUBCASE("Numéro de l'UE choisi valide")
    {
        SUBCASE("Numéro de l'UE indiqué est négatif")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T1 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), -1};

            REQUIRE_EQ(T1.numeroUeChoix(), 0);
        }

        SUBCASE("Numéro de l'UE indiqué est positif et inférieur au nombre de choix")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T2 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

            REQUIRE_EQ(T2.numeroUeChoix(), NumeroUE);
        }

        SUBCASE("Numéro de l'UE indiqué est supérieur ou égal au nombre de choix")
        {
            std::vector<std::unique_ptr<Ue>> TabUE;
            TabUE.push_back(std::make_unique<Ue>(UE0));
            TabUE.push_back(std::make_unique<Ue>(UE1));

            UeChoix T3 {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), 10};

            REQUIRE_EQ(T3.numeroUeChoix(), 1);
        }
    }

    SUBCASE("UE choisie valide")
    {
        std::vector<std::unique_ptr<Ue>> TabUE;
        TabUE.push_back(std::make_unique<Ue>(UE0));
        TabUE.push_back(std::make_unique<Ue>(UE1));

        UeChoix T {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.ueChoisi().code(), T.ues()[NumeroUE]->code());
    }

    SUBCASE("Nombre d'heures de l'UE choisie correspond")
    {
        std::vector<std::unique_ptr<Ue>> TabUE;
        TabUE.push_back(std::make_unique<Ue>(UE0));
        TabUE.push_back(std::make_unique<Ue>(UE1));

        UeChoix T {code0, intitule0, Nb_ECTS0, coef0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.heures(), T.ueChoisi().heures());
    }
}