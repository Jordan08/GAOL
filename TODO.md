# À faire

Ce qui reste à faire sur GAOL v5 au commit `82002563` de `dev` (la fusion de
#494 le 9 décembre 2026 à 20 h 18 UTC, hors des points ; avant, `f385c691`, la
fusion de #493 à 20 h 03 UTC, hors des points ; avant, `43178590`, la
fusion de #492 à 13 h 31 UTC, hors des points ; avant, `c50bfd35`, la fusion
de #491 à 10 h 39 UTC, hors des points, après celle de #490 à 8 h 14 UTC, dont
les registres viennent de sa session ; avant, `6b501a43`, la fusion de #488 le
8 décembre à 22 h 15 UTC, après celles de #487, #489, #486 et #485) : la tâche
VN, ajoutée le 6 décembre après le nettoyage de `TODO_AFTER.md`
(`TODO_DONE.md` 3.98), ce que #485 à #489 laissent à faire, la part de #491 à
#494 dans la synthèse et la version 5.2.0 (ci-dessous), que #495 et #496,
ouvertes le 9 décembre, proposent.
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
entre eux : chacun est une pull request ou un texte à part, et ne commence que
sur le mot du mainteneur. Les deux derniers préparent des signalements : rien
n'est envoyé à un autre projet sans son accord.

- **VN.1** [S] : le diagnostic de `reverse` sous Rosetta (`TODO_AFTER.md`
  4.8). Sur un point non décidé, le contrôle « atan2_rel_y and atan2_rel_x:
  whether the angle of a sampled point is in c is always decided » de
  `tests/reverse.cpp` écrit aussi ce que `next_double()` rend pour la borne
  inférieure de l'atan2 vu, et le résultat de chaque comparaison
  d'`angle_in()` et du test de l'origine de `sample()` (ligne 1172), refaites,
  pour savoir quelle instruction Rosetta exécute mal ; on relance en
  attendant. Une pull request ; un échec forcé montre le message.
- **VN.2** [S] : `-DGAOL_FMA=OFF` et les paquets pour tout processeur
  (`TODO_AFTER.md` 5.21). Le tableau des réglages de `doc/building.md`
  (lignes 241 et 244), sa phrase de la ligne 396 et le manuel
  (`02_installation.tex`, lignes 238, 1093, 1107 et 1232) disent que
  `-DGAOL_FMA=OFF` seul fait une bibliothèque pour tout processeur : les
  compléter de `-march=x86-64` là où le compilateur vise plus haut par défaut,
  comme la section des paquets de `doc/building.md` (lignes 368 et 369). Une
  pull request `manual*`, qui refait le PDF.
- **VN.3** [S] : la Table 10.7 d'`overlap` dans les textes d'ITF1788
  (`TODO_AFTER.md` 2.6, issue #129). Un paragraphe en anglais, ajouté aux
  textes de #129, sur l'ambiguïté de 10.6.4 : les spécifications de `meets` et
  de `metBy` de la Table 10.7 sont vraies aussi pour un point sur une borne de
  l'autre intervalle ([2] et [1, 2]), que la phrase de 10.6.4 et la colonne
  des bornes excluent ; GAOL suit la phrase (`TODO_DONE.md` 3.22). Relu sur la
  norme avant d'être écrit.
- **VN.4** [M] : le test de la pull request de Boost.Interval (`TODO_AFTER.md`
  2.6, issue #130). Le test que le README de Boost demande (Boost.Test,
  licence BSL : les fonctions de `rounded_transc_opp` contre MPFR, qui échoue
  sans le correctif), et la pull request du correctif, mis prêts dans #130.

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
  #489 (*décidé le 8 décembre*, 3.102).
- **La synthèse de #488, #489, #491, #492, #493 et #494** [S] : le `ChangeLog`,
  `doc/differences.md` (#488 : « The version is 5.0.0 everywhere » dit encore
  que `configure --help` et le résumé de meson donnent l'adresse électronique ;
  #489 : sa puce ; #491 : ses deux puces, GAOL construit pour un x86 32 bits
  sans SSE2 et `-fexcess-precision=standard` plus donné à CORE-MATH sur l'x87 ;
  #492 : ses quatre puces, les refus qui disent quoi utiliser à la place, les
  cibles de Windows refusées dès la configuration, la CI, `/EHsc` pour Visual
  C++ sur ARM 32 bits ; #493 : sa puce, `-fexcess-precision=standard` plus
  donné nulle part, où il ne changeait aucun résultat (la seconde puce de #491
  ne le dit que de l'x87) ; #494 : ses deux puces, `-frounding-math` (ou
  `/fp:strict`) redonné au code qui utilise GAOL sans `GAOL_PRESERVE_ROUNDING`,
  et les contrôles de ce drapeau ; `TODO_DONE.md` 2.3) et le PDF du manuel,
  dont #488, #489, #492 (chapitres 2 et 14) et #494 (chapitres 2, 3, 4, 14 et
  15) changent des chapitres ; #485, #486 et #487
  ne changent rien pour l'utilisateur. Pour #491, aussi le manuel (les
  chapitres 2 à 4 rangent encore l'x87 parmi les refus ; le réglage
  `GAOL_SSE2=OFF` et les avertissements) et, dans `doc/using.md`, la précision
  de l'x87 que GAOL laisse au programme (fausse à 24 bits), #492, qui récrit
  les mêmes paragraphes du chapitre 2, étant fusionnée (*décidé le 9
  décembre*, `TODO_DONE.md` 3.103). Faite dans #495, la pull request de la
  version 5.2.0 (ci-dessous), ouverte le 9 décembre (3.107).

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
  ci-dessus avant elle (*décidé le 9 décembre*, `TODO_DONE.md` 3.106 et 3.107).
  Proposée le 9 décembre, sur la demande du mainteneur, par #495
  (`version-5.2.0` → `dev`) et #496 (`release-5.2.0` → `master`, la même
  branche plus la suppression des cinq notes), à fusionner par lui
  (`process.md` §13). Restent ses questions ouvertes (la couverture, non
  refaite ; les textes qui disent les bornes les plus serrées partout, sans
  réserve pour l'x87 de #491), puis, après la fusion, l'étiquette `v5.2.0`, la
  Release et ses notes ; la session qui travaille sur Codac est à prévenir
  quand `master` aura 5.2.0.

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
