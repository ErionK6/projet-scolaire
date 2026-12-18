#include "UEChoix.h"
#include <memory>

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

    std::vector<ECUE> Matieres0;
    std::vector<ECUE> Matieres1;

    UE UE0 {code0, intitule0, Nb_ECTS0, coef0, Matieres0};
    UE UE1 {code1, intitule1, Nb_ECTS1, coef1, Matieres1};

    SUBCASE("Numéro de l'UE choisi valide")
    {
        SUBCASE("Numéro de l'UE indiqué est négatif")
        {
            std::vector<std::unique_ptr<UE>> TabUE;
            TabUE.push_back(std::make_unique<UE>(UE0));
            TabUE.push_back(std::make_unique<UE>(UE1));

            UEChoix T1 {code0, intitule0, Nb_ECTS0, coef0, Matieres0, std::move(TabUE), -1};

            REQUIRE_EQ(T1.NumeroUEChoix(), 0);
        }

        SUBCASE("Numéro de l'UE indiqué est positif et inférieur au nombre de choix")
        {
            std::vector<std::unique_ptr<UE>> TabUE;
            TabUE.push_back(std::make_unique<UE>(UE0));
            TabUE.push_back(std::make_unique<UE>(UE1));

            UEChoix T2 {code0, intitule0, Nb_ECTS0, coef0, Matieres0, std::move(TabUE), NumeroUE};

            REQUIRE_EQ(T2.NumeroUEChoix(), NumeroUE);
        }

        SUBCASE("Numéro de l'UE indiqué est supérieur ou égal au nombre de choix")
        {
            std::vector<std::unique_ptr<UE>> TabUE;
            TabUE.push_back(std::make_unique<UE>(UE0));
            TabUE.push_back(std::make_unique<UE>(UE1));

            UEChoix T3 {code0, intitule0, Nb_ECTS0, coef0, Matieres0, std::move(TabUE), 10};

            REQUIRE_EQ(T3.NumeroUEChoix(), 1);
        }
    }

    SUBCASE("UE choisie valide")
    {
        std::vector<std::unique_ptr<UE>> TabUE;
        TabUE.push_back(std::make_unique<UE>(UE0));
        TabUE.push_back(std::make_unique<UE>(UE1));

        UEChoix T {code0, intitule0, Nb_ECTS0, coef0, Matieres0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.UEChoisi().Code(), T.TabUE()[NumeroUE]->Code());
    }

    SUBCASE("Nombre d'heures de l'UE choisie correspond")
    {
        std::vector<std::unique_ptr<UE>> TabUE;
        TabUE.push_back(std::make_unique<UE>(UE0));
        TabUE.push_back(std::make_unique<UE>(UE1));

        UEChoix T {code0, intitule0, Nb_ECTS0, coef0, Matieres0, std::move(TabUE), NumeroUE};

        REQUIRE_EQ(T.NbHeuresUE(), T.UEChoisi().NbHeuresUE());
    }
}