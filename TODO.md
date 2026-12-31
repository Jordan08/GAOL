# À faire

Ce qui reste à faire sur GAOL v5 au commit `cc8cfb87` de `dev`, `dev-deco`
étant à `bba3d6e8` (le report de `dev` le 30 décembre 2026 ; avant, la fusion
de #514 dans `dev-deco` le 29 à 22 h 05 UTC, hors des points : le constructeur
à partir d'un registre signale ; avant, la fusion de #515 dans `dev` à 21 h 57
UTC, hors des points : `x = {}` et les affectations composées ; avant, la
fusion de #505 dans `dev-deco` le 27 décembre à 22 h 32 UTC, la tâche W, 1/3 :
les exceptions d'IEEE 1788-2015 ; avant,
`3d089d32`, la fusion de #511 à 9 h 08 UTC, hors des points : deux défauts des
textes ; avant, `d8b9420d`, la fusion de #512 à 9 h 07 UTC, hors des points :
le processeur dans les jobs en conteneur de `release.yml` ; avant, `aadb30b1`,
la fusion de #509 le 26 décembre à 12 h 43 UTC, hors des points : les tests
sous
Intel SDE sans les tailles de caches de la machine ; avant, `db8a89cb`, la
fusion de #507 le 22 décembre à 21 h 57 UTC, une part de la tâche W hors des
points : `interval` copiable trivialement ; avant, `3693c9b2`, la fusion de
#503 le 14 décembre à 15 h 25 UTC, hors des points : le retrait de
`gaol/float/` et de `GAOL_USING_SSE3_INSTRUCTIONS` ; avant, `1d6eb4e9`, la
fusion de #506 le 13 décembre à 7 h 44 UTC, hors des points : les durées des
jobs macOS 15 x86_64 et `timeout` sous deux noms ; avant, `47d10f30`, la
fusion de #504 le 12 décembre à 18 h 27 UTC, hors des points : le namespace
`nearest` retiré ; avant, `f5fcc35b`, la fusion de #501 à 18 h 26 UTC, hors
des points : la simplification de `gaol/` ; avant, `23fe7f7d`, la fusion de
#500 à 18 h 21 UTC : VN.2, la tâche VN est faite ; avant, `4f7ccbff`, la
fusion de #499 à 13 h 54 UTC : VN.1 ; avant,
`98cea339`, la fusion de #502 à 13 h 34 UTC, hors des points : `pipx`,
`gcc@15` et `coreutils` sur macOS 15 x86_64, où Homebrew 7 ne fait plus de
bouteilles ; avant, `2e8b9209`, la fusion de #498 à
13 h 33 UTC, hors des points : les bibliothèques de la Release, sur les 39
configurations de celle de Codac et 9 variantes AVX-512 ; avant, `bfe2fe5a`,
la fusion de
#497 le 10 décembre à 21 h 17 UTC, hors des points : les sanitizers
de macOS 15 x86_64 avec GCC 15 ; avant, `f6171faa`, la fusion de #495 le 9
décembre à 22 h 08 UTC : la version 5.2.0, avec la synthèse de #488, #489
et #491 à #494, et #496 dans `master`, `0bab22bb` ; avant,
`82002563`, la fusion de
#494 à 20 h 18 UTC, hors des points ; avant, `f385c691`, la
fusion de #493 à 20 h 03 UTC, hors des points ; avant, `43178590`, la
fusion de #492 à 13 h 31 UTC, hors des points ; avant, `c50bfd35`, la fusion
de #491 à 10 h 39 UTC, hors des points, après celle de #490 à 8 h 14 UTC, dont
les registres viennent de sa session ; avant, `6b501a43`, la fusion de #488 le
8 décembre à 22 h 15 UTC, après celles de #487, #489, #486 et #485) : la part
de la synthèse de la tâche VN, faite le 12 décembre (`TODO_DONE.md` 3.108),
ce que #485 à #489 laissent à faire, et ce que laisse
la version 5.2.0, faite le 10 décembre, ce que laisse #498, et la part de
#501, #503 et #504 dans la synthèse (ci-dessous) ; #502 ne laisse rien depuis
#506 ; ce que laissent #505, #507, #509, #511 et #515, et une piste reportée
pendant #505 (ci-dessous) ; #512 ne laisse rien.
Quatre pull requests sont ouvertes sur la tâche W, à fusionner dans cet ordre :
#508 (la tâche W, 2/3 : le type et les opérations décorés) et #510 (3/3 : les
littéraux décorés), vers `dev-deco`, puis #513 (les intervalles totaux, ι),
empilée sur #510, puis #516 (leurs fonctions inverses), empilée sur #513.
`dev`, avec #515, est reporté le 30 décembre dans `dev-deco` et dans les quatre
branches, dont la CI est relancée. #505 (1/3 : les exceptions, `TODO_AFTER.md`
1.4) est fusionnée dans `dev-deco` le 27 décembre, et #514 (le constructeur à
partir d'un registre signale, une question de #505) le 29 ; `dev` n'a pas
encore ce code.
Les tâches de ce fichier, de PA à VN, sont toutes faites, closes ou retirées
(`TODO_DONE.md`), sauf PO, reportée dans `TODO_AFTER.md` (1.5). Ce qui en était
dit, fait, est retiré de ce fichier le 6 décembre, sur la demande du mainteneur
(`TODO_DONE.md` 3.97) ; l'ancien texte se lit par `git show bc203c00:TODO.md`,
avec ses deux annexes : la relecture complète des 19 et 20 novembre, sur l'arbre
`e733f87` (l'annexe 1, ses constats en entier, vide depuis #479 ; tous sont dans
`git show cf27dff:TODO.md`) et ce que chacun de ses 17 relecteurs a lu (l'annexe
2).

Ce fichier et l'issue #179 ont le même contenu. Ce qui est fait et décidé est
dans `TODO_DONE.md` (l'issue #177 n'est plus mise à jour), ce qui est reporté
dans `TODO_AFTER.md` (issue #178), dont les signalements à d'autres projets,
dans leurs issues (#125 à #138 sauf #128, #175 et #517 : 2.6). Ces registres
sont gardés après la version (*décidé le 6 décembre*, `TODO_DONE.md` 3.98).

## La tâche VN est faite

Ajoutée le 6 décembre (`TODO_DONE.md` 3.98), traitée un point après l'autre
sur la demande du mainteneur du 10 décembre au soir (3.108) : VN.1 (le
diagnostic de `reverse` sous Rosetta) et VN.2 (`-DGAOL_FMA=OFF` et
`-march=x86-64` pour un paquet pour tout processeur) sont fusionnées le 12
décembre, #499 à 13 h 54 UTC et #500 à 18 h 21 UTC (2.3) ; VN.3 est fait le
11 (le troisième texte de #129) ; VN.4 est abandonné sans code (*décidé le 11
décembre* : « ne pas écrire ce test. ne jamais faire de test factice, ni
corriger des bug dans d'autre librairie »). Reste :

- **Sa part de la synthèse**, dans la pull request de la prochaine version :
  une ligne du `ChangeLog` pour #499 et une pour #500, dont les textes sont
  dans leurs descriptions ; rien pour `doc/differences.md`.

## Après les pull requests des 8 et 9 décembre

#485 (le passage de simplification du code changé depuis 5.0.2), #486 (le
README), #487 (un appel par cas dans quatre tests), #488 (les issues comme
adresse des signalements) et #489 (les tests des intervalles de floats
seulement là où ils sont compilés), hors des points, sont fusionnées le 8
décembre (`TODO_DONE.md` 2.3, 3.100 à 3.102), et #490 à #494, hors des points
aussi, le 9 (2.3, 3.103 à 3.106) ; les quatre questions de #491 y sont
tranchées, sans autre code que #493 (3.103). Restent :

- **La simplification de `gaol/`** (*décidé le 8 décembre*, `TODO_DONE.md`
  3.100) : faite par #501, fusionnée le 12 décembre à 18 h 26 UTC (2.3 et
  3.108). Restent sa part de la synthèse (une ligne du `ChangeLog`, dans sa
  description) et cinq de ses questions ouvertes, **à décider** ; les
  questions 1 et 6 sont tranchées le 12 décembre (3.109 : #504 et #503), et
  la 7, sur les intervalles de floats, tombe avec leur retrait :
  - la ligne `friend GAOL_PUBLIC interval sqr(const interval& I);` des
    intervalles FPU (`gaol/core/gaol_interval_core.h`), qui ne sert plus (le
    `sqr()` FPU passe par `upward_access::checked_sqr()`), dans un en-tête
    installé (question 2) ;
  - la branche `_MSC_VER` d'`is_canonical()` (`gaol_interval_core.cpp`), qui
    donne la même valeur que l'autre : la fusionner ne change que le code de
    Visual C++, que l'assembleur de GCC ne prouve pas (question 3) ;
  - le bloc `\mainpage` de `gaol/gaol_common.cpp`, un reste de Doxygen, qui
    porte deux adresses électroniques que `process.md` §4.10 exclut
    (question 4) ;
  - deux commentaires « in the two builds » (`gaol_interval_relational.cpp`
    et `gaol_interval_trig.cpp`), d'avant les intervalles NEON (question 5) ;
  - la règle `tags` de `gaol/Makefile.am`, un reste de GAOL 4, qui remplace
    celles d'automake et passe à `etags` un `*.c` qui ne correspond à rien
    (question 8).
- **La synthèse de #488, #489, #491, #492, #493 et #494** : faite dans #495,
  la pull request de la version 5.2.0, fusionnée le 9 décembre (ci-dessous ;
  `TODO_DONE.md` 2.3 et 3.107).

## Les suites de #500 et #501 sont faites

*Décidé le 12 décembre*, sur les questions ouvertes de ces deux pull
requests (`TODO_DONE.md` 3.109) ; chaque point était une pull request à part,
traitée l'une après l'autre :

- **Le retrait des intervalles de floats** [M] : `intervalf` et `interval2f`,
  tout le dossier `gaol/float/`, avec ce qui les nommait
  (`GAOL_FLOAT_INTERVALS` de `gaol/gaol_config.h`, les tests `intervalf` et
  `interval2f` dans les trois builds, les textes et le manuel). Décidé à la
  place d'une correction d'`intervalf(const char*)`, qui oubliait le signe de
  la borne inférieure (#501, question 6). Fait par #503, fusionnée le 14
  décembre à 15 h 25 UTC (`TODO_DONE.md` 2.3 ; 53 fichiers, −5 452 lignes),
  où `dev` était fusionnée après #501, qui touchait trois fichiers de
  `gaol/float/`. Sur sa question ouverte (`TODO_DONE.md` 3.112),
  `GAOL_USING_SSE3_INSTRUCTIONS`, qu'aucune source ne lisait plus, y part des
  trois builds et de l'en-tête de configuration, avec `-msse3` (l'assembleur
  de la bibliothèque est le même sans `-msse3`), et la couverture y est
  refaite, la part NEON par la session MACarm5 sur l'Apple M2. Reste sa part
  de la synthèse, dans la pull request de la prochaine version (les textes
  sont dans sa description) :
  - deux lignes du `ChangeLog`, l'une pour `gaol/float/`, l'autre pour
    `GAOL_USING_SSE3_INSTRUCTIONS` ;
  - dans `doc/differences.md` : le retrait des intervalles de floats, là où
    le document dit qu'ils sont « compiled by a developer of GAOL only »
    (lignes 2866 à 2890) ; `-msse2` seul à la ligne 3074 (« `-msse2 -msse3`
    where the SSE2 intervals are used ») ; et une phrase pour le code qui
    utilise GAOL : la macro n'est plus dans l'en-tête installé, et un
    programme qui teste `#if GAOL_USING_SSE3_INSTRUCTIONS` avertit sous
    `-Wundef` (une erreur avec `-Werror`) ;
  - le PDF du manuel, que #503 ne refait pas.
- **Le namespace `nearest` de `gaol/math/gaol_double_op.h`** : ses 32
  fonctions, qu'aucun fichier n'appelait, retirées par #504, fusionnée le 12
  décembre à 18 h 27 UTC (`TODO_DONE.md` 2.3). Reste sa part de la synthèse
  (une ligne du `ChangeLog`, dans sa description).

## Après #498 : les bibliothèques de la Release

#498 (hors des points, sur la demande du mainteneur du 10 décembre),
fusionnée le 12 décembre à 13 h 33 UTC (`2e8b9209` ; `TODO_DONE.md` 2.3 et
3.110) : à chaque étiquette, `release.yml` construit la bibliothèque sur les
39 configurations de la Release de Codac et 9 variantes AVX-512, chacune sur
son système, et la publie en 83 fichiers (48 archives, 21 `.deb`, 6 `.pkg`,
8 `.exe`). Deux de ses questions sont tranchées le 12 décembre : les
variantes AVX-512 restent, et un job arrêté parce que le runner arm64
n'exécute pas le code ARM 32 bits se relance, sans qemu (3.110). Restent :

- **Sa part de la synthèse** (`doc/differences.md`, `ChangeLog`), dans la
  pull request de la prochaine version : la Release d'une version contient
  la bibliothèque construite sur 39 configurations (les systèmes,
  processeurs et compilateurs de la Release de Codac) et 9 variantes avec le
  chemin AVX-512 et `GAOL_PRESERVE_ROUNDING`, chacune construite sur son
  système, dans une archive `gaol-<version>-<nom>.tar.gz` (`.zip` sous
  Windows) et, selon le système, un `.deb`, un `.pkg` ou un `.exe` ; toutes
  prennent FMA. Les trois anciens noms (`libgaol-dev_<version>_amd64.deb`,
  `gaol-<version>-macos-arm64.pkg`, `gaol-<version>-windows-x64.exe`)
  disparaissent : la synthèse le dit. Le texte est dans la description de
  #498.
- **La première Release à 83 fichiers** : celle de la prochaine étiquette
  (`process.md` §13). Le job `release` attend les 48 jobs ; un job Raspbian
  arrêté par « exec format error » se relance (`gh run rerun --failed`).
- **À décider** (les questions ouvertes de #498, sans réponse) :
  - le coût sur les pull requests : `release.yml` tourne aussi sur celles
    qui changent ce workflow, son script, `CMakeLists.txt` ou `cmake/`, soit
    48 jobs de plus (6 sur macOS), de 2 à 10 minutes chacun ;
  - les images Raspbian : celles de `lebarsfa/pi`, publiées par le
    mainteneur de la Release de Codac, et non des images officielles
    (Raspbian n'en a pas sur Docker Hub) ;
  - la même faille de `set -e` dans l'action
    `.github/actions/containers-container` : `$tools` y est lancé sous `sh
    -c "set -e …"`, et un `apt-get` raté au milieu d'une liste `&&` y passe,
    l'échec venant plus tard de la compilation ; #498 l'a corrigée dans son
    propre conteneur (`|| exit 1`), pas là.

## Après #507 : `interval` copiable trivialement

#507 (une part de la tâche W, à part de #505 sur la décision du mainteneur du
20 décembre), fusionnée le 22 décembre à 21 h 57 UTC (`db8a89cb` ;
`TODO_DONE.md` 2.3 et 3.113) : le constructeur de copie de `interval` est
celui du compilateur (`= default`), et la classe est copiable trivialement ;
un intervalle passe et revient dans des registres avec l'ABI System V de
x86-64 et sur 64-bit ARM (Linux, macOS), et, pour les intervalles FPU, sur
armhf, ppc64le et RISC-V. Restent :

- **Sa part de la synthèse** : `doc/differences.md` (l. 2304-2310, « the class
  is still not trivially copyable » n'est plus vrai) et une ligne du
  `ChangeLog` (le texte est dans la description de #507).
- **Le soname reste `libgaol.so.5`** (*décidé le 30 décembre*, `TODO_DONE.md`
  3.121), l'ABI changeant sous ce nom (les mêmes 653 symboles qu'en 5.2.0) : à
  écrire dans la synthèse (`ChangeLog`, `doc/differences.md` et les notes de la
  version) que les programmes liés à la bibliothèque partagée 5.2.0 ou
  antérieure sont à recompiler.
- **À décider** (les autres questions ouvertes de #507, sans réponse) :
  - GCC 9 sur ARM et POWER : un programme compilé en C++17 attend le
    `std::pair<interval, interval>` de `bisect()` en mémoire, la
    bibliothèque, compilée en C++11, le rend dans des registres ; la
    réserve est écrite dans `doc/building.md` et le manuel ; suffit-elle ?
  - les notes `-Wpsabi` de GCC 10 et plus en C++17 sur ARM : la CI de #507
    en montre de 16 à 35 lignes par job arm64 (« parameter passing for
    argument of type `std::pair<gaol_core::interval, gaol_core::interval>`
    when C++17 is enabled changed to match C++14 in GCC 10.1 »), pour
    `mulRevToPair()` (`gaol/gaol_ieee1788.h`, en ligne), dans le code qui
    utilise GAOL ; les tests les taisent (`-Wno-psabi`), pas les exemples ni
    le code des utilisateurs. Les taire dans l'en-tête, ou les laisser ?

## Après #509 : les tests sous Intel SDE

#509 (hors des points, sur le mot du mainteneur du 24 décembre), fusionnée le
26 décembre à 12 h 43 UTC (`aadb30b1` ; `TODO_DONE.md` 2.3 et 3.114) : SDE ne
recopie plus dans le processeur qu'il émule les tailles de caches de la
machine, nulles sur AMD, avec lesquelles le `memcpy()` de la glibc 2.28
plantait dans le job « manylinux_2_28 x86_64 GCC 14, AVX-512 » de
`release.yml`. Rien pour la synthèse, et plus rien à décider : sa question
ouverte (le processeur dans les jobs en conteneur de `release.yml`) est
répondue par #512 (`TODO_DONE.md` 2.3 et 3.115).

## Après #511 : les textes

#511 (hors des points : deux défauts des textes trouvés pendant la tâche W),
fusionnée le 27 décembre à 9 h 08 UTC (`3d089d32` ; `TODO_DONE.md` 2.3 et
3.115) : le texte d'un intervalle ne dépend plus de la locale globale du
programme, et `operator>>` met `failbit` même quand la mémoire manque pour son
message. `dev` est reporté depuis dans `dev-deco` et dans les branches de #505,
#508 et #510. Reste :

- **Sa part de la synthèse** : deux lignes, au `ChangeLog` et à
  `doc/differences.md`, dont les textes sont dans sa description.

## Après #505 : les exceptions d'IEEE 1788-2015

#505 (la tâche W, 1/3), fusionnée dans `dev-deco` le 27 décembre à 22 h 32 UTC
(`80da2df8` ; `TODO_DONE.md` 2.3 et 3.117) : `set_exception_handler()`, un
gestionnaire et un mode `InvalidOperand` par thread. Reste :

- **Sa part de la synthèse** : les puces de la section « Pour
  `doc/differences.md` et `ChangeLog` » de sa description, et celles de #514,
  fusionnée dans `dev-deco` le 29 décembre (`efc124eb` ; `TODO_DONE.md` 2.3) :
  `interval(const __m128d&)` et `interval(const float64x2_t&)` signalent
  `UndefinedOperation` pour une voie à −∞.
- **Rien d'autre à décider** : ses autres questions sont tranchées le 28
  décembre (`TODO_DONE.md` 3.117). `examples/examples.md`, qui dit encore
  qu'une entrée invalide ne se distingue pas de `[empty]`, reste un texte
  historique, sauf avis contraire du mainteneur.
- Limite connue, documentée : un thread qui se termine mode allumé laisse le
  compteur partagé non nul, et les opérations des autres threads appellent
  alors la bibliothèque pour lire leur propre mode.

## #508 : reporté au premier autre type d'intervalle

`marked_interval<Derived, I, Mark>` reçoit le type d'intervalle `I`, mais les
tests de domaine et de continuité de ses fonctions sont écrits pour
`gaol::interval` seul : à reprendre pour `I` avec le premier autre type (float,
`interval2f`, types de RISC-V), aucun n'existant pour l'essayer (*décidé le 28
décembre*, `TODO_DONE.md` 3.118).

## #515 : `x = {}` et les affectations composées

- **#515, fusionnée dans `dev` le 29 décembre** (`cc8cfb87` ; `TODO_DONE.md`
  2.3, 3.119 et 3.120). Les retouches correspondantes sont dans #508
  (`46c1aeeb`) et #513 (`4ba75bc7`), relues le 28 décembre.
- **Sa part de la synthèse** : sa section « Pour `doc/differences.md` et
  `ChangeLog` ».
- **Le report de `dev` est fait le 30 décembre** (*décidé le 30 décembre* :
  « Maintenant, partout » ; `TODO_DONE.md` 3.121) : `dev-deco` à `bba3d6e8`,
  puis #508 `60d8ceae`, #510 `9fa3a7c7`, #513 `0260858d` et #516 `437f9788`.
  Dans `dev-deco`, les deux conflits sont réglés en gardant les deux côtés ;
  dans #508, la fusion, sans conflit, doublait `gaol_detail::empty_braces`, que
  la branche avait déjà : un seul exemplaire est gardé.

## #516 : les réciproques des `marked_interval`

- **Les lambdas restent** (*décidé le 30 décembre* : « Revenir aux lambdas » ;
  `TODO_DONE.md` 3.121). Une réécriture qui passait des valeurs à `unary_rel`,
  `binary_rel` et `ternary_rel` (`9f39f448`) rendait les mêmes résultats, mais
  coûtait jusqu'à 3,3 ns par appel sans ι, et 2 à 15 ns quand les deux premiers
  arguments contiennent ι ; retirée (`f8671857`).
- **Les adresses** : `auto f = &gaol::sqrt_rel;` ne compile plus avec #516, ni
  pour 16 autres réciproques ; le guide, le manuel et la description de #516 le
  disent.
- **À décider** : les réciproques pour tous les `marked_interval`, dont les
  `decorated_interval` (question du mainteneur, le 30 décembre : « Est ce que
  les réciproque _rel ne peuvent pas être écrite pour tous les
  marked_interval? »). La réponse est oui, essayée hors du dépôt sur trois
  réciproques : une définition par réciproque et une règle par marque (pour une
  décoration, NaI si une entrée est NaI, sinon `trv`), les lambdas faisant
  calculer à chaque marque ce qui lui sert seulement. 74 849 comparaisons sans
  écart avec les réciproques de #516 et avec les décorations de
  `gaol_ieee1788`, en C++11 avec GCC 15 et Clang 21. Dans #516, ou dans une
  pull request à part après sa fusion ?

## La PR ι : les intervalles totaux

#513 (`todo-w-iota`, empilée sur #510), ouverte le 27 décembre :
`total_interval`, un intervalle et ι, « pas un nombre », et `has_iota()` sur les
intervalles décorés, d'après <https://webperso.ensta.fr/jaulin/paper_iota.pdf>.
Demandée par le mainteneur « dans une futur PR » le 24 décembre, à la suite
d'une autre session ; ses réponses sont dans `TODO_DONE.md` 3.116, 3.117,
3.119 et 3.120. Seuls ses changements du 28 décembre ont eu une relecture
indépendante. Reste :

- **À décider** : `total_interval x{y}` (y nu) compile, là où
  `decorated_interval x{y}` ne compile pas.
- **Les fonctions inverses** : **#516** (`todo-w-iota-reverse`, empilée sur
  #513), ouverte le 29 décembre : 66 fonctions `_rel` pour `total_interval`,
  les contracteurs minimaux de l'article (*décidé le 29 décembre* : « ajoute
  les fonctions _rel pour iota_interval », puis « code la version complete »).
  *Décidé le 29 décembre* : `iota_interval` s'appelle `total_interval`, et
  `textToIotaInterval` `textToTotalInterval`, dans #513 (`3d041dd4`) et #516
  (`a67ba846`).
- **La partie réelle de `add_rel`** : *décidé le 29 décembre*, la version
  complète : les réels de x sont gardés quand y et z ont ι, ceux de y quand x
  et z l'ont (sans quoi (x, ι, ι) est perdu ; les autres réciproques à deux
  arguments de même). « oui, écris ta version complète de l'algorithme dans le
  manuel et le guide de #516 » : fait (`4e076cd3`). La recette proposée
  auparavant, `if (!z.has_iota()) x = x & (z - y);`, est son algorithme 5 :
  correct, mais pas minimal. La description de #516 donne le coût, les
  questions et sa part de la synthèse.
- **À décider** : des `_rel` pour `decorated_interval` aussi ? La décision du
  27 décembre disait « pour les décorés et pour `total_interval` » ; les décorés
  n'ont que les inverses de `gaol_ieee1788`, qui rendent `trv`.
- **Le signalement aux auteurs de l'article** : #517, écrit le 29 décembre
  (« Créer une issue sur github pour signaler l'erreur aux auteurs ») :
  l'algorithme « optimal » de la page 7 perd des solutions ; leur code publié,
  qui applique l'algorithme 5, est correct. Rien n'est envoyé
  (`TODO_AFTER.md` 2.6).
- **L'architecture commune des intervalles marqués** : codée le 29 décembre
  dans #508 (`358ca3f8`, `b9120490`), reportée dans #510 (`3bf16f6f`), #513
  (`609b917e` : `total_interval` est sa classe et `iota_mark`,
  `gaol_iota.cpp` supprimé) et #516 (`6c73bd32` : les `_rel` restent
  compilées, appelées par des gabarits, sans quoi des accolades seraient
  ambiguës avec les `_rel` nues). Résultats des fonctions identiques avant et
  après (décorés, totaux, réciproques).
  L'essai a montré que le gabarit sur la classe de base perd les pointeurs vers
  les fonctions décorées et passe après un gabarit de même nom d'un programme,
  sans message ; **choix du mainteneur le 29 décembre : garder cette forme**,
  plutôt qu'une liste de noms par type, un gabarit sur `const D&` ou un alias.
  De même, ni accolades ni `std::reference_wrapper`, et les opérateurs, amis de
  la base, n'ont pas de nom. `-fno-honor-infinities` de Clang, placé après les
  options de `gaol.pc`, casse maintenant les décorés comme les nus. Sans
  relecture indépendante : le report dans #513 et #516.
- **Cygwin** : `<math.h>` déclare `infinity()` ; une variable de ce nom dans
  `tests/project_options.cpp` arrêtait les trois jobs Cygwin (`7a1fc2b0`).
- **Fonctions en ligne et arrondi** : les deux sommes de `jump_at_half()`
  avaient suivi les fonctions dans un en-tête installé, ce que refuse
  `check_inline.py` ; elle est revenue dans la bibliothèque (`1a91386d`,
  reporté jusqu'à `e9cb5c6d`). Ce contrôle et `check_order.py` ne sont pas
  dans `ctest` : les lancer après tout code déplacé dans un en-tête.
- **À décider** : `gaol_ieee1788::intervalToText` écrit `U {iota}`, qui n'est
  pas un littéral d'IEEE 1788-2015 : garder l'aller-retour, ou écrire le
  littéral de la norme sans ι (le conseil de la session) ?
- Plus tard : les types RISC-V dont il a parlé à propos de l'architecture.

## Reporté pendant #505 : le test du mode par la direction d'arrondi

Sur la réponse du mainteneur du 23 décembre à une question de la session de
#505 (« reporter dans TODO.md » ; `TODO_DONE.md` 3.117) :

- **Le test du mode InvalidOperand porté par la direction d'arrondi** (M à L, à
  reprendre, #505 étant fusionnée). Avec le mode éteint partout, le test coûte 4
  instructions par opération des intervalles SSE2 et NEON : lire le compteur
  partagé des threads au mode allumé, le tester, sauter. Ces instructions
  coûtent 5 à 12 % aux lignes de `doc/compare` dont les opérations ne
  s'attendent pas (`mul8_tree`, `mix_tree`), et au plus 5 % aux chaînes
  (i7-1185G7, Clang 21 et GCC 15, paragraphe du coût de `doc/using.md` dans
  #505). La piste : un thread qui allume le mode garderait, entre deux
  opérations, une direction autre que vers le haut. Le contrôle d'arrondi que
  fait déjà chaque noyau l'enverrait alors sur le chemin lent, qui lirait le
  mode du thread, et les threads au mode éteint ne paieraient plus rien.
  Limites à étudier :
  - le chemin AVX-512 n'a pas ce contrôle (l'arrondi est dans l'instruction) ;
  - les opérateurs des en-têtes (`&=`, `|`, les relations) n'arrondissent pas
    et garderaient le compteur ;
  - avec `GAOL_PRESERVE_ROUNDING`, la direction du programme est rendue telle
    qu'elle était ;
  - le mode allumé change la direction que voit le programme entre deux
    opérations ;
  - un programme qui remet lui-même la direction vers le haut éteindrait le
    contrôle sans le savoir.

## Pour la prochaine version

- La version 5.1.0, qui porte VK (le soname `libgaol.so.5` gardé malgré la
  rupture de #448, *décidé le 3 décembre*, `TODO_DONE.md` 3.75) et VA.2, est
  fusionnée le 7 décembre par #483 (vers `dev`) et #484 (vers `master`, sans
  les notes de travail, `29490de2`), l'intitulé « After GAOL 5.0.2 » du
  `ChangeLog` devenu « GAOL 5.1.0 » (`TODO_DONE.md` 3.99). L'étiquette
  annotée `v5.1.0` est posée sur `29490de2` le 7 décembre, la CI de `master`
  verte, et la Release « GAOL 5.1.0 » publiée avec ses trois paquets et ses
  notes : un résumé en anglais tiré du `ChangeLog`, sur l'accord du
  mainteneur, au-dessus de la liste que GitHub engendre (*décidé le 7
  décembre*). La version est faite. Après elle, aucune tâche ne commence sans
  son mot (VN comprise).
- **La version 5.2.0** [S] (5.1.1 avant le 9 décembre au soir) : elle porte
  #494, que Codac attend (son `FetchContent` prend `master`), et la synthèse
  avant elle (*décidé le 9 décembre*, `TODO_DONE.md` 3.106 et 3.107). Proposée
  le 9 décembre, sur la demande du mainteneur, par #495 (`version-5.2.0` →
  `dev`) et #496 (`release-5.2.0` → `master`, la même branche plus la
  suppression des cinq notes), qu'il a fusionnées le 9 décembre à 22 h 08 UTC
  (`f6171faa` et `0bab22bb` ; `process.md` §13) : l'arbre de `master` est
  celui de `release-5.2.0`, sans les notes. La CI de `master` verte (le job
  macOS 15 x86_64 relancé une fois, ci-dessous), la session a posé
  l'étiquette annotée `v5.2.0` sur `0bab22bb` le 10 décembre, et
  `release.yml` a publié la Release « GAOL 5.2.0 » avec ses trois paquets,
  puis ses notes : le résumé en anglais que le mainteneur a accepté, au-dessus
  de la liste que GitHub engendre (*décidé le 9 décembre*, `TODO_DONE.md`
  3.107). La couverture n'est pas refaite (*décidé le 9 décembre*). La
  session de Codac est prévenue (elle prend 5.2.0). Les textes qui disent les
  bornes les plus serrées partout restent sans réserve pour l'x87 de #491
  (*décidé le 10 décembre*, `TODO_DONE.md` 3.107). La version est faite.
- **Le job « macOS 15 x86_64 » de la CI, avec GCC** (trouvé le 10 décembre) :
  sur l'image macos-15 du 7 décembre (Homebrew 7, qui ne fait plus de
  bouteilles pour macOS sur Intel), `brew install gcc` compile GCC 16.2.0, et
  la configuration « GCC Debug ASan+UBSan » dépasse ses 90 minutes avant de
  compiler GAOL (`TODO_DONE.md` 3.107). #497, ouverte le 10 décembre sur le
  mot du mainteneur (*décidé le 10 décembre*), lui fait prendre `gcc@15`, que
  l'image a déjà ; sa CI est verte (la configuration y prend GCC 15.3.0,
  sur l'ancienne image), et le mainteneur l'a fusionnée le 10 décembre à 21 h
  17 UTC (`bfe2fe5a` ; `TODO_DONE.md` 2.3). Le job est corrigé. Sa question
  ouverte, les deux jobs macOS 15 x86_64
  de `build-systems.yml`, dont `brew install coreutils` et `brew install
  pipx` seraient compilés de même sur la nouvelle image, est tranchée : rien
  n'y change, et s'ils échouent sur elle, ils seront corrigés dans une autre
  pull request. Les jobs Intel restent sur macos-15-intel, sans passer à
  macos-26-intel, qui aurait les mêmes limites de Homebrew (*décidé le 10
  décembre*, `TODO_DONE.md` 3.107). Après #497 et ses registres, faits le
  10 décembre, rien ne commence sans son mot, ni la simplification de `gaol/`
  ni VN (*décidé le 10 décembre*). Le mot est venu le 10 décembre au soir :
  « traite une par une les tâches qu'il reste dans le fichier TODO.md »
  (`TODO_DONE.md` 3.108).
- **Les jobs macOS 15 x86_64 de `build-systems.yml`** (trouvés le 10
  décembre, après la fusion de #497) : sur l'image du 7 décembre, `brew
  install pipx` compilait `pipx`, CMake et Python 3.15, puis échouait (b15 et
  b14 c2). #502, ouverte le 11 décembre sur le mot du mainteneur, garde le
  `pipx` de l'image, donne la même forme à la ligne `gcc@N` de #497 et
  corrige les durées de `doc/continuous-integration.md` (ses réponses du 11
  décembre) ; b14 c1 ayant ensuite échoué deux fois à télécharger chez GNU
  les sources de `coreutils`, que Homebrew compile sur cette image, elle
  n'installe plus `coreutils` sur macOS Intel, où `make check` tourne sans
  limite par test (sa réponse du 12 décembre ; `TODO_DONE.md` 3.111). Le
  mainteneur l'a fusionnée le 12 décembre à 13 h 34 UTC (`98cea339` ;
  `TODO_DONE.md` 2.3), sa CI verte sur la nouvelle image. Deux de ses
  questions ouvertes restaient ; #506, ouverte le 12 décembre sur son mot
  (« oui, fais la PR sur dev », *décidé le 12 décembre*, `TODO_DONE.md`
  3.111) et fusionnée par le mainteneur le 13 décembre à 7 h 44 UTC
  (`1d6eb4e9` ; `TODO_DONE.md` 2.3), les a corrigées, et rien n'en reste :
  - les durées de `doc/continuous-integration.md` (vers la ligne 500)
    disaient encore que, sur l'image du 7 décembre, `brew` compile
    `coreutils` et OpenSSL 4 et que la configuration autotools prend 22
    minutes ; depuis #502, b14 y prend 16 minutes et b15 8, et la
    conclusion ne change pas (les deux ensemble dépassent les quinze
    minutes d'un groupe). #506 donne b15 de 6 à 11 minutes et b14 de 13 à
    20, mesurés du 9 au 12 décembre sur les deux images.
  - les commentaires de `configure.ac` (lignes 1106-1107) et de l'action
    `macos-universal-autotools` (ligne 40) disaient que Homebrew donnait
    `gtimeout`, alors qu'il installe `timeout` sans préfixe, que `configure`
    trouve en premier ; rien n'en dépend. #506 dit que Homebrew installe les
    deux noms (`configure` engendré de nouveau).
- **La prochaine version est la 5.3.0** ; les versions 5.0 et 5.2 ne seront
  plus considérées (*décidé le 31 décembre*).
- **Les quatre constantes `pi_dn`, `pi_up`, `half_pi_dn` et `half_pi_up`** [S]
  (demandé le 31 décembre) : les définir dans GAOL. Ce sont les seuls noms qui
  manquent au wrapper GAOL d'IBEX (`interval_lib_wrapper/gaol/`, tag
  `ibex-2.8.9.20260819` de `lebarsfa/ibex-lib`) pour compiler contre GAOL v5 :
  essayé le 31 décembre, il compile une fois les quatre définis ; ni l'édition
  de liens ni les tests d'IBEX ne sont essayés.

## Comment tenir ce fichier

- Une nouvelle tâche ne vient que du mainteneur : ne commence rien sans lui.
  Chaque session fait les registres de ses pull requests (*décidé le 26
  novembre*, `TODO_DONE.md` 3.65). La procédure est dans `process.md` ; son §9
  dit comment tenir ces trois registres à jour après une fusion.
- Une tâche regroupe des points qui touchent le même code, les mêmes fichiers ou
  les mêmes builds de validation, pour les traiter dans la même session ; chaque
  point reste une pull request à part (`process.md` : un point, une branche),
  sauf quand la tâche dit qu'une seule suffit. Critères de l'ordre : la sûreté
  des bornes d'abord ; ce qui coûte plus cher en attendant (une décision qui
  bloque) ; ce qui tue un programme ou rompt une promesse écrite avant ce qui ne
  fait que ralentir ; le petit et sans dépendance avant le gros ; la version en
  dernier. Tailles : S, moins d'une demi-journée ; M, un à deux jours ; L,
  plusieurs jours ou incertain.
- Chaque point garde sa lettre et son numéro, par exemple « VF.24 » ou « 79
  (AB) » : ce sont ceux des pull requests, des issues, des commentaires du code
  et de `TODO_DONE.md` (section 4 pour les lettres, section 5 pour les anciens
  numéros).
- « *Décidé le ...* » marque une décision du mainteneur, dans `TODO_DONE.md` :
  applique-la telle quelle. « À décider » marque une question sans réponse :
  pose-la au mainteneur avant d'écrire du code.
