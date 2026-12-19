## projet-scolaire

# Projet Qualité de programmation : gestion de la maquette d’une formation

On veut gérer la maquettes de formation d’une année de formation.

# Maquette de formation

La maquette de formation d’une année de formation est composée de deux semestres.
Chaque semestre est composé d’Unités d’Enseignement (UE).

Une UE a un code, un intitulé, un nombre entier de crédits ECTS et un coefficient (réel). Une UE
doit aussi indiquer le nombre d’heures de cours intégrés (CI), cours magistraux (CM), travaux
dirigés (TD) et travaux pratiques (TP) qu’elle contient. Il y a différents types d’UE : UE simple, UE
composée et UE à choix.

Une UE simple n’est composée que d’elle même.

Une UE composée contient des éléments constitutifs d’unité d’enseignement (ECUE, c’est-à-dire
des matières). Chaque matière a un intitulé, des heures de CI, CM, TD et TP et un coefficient (réel).
Les heures d’une telle UE sont les sommes des heures des ECUE.

Une UE à choix est une UE qui contient plusieurs UE, une seule au choix étant suivie. On
suppose que les UE contenues ont le même nombre de crédits ECTS qui est le nombre de crédits de
l’UE à choix . Les nombres d’heures de l’UE à choix sont les maximums des nombres d’heures
correspondants des UE contenues.

Il faut pouvoir sauver une maquette dans un flot de sortie et pouvoir relire la maquette depuis un
flot d’entrée (vous êtes libres de choisir le format à utiliser)
Pour le groupe de 5 : un semestre est composé de Blocs de Connaissances et de Compétences
(BCC) ; un BCC a un intitulé, contient des UE et a un coefficient qui vaut la somme des coefficients
des UE qu’il contient.

# Programme à réaliser

Il faut faire un programme en mode texte qui permet à l’utilisateur de gérer une maquette de
formation. Il faut pouvoir charger une maquette depuis un fichier texte et sauver la maquette dans
un fichier texte. Il faut pouvoir modifier une maquette : ajouter ou enlever des UE.
Il faut pouvoir afficher une maquette sous différentes formes, notamment sous forme texte
simple et sous forme HTML. L’affichage sous forme texte simple affiche les différentes
informations sans faire attention au formatage (c.-à-d. sans chercher à aligner). L’affichage HTML
doit produire une page HTML contenant la maquette de formation dans un tableau <table> en
vous inspirant par exemple de l’exemple d’affichage donné, page qui pourra être sauvée dans un
fichier et que l’on pourra ensuite ouvrir dans un navigateur.
