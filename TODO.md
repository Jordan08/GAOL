# À faire

Ce qui reste à faire sur GAOL v5 au commit `98cea339` de `dev` (la fusion
de #502 le 12 décembre 2026 à 13 h 34 UTC, hors des points : `pipx`,
`gcc@15` et `coreutils` sur macOS 15 x86_64, où Homebrew 7 ne fait plus de
bouteilles ; #499 et #500, fusionnées ensuite, `4f7ccbff` et `23fe7f7d`, ont
leurs registres par leur session ; avant, `2e8b9209`, la fusion de #498 à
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
8 décembre à 22 h 15 UTC, après celles de #487, #489, #486 et #485) : la tâche
VN, ajoutée le 6 décembre après le nettoyage de `TODO_AFTER.md`
(`TODO_DONE.md` 3.98), ce que #485 à #489 laissent à faire, et ce que laisse
la version 5.2.0, faite le 10 décembre, et ce que laissent #498 et #502
(ci-dessous).
Cinq pull requests sont ouvertes : #499 (VN.1), #500 (VN.2), #501 (la
simplification de `gaol/`), #503 et #504 (ses deux suites : le retrait de
`gaol/float/`, et du namespace `nearest`).
Les tâches de ce fichier, de PA à VM, sont toutes faites, closes ou retirées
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
dans leurs issues (#125 à #138 sauf #128, et #175 : 2.6). Ces registres sont
gardés après la version (*décidé le 6 décembre*, `TODO_DONE.md` 3.98).

## La tâche VN : les suites du nettoyage de `TODO_AFTER.md`

Ajoutée le 6 décembre, sur les réponses du mainteneur aux questions qui
restaient dans `TODO_AFTER.md` (`TODO_DONE.md` 3.98). Quatre points sans lien
entre eux, chacun une pull request ou un texte à part. Le 10 décembre au soir,
le mainteneur demande de les traiter un par un (« traite une par une les
tâches qu'il reste dans le fichier TODO.md », `TODO_DONE.md` 3.108) : VN.1 et
VN.2 sont ouverts par #499 et #500, le 11 décembre ; VN.3 est fait (le
troisième texte de #129) ; VN.4 est abandonné sans code (*décidé le 11
décembre* : « ne pas écrire ce test. ne jamais faire de test factice, ni
corriger des bug dans d'autre librairie »). Rien n'est envoyé à un autre
projet sans son accord.

- **VN.1** [S] : le diagnostic de `reverse` sous Rosetta (`TODO_AFTER.md`
  4.8). Sur un point non décidé, le contrôle « atan2_rel_y and atan2_rel_x:
  whether the angle of a sampled point is in c is always decided » de
  `tests/reverse.cpp` écrit aussi ce que `next_double()` rend pour la borne
  inférieure de l'atan2 vu, et le résultat de chaque comparaison
  d'`angle_in()` et du test de l'origine de `sample()` (ligne 1172), refaites,
  pour savoir quelle instruction Rosetta exécute mal ; on relance en
  attendant. Une pull request ; un échec forcé montre le message. Ouvert
  par #499 le 11 décembre (les réponses d'`angle_in()` et de `y == 0`
  gardées dans des `volatile`, et refaites).
- **VN.2** [S] : `-DGAOL_FMA=OFF` et les paquets pour tout processeur
  (`TODO_AFTER.md` 5.21). Le tableau des réglages de `doc/building.md`
  (lignes 241 et 244), sa phrase de la ligne 396 et le manuel
  (`02_installation.tex`, lignes 238, 1093, 1107 et 1232) disent que
  `-DGAOL_FMA=OFF` seul fait une bibliothèque pour tout processeur : les
  compléter de `-march=x86-64` là où le compilateur vise plus haut par défaut,
  comme la section des paquets de `doc/building.md` (lignes 368 et 369). Une
  pull request `manual*`, qui refait le PDF. Ouvert par #500 le 11 décembre.

## Après les pull requests des 8 et 9 décembre

#485 (le passage de simplification du code changé depuis 5.0.2), #486 (le
README), #487 (un appel par cas dans quatre tests), #488 (les issues comme
adresse des signalements) et #489 (les tests des intervalles de floats
seulement là où ils sont compilés), hors des points, sont fusionnées le 8
décembre (`TODO_DONE.md` 2.3, 3.100 à 3.102), et #490 à #494, hors des points
aussi, le 9 (2.3, 3.103 à 3.106) ; les quatre questions de #491 y sont
tranchées, sans autre code que #493 (3.103). Restent :

- **La simplification de `gaol/`** [M] (*décidé le 8 décembre*, `TODO_DONE.md`
  3.100) : le passage de #485 sur le code plus ancien de `gaol/`, dans une
  nouvelle branche depuis `dev`, une pull request, avec la même preuve :
  l'assembleur de chaque source le même avant et après, sur x86-64 (GCC et
  Clang ; SSE2, FPU et AVX-512, avec et sans `GAOL_PRESERVE_ROUNDING`) et sur
  aarch64 en compilation croisée. Elle vient après les registres de #485 à
  #489 (*décidé le 8 décembre*, 3.102). Ouverte par #501 le 11 décembre
  (`TODO_DONE.md` 3.108) : des commentaires devenus faux, des doublons et le
  code mort des intervalles de floats, l'assembleur identique sur x86-64 et
  sur aarch64 ; ses questions ouvertes attendent la fusion.
- **La synthèse de #488, #489, #491, #492, #493 et #494** : faite dans #495,
  la pull request de la version 5.2.0, fusionnée le 9 décembre (ci-dessous ;
  `TODO_DONE.md` 2.3 et 3.107).

## Les suites de #500 et #501

*Décidé le 12 décembre*, sur les questions ouvertes de ces deux pull
requests (`TODO_DONE.md` 3.109) ; chaque point est une pull request à part,
traitée l'une après l'autre :

- **Le retrait des intervalles de floats** [M] : `intervalf` et `interval2f`,
  tout le dossier `gaol/float/`, avec ce qui les nomme (`GAOL_FLOAT_INTERVALS`
  de `gaol/gaol_config.h`, les tests `intervalf` et `interval2f` dans les
  trois builds, les textes et le manuel). Décidé à la place d'une correction
  d'`intervalf(const char*)`, qui oubliait le signe de la borne inférieure
  (#501, question 6). #501 touche aussi trois fichiers de `gaol/float/` : la
  seconde fusionnée des deux prendra `dev` par un merge. Ouvert par #503 le
  12 décembre (45 fichiers, −5 326 lignes) ; sa question ouverte :
  `GAOL_USING_SSE3_INSTRUCTIONS`, qu'aucune source ne lit plus.
- **Le namespace `nearest` de `gaol/math/gaol_double_op.h`** [S] : ses 32
  fonctions, qu'aucun fichier n'appelle, retirées dans une pull request à part
  (#501, question 1), avec l'assembleur identique aux numéros des étiquettes
  `.LFB` et `.LFE` près. Ouvert par #504 le 12 décembre : les objets sont
  identiques octet pour octet (GCC 15 et Clang 18). Le mainteneur avait remis
  ce namespace le 15 novembre (`a40879e2`), après son retrait par PY.11 ;
  #504 le dit.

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
  questions ouvertes restent :
  - les durées de `doc/continuous-integration.md` (vers la ligne 500) disent
    encore que, sur l'image du 7 décembre, `brew` compile `coreutils` et
    OpenSSL 4 et que la configuration autotools prend 22 minutes ; depuis
    #502, b14 y prend 16 minutes et b15 8, et la conclusion ne change pas
    (les deux ensemble dépassent les quinze minutes d'un groupe). Corriger
    la phrase dans une autre pull request ? *À décider.*
  - les commentaires de `configure.ac` (lignes 1106-1107) et de l'action
    `macos-universal-autotools` (ligne 40) disent que Homebrew donne
    `gtimeout`, alors qu'il installe `timeout` sans préfixe, que `configure`
    trouve en premier ; rien n'en dépend. Les corriger dans une autre pull
    request ? *À décider.*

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
