Rapport d’audit indépendant — docs/CPP09_SPEC.md
Méthode : extraction texte des deux PDF avec pdftotext -layout, contrôle page par page, puis comparaison ligne à ligne avec la spécification. Correspondance vérifiée : pour le sujet, page PDF = page imprimée + 1 ; pour EvalHub, pages 1 à 8.
1. Problèmes identifiés
F-01 — Section A.9 — exigence inventée et mal attribuée — IMPORTANTE
- Extrait : « L’étudiant doit développer sa propre compréhension et être capable d’expliquer tout son code lors de la soutenance (Sujet p.8-9 PDF (p.7-8)). »
- Ce que disent les PDF : le chapitre AI Instructions (imprimé pp.7-8) demande de raisonner avant de recourir à l’IA, de ne pas demander de réponses directes, de connaître l’approche 42 ; il donne l’exemple de mauvaise pratique « During peer evaluation, I can’t explain anything. I fail. » Il n’énonce jamais formellement l’obligation d’expliquer « tout son code ». Les exigences d’explication sont dans EvalHub p.4-7 : choix des conteneurs, Ford-Johnson, différence de temps.
- Correction : reclasser en [EVALHUB]/[RECO], citer EvalHub p.4-7, et résumer les règles IA séparément sans en faire une obligation officielle.
F-02 — Section B.1 et matrice REQ-CNT-04 — généralisation abusive d’un critère bloquant — IMPORTANTE
- Extrait : « Pour chaque exercice (ex00, ex01, ex02), […] À défaut d’explication satisfaisante, l’évaluation s’arrête (EvalHub p.4, p.5, p.7). »
- Ce que disent les PDF : en ex00 (p.4) et ex01 (p.5), le « If not, the evaluation stops here » suit la phrase sur l’explication ; l’interprétation est défendable. En ex02 (p.7), le texte est : « Check […] uses at least two containers. If not, the evaluation stops here. The person […] must explain why […] ». Le « If not » porte sur le nombre de conteneurs, pas sur l’explication. Les arrêts explicitement prévus en ex02 sont : moins de deux conteneurs, absence/doute sur Ford-Johnson, conteneur déjà utilisé.
- Correction : pour ex02, dire que l’explication est exigée mais que le texte ne rattache pas explicitement un arrêt à son absence ; réserver le caractère bloquant aux conditions explicites.
F-03 — Section B.2 — justification causale inventée — MINEURE
- Extrait : « Le sujet recommande explicitement de lire l’intégralité du module […] précisément parce que le choix effectué dans ex00 et ex01 restreint l’espace disponible pour ex02… »
- Ce que disent les PDF : « Read each module completely before starting! Really, do it! » (imprimé p.4) et « It is advisable to read the subject in its entirety before doing the exercises. » (imprimé p.6). Aucune justification causale n’est donnée. Le lien avec la rareté des conteneurs est une inférence de l’auditeur.
- Correction : conserver la recommandation en [SUJET], déplacer la justification en [RECO].
F-04 — Section C.7 — recommandations présentées dans une section d’exigences — IMPORTANTE
- Extrait : « Cas limites à couvrir : aucun argument ou trop d’arguments, fichier inexistant, dossier passé en argument, permissions refusées […] 30 février, 29 février hors année bissextile […] 1000.1, -0.1… »
- Ce que disent les PDF : le sujet ne montre que l’absence d’argument, 2001-42-42, -1 et 2147483648 ; EvalHub p.4 ne cite que le fichier vide ou avec erreurs, une mauvaise date, une valeur > 1000 ou < 0. Le reste est utile mais non officiel. La liste n’est pas étiquetée [RECO], alors que la convention du document impose ce qualificatif.
- Correction : étiqueter la liste [RECO] et séparer explicitement « exemples officiels » et « cas suggérés ».
F-05 — Section G — détails techniques et contrôles non officiels dans la checklist — IMPORTANTE
- Extrait : G.1 ex02 : « Implémentation authentique de Ford-Johnson (appariement, tri récursif des grands éléments, insertion binaire des petits éléments selon l’ordre de Jacobsthal…) » ; G.1 ex01 : « Validation stricte des tokens (0-9 et + - / *) » ; G.3 : « dépôt Git est propre (git status) ».
- Ce que disent les PDF : le sujet exige Ford-Johnson mais ne prescrit ni Jacobsthal, ni l’appariement, ni l’insertion binaire ; il cite seulement Knuth, Art of Computer Programming, vol. 3, p. 184. Il n’exige pas de validation stricte au-delà de « nombres < 10 » et des opérateurs ; il précise même que les parenthèses et décimaux ne sont pas à gérer. Un git status propre n’est exigé ni par le sujet ni par EvalHub.
- Correction : étiqueter ces points [RECO] et les sortir des critères officiels.
F-06 — Section H.8 — interprétation présentée comme certitude — MINEURE
- Extrait : « … bien que tous relèvent manifestement d’un message d’erreur sur stderr. »
- Ce que disent les PDF : le sujet dit seulement : « If an error occurs during the execution of the program an error message should be displayed on the standard error. » Il ne définit pas les nombres négatifs, les tokens collés, l’overflow ou la division par zéro comme des erreurs. Le mot « manifestement » transforme une hypothèse en règle.
- Correction : supprimer « manifestement » ; dire que ces cas sont non spécifiés et que, si l’implémentation les traite comme des erreurs, stderr s’applique.
F-07 — Section B.1 — conséquence logique présentée comme exigence explicite — MINEURE
- Extrait : « Total minimal sur le module : au moins 4 conteneurs STL distincts sur l’ensemble des 3 exercices. »
- Ce que disent les PDF : cette phrase n’existe pas. Elle découle logiquement de 1 + 1 + 2 et de la non-réutilisation, mais ce n’est pas une exigence littérale.
- Correction : présenter comme « conséquence logique » ou [RECO], pas [SUJET].
F-08 — Sections A.5 et G.1 — définition OCF et « classes concrètes » — MINEURE
- Extrait : OCF défini par « constructeur par défaut, constructeur de copie, opérateur d’affectation par copie, destructeur » ; G.1 : « Toutes les classes concrètes… »
- Ce que disent les PDF : le sujet dit « your classes must be designed in the Orthodox Canonical Form » sans lister les quatre membres ; EvalHub parle de « non-interface class ». La définition est standard, mais absente du PDF ; « concrètes » est une interprétation.
- Correction : marquer la définition comme glossaire/[RECO] ; utiliser « classes non-interface » conformément à EvalHub.
F-09 — Section A.1 — « note 0 » au lieu de « ne pas noter » — MINEURE
- Extrait : EvalHub « interdit de noter l’exercice (note 0) ».
- Ce que disent les PDF : EvalHub p.3 dit « you must not grade the exercise in question », pas littéralement « note 0 ». L’effet pratique est proche, mais la formulation est une extrapolation.
- Correction : citer « ne pas noter l’exercice » plutôt que « note 0 ».
F-10 — Section A.7 — « dépôt Git officiel » — MINEURE
- Extrait : « Seul le travail présent dans le dépôt Git officiel de l’étudiant (cloné dans un dossier vide) est évalué… »
- Ce que disent les PDF : le sujet p.17 dit « your Git repository » ; EvalHub p.2 demande de vérifier que le dépôt appartient à l’étudiant ou au groupe, concerne le bon projet, et que git clone est utilisé dans un dossier vide. Le mot « officiel » n’est pas dans les textes.
- Correction : supprimer « officiel » ou citer les contrôles EvalHub.
F-11 — Section C.3 — en-tête date | value — MINEURE
- Extrait : « L’exemple input.txt du sujet débute par la ligne d’en-tête date | value […], qui ne produit ni résultat ni message d’erreur dans la sortie d’exemple. »
- Ce que disent les PDF : la sortie d’exemple n’a effectivement pas de ligne pour l’en-tête, mais le sujet ne dit jamais que l’en-tête est ignoré. C’est une inférence à partir de l’exemple.
- Correction : présenter comme observation de l’exemple, pas comme règle explicite ; renvoyer à H.4.
F-12 — Section D.2 — algorithme RPN décrit comme exigence officielle — MINEURE
- Extrait : « Il évalue l’expression de gauche à droite : les opérandes sont empilés, chaque opérateur consomme deux opérandes […] pour a b -, on calcule a - b […] ce que confirment les exemples… »
- Ce que disent les PDF : le sujet dit seulement de prendre une expression polonaise inversée, de la traiter et d’afficher le résultat. Il ne décrit ni la pile ni l’ordre des opérandes. Les exemples sont cohérents avec le RPN standard, mais l’explication est une extrapolation.
- Correction : étiqueter la description [RECO]/RPN standard, pas [SUJET].
F-13 — Section E.2 — omission d’une phrase explicite du sujet — MINEURE
- Extrait omis : « The commands shown above (shuf, jot) are only examples used to generate an input sequence. Your program must handle any sequence of positive integers, including repeated values. »
- Ce que disent les PDF : sujet p.15 (imprimé p.14). La spec mentionne 3000 et les doublons, mais pas le caractère purement illustratif de shuf/jot ni l’exigence « any sequence ».
- Correction : ajouter cette phrase en [SUJET].
F-14 — Section A.9 — omissions dans le chapitre IA — MINEURE
- Extrait omis : règles détaillées (« apply reasoning », « should not ask for direct answers to the AI », « learn about 42 global approach on AI ») et phase outcomes.
- Ce que disent les PDF : imprimé pp.7-8.
- Correction : résumer fidèlement ou déclarer explicitement que les consignes non techniques sont hors périmètre.
F-15 — EvalHub p.2-3 — omissions de conduite d’évaluation — MINEURE
- Extrait omis : absence d’alias malveillants, revue des scripts, obligation pour l’évaluateur n’ayant pas fait le projet de lire le sujet, flags pour dépôt vide/programme non fonctionnel/norme, interdiction d’éditer des fichiers sauf configuration.
- Ce que disent les PDF : EvalHub p.2-3.
- Correction : ajouter une courte section « conduite de l’évaluation » ou préciser que la spec est limitée aux exigences techniques.
F-16 — Section E.5 — reproduction approximative des exemples — MINEURE
- Extrait : « After: 3 4 5 7 9 » et « range of  5 elements » (double espace).
- Ce que disent les PDF : le sujet affiche « After:   3 4 5 7 9 » et « range of 5 elements » (sujet p.15, imprimé p.14).
- Correction : reproduire exactement ou signaler que l’espacement est illustratif.
2. Points correctement traités (à ne pas « corriger »)
- Règle de non-réutilisation : citation exacte « Once a container is used you cannot use it for the rest of the module » et rappel correct des trois avertissements (ex00 → ex01 → ex02). Le total de 4 conteneurs est une déduction, pas une citation, mais il est logiquement juste.
- std::stack / std::deque : l’analyse est correcte et bien nuancée. std::stack et std::queue utilisent std::deque par défaut, std::priority_queue utilise std::vector. La règle officielle ne tranche pas le cas des adaptateurs ; la spec ne l’invente pas comme interdiction, elle parle de risque interprétatif. C’est le bon traitement.
- Ford-Johnson et chronométrage : l’exigence d’algorithme, la référence Knuth p.184, l’implémentation par conteneur, les 3000 entiers, les 4 lignes de sortie et le périmètre « tri + gestion des données » sont correctement retranscrits. Seul le détail Jacobsthal de la checklist G est une recommandation technique non officielle.
- Bitcoin Exchange : fichiers, binaire btc, format date | value, date Year-Month-Day, valeur entre 0 et 1000, CSV fourni, date inférieure la plus proche, messages d’erreur et continuité de traitement sont fidèles.
- RPN : binaire RPN, expression en argument, nombres < 10, opérateurs + - / *, résultat sur stdout, erreurs sur stderr, parenthèses/décimaux non requis, exemples du sujet et tests EvalHub sont fidèles.
- PmergeMe : binaire, séquence d’entiers positifs, Ford-Johnson, deux conteneurs, 3000 entiers avec doublons, sortie avant/après et temps, exemples et commandes shuf/jot sont fidèles.
- Pages et citations : tous les numéros de page vérifiés sont corrects (sujet PDF = imprimé + 1 ; EvalHub 1-8). La seule discordance contenu/page est F-01 (A.9).
3. Synthèse demandée
Exigences correctement retranscrites
- C++98, c++ -Wall -Wextra -Werror, -std=c++98, Makefile par exercice, règles $(NAME), all, clean, fclean, re, absence de relink.
- Interdiction de *printf, *alloc, free, using namespace, friend ; bibliothèques externes, C++11 et Boost interdits.
- OCF, fuites mémoire, headers autonomes avec include guards, interdiction d’implémentation de fonction dans les headers.
- Dossiers ex00/ex01/ex02, noms de fichiers, UpperCamelCase, sortie standard avec \n.
- Obligation de conteneurs STL, non-réutilisation, minimum 1/1/2.
- Toutes les exigences spécifiques à btc, RPN et PmergeMe (fichiers, binaires, formats, erreurs, exemples, Ford-Johnson, 3000 entiers, chronométrage).
- Les contrôles EvalHub principaux : Makefile, conteneurs, justification orale, réutilisation, gestion des erreurs, OCF, Ford-Johnson, tests 5-10 et 3000 entiers.
Exigences oubliées
- « Name your files, classes, functions, member functions and attributes as required » : seuls les noms de classes/fichiers sont couverts.
- « no Containers and no Algorithms until Module 08, otherwise -42 » : règle générale historique, non reprise (peu utile en CPP09, mais omission dans un document qui se veut exhaustif).
- « Sometimes the guidelines look short but the examples can show requirements… » : méta-règle non mentionnée.
- Chapitre IA : raisonnement préalable, interdiction de demander des réponses directes, approche globale 42, phase outcomes.
- EvalHub : absence d’alias malveillants, revue des scripts, obligation de lire le sujet si l’évaluateur n’a pas fait le projet, flags dépôt vide/programme non fonctionnel/norme, interdiction d’éditer des fichiers hors configuration.
- Ex02 : « shuf/jot are only examples ; handle any sequence of positive integers, including repeated values. »
- Chapitre VIII : « double check the names of your folders and files » ; modification faisable « in any development environment » et « within a few minutes ».
Erreurs factuelles
- A.9 : exigence d’explication de « tout son code » attribuée au chapitre IA, alors qu’elle relève d’EvalHub.
- B.1 / REQ-CNT-04 : arrêt de l’évaluation en ex02 pour absence d’explication du choix des conteneurs, alors que le texte EvalHub rattache le « If not » au nombre de conteneurs.
- B.2 : justification causale « précisément parce que… » absente du sujet.
- H.8 : « manifestement » pour des cas non définis comme erreurs.
- A.1 : « note 0 » au lieu de « ne pas noter l’exercice ».
- C.3 : en-tête présenté comme officiellement ignoré, alors que c’est une inférence.
- D.2 : algorithme RPN détaillé présenté comme exigence du sujet.
- E.5 : espacement des exemples non exact.
- A.7 : « dépôt Git officiel » ajouté.
Recommandations discutables
- Total de 4 conteneurs distincts présenté comme exigence.
- Détails Jacobsthal/appariement/insertion binaire présentés comme critères de validation.
- « Validation stricte des tokens 0-9 » comme obligation.
- git status propre comme contrôle.
- Cas limites très détaillés (trop d’arguments, permissions, années bissextiles, 1000.1, -0.1) présentés dans une section d’exigences.
- Note sur std::string « généralement pas traité comme un conteneur » : prudence utile, mais non officielle.
- Hypothèse de coquille shuf -i 1-1000 -n 3000 : raisonnable et bien hedgée, mais reste une inférence.
Ambiguïtés correctement documentées
- Nom/provenance du CSV de référence (data.csv vs input.csv).
- stdout vs stderr pour les erreurs de btc.
- Bornes 0/1000 incluses ou exclues.
- En-tête date | value, lignes vides, espaces autour de |.
- Date antérieure à la plus ancienne date du CSV.
- Granularité calendaire des dates.
- Format numérique des résultats (0.9, 7.1, notation scientifique).
- Cas d’erreur RPN non détaillés (négatifs, tokens collés, overflow, division par zéro).
- Statut de 0 et borne maximale en ex02 ; passage en un seul argument quoté vs plusieurs arguments.
- Divergence shuf Sujet/EvalHub.
- Adaptateurs (std::stack, std::queue) vs conteneur sous-jacent (std::deque, std::vector).
- « Enough tests » dans EvalHub.
- Troncature [...] pour 3000 éléments.
- Format/unité du temps et caractère « deliberately strange » des exemples.
4. Verdict général
VALIDÉ SOUS RÉSERVE
Le socle technique est fidèle : noms de fichiers, binaires, contraintes C++98, fonctions interdites, OCF, headers, règle de non-réutilisation, exigences de btc, RPN et PmergeMe, Ford-Johnson et chronométrage sont correctement retranscrits, et les ambiguïtés majeures sont bien identifiées. Les réserves portent sur des extrapolations présentées comme officielles (A.9, B.2, C.7, G), une généralisation abusive d’un critère bloquant EvalHub en ex02 (B.1/REQ-CNT-04), et quelques omissions mineures (chapitre IA, conduite EvalHub, phrase « shuf/jot only examples »). Aucun problème critique sur les exigences techniques structurantes n’a été trouvé.
