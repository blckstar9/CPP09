# Spécification technique exhaustive — C++ Module 09 (STL)

Ce document constitue la référence commune de spécification et de validation pour le projet **C++ Module 09 (42)**. Il synthétise fidèlement et sans extrapolation les exigences issues exclusivement des deux documents de référence du workspace :

1. **Sujet officiel** : [en.subjectcpp09.pdf](file:///home/aybelaou/CPP09/en.subjectcpp09.pdf) — *C++ - Module 09: STL*, Version 3.3 (17 pages PDF ; pages numérotées 1 à 16 après la page de garde).
2. **Grille d'évaluation** : [42EvalHubcpp09.pdf](file:///home/aybelaou/CPP09/42EvalHubcpp09.pdf) — *42 EvalHub: Scale for project CPP Module 09* (8 pages PDF).

> **Convention de lecture et distinction des niveaux normatifs**
> Dans tout le document, chaque point est explicitement qualifié selon son statut :
> - **[SUJET]** : Exigence officielle issue de `en.subjectcpp09.pdf`.
> - **[EVALHUB]** : Critère ou modalité de contrôle issu de `42EvalHubcpp09.pdf`.
> - **[RECO]** : Recommandation technique facultative, déduction logique, test supplémentaire ou piste d'analyse (ne constitue jamais une règle officielle ni une proposition d'implémentation imposée).
>
> Pour les citations de `en.subjectcpp09.pdf`, la notation `Sujet p.X PDF (p.Y)` indique respectivement le numéro de page dans le fichier PDF (`X` sur 17) et la pagination imprimée en pied de page (`Y`). Pour `42EvalHubcpp09.pdf`, la notation `EvalHub p.X` indique la page (`X` sur 8).

---

## A. Règles générales

### 1. Standard C++ et compilation
- **[SUJET]** Le code doit être conforme au standard **C++98** (*Sujet p.3 PDF (p.2)*).
- **[SUJET]** La compilation doit s'effectuer avec le compilateur `c++` et les drapeaux `-Wall -Wextra -Werror` (*Sujet p.4 PDF (p.3), p.7 PDF (p.6)*).
- **[SUJET]** Le code doit continuer à compiler si le drapeau `-std=c++98` est ajouté (*Sujet p.4 PDF (p.3)*).
- **[EVALHUB]** Les fonctionnalités de C++11 et versions ultérieures ne sont pas attendues ; la compilation avec un autre compilateur que `c++` ou sans les drapeaux `-Wall -Wextra -Werror` interdit de noter l'exercice (*« you must not grade the exercise in question »*, *EvalHub p.3*).

### 2. Règles Makefile
- **[SUJET]** Un `Makefile` doit être soumis pour chaque programme (`ex00`, `ex01`, `ex02`) (*Sujet p.7 PDF (p.6)*).
- **[SUJET]** Le `Makefile` doit compiler les fichiers sources vers l'exécutable demandé en utilisant `c++` et les drapeaux `-Wall -Wextra -Werror` (*Sujet p.7 PDF (p.6)*).
- **[SUJET]** Le `Makefile` ne doit **pas relinker** (*Sujet p.7 PDF (p.6)*).
- **[SUJET]** Le `Makefile` doit contenir au minimum les règles : `$(NAME)`, `all`, `clean`, `fclean` et `re` (*Sujet p.7 PDF (p.6)*).
- **[SUJET]** Pour les projets C++, les mêmes règles de `Makefile` qu'en C s'appliquent (référence au chapitre *Norm* concernant le `Makefile`) (*Sujet p.5 PDF (p.4)*).
- **[EVALHUB]** La présence d'un `Makefile` respectant les règles usuelles de compilation est vérifiée dans chacun des trois exercices (*EvalHub p.4, p.5, p.7*).

### 3. Fonctions, bibliothèques et fonctionnalités interdites
- **[SUJET]** L'utilisation de la quasi-totalité de la bibliothèque standard C++ est autorisée ; le sujet encourage à privilégier les versions C++ des fonctions C habituelles (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** L'utilisation de la STL (conteneurs et `<algorithm>`) n'est autorisée que dans les Modules 08 et 09 (tout usage antérieur entraîne `-42`, mais son usage est bien autorisé ici en Module 09) (*Sujet p.5 PDF (p.4)* ; *EvalHub p.3*).
- **[SUJET]** Toute bibliothèque externe est interdite, ce qui inclut **C++11 (et formes dérivées)** ainsi que les bibliothèques **Boost** (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** Les fonctions suivantes sont strictement interdites : `*printf()`, `*alloc()` et `free()`. Leur utilisation entraîne la note **0** (*Sujet p.4 PDF (p.3)*).
- **[EVALHUB]** Le flag **« Forbidden Function »** doit être appliqué en cas d'utilisation de :
  - une fonction C (`*alloc`, `*printf`, `free`) ;
  - une fonction non autorisée par les consignes de l'exercice ;
  - une bibliothèque externe ou des fonctionnalités de versions autres que C++98 (*EvalHub p.4*).

### 4. Interdiction de `using namespace` et de `friend`
- **[SUJET]** Sauf mention contraire explicite, les mots-clés `using namespace <ns_name>` et `friend` sont strictement interdits. Leur utilisation entraîne la note **-42** (*Sujet p.5 PDF (p.4)*).

### 5. Orthodox Canonical Form (OCF)
- **[SUJET]** Du Module 02 au Module 09, toutes les classes doivent être conçues selon l'**Orthodox Canonical Form**, sauf mention contraire explicite (*Sujet p.5 PDF (p.4)*).
- **[EVALHUB]** Dans l'exercice 02, EvalHub rappelle explicitement : si une classe non-interface (*non-interface class*) n'est pas sous forme canonique orthodoxe, l'exercice ne doit pas être noté (*EvalHub p.6-7*).
- **[RECO]** Rappel de glossaire C++98 (non détaillé dans les PDF du Module 09) : l'Orthodox Canonical Form désigne classiquement la présence des quatre fonctions membres : constructeur par défaut, constructeur de copie, opérateur d'affectation par copie et destructeur.

### 6. Gestion mémoire et absence de fuites
- **[SUJET]** Lors d'allocations dynamiques via l'opérateur `new`, toute fuite mémoire (*memory leak*) doit être évitée (*Sujet p.5 PDF (p.4)*).
- **[EVALHUB]** L'évaluateur doit vérifier l'absence de fuites mémoire : toute mémoire allouée sur le tas (*heap*) doit être correctement libérée avant la fin de l'exécution, à l'aide d'outils comme `leaks`, `valgrind` ou `e_fence` (*EvalHub p.3*).
- **[EVALHUB]** Aucun `segfault` ni autre arrêt inopiné, prématuré ou incontrôlé du programme n'est toléré pendant la soutenance ; le cas échéant, la note finale est **0** (*EvalHub p.2*).

### 7. Organisation des dossiers, fichiers et sorties
- **[SUJET]** Les dossiers d'exercices doivent être nommés `ex00/`, `ex01/`, `ex02/` (*Sujet p.4 PDF (p.3), p.10 PDF (p.9), p.12 PDF (p.11), p.14 PDF (p.13)*).
- **[SUJET]** Les fichiers, classes, fonctions, fonctions membres et attributs doivent être nommés conformément aux consignes (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** Les noms des classes doivent utiliser le format `UpperCamelCase`. Les fichiers contenant le code d'une classe doivent être nommés d'après cette classe : `ClassName.hpp`/`ClassName.h`, `ClassName.cpp`, ou `ClassName.tpp` (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** Des fichiers supplémentaires peuvent être ajoutés si nécessaire (par exemple pour découper le code), à condition de rendre tous les fichiers obligatoires (*Sujet p.5 PDF (p.4)*).
- **[SUJET]** Sauf indication contraire explicite, tout message affiché doit se terminer par un caractère de retour à la ligne (`\n`) et être écrit sur la sortie standard (*standard output*) (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** Aucun style de code (*Norminette*) n'est imposé en C++, mais le code doit rester propre et lisible pour les évaluateurs (*Sujet p.4 PDF (p.3)*).
- **[SUJET]** Il est conseillé de vérifier deux fois les noms des dossiers et fichiers avant le rendu ; parfois les consignes semblent courtes mais les exemples peuvent montrer des exigences non écrites explicitement dans les instructions (*Sujet p.5 PDF (p.4), p.17 PDF (p.16)*).
- **[SUJET / EVALHUB]** Seul le travail présent dans le dépôt Git de l'étudiant est évalué ; EvalHub demande de vérifier que le dépôt appartient bien à l'étudiant (ou au groupe), qu'il correspond au projet évalué et que `git clone` est utilisé dans un dossier vide (*Sujet p.17 PDF (p.16)* ; *EvalHub p.2*).

### 8. Règles concernant les headers et les include guards
- **[SUJET]** Toute implémentation de fonction placée dans un fichier d'en-tête (`.hpp` / `.h`), **à l'exception des fonctions templates**, entraîne la note **0** à l'exercice (*Sujet p.5 PDF (p.4)*).
- **[EVALHUB]** Un exercice contenant une implémentation de fonction dans un header (hors fonctions templates) ne doit pas être noté (*EvalHub p.3*).
- **[SUJET]** Chaque fichier header doit pouvoir être utilisé indépendamment des autres : il doit inclure toutes les dépendances dont il a besoin et éviter la double inclusion grâce à des **include guards**. À défaut, la note est **0** (*Sujet p.5 PDF (p.4)*).

### 9. Consignes sur l'IA, l'évaluation et la soutenance
- **[SUJET]** **Consignes IA (Chapitre IV)** (*Sujet p.8-9 PDF (p.7-8)*) :
  - Règles de l'apprenant : appliquer son propre raisonnement aux tâches assignées avant de recourir à l'IA ; ne pas demander de réponses directes à l'IA ; s'informer sur l'approche globale de 42 concernant l'IA.
  - Objectifs de phase : acquérir de solides bases techniques et de programmation ; comprendre pourquoi et comment l'IA peut être dangereuse dans cette phase (notamment en contexte d'évaluation par les pairs ou d'examen sans IA).
- **[EVALHUB]** **Attentes d'explication orale en soutenance** : l'étudiant doit être capable d'expliquer :
  - le choix du ou des conteneur(s) utilisé(s) plutôt qu'un autre pour `ex00`, `ex01` et `ex02` (*EvalHub p.4, p.5, p.7*) ;
  - brièvement l'algorithme de Ford-Johnson en `ex02` (*EvalHub p.7*) ;
  - la différence de temps observée entre les deux conteneurs sélectionnés en `ex02` (*EvalHub p.8*).
- **[SUJET]** Une brève modification du projet peut occasionnellement être demandée pendant l'évaluation (changement mineur de comportement, quelques lignes, petit ajout) si les directives d'évaluation la prévoient, afin de vérifier la maîtrise réelle du code. Elle peut être réalisée dans n'importe quel environnement de développement choisi et doit être faisable en quelques minutes (sauf délai spécifique défini) (*Sujet p.17 PDF (p.16)*).
- **[EVALHUB]** Toute suspicion de triche entraîne l'arrêt de l'évaluation et le flag « Cheat » (note `-42`) (*EvalHub p.2-3*).
- **[RECO]** Par bonne pratique de préparation à la soutenance, maîtriser et savoir expliquer l'intégralité du code produit.

### 10. Conduite de l'évaluation (EvalHub)
- **[EVALHUB]** Vérifications préalables et conduite de la soutenance (*EvalHub p.2-3*) :
  - vérifier attentivement qu'aucun alias malveillant n'a été utilisé pour évaluer autre chose que le contenu du dépôt ;
  - vérifier que l'évaluateur et l'évalué ont passé en revue ensemble les éventuels scripts utilisés pour faciliter la notation ;
  - si l'évaluateur n'a pas encore complété ce projet, il lui est obligatoire de lire l'intégralité du sujet avant de démarrer la soutenance ;
  - utiliser les flags prévus sur la grille pour signaler un dépôt vide, un programme non fonctionnel, une erreur de norme ou de la triche (note finale `0`, ou `-42` en cas de triche) ;
  - ne jamais éditer de fichier sauf un éventuel fichier de configuration s'il existe (et en cas d'édition, en expliquer les raisons et obtenir l'accord des deux parties).

---

## B. Règles spécifiques aux conteneurs

### 1. Exigences officielles et critères EvalHub
- **[SUJET]** **Obligation STL** : Il est obligatoire d'utiliser les conteneurs standard de la STL pour réaliser chaque exercice du module (*Sujet p.7 PDF (p.6)*).
- **[SUJET]** **Règle de non-réutilisation (verrouillage progressif)** : *« Once a container is used you cannot use it for the rest of the module. »* (*Sujet p.7 PDF (p.6)*). Cette interdiction est répétée dans les encadrés d'avertissement de chaque exercice :
  - Fin `ex00` : le(s) conteneur(s) utilisé(s) pour valider `ex00` ne sont plus utilisables pour le reste du module (*Sujet p.11 PDF (p.10)*).
  - Fin `ex01` : le(s) conteneur(s) utilisés dans `ex00` sont interdits en `ex01`, et le(s) conteneur(s) utilisés pour valider `ex01` deviennent interdits pour le reste du module (*Sujet p.13 PDF (p.12)*).
  - Fin `ex02` : le(s) conteneur(s) utilisés dans les exercices précédents (`ex00` et `ex01`) sont interdits en `ex02` (*Sujet p.16 PDF (p.15)*).
- **[SUJET]** **Nombre minimal de conteneurs par exercice** (*Sujet p.7 PDF (p.6)*) :
  - `ex00` : au moins **1** conteneur STL (*Sujet p.10 PDF (p.9)*).
  - `ex01` : au moins **1** conteneur STL (*Sujet p.12 PDF (p.11)*).
  - `ex02` : au moins **2** conteneurs STL différents (*Sujet p.14 PDF (p.13)*).
- **[RECO]** **Conséquence logique sur le module** : la combinaison de ces minimums (`1 + 1 + 2`) et de la règle de non-réutilisation implique l'utilisation d'au moins **4 conteneurs STL distincts** sur l'ensemble des 3 exercices (déduction logique, non formulée littéralement dans les PDF).
- **[EVALHUB]** **Contrôles en soutenance** :
  - **`ex00`** : vérifier que le code utilise au moins un conteneur ; l'évalué doit expliquer pourquoi il a choisi ce conteneur et pas un autre, **sinon l'évaluation s'arrête** (*EvalHub p.4*).
  - **`ex01`** : vérifier que le code utilise au moins un conteneur ; l'évalué doit expliquer pourquoi il a choisi ce conteneur et pas un autre, **sinon l'évaluation s'arrête**. De plus, si le conteneur choisi ici est présent dans `ex00`, **l'évaluation s'arrête** (*EvalHub p.5*).
  - **`ex02`** : vérifier que le code utilise au moins deux conteneurs, **sinon l'évaluation s'arrête**. L'évalué doit expliquer pourquoi il a choisi ces conteneurs et pas d'autres (*note : dans cette section d'EvalHub p.7, le critère d'arrêt explicite « If not, the evaluation stops here » porte sur le nombre minimal de deux conteneurs, et non sur cette question d'explication*). Les arrêts explicites de la *Code review* d'`ex02` concernent l'absence de deux conteneurs, l'absence ou le doute sur Ford-Johnson, et la réutilisation d'un conteneur déjà employé en `ex00` ou `ex01` (*EvalHub p.7*). En *Main usage*, tout problème lors de l'exécution ou de l'explication de la différence de temps arrête également l'évaluation (*EvalHub p.8*).

### 2. Conséquences sur le choix des conteneurs
- **[SUJET]** Le sujet recommande explicitement de **lire chaque module / le sujet dans son intégralité avant de commencer les exercices** (*Sujet p.5 PDF (p.4), p.7 PDF (p.6)*) (aucune justification causale explicite n'est rédigée dans le sujet pour cette recommandation).
- **[RECO]** Conséquences pratiques en C++98 :
  - Parce que les choix effectués dans `ex00` et `ex01` restreignent les conteneurs disponibles pour `ex02` (qui requiert deux conteneurs distincts et une comparaison de leurs temps), il est recommandé de planifier l'allocation des conteneurs sur les trois exercices avant de commencer à coder.
  - Les conteneurs standard disponibles en C++98 se répartissent entre :
    - **Conteneurs associatifs** : `std::map`, `std::multimap`, `std::set`, `std::multiset`.
    - **Conteneurs séquentiels** : `std::vector`, `std::deque`, `std::list`.
    - **Adaptateurs de conteneurs** : `std::stack`, `std::queue`, `std::priority_queue` (note : `std::string` n'est généralement pas traité comme un conteneur de substitution aux conteneurs STL du module, même s'il possède une interface proche d'un conteneur).
  - **Vigilance sur les adaptateurs** : en C++98, `std::stack<T>` et `std::queue<T>` utilisent `std::deque<T>` comme conteneur sous-jacent par défaut, et `std::priority_queue<T>` utilise `std::vector<T>` par défaut. Utiliser `std::stack` avec son paramètre par défaut puis `std::deque` dans `ex02` peut prêter à discussion lors de l'évaluation si un évaluateur considère le conteneur sous-jacent comme déjà utilisé (voir Section H, point 11). Il est possible de spécifier un autre conteneur sous-jacent ou de choisir des conteneurs complètement disjoints.
  - **Adéquation par problème (à titre purement indicatif, sans imposition)** :
    - `ex00` nécessite une association clé-valeur (`date -> taux`) ordonnée avec recherche de la clé inférieure la plus proche (ex. `std::map`, ou autre structure triée).
    - `ex01` nécessite une évaluation de type LIFO (pile) pour les opérandes (ex. `std::stack`, `std::list`, `std::deque`, `std::vector`, etc.).
    - `ex02` nécessite **deux** conteneurs restants pour implémenter Ford-Johnson et comparer leurs temps d'exécution sur au moins 3000 éléments (par ex. deux conteneurs séquentiels comme `std::vector` et `std::deque`, ou `std::vector` et `std::list`, ou `std::deque` et `std::list`, selon ce qui n'a pas été consommé en `ex00` et `ex01`).

---

## C. EX00 — Bitcoin Exchange

### 1. Fichiers et noms obligatoires
- **[SUJET]** Répertoire : `ex00/` (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Fichiers à rendre : `Makefile`, `main.cpp`, `BitcoinExchange.cpp`, `BitcoinExchange.hpp` (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Nom du programme exécutable : `btc` (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Fonctions/éléments interdits spécifiques : `None` (les règles générales restent applicables) (*Sujet p.10 PDF (p.9)*).

### 2. Fonctionnement attendu
- **[SUJET]** Créer un programme qui calcule et affiche la valeur d'une certaine quantité de bitcoin à une date donnée (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Le programme s'appuie sur deux sources de données :
  1. Une base de données au format **CSV** représentant le cours du bitcoin dans le temps, **fournie avec le sujet** (*Sujet p.10 PDF (p.9)*).
  2. Un second fichier passé en **argument** du programme, contenant les couples date/quantité à évaluer (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Le programme doit utiliser au moins **un conteneur STL** et gérer les erreurs possibles avec un message approprié (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Pour chaque ligne valide du fichier d'entrée, le programme affiche sur la sortie standard le résultat de la multiplication de la valeur d'entrée par le taux de change correspondant à la date dans la base CSV (*Sujet p.11 PDF (p.10)*).
- **[SUJET]** Format d'affichage d'un résultat valide observé dans l'exemple :
  ```text
  YYYY-MM-DD => <value> = <result>
  ```
  Exemples du sujet (*Sujet p.11 PDF (p.10)*) :
  - `2011-01-03 => 3 = 0.9`
  - `2011-01-03 => 1.2 = 0.36`
  - `2011-01-09 => 1 = 0.32`
  - `2012-01-11 => 1 = 7.1`

### 3. Format des entrées
- **[SUJET]** Le programme prend un fichier en argument (`./btc <fichier>`) (*Sujet p.10-11 PDF (p.9-10)*).
- **[SUJET]** Chaque ligne de ce fichier doit respecter le format : `"date | value"` (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** L'exemple `input.txt` du sujet débute par la ligne d'en-tête `date | value` (*Sujet p.11 PDF (p.10)*). Dans la sortie d'exemple associée, aucune ligne de résultat ni d'erreur n'apparaît pour cette première ligne (observation tirée de l'exemple, non formulée comme une règle explicite dans le texte — voir Section H, point 4).

### 4. Validation des dates et des valeurs
- **[SUJET]** Une date valide doit toujours respecter le format : `Year-Month-Day` (`YYYY-MM-DD`) (*Sujet p.10 PDF (p.9)*). Dans l'exemple, `2001-42-42` est rejeté comme une mauvaise entrée (*Sujet p.11 PDF (p.10)*).
- **[SUJET]** Une valeur valide doit être soit un nombre flottant (`float`), soit un entier positif, compris **entre `0` et `1000`** (*Sujet p.10 PDF (p.9)*).
- **[EVALHUB]** L'évaluateur peut tester une date erronée et des valeurs supérieures à `1000` ou inférieures à `0` (*EvalHub p.4*).

### 5. Gestion des erreurs
- **[SUJET]** Le sujet précise : *« You should handle possible errors with an appropriate error message. »* (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** Messages d'erreur montrés dans l'exemple officiel (*Sujet p.11 PDF (p.10)*) :
  - Absence d'argument / impossible d'ouvrir le fichier :
    `Error: could not open file.`
  - Valeur négative (ex. `2012-01-11 | -1`) :
    `Error: not a positive number.`
  - Ligne ou date malformée / invalide (ex. `2001-42-42`) :
    `Error: bad input => 2001-42-42`
  - Valeur dépassant 1000 (ex. `2012-01-11 | 2147483648`) :
    `Error: too large a number.`
- **[EVALHUB]** Exigence critique de continuité : le programme doit accepter un fichier vide ou un fichier contenant des erreurs et **ne doit pas interrompre son exécution avant d'avoir traité l'intégralité du fichier passé en argument** (*EvalHub p.4*).

### 6. Utilisation de la base CSV et recherche de la date inférieure la plus proche
- **[SUJET]** Le programme doit charger et utiliser la base CSV fournie avec le sujet (*Sujet p.10 PDF (p.9)*).
- **[SUJET]** *« If the date used in the input does not exist in your DB then you must use the closest date contained in your DB. Be careful to use the lower date and not the upper one. »* (*Sujet p.11 PDF (p.10)*).
- **[EVALHUB]** L'évaluateur doit comparer manuellement quelques dates avec les valeurs spécifiées et vérifier que, lorsque la date n'existe pas dans la base, la date **inférieure la plus proche** est utilisée (*EvalHub p.5*).

### 7. Exemples officiels et cas limites suggérés
- **[SUJET]** Exemple complet du sujet (*Sujet p.11 PDF (p.10)*) :
```text
$> head input.txt
date | value
2011-01-03 | 3
2011-01-03 | 2
2011-01-03 | 1
2011-01-03 | 1.2
2011-01-09 | 1
2012-01-11 | -1
2001-42-42
2012-01-11 | 1
2012-01-11 | 2147483648
```
Exécutions attendues (*Sujet p.11 PDF (p.10)*) :
```text
$> ./btc
Error: could not open file.
$> ./btc input.txt
2011-01-03 => 3 = 0.9
2011-01-03 => 2 = 0.6
2011-01-03 => 1 = 0.3
2011-01-03 => 1.2 = 0.36
2011-01-09 => 1 = 0.32
Error: not a positive number.
Error: bad input => 2001-42-42
2012-01-11 => 1 = 7.1
Error: too large a number.
```
- **[EVALHUB]** Cas explicitement mentionnés dans la grille (*EvalHub p.4-5*) : fichier vide, fichier avec erreurs, mauvaise date, valeur `> 1000` ou `< 0`, exécution avec le fichier `input.csv` (pièce jointe EvalHub).
- **[RECO]** Cas limites supplémentaires recommandés pour les tests (non spécifiés littéralement dans les PDF ; voir aussi Section H) :
  - Trop d'arguments, fichier inexistant, dossier passé en argument, permissions refusées.
  - Fichier ne contenant que l'en-tête `date | value` ou contenant des lignes vides.
  - Dates absentes tombant entre deux dates CSV (week-end/jour férié) ou antérieures à la première date de la base.
  - Dates calendaires invalides (mois `00`/`13`, jour `00`/`32`, 30 février, 29 février hors année bissextile, format non `YYYY-MM-DD`).
  - Valeurs limites (`0`, `1000`, `1000.1`, `-0.1`, dépassements `int`/`float`, caractères non numériques).

### 8. Critères EvalHub (`ex00`)
- **[EVALHUB]** Présence d'un `Makefile` avec règles usuelles et fichiers requis (*EvalHub p.4*).
- **[EVALHUB]** Utilisation d'au moins un conteneur dans le code (*EvalHub p.4*).
- **[EVALHUB]** Justification orale satisfaisante du choix de ce conteneur plutôt qu'un autre (sinon arrêt de l'évaluation) (*EvalHub p.4*).
- **[EVALHUB]** Gestion de fichier vide et de fichier avec erreurs sans arrêt prématuré avant la fin du fichier (*EvalHub p.4-5*).
- **[EVALHUB]** Test avec `input.csv` (pièce jointe EvalHub, éventuellement modifiée par l'évaluateur), vérification manuelle de calculs et vérification de l'utilisation de la date inférieure la plus proche (*EvalHub p.5*).

---

## D. EX01 — Reverse Polish Notation

### 1. Fichiers et noms obligatoires
- **[SUJET]** Répertoire : `ex01/` (*Sujet p.12 PDF (p.11)*).
- **[SUJET]** Fichiers à rendre : `Makefile`, `main.cpp`, `RPN.cpp`, `RPN.hpp` (*Sujet p.12 PDF (p.11)*).
- **[SUJET]** Nom du programme exécutable : `RPN` (*Sujet p.12 PDF (p.11)*).
- **[SUJET]** Fonctions/éléments interdits spécifiques : `None` (les règles générales + interdiction du/des conteneur(s) de `ex00` s'appliquent) (*Sujet p.12-13 PDF (p.11-12)*).

### 2. Fonctionnement de la notation polonaise inversée (NPI / RPN)
- **[SUJET]** Le programme prend en argument une expression mathématique en notation polonaise inversée (ex. `./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"`) (*Sujet p.12-13 PDF (p.11-12)*).
- **[SUJET]** Le programme doit traiter cette expression et afficher le résultat correct sur la **sortie standard (`stdout`)** (*Sujet p.12 PDF (p.11)*).
- **[RECO]** Rappel du fonctionnement standard de la notation polonaise inversée (cohérent avec les exemples du sujet, sans que le sujet en détaille l'algorithme) : l'expression est évaluée de gauche à droite à l'aide d'une pile d'opérandes ; chaque opérateur binaire consomme deux opérandes (pour `a b -`, on calcule `a - b` ; pour `a b /`, on calcule `a / b`, en cohérence avec `7 7 * 7 -` = `42` et `2 4 -` = `-2` dans `"1 2 * 2 / 2 * 2 4 - +"` = `0`) et empile le résultat.

### 3. Opérateurs autorisés et contraintes sur les nombres
- **[SUJET]** Opérateurs obligatoires à gérer : `"+ - / *"` (*Sujet p.12 PDF (p.11)*).
- **[SUJET]** Les nombres passés en argument dans l'expression seront **toujours inférieurs à 10** (`< 10`). En revanche, les résultats intermédiaires des calculs et le résultat final ne sont pas soumis à cette limite (*Sujet p.12 PDF (p.11)*).
- **[SUJET / EVALHUB]** Il n'est **pas nécessaire** de gérer les parenthèses ni les nombres décimaux (*Sujet p.13 PDF (p.12)* ; *EvalHub p.6*).

### 4. Gestion du conteneur et des erreurs
- **[SUJET]** Le programme doit utiliser au moins **un conteneur STL** (autre que celui/ceux utilisés en `ex00`) (*Sujet p.12-13 PDF (p.11-12)*).
- **[SUJET]** Si une erreur survient durant l'exécution du programme, un message d'erreur doit être affiché sur la **sortie d'erreur standard (`stderr`)** (*Sujet p.12 PDF (p.11)*).
- **[SUJET]** Dans l'exemple du sujet, `./RPN "(1 + 1)"` affiche `Error` (*Sujet p.13 PDF (p.12)*).
- **[RECO]** Situations d'erreur recommandées à anticiper (non détaillées une à une dans les PDF ; voir Section H, point 8) :
  - Nombre d'arguments incorrect (`argc != 2`).
  - Expression vide ou ne contenant que des espaces.
  - Token inconnu / caractère interdit (ex. parenthèses `(`, `)`, lettres, opérateur non géré).
  - Nombre non conforme aux contraintes (ex. `>= 10`, nombre décimal, ou signe négatif selon l'analyse — voir Section H).
  - Opérateur rencontré avec moins de 2 opérandes disponibles dans le conteneur (underflow).
  - Division par zéro (`b == 0`).
  - Expression incomplète ou mal formée laissant plus d'un élément (ou 0 élément) dans le conteneur à la fin de l'évaluation.

### 5. Exemples et cas limites
- **[SUJET]** Exemples officiels du sujet (*Sujet p.13 PDF (p.12)*) :
```text
$> ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
42
$> ./RPN "7 7 * 7 -"
42
$> ./RPN "1 2 * 2 / 2 * 2 4 - +"
0
$> ./RPN "(1 + 1)"
Error
```
- **[EVALHUB]** Tests avancés fournis dans EvalHub (*EvalHub p.6*) :
  - `8 9 * 9 - 9 - 9 - 4 - 1 +` → `42`
  - `9 8 * 4 * 4 / 2 + 9 - 8 - 8 - 1 - 6 -` → `42`
  - `1 2 * 2 / 2 + 5 * 6 - 1 3 * - 4 5 * * 8 /` → `15`

### 6. Critères EvalHub (`ex01`)
- **[EVALHUB]** Présence du `Makefile` avec règles usuelles et fichiers requis (*EvalHub p.5*).
- **[EVALHUB]** Présence d'au moins un conteneur dans le code (*EvalHub p.5*).
- **[EVALHUB]** Explication orale du choix de ce conteneur plutôt qu'un autre (sinon arrêt de l'évaluation) (*EvalHub p.5*).
- **[EVALHUB]** **Vérification bloquante** : si le conteneur choisi est présent dans `ex00`, l'évaluation s'arrête (*EvalHub p.5*).
- **[EVALHUB]** Exécution correcte sur différentes formules choisies par l'évaluateur (sans parenthèses ni décimaux) et sur les tests avancés EvalHub ; tout problème d'exécution arrête l'évaluation (*EvalHub p.6*).

---

## E. EX02 — PmergeMe

### 1. Fichiers et noms obligatoires
- **[SUJET]** Répertoire : `ex02/` (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Fichiers à rendre : `Makefile`, `main.cpp`, `PmergeMe.cpp`, `PmergeMe.hpp` (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Nom du programme exécutable : `PmergeMe` (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Fonctions/éléments interdits spécifiques : `None` (les règles générales + interdiction des conteneurs de `ex00` et `ex01` s'appliquent) (*Sujet p.14, p.16 PDF (p.13, p.15)*).

### 2. Séquence d'entiers positifs et gestion d'erreurs
- **[SUJET]** Le programme doit accepter une séquence d'entiers positifs en argument (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Le programme doit être capable de traiter **au moins 3000 entiers, valeurs dupliquées incluses** (*« duplicate values included »*) (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Le sujet précise explicitement que les commandes `shuf` et `jot` montrées en exemple ne sont que des illustrations : *« The commands shown above (shuf, jot) are only examples used to generate an input sequence. Your program must handle any sequence of positive integers, including repeated values. »* (*Sujet p.15 PDF (p.14)*).
- **[SUJET]** Si une erreur survient pendant l'exécution du programme, un message d'erreur doit être affiché sur la **sortie d'erreur standard (`stderr`)** (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Exemple d'erreur : `./PmergeMe "-1" "2"` affiche `Error` (*Sujet p.15 PDF (p.14)*).

### 3. Algorithme obligatoire : Ford-Johnson / Merge-Insertion Sort
- **[SUJET]** Le programme **doit utiliser l'algorithme merge-insert sort** pour trier la séquence d'entiers positifs (*Sujet p.14 PDF (p.13)*).
- **[SUJET]** Clarification explicite du sujet : *« To clarify, yes, you need to use the Ford-Johnson algorithm. (source: Art Of Computer Programming, Vol.3. Merge Insertion, Page 184.) »* (*Sujet p.14 PDF (p.13)*).
- **[EVALHUB]** L'évaluateur doit vérifier dans le code que l'algorithme **merge-insert sort (Ford-Johnson)** est bien présent et utilisé **pour chaque conteneur**. Une brève explication orale est attendue ; **en cas de doute, l'évaluation s'arrête** (*EvalHub p.7*).
- **[SUJET]** Conseil fort du sujet : *« It is strongly advised to implement your algorithm for each container and thus to avoid using a generic function. »* (*Sujet p.15 PDF (p.14)*).

### 4. Obligation d'utiliser au moins deux conteneurs différents
- **[SUJET]** Il est obligatoire d'utiliser **au moins deux conteneurs différents** dans `ex02` pour valider l'exercice (*Sujet p.7 PDF (p.6), p.14 PDF (p.13)*).
- **[SUJET]** Les conteneurs utilisés dans `ex00` et `ex01` sont interdits dans `ex02` (*Sujet p.16 PDF (p.15)*).
- **[EVALHUB]** L'évaluateur vérifie la présence d'au moins deux conteneurs (sinon l'évaluation s'arrête), demande pourquoi ils ont été choisis plutôt que d'autres, et vérifie qu'aucun n'a été utilisé dans `ex00` ou `ex01` (sinon arrêt immédiat de l'évaluation) (*EvalHub p.7*).

### 5. Affichage avant/après et mesure du temps
- **[SUJET]** Le programme doit afficher exactement les informations suivantes ligne par ligne sur la **sortie standard (`stdout`)** (*Sujet p.15 PDF (p.14)*) :
  1. **Ligne 1** : un texte explicite suivi de la séquence d'entiers positifs **non triée**.
  2. **Ligne 2** : un texte explicite suivi de la séquence d'entiers positifs **triée**.
  3. **Ligne 3** : un message explicite indiquant le **temps pris** par l'algorithme, en précisant le **premier conteneur** utilisé.
  4. **Ligne 4 (dernière ligne)** : un texte explicite indiquant le **temps utilisé** par l'algorithme, en précisant le **second conteneur** utilisé.
- **[SUJET]** Le format d'affichage du temps est libre, mais **la précision choisie doit permettre de voir clairement la différence entre les deux conteneurs utilisés** (*Sujet p.15 PDF (p.14)*).
- **[SUJET]** **Périmètre de la mesure de temps** : l'encadré d'avertissement précise que les temps de l'exemple sont *« deliberately strange »* et que **vous devez mesurer et indiquer le temps utilisé pour effectuer l'ensemble de vos opérations : à la fois la partie tri ET la partie gestion des données** (*« both the sorting part and the data management part »*) (*Sujet p.16 PDF (p.15)*).

Exemples du sujet (*Sujet p.15 PDF (p.14)* ; l'espacement exact et l'alignement des colonnes dans la capture du sujet sont illustratifs) :
```text
$> ./PmergeMe 3 5 9 7 4
Before: 3 5 9 7 4
After:  3 4 5 7 9
Time to process a range of 5 elements with std::[..] : 0.00031 us
Time to process a range of 5 elements with std::[..] : 0.00014 us
$> ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
Before: 141 79 526 321 [...]
After:  79 141 321 526 [...]
Time to process a range of 3000 elements with std::[..] : 62.14389 us
Time to process a range of 3000 elements with std::[..] : 69.27212 us
$> ./PmergeMe "-1" "2"
Error
$> # For OSX USER:
$> ./PmergeMe `jot -r 3000 1 100000 | tr '\n' ' '`
[...]
```

### 6. Comparaison des performances et cas limites
- **[EVALHUB]** Après l'exécution avec 3000 entiers, l'étudiant doit être capable d'**expliquer la différence de temps observée entre chaque conteneur sélectionné**. Tout problème lors de l'exécution ou de l'explication arrête l'évaluation (*EvalHub p.8*).
- **[RECO]** Cas limites recommandés à couvrir (non listés explicitement dans les PDF ; voir Section H) :
  - 0 argument (`./PmergeMe`).
  - 1 seul entier (`./PmergeMe 42`), 2 entiers (déjà triés / inversés), petits nombres impairs d'éléments (ex. 3, 5, 7, 11) pour vérifier la gestion de l'élément isolé (*straggler*).
  - Séquence déjà triée, séquence triée en ordre inverse, séquence avec tous les éléments identiques, doublons nombreux.
  - 3000 éléments et plus (ex. 3000, 3001, 5000, 10000).
  - Entrées invalides : négatifs (`-1`), caractères non numériques (`12a`, `+` seul, chaîne vide `""`), dépassement d'entier (`2147483648` ou `9999999999999`), zéro (`0` — voir Section H, point 9).

### 7. Critères EvalHub (`ex02`)
- **[EVALHUB]** Suffisamment de tests pour prouver que le programme fonctionne comme attendu (sinon ne pas noter l'exercice) (*EvalHub p.6*).
- **[EVALHUB]** Toute classe non-interface doit être en Orthodox Canonical Form (sinon ne pas noter l'exercice) (*EvalHub p.6-7*).
- **[EVALHUB]** Présence d'un `Makefile` avec règles usuelles (*EvalHub p.7*).
- **[EVALHUB]** Présence d'au moins deux conteneurs (sinon arrêt de l'évaluation), explication du choix de ces conteneurs, et vérification qu'aucun n'est utilisé dans `ex00` ou `ex01` (sinon arrêt de l'évaluation) (*EvalHub p.7*).
- **[EVALHUB]** Présence et utilisation réelle de **Ford-Johnson (merge-insert sort)** pour chaque conteneur, avec brève explication orale (en cas de doute, arrêt de l'évaluation) (*EvalHub p.7*).
- **[EVALHUB]** Test manuel avec 5 à 10 entiers positifs différents choisis par l'évaluateur (sinon arrêt de l'évaluation) (*EvalHub p.7*).
- **[EVALHUB]** Test avec 3000 entiers générés via `shuf` (Linux) ou `jot` (OSX), puis explication orale de la différence de temps entre les deux conteneurs (en cas de problème, arrêt de l'évaluation) (*EvalHub p.7-8*).

---

## F. Matrice de conformité

| ID | Exercice | Exigence exacte | Source et page PDF | Méthode de vérification | Priorité |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `REQ-GEN-01` | Général | Conformité au standard C++98 ; pas de C++11 ni Boost ni bibliothèques externes | Sujet p.3 PDF (p.2), p.4 PDF (p.3) ; EvalHub p.3-4 | Compilation avec `-std=c++98` + inspection des `#include` et syntaxes | **Bloquant (Forbidden Function / Ne pas noter)** |
| `REQ-GEN-02` | Général | Compilation avec `c++` et drapeaux `-Wall -Wextra -Werror` | Sujet p.4 PDF (p.3), p.7 PDF (p.6) ; EvalHub p.3 | Exécution `make` + inspection du `Makefile` | **Bloquant (Ne pas noter l'exercice)** |
| `REQ-GEN-03` | Général | `Makefile` par exercice avec règles `$(NAME)`, `all`, `clean`, `fclean`, `re` et sans relink | Sujet p.5 PDF (p.4), p.7 PDF (p.6) ; EvalHub p.4-5, p.7 | Exécution successive des cibles `make` et double `make` | **Obligatoire** |
| `REQ-GEN-04` | Général | Interdiction de `*printf()`, `*alloc()` et `free()` | Sujet p.4 PDF (p.3) ; EvalHub p.4 | Recherche textuelle / `grep` + revue de code | **Bloquant (Note 0 / Forbidden Function)** |
| `REQ-GEN-05` | Général | Interdiction de `using namespace <ns_name>` et `friend` | Sujet p.5 PDF (p.4) | Recherche textuelle / `grep` sur tous les fichiers | **Bloquant (Note -42)** |
| `REQ-GEN-06` | Général | Classes en Orthodox Canonical Form (OCF) ; rappel EvalHub pour toute classe non-interface en `ex02` | Sujet p.5 PDF (p.4) ; EvalHub p.6-7 | Revue de code de toutes les classes | **Bloquant (Non noté en ex02)** |
| `REQ-GEN-07` | Général | Aucune fuite mémoire (`new` libéré) ; aucun segfault ni arrêt incontrôlé | Sujet p.5 PDF (p.4) ; EvalHub p.2-3 | Tests sous `valgrind --leak-check=full` / `leaks` + tests d'erreurs | **Bloquant (Note 0)** |
| `REQ-GEN-08` | Général | Aucune implémentation de fonction dans les headers (hors fonctions templates) | Sujet p.5 PDF (p.4) ; EvalHub p.3 | Inspection des fichiers `.hpp` / `.h` | **Bloquant (Note 0 / Ne pas noter)** |
| `REQ-GEN-09` | Général | Headers autonomes (incluant leurs dépendances) avec include guards contre la double inclusion | Sujet p.5 PDF (p.4) | Compilation unitaire de chaque `.hpp` seul + vérification `#ifndef/#define/#endif` | **Bloquant (Note 0)** |
| `REQ-GEN-10` | Général | Dossiers `ex00/`, `ex01/`, `ex02/`, nommage requis, classes `UpperCamelCase`, fichiers `ClassName.{cpp,hpp}`, `\n` sur `stdout` | Sujet p.4 PDF (p.3), p.17 PDF (p.16) | Inspection arborescence Git + vérification sorties | **Obligatoire** |
| `REQ-CNT-01` | Module | Utilisation obligatoire des conteneurs STL dans chaque exercice | Sujet p.7 PDF (p.6) | Revue de code | **Obligatoire** |
| `REQ-CNT-02` | Module | Non-réutilisation d'un conteneur déjà utilisé dans un exercice précédent (`ex00` -> `ex01` -> `ex02`) | Sujet p.7, 11, 13, 16 PDF ; EvalHub p.5, p.7 | Audit croisé des conteneurs utilisés dans les 3 exercices | **Bloquant (Arrêt éval.)** |
| `REQ-CNT-03` | Module | Nombre minimal de conteneurs : `>= 1` en `ex00`, `>= 1` en `ex01`, `>= 2` différents en `ex02` | Sujet p.7, 10, 12, 14 PDF ; EvalHub p.4, 5, 7 | Revue de code | **Bloquant (Arrêt éval.)** |
| `REQ-CNT-04` | Module | Capacité à justifier oralement le choix de chaque conteneur plutôt qu'un autre | EvalHub p.4, 5, 7 | Préparation soutenance / Q&A | **Bloquant en ex00/ex01 (Arrêt éval.) ; Exigé en ex02** |
| `REQ-EX00-01` | `ex00` | Fichiers obligatoires : `ex00/{Makefile, main.cpp, BitcoinExchange.{cpp, hpp}}` et binaire `btc` | Sujet p.10 PDF (p.9) | `ls ex00` + `make` | **Obligatoire** |
| `REQ-EX00-02` | `ex00` | Lecture base CSV fournie + fichier en argument au format `"date | value"` (`Year-Month-Day`, valeur float/int positif entre 0 et 1000) | Sujet p.10-11 PDF (p.9-10) | Tests avec `input.txt` et `input.csv` | **Critique** |
| `REQ-EX00-03` | `ex00` | Calcul `value * rate` et utilisation de la date **inférieure** la plus proche si date absente de la DB | Sujet p.11 PDF (p.10) ; EvalHub p.5 | Vérification manuelle sur dates exactes et absentes | **Critique** |
| `REQ-EX00-04` | `ex00` | Gestion des erreurs (fichier absent/illisible, date invalide, valeur < 0, valeur > 1000, mauvaise ligne) sans arrêt avant la fin du fichier | Sujet p.10-11 PDF ; EvalHub p.4-5 | Tests sur fichier vide, fichier avec erreurs multiples, absence d'argument | **Bloquant (Arrêt éval.)** |
| `REQ-EX01-01` | `ex01` | Fichiers obligatoires : `ex01/{Makefile, main.cpp, RPN.{cpp, hpp}}` et binaire `RPN` | Sujet p.12 PDF (p.11) | `ls ex01` + `make` | **Obligatoire** |
| `REQ-EX01-02` | `ex01` | Évaluation NPI avec opérateurs `+ - / *`, nombres en entrée `< 10` (calculs/résultat libres), résultat sur `stdout` | Sujet p.12-13 PDF (p.11-12) ; EvalHub p.6 | Tests exemples sujet + 3 formules EvalHub + formules custom | **Critique** |
| `REQ-EX01-03` | `ex01` | Erreurs affichées sur la **sortie d'erreur standard (`stderr`)** (ex. `"(1 + 1)"` -> `Error`) | Sujet p.12-13 PDF (p.11-12) | Redirection `2>err.log 1>out.log` sur entrées invalides | **Critique** |
| `REQ-EX02-01` | `ex02` | Fichiers obligatoires : `ex02/{Makefile, main.cpp, PmergeMe.{cpp, hpp}}` et binaire `PmergeMe` | Sujet p.14 PDF (p.13) | `ls ex02` + `make` | **Obligatoire** |
| `REQ-EX02-02` | `ex02` | Tri par algorithme **Ford-Johnson (merge-insert sort)** (Knuth Vol. 3, p. 184) utilisé pour chacun des 2 conteneurs | Sujet p.14-15 PDF (p.13-14) ; EvalHub p.7 | Inspection du code des deux tris + explication orale | **Bloquant (Arrêt éval.)** |
| `REQ-EX02-03` | `ex02` | Traitement de toute séquence d'entiers positifs d'au moins 3000 éléments, doublons inclus ; erreur sur `stderr` si entrée invalide | Sujet p.14-15 PDF (p.13-14) ; EvalHub p.7-8 | Tests 5-10 entiers, `shuf`/`jot` 3000 entiers, doublons, `"-1" "2"` sur `stderr` | **Bloquant (Arrêt éval.)** |
| `REQ-EX02-04` | `ex02` | Sortie en 4 lignes sur `stdout` (unsorted, sorted, temps conteneur 1, temps conteneur 2) | Sujet p.15 PDF (p.14) | Inspection de la sortie standard | **Critique** |
| `REQ-EX02-05` | `ex02` | Mesure incluant **tri + gestion des données**, précision distinguant les deux conteneurs, et explication orale de la différence | Sujet p.15-16 PDF (p.14-15) ; EvalHub p.8 | Revue du chronométrage + vérification différence visible + Q&A | **Bloquant (Arrêt éval.)** |

---

## G. Checklist de validation

### 1. Pendant l'implémentation
- [ ] **`[SUJET / EVALHUB]` Planification des conteneurs** : Respecter `>= 1` en `ex00`, `>= 1` en `ex01` et `>= 2` en `ex02` sans aucune réutilisation entre exercices (ce qui implique `[RECO]` au moins 4 conteneurs STL distincts).
- [ ] **`[SUJET / EVALHUB]` C++98 strict** : Aucune syntaxe C++11+ (`auto`, `nullptr`, `to_string`, `stoi`, range-based `for`, `emplace_back`, `<unordered_map>`, `<chrono>`, etc.), aucune bibliothèque externe/Boost.
- [ ] **`[SUJET / EVALHUB]` Fonctions et mots-clés bannis** : Zéro occurrence de `*printf`, `*alloc`, `free`, `using namespace`, `friend`.
- [ ] **`[SUJET / EVALHUB]` Headers conformes** : Tous les `.hpp` ont des include guards, incluent leurs propres dépendances, et ne contiennent aucune implémentation de fonction non-template.
- [ ] **`[SUJET / EVALHUB]` OCF** : Toutes les classes (et explicitement toute classe non-interface en `ex02` selon EvalHub) sont conçues en Orthodox Canonical Form.
- [ ] **`[SUJET / EVALHUB]` Makefiles** : `c++ -Wall -Wextra -Werror` (et compatible `-std=c++98`), règles `$(NAME)`, `all`, `clean`, `fclean`, `re`, aucun relink.
- [ ] **`[SUJET / EVALHUB]` ex00** : Chargement du CSV fourni, utilisation d'un conteneur, recherche de la date inférieure la plus proche, traitement continu de tout le fichier d'entrée sans arrêt prématuré malgré les erreurs.
- [ ] **`[SUJET]` ex01** : Gestion des opérateurs `+ - / *`, nombres passés en argument `< 10`, résultat sur `stdout`, erreurs sur `stderr` (ex. `"(1 + 1)"` -> `Error`), parenthèses et décimaux non requis.
- [ ] **`[RECO]` ex01 (robustesse suggérée)** : Validation stricte des tokens (`0-9` et `+ - / *`), vérification de l'ordre standard des opérandes pour `-` et `/`, détection division par zéro, underflow et restes multiples sur la pile.
- [ ] **`[SUJET / EVALHUB]` ex02** : Implémentation de **Ford-Johnson (merge-insert sort, Knuth Vol. 3 p. 184)** pour chacun des deux conteneurs (fortement conseillé séparément plutôt qu'en fonction générique), chronométrage incluant gestion des données + tri, erreurs sur `stderr`.
- [ ] **`[RECO]` ex02 (détails algorithmiques usuels)** : Appariement des éléments, tri récursif des grands éléments, construction de la chaîne principale et insertion binaire des petits éléments selon l'ordre de Jacobsthal.

### 2. Pendant les tests
- [ ] **`[SUJET / EVALHUB]` Compilation stricte** : Tester `c++ -Wall -Wextra -Werror -std=c++98` sur les 3 exercices et vérifier l'absence de relink (`make` deux fois de suite).
- [ ] **`[SUJET / EVALHUB]` Fuites mémoire et stabilité** : Passer `valgrind --leak-check=full --show-leak-kinds=all` (ou `leaks` / `e_fence`) sur cas valides ET cas d'erreur pour `btc`, `RPN` et `PmergeMe` ; zéro leak, zéro crash/segfault.
- [ ] **Tests `ex00` (`btc`)** :
  - `[SUJET / EVALHUB]` `./btc` sans argument, exemple exact `input.txt` du sujet, fichier `input.csv` d'EvalHub, fichier vide, fichier avec erreurs, mauvaise date, valeurs `> 1000` et `< 0`, vérification manuelle de la date inférieure la plus proche.
  - `[RECO]` Fichier inexistant, trop d'arguments, fichier d'en-tête seul, valeurs `0`, `1000`, `1000.1`, `-0.1`, dates calendaires invalides (29 février non bissextile, etc.), date antérieure à la plus ancienne du CSV, overflow.
- [ ] **Tests `ex01` (`RPN`)** :
  - `[SUJET / EVALHUB]` Les 4 exemples du sujet (`42`, `42`, `0`, `Error` sur `stderr`) et les 3 expressions avancées d'EvalHub (`42`, `42`, `15`), plus des formules variées sans parenthèses ni décimaux.
  - `[RECO]` Résultats négatifs intermédiaires, division par zéro (`stderr`), nombres `>= 10` (`stderr`), tokens invalides (`stderr`), pile vide ou reste > 1 élément (`stderr`).
- [ ] **Tests `ex02` (`PmergeMe`)** :
  - `[SUJET / EVALHUB]` 5 à 10 entiers positifs différents ; `>= 3000` entiers incluant doublons (`shuf -i 1-100000 -n 3000`, `shuf` EvalHub, `jot -r 3000 1 1000`) ; entrée invalide `"-1" "2"` -> `Error` sur `stderr` ; vérification que les deux durées distinguent clairement les deux conteneurs.
  - `[RECO]` 1 élément, 2 éléments, petits ensembles pairs/impairs, séquence déjà triée / inversée / identique, vérification mathématique que `After:` est une permutation triée exacte de `Before:`, caractères non numériques, overflow.

### 3. Pendant l'audit indépendant
- [ ] **`[EVALHUB]` Dépôt et fichiers** : Vérifier que seuls les fichiers attendus (et éventuels fichiers complémentaires légitimes) sont présents, que le dépôt appartient au bon étudiant/groupe et que `git clone` fonctionne dans un dossier vide (`[RECO]` vérifier l'état du dépôt avec `git status`).
- [ ] **`[SUJET / EVALHUB]` Fonctions/mots-clés interdits** : Vérifier avec `grep` l'absence de `printf`, `malloc`, `calloc`, `realloc`, `free`, `using namespace`, `friend`.
- [ ] **`[SUJET]` Autonomie des headers** : Vérifier la compilation isolée de chaque `.hpp` (`c++ -Wall -Wextra -Werror -std=c++98 -fsyntax-only Header.hpp`).
- [ ] **`[SUJET / EVALHUB]` Conteneurs** : Vérifier qu'aucun conteneur STL n'apparaît dans plus d'un exercice (`[RECO]` et contrôler le cas éventuel des adaptateurs vs conteneurs sous-jacents).
- [ ] **`[SUJET / EVALHUB]` Ford-Johnson et chronométrage** : Vérifier dans `ex02` que l'algorithme présent et utilisé pour chaque conteneur est bien Ford-Johnson (et non `std::sort`, un simple merge sort, ou un insertion sort naïf), et que la mesure de temps englobe gestion des données + tri.

### 4. Pendant la préparation à la soutenance
- [ ] **`[EVALHUB]` `ex00`** : Savoir expliquer pourquoi ce conteneur a été choisi plutôt qu'un autre (`[RECO]` ex. complexité de recherche et ordre des clés pour trouver la date inférieure la plus proche).
- [ ] **`[EVALHUB]` `ex01`** : Savoir expliquer pourquoi ce conteneur a été choisi plutôt qu'un autre (`[RECO]` ex. accès LIFO, complexité des opérations, compatibilité avec la non-réutilisation) et savoir dérouler un calcul NPI.
- [ ] **`[EVALHUB]` `ex02`** :
  - Savoir expliquer pourquoi ces deux conteneurs ont été choisis plutôt que d'autres.
  - Savoir expliquer brièvement l'algorithme **Ford-Johnson** (`[RECO]` appariement, tri récursif des grands éléments, chaîne principale et insertion binaire des éléments restants selon l'ordre de Jacobsthal).
  - Savoir expliquer pourquoi les temps mesurés diffèrent entre les deux conteneurs (`[RECO]` contiguïté mémoire / cache CPU, accès aléatoire vs séquentiel, coût des insertions/décalages ou allocations).
- [ ] **`[SUJET]` Modification en direct** : Être prêt à effectuer une modification rapide en quelques minutes dans son environnement de développement si la grille le demande.

---

## H. Ambiguïtés et points à surveiller

Les deux documents de référence laissent plusieurs points partiellement non spécifiés ou présentent des nuances entre le sujet et EvalHub. Conformément aux consignes, aucune supposition n'est transformée en règle officielle :

1. **Nom et provenance du fichier CSV de référence (`ex00`)**
   - *Sujet p.10 PDF (p.9)* : indique qu'une base de données au format CSV est *« provided with this subject »*, sans citer explicitement le nom `data.csv` ni préciser s'il doit être dans le dossier courant ou versionné.
   - *EvalHub p.3 & p.5* : liste trois pièces jointes (`input.csv`, `subject.pdf`, `cpp_09.tgz`) et demande d'exécuter `./btc input.csv`.
   - *Point de vigilance* : vérifier le contenu de `cpp_09.tgz` lors de la récupération des ressources officielles sur l'intranet 42 ; si le nom de la base fournie est `data.csv`, prévoir la gestion claire du chemin attendu et ne pas confondre la base historique (CSV fourni) avec le fichier d'entrée à évaluer (`input.txt` / `input.csv`).

2. **Flux de sortie des erreurs dans `ex00` (`stdout` vs `stderr`)**
   - *Sujet p.4 PDF (p.3)* : *« Unless specified otherwise, every output message must end with a newline character and be displayed to the standard output. »*
   - *Sujet p.10-11 PDF (p.9-10)* : pour `ex00`, le sujet indique *« You should handle possible errors with an appropriate error message »* sans préciser `stderr` (contrairement à `ex01` p.12 PDF et `ex02` p.14 PDF qui exigent explicitement `standard error`).
   - *Conflit/Ambiguïté* : l'exemple de `ex00` montre les erreurs intercalées avec la sortie normale dans le terminal, sans indiquer si elles passent par `stdout` ou `stderr`. Ce point reste non tranché par les textes.

3. **Bornes exactes de la valeur dans `ex00` (`0` et `1000` inclus ou exclus)**
   - *Sujet p.10 PDF (p.9)* : *« A valid value must be either a float or a positive integer, between 0 and 1000. »*
   - *Sujet p.11 PDF (p.10)* : l'exemple rejette `-1` avec `Error: not a positive number.` et `2147483648` avec `Error: too large a number.`
   - *EvalHub p.4* : *« You can enter a value greater than 1000 or less than 0. »*
   - *Point de vigilance* : la formulation d'EvalHub (`greater than 1000 or less than 0`) suggère l'intervalle fermé `[0, 1000]`, mais le mot « positive » en anglais/français peut parfois prêter à ambiguïté pour `0`. Aucun exemple officiel ne teste `0` ou `1000`.

4. **En-tête `date | value`, espaces et lignes vides dans le fichier d'entrée (`ex00`)**
   - *Sujet p.11 PDF (p.10)* : `input.txt` contient `date | value` en première ligne et la sortie attendue ne mentionne rien pour cette ligne.
   - *Point de vigilance* : les documents ne précisent pas si l'en-tête est obligatoire, s'il doit être ignoré ou peut être absent (ex. dans `input.csv` d'EvalHub ou un fichier vide), ni comment traiter les lignes vides ou des variantes d'espacement autour de `|`.

5. **Date inférieure à la plus ancienne date de la base CSV (`ex00`)**
   - *Sujet p.11 PDF (p.10)* & *EvalHub p.5* : imposent d'utiliser la date inférieure la plus proche si la date n'est pas dans la base, mais ne spécifient pas le comportement si la date demandée est antérieure à la toute première date disponible dans la base CSV (aucune date inférieure n'existe).

6. **Granularité de la validation des dates (`ex00`)**
   - *Sujet p.10-11 PDF (p.9-10)* : impose `Year-Month-Day` et rejette `2001-42-42` avec `Error: bad input => 2001-42-42`. Les règles calendaires exactes (mois de 28/29/30/31 jours, années bissextiles, plage d'années acceptée) ne sont pas détaillées.

7. **Format numérique de sortie des résultats (`ex00`)**
   - *Sujet p.11 PDF (p.10)* : affiche `0.9`, `0.6`, `0.3`, `0.36`, `0.32`, `7.1`, sans préciser la précision maximale ni la gestion de la notation scientifique pour de grands résultats (ex. `1000 * 50000`).

8. **Cas d'erreurs non détaillés dans `ex01` (`RPN`)**
   - *Sujet p.12-13 PDF (p.11-12)* : précise `< 10` pour les nombres en argument et exclut parenthèses et décimaux. Les textes ne définissent pas explicitement le traitement des nombres négatifs donnés en entrée (ex. `"-1"`), des tokens collés sans espace (`"12+"`), du dépassement d'entier (`int`/`long`), ou de la division par zéro ; toutefois, conformément au sujet (*Sujet p.12 PDF (p.11)*), si l'implémentation traite ces situations comme des erreurs d'exécution, le message d'erreur doit être affiché sur `stderr`.

9. **Passage des arguments, valeur `0` et bornes d'entiers dans `ex02` (`PmergeMe`)**
   - *Sujet p.14-15 PDF (p.13-14)* : parle de *« positive integer sequence »*. Le statut du nombre `0` (positif au sens large `>= 0` vs strictement positif `> 0`), la borne maximale (`INT_MAX` vs `unsigned int`), et le passage d'une séquence entière dans un seul argument entre guillemets (`./PmergeMe "3 5 9 7 4"`) par opposition à plusieurs arguments (`./PmergeMe 3 5 9 7 4`) ne sont pas explicitement tranchés.

10. **Divergence sur la commande `shuf` entre le Sujet et EvalHub (`ex02`)**
    - *Sujet p.15 PDF (p.14)* : `` ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "` `` (produit bien 3000 entiers distincts).
    - *EvalHub p.7* : `` `shuf -i 1-1000 -n 3000 | tr "\n" " "` `` (sans `-r`, sous GNU/Linux `shuf -i 1-1000 -n 3000` s'arrête à 1000 nombres car l'intervalle `1-1000` ne contient que 1000 valeurs uniques, alors que la commande OSX sur *EvalHub p.8* utilise bien `-r` : `` `jot -r 3000 1 1000 | tr '\n' ' '` ``).
    - *Point de vigilance* : il s'agit probablement d'une coquille dans la commande Linux d'EvalHub (`1-1000` au lieu de `1-100000` ou omission de `-r`), mais il faut s'assurer que le programme fonctionne aussi bien avec 1000 qu'avec 3000+ entiers avec ou sans doublons.

11. **Adaptateurs de conteneurs (`std::stack`, `std::queue`) vs conteneur sous-jacent (`std::deque`, `std::vector`, `std::list`)**
    - *Sujet p.7, 11, 13, 16 PDF* & *EvalHub p.5, p.7* : interdisent de réutiliser un conteneur déjà utilisé dans un exercice précédent, sans statuer explicitement sur le cas des adaptateurs de conteneurs dont le conteneur sous-jacent par défaut est `std::deque` ou `std::vector`.
    - *Point de vigilance* : choisir des conteneurs dont même les types sous-jacents par défaut ne se recoupent pas élimine tout risque d'interprétation défavorable en soutenance ; cela reste toutefois un choix architectural à décider ultérieurement.

12. **Exigence « enough tests » dans EvalHub (`ex02`)**
    - *EvalHub p.6* : *« As usual, there has to be enough tests to prove the program works as expected. If there isn't, do not grade this exercise. »*
    - *Point de vigilance* : EvalHub ne précise pas si cela désigne des cas de test fournis dans le `Makefile`/dépôt ou la batterie de tests déroulée pendant la soutenance (ce paragraphe est un copier-coller récurrent des grilles CPP de 42).

13. **Troncature de l'affichage pour 3000 éléments (`ex02`)**
    - *Sujet p.15 PDF (p.14)* : la consigne textuelle demande d'afficher la séquence non triée puis triée, tandis que l'exemple pour 3000 éléments illustre `[...]` (`Before: 141 79 526 321 [...]`). Les documents ne précisent pas si la troncature à l'affichage est attendue, optionnelle ou déconseillée.

14. **Format et unité de temps, et « deliberately strange » (`ex02`)**
    - *Sujet p.15-16 PDF (p.14-15)* : l'unité et le format du temps sont libres tant que la précision montre clairement la différence entre les deux conteneurs, et le sujet avertit explicitement que les valeurs numériques de l'exemple (où 5 éléments mettent `0.00031 us` et l'ordre de rapidité diffère entre 5 et 3000 éléments) sont *« deliberately strange »*. Il ne faut donc pas chercher à reproduire les chiffres d'exemple, mais mesurer fidèlement tri + gestion des données.
