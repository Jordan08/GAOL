# Fait et décidé sur GAOL v5

Tout ce qui est fait sur GAOL v5 et tout ce qui a été décidé, au 3 décembre 2026
(le commit `e25e55b0` de `dev`, la fusion de #454, après celle de #453, hors
des points : les deux dernières remarques faites pendant VK ; avant,
`8f991fb6`, la fusion de #458, hors des points : `is_entire()` par les bits des
bornes avec tous les compilateurs ; avant,
`dae160ae`, la fusion de #451, après celle de #452, hors des points : deux
remarques faites pendant VK ; avant, `d5670fdd`, la fusion de
#449 : VK.2 à VK.10, la tâche VK est faite ; avant, `6e886a0b`, la fusion de
#448 :
VK.1 ; avant,
`7dc5789f`, la fusion de #450, hors des points :
CORE-MATH importé à l'amont `4531625f`, après `75f38b16`, la fusion de #447,
hors des points : `gaol_pown_ll()` seule pour les puissances entières ; avant,
`12a82ac`, la fusion de #446, après celles de #445 et
de #444 : VF.13 et VF.14 ; avant, `4265451`, la fusion de #443, après celles de
#441 et de #440 : VF.10 à VF.12 ; avant, `82c3434`, la fusion de #442, la
synthèse de VE ; avant, `287dd9a`, la fusion de #439, après celle de #438 : les
suites de la tâche VE ; avant, `eb74b32`, la fusion de #433, après celles de
#431 et de #432 : la tâche VE ; avant, `b820c6e`, la fusion de #437, la synthèse
de VD ; avant, `a290939`, la fusion de #434, hors des points, après celles de
#423 à #430 : la tâche VD ; avant, `06216ba`, la fusion de #422, la synthèse de
VA, de VB et de VC ; avant, `339555a`, la fusion directe de `master`, avec
#407 ; avant,
`348cda4`, la fusion de #421, après celles de #416 à #420 : la tâche VC ;
avant, `76ccb63`, la fusion de
#415, hors des points, après celle de #414, la tâche VG, et `a47a146`, la fusion
de #411, après celles de #408 à #410 : la tâche VB ; avant, le commit `f684b1a`,
la fusion de #413, après celle de #412 : la tâche VA ; avant, la version 5.0.2,
publiée : le commit de fusion de #405 dans `master`, celui de l'étiquette
`v5.0.2`, que #406 fait entrer dans `dev` ; le commit `eeb1f1c` de `dev`, la
fusion de #404, après celle de #403, les registres de 5.0.1 ; avant, le commit
de fusion de #402 dans `master`, celui de l'étiquette `v5.0.1`,
après celui de #399, celui de l'étiquette `v5.0.0` ;
`configure-clean`, qui était à `83e2f69`, la fusion de #321, est supprimée le 17
novembre : voir la section 1). Ce fichier est dans `dev` et dans `master`
(depuis #390), non dans les archives des sources. Ce fichier fait foi : l'issue
#177, qui avait le même contenu, n'est plus mise à jour depuis le 28 octobre
(voir 7.8).

Il réunit l'historique de l'ancienne issue #49 (« Suivi du TODO de GAOL v5 »),
ce qui est fait dans l'ancienne issue #142 (« Reste à faire sur GAOL v5 »), dans
l'ancien `TODO.md` et dans `TODO_mistral.md`, avec les réponses du mainteneur
des 22 et 23 octobre. #49 et #142 sont fermées le 24 octobre, `TODO_mistral.md`
est supprimé. Le reste du travail est dans deux autres registres :

- `TODO.md` (issue #179) : ce qu'il reste à faire (les tâches VF, VH à VJ et
  VM ; PJ, la version, est faite le 18 novembre, VA le 27, VB et VC le 28, VD
  et VE le 29, VK le 2 décembre, VG est close le 28 et VL retirée le 2
  décembre) ;
- `TODO_AFTER.md` (issue #178) : ce qui est reporté, après la version, jusqu'à
  une décision ou jusqu'à du matériel.

## Comment lire ce fichier

- Les points ont des lettres (A à Z, puis AA à AP, et ZZ) et des numéros (1 à
  133). Un point réunit ce qui touche le même code ou le même fichier, ou ce
  qu'un ordre impose de faire ensemble, et garde en sous-points les numéros de
  l'ancienne liste, auxquels renvoient les pull requests, les issues, les
  rapports des agents et les commentaires du code : « point Q of TODO.md » dans
  le code renvoie au point Q de la section 4 ci-dessous (le point ZZ, #124, est
  en 2.3 et 3.4).
- Les numéros viennent : de la revue du 2026-09-27,
  [examples/examples.md](examples/examples.md) (« revue n° n » renvoie au numéro
  n de sa section 5), pour les anciens 4 à 30 et 34 à 40 ; de la vérification de
  `VERSION.txt` (41 à 44) ; des corrections, des relectures des pull requests,
  du tri de `TODO_mistral.md` et d'une comparaison de `pown` avec le `pow` de
  CORE-MATH (45 à 76) ; de la relecture de `configure-clean` du 14 octobre (77 à 103)
  ; des décisions du point AA et des mesures de la CI de #124 (104 à 112) ;
  d'une question du mainteneur du 18 octobre (113) ; de la relecture des notes
  et des commentaires des pull requests fermées et de #49 (114 à 127, le 18
  octobre) ; des réponses du mainteneur des 22 et 23 octobre (128 à 133).
- Dans les textes écrits avant le 24 octobre, « `TODO.md` », « cette issue »
  (quand le texte vient de #49) et « #142 » désignent les anciens registres :
  l'ancien `TODO.md`, l'ancienne issue #49 et l'ancienne issue #142, que ce
  fichier remplace en partie.
- « Décidé le 3 octobre » (ou une autre date) marque une décision du mainteneur
  : elle s'applique telle quelle.
- Le classement par rang et par tiers (A à I) de l'ancien #142 n'existe plus :
  un « rang N » cité dans un texte d'avant le 24 octobre désigne cet ancien
  classement. Ce qui reste à faire est classé en tâches dans
  `TODO.md` (VF et VH à VL au 29 novembre).
- Ce qui sert encore des rapports des agents est dans `todo-notes/synthese.md`,
  retiré du dépôt par #387 (`git show 5d07c3a2:todo-notes/synthese.md`), leurs
  originaux au commit `16a2f60` (`todo-notes/`, ceux du 30 septembre dans
  `todo-notes/2026-09-30/`) ; la procédure suivie pour chaque point est dans
  `process.md`.

Sommaire : 1. L'état au 3 décembre ; 2. Les pull requests ; 3. Les décisions,
par date ; 4. Les points faits, par lettre ; 5. Les anciens numéros faits ; 6.
Les questions ouvertes des pull requests, tranchées ; 7. Le travail direct sur
`configure-clean` ; 8. Le ménage fait.

## 1. L'état au 3 décembre 2026

- **Décidé le 3 décembre** (3.75), sur deux questions de la session : la
  synthèse de VK et de VF portera la version 5.1.0, le soname `libgaol.so.5`
  gardé malgré la rupture d'ABI (un programme de 5.0.x qui calcule une
  puissance entière meurt au chargement sur un symbole indéfini, ce que #454
  documente) ; VF.21 se fera par des boucles de test seulement, sans changer
  `strictly_less()` ni `set_strictly_contains()`.
- **#453 et #454 sont fusionnées** (hors des points ; 2.3 et 3.75), les deux
  dernières remarques faites pendant la tâche VK : plus d'avertissement
  d'automake sur les `CXXFLAGS` des tests et des exemples (#453), et
  `doc/building.md` et le manuel disent qu'un programme compilé avec les
  en-têtes de 5.0.0 à 5.0.2 est à recompiler (#454). Fusionnées par le
  mainteneur le 3 décembre à 16 h 42 et 16 h 43 UTC (`697b63a3` et
  `e25e55b0`), après #458, sans que `dev` y ait été fusionnée : la CI de leur
  tête n'échouait qu'avec Clang 14, ce que #458 répare.
- **#458 est fusionnée** (hors des points ; 2.3 et 3.75) : `is_entire()` teste
  les bits des bornes avec tous les compilateurs, et non plus seulement avec
  GCC. La CI de `dev` était rouge depuis la fusion de #451 : avec Clang 14, les
  tests, compilés sans `-frounding-math` depuis #449, levaient « invalid » dans
  un choix de doubles fait sur `is_entire()`. Fusionnée par le mainteneur le 3
  décembre à 16 h 36 UTC (`8f991fb6`).
- **La tâche VH est en cours** (3.77) : ses 29 constats sont décrits dans
  l'annexe 2 de `TODO.md`, que VH croyait muette ; revérifiés le 3 décembre,
  25 tiennent encore, aucun ne touche une borne. Avec deux vus en passant, ils
  deviennent VH.1 à VH.23, en cinq pull requests vers `dev`, et quatre
  corrections des registres, faites par le commit de ces registres.
- **VJ et VM sont revues** (7.90), le 2 décembre au code de `c329cf86`, sur
  deux questions du mainteneur après la tâche VK : tous les points de VJ
  restent ouverts ; VM ne tient plus qu'à `-fno-honor-nans` et
  `-fno-honor-infinities` de Clang, les seules options mesurées qui changent
  encore des résultats des fonctions en ligne (1/[0, 1] rend le vide avec
  Clang 21 et la seconde). L'état, les mesures et les choix sont dans
  `TODO.md`. Le 3 décembre, le mainteneur clôt VJ.2, VJ.5 et VJ.7 sans code et
  décide de seulement documenter VM (3.78) : c'est #464, ouverte. Après sa
  relecture, il décide de refuser aussi les deux options avec Clang 18 et
  plus, dans une pull request à part (VM.2 : 3.79). Au 3 décembre, #455 à
  #457, #459 à #461 et #464 sont ouvertes ; #458, pour la CI de `dev`, rouge
  avec Clang 14 depuis la fusion de #451, est fusionnée à 16 h 36 UTC, puis
  #453 et #454.
- **La tâche VL est retirée** (3.76) : le mainteneur, le 2 décembre, après la
  tâche VK : « supprime VL. On ne le fera pas. »
- **La tâche VK est faite** (3.75) : #448 (VK.1 : les fonctions qui
  arrondissent dans la bibliothèque, et des en-têtes installés justes sans les
  options de GAOL) et #449 (VK.2 à VK.10 : `gaol::gaol`, les deux `gaol.pc` et
  `gaol_dep` ne donnent plus que l'en-tête et la bibliothèque, sauf sur x86 32
  bits), fusionnées par le mainteneur le 2 décembre à 21 h 17 et 21 h 42 UTC
  (`6e886a0b` et `d5670fdd`), puis #452 (`rounding_direction` à `-O0` sur
  i386) et #451 (`is_entire()` sans « invalid » pour un vide avec GCC), deux
  remarques faites pendant la tâche, hors d'elle, à 21 h 46 et 21 h 47 UTC
  (`03b8667` et `dae160ae`), et les deux autres, #453 et #454, le 3 décembre à
  16 h 42 et 16 h 43 UTC (`697b63a3` et `e25e55b0`), après #458, qui répare la
  CI de `dev`, que #449 et #451 ensemble rendaient rouge avec Clang 14. La
  synthèse de VK se fera avec toute la tâche VF.
- **#450 est fusionnée** (hors des points) : le CORE-MATH vendu passe à l'amont
  `4531625f`, avec ses corrections de `pow` (les exposants énormes d'une
  puissance de deux, juste au-dessus de 2^-1075), de `tan` et de `cos` (2.3 et
  3.74).
- **#447 est fusionnée** (hors des points) : `gaol_pown_ll()` seule pour les
  puissances entières, `gaol_pown()` et `gaol_uipow()` fusionnées dedans (2.3).
- **VF.13 et VF.14 sont faits** (3.73) : #444 (VF.13 : les étapes « The
  examples » d'autotools et de meson échouent si aucun exemple n'a tourné) et
  #446 (VF.14 : les puissances entières négatives du chemin AVX-512 ne lèvent
  plus « inexact »), et, hors des points, #445 (quatre essais de `choco install`
  pour MinGW-w64), fusionnées par le mainteneur le 30 novembre de 8 h 32 à 8 h
  46 UTC (`6aae4bc`, `12a82ac` et `f803ffe`). Leur synthèse se fera avec toute
  la tâche VF.
- **VF.10, VF.11 et VF.12 sont faits** (3.72) : #440 (VF.10 : les options de la
  base dans la clé du cache de `performance.yml`), #441 (VF.12 : la liste des
  machines que l'audit des trois builds contrôle) et #443 (VF.11 : la cause de
  la lenteur de `numbers` sous couverture, et ses produits par pointeurs),
  fusionnées par le mainteneur le 29 novembre de 21 h 46 à 22 h 12 UTC
  (`e70c467`, `a3ff027` et `4265451`). Leur synthèse se fera avec toute la tâche
  VF (3.72).
- **La tâche VE est faite** (3.71) : #431 (VE.1 : l'exemple 13 dit juste la
  direction d'arrondi avec le chemin AVX-512), #432 (VE.2 : les facteurs des
  exemples 03 et 12 prouvés par intervalles) et #433 (VE.3 : l'exemple 16
  calcule le programme du manuel avec ses entiers), fusionnées par le mainteneur
  le 29 novembre de 15 h 31 à 15 h 33 UTC (`d2483fd`, `011d757` et `eb74b32`),
  après #435 (les jobs en `-Werror` et `/WX` exécutent les exemples, `1bf7089`,
  13 h 03) et #436 (la direction laissée par les puissances de l'ensemble vide
  et la portée du noyau AVX-512, `1bdc2b0`, 13 h 50), de la même session, et
  avant #438 (les exemples avec la direction préservée, dans la CI, `360ec47`)
  et #439 (la portée du noyau AVX-512 dans les autres textes, `287dd9a`), à 18 h
  25 UTC. Leur synthèse, seule, est faite par #442 (2.3 et 3.71), fusionnée à 19
  h 44 UTC (`82c3434`).
- **La tâche VD est faite** (3.70) : #423 (VD.1 : le chemin AVX-512 de GCC et de
  Clang sous Intel SDE), #424 (VD.2 : la couverture compte une fois chaque
  ligne, gcovr 7.2), #425 (VD.5 : les versions des paquets dans la clé du cache
  de `performance.yml`), #426 (VD.6 : les chemins de `manual.yml`), #427 (VD.7 :
  `VERSION.txt` dans le job des archives), #428 (VD.8 : le contrôle `/MD` de la
  Release), #429 (VD.3 : les sanitizers LLVM de macOS gardent la libc++ de
  macOS) et #430 (VD.4 : l'audit des trois builds sur Cygwin), fusionnées par le
  mainteneur le 29 novembre de 13 h 06 à 13 h 53 UTC (`bf396e3`, `4a4d964`,
  `bce1e66`, `373bf01`, `8790305`, `c88f35d`, `dbe409e` et `8c1b21e`), avec #434
  (hors des points : 600 s pour `numbers` sous couverture, `a290939`). Leur
  synthèse est faite par #437 (2.3 et 3.70), fusionnée à 15 h 28 UTC
  (`b820c6e`).
- **La tâche VC est faite** (3.68) : #416 (VC.1 : les racines n-ièmes au hasard
  à 2 doubles des bornes), #417 (VC.2 : les bornes exactes de `elementary`),
  #418 (VC.3 : les commentaires sur `GAOL_SOFT_FMA`), #419 (VC.4 : les
  sous-normaux des tirages au hasard), #420 (VC.5 : `TEST_PEQ` retiré) et #421
  (VC.6 : l'expression vide), fusionnées par le mainteneur le 28 novembre de 20
  h 33 à 20 h 40 UTC (`e8c09eb`, `6ffcdb4`, `dbb0f85`, `ed93f5b`, `b0e4238` et
  `348cda4`) ; la CI de `dev` à `348cda4`, où VA, VB, VC et VG sont réunies, est
  au vert (cinq workflows, 60 jobs) ; la synthèse de VA, de VB et de VC est
  faite par #422 (2.3 et 3.69), fusionnée à 22 h 12 UTC.
- **La tâche VB est faite** (3.67) : #408 (VB.1 : `gaol::gaol` ne donne
  `-mno-daz-ftz` à GCC 13 et plus que pour x86), #409 (VB.2 :
  `-DCMAKE_BUILD_TYPE=debug` est le build Debug), #410 (VB.3 : l'archive de
  CMake écarte ce que les `.gitignore` ignorent) et #411 (VB.4 : les en-têtes du
  système hors de `gaol_core`, le chemin AVX-512 sans FMA dans la CI),
  fusionnées par le mainteneur le 28 novembre de 20 h 21 à 20 h 26 UTC
  (`ff35393`, `4a2c8fb`, `c9e8c19` et `a47a146`) ; sa synthèse est faite par
  #422.
- **La tâche VG est close** (3.66) : #414, fusionnée par le mainteneur le 28
  novembre à 20 h 31 UTC (`4864869`), retirait les crédits du CMake d'IBEX ; son
  dernier commit, du mainteneur (`89988a01`, « relecture et corrections »), les
  remet, et c'est sa décision : ils restent. #415 (hors des points : l'index du
  manuel construit dans un répertoire neuf n'est plus en retard d'un passage)
  est fusionnée à 20 h 32 UTC (`76ccb63`).
- **La tâche VA est faite** (3.65) : #412 (VA.1 : `pow_rel()` et `powRev1()` ne
  lèvent plus `FE_OVERFLOW` pour un résultat fini ou vide) et #413 (VA.2 :
  `exact_string()` écrit une borne nulle `0x0p+0` quel que soit son signe),
  fusionnées par le mainteneur le 27 novembre à 6 h 45 et 7 h 08 UTC (`f89e6e1`
  et `f684b1a`) ; sa synthèse (`doc/differences.md`, le `ChangeLog`, le PDF du
  manuel) est faite par #422.
- **La version 5.0.2 est publiée.** #405 (`release-5.0.2`, de `dev` vers
  `master`, 2.3 et 3.64) : `dev` à `13f2705` avec `VERSION.txt` et `configure` à
  5.0.2, l'entrée du `ChangeLog`, le PDF du manuel refait et ces registres,
  fusionnée par le mainteneur le 24 novembre à 9 h 21 UTC (`c4438d9`) ; la CI de
  `master` sur ce commit au vert (six workflows, 61 contrôles), la session y a
  posé l'étiquette annotée `v5.0.2` à 9 h 57 UTC, et `release.yml` (run
  45370113656, ses cinq jobs réussis) a publié la Release « GAOL 5.0.2 » à 10 h
  02 UTC avec `libgaol-dev_5.0.2_amd64.deb`, `gaol-5.0.2-macos-arm64.pkg` et
  `gaol-5.0.2-windows-x64.exe` (7.69). #406 a fait entrer `master` dans `dev`
  (`bc25407`, 10 h 20 UTC).
- **`master`**, GAOL 4.3.2 jusqu'au 17 novembre, est au commit `61f0597` (la
  fusion de #407, `AUTHORS`, du mainteneur, le 26 novembre à 7 h 50 UTC), après
  le commit de fusion de #405 (`c4438d9`, le 24 novembre à 9 h 21 UTC : `dev`
  avec la version 5.0.2), celui de l'étiquette `v5.0.2`. Avant, il était au
  commit de fusion de #402
  (`dc16487`, le 23 novembre à 12 h 49 UTC : `dev` avec la version 5.0.1), celui
  de l'étiquette `v5.0.1` (3.62), et avant au commit de fusion de #399 (les
  corrections de la relecture complète des 19 et 20 novembre), celui de
  l'étiquette `v5.0.0` (3.61), et avant au commit
  `e733f87` (la fusion de #398 le 19 novembre à 22 h 10 UTC, par la
  session sur le mot du mainteneur : les textes du `.deb` corrigés, 3.60), et
  avant au commit `f4b691d` (la
  fusion de #397 le 19 novembre à 20 h 22 UTC : le `.deb` et le `.exe` avec FMA, le
  `.pkg` pour macOS 15 et plus), et avant au commit `a3428f2` (la fusion de #391 le 19 novembre à 16 h 11
  UTC : les registres de la version, de `dev` dans `master`, 3.57), et avant au
  commit `313ef2d` (la fusion de #390 le 17 novembre à 22 h 20 UTC : `dev`, à
  `c38417e`, y entre, 2 338 commits et 980 fichiers ; l'arbre de `master` est
  celui de `dev`).
- **`dev`**, la base du développement depuis le 13 novembre (3.38), est au
  commit `e25e55b0` (la fusion de #454 le 3 décembre à 16 h 43 UTC, hors des
  points ; 3.75), après celle de #453 à 16 h 42 (`697b63a3`, hors des points),
  les registres `a9a3e711`, `8f991fb6` (la fusion de #458 à 16 h 36 UTC, hors
  des points), les registres `c329cf86`, `ab6ff7ba`, `75abaac8` et
  `ab4b5639`, `dae160ae` (la fusion de #451 le 2 décembre à 21 h 47 UTC, hors
  des points), après celle de #452 à 21 h 46 (`03b8667`, hors des points),
  `d5670fdd` (la fusion de #449 à 21 h 42 UTC, VK.2 à VK.10 ; 3.75), les
  registres `7264c02`, `6e886a0b` (la fusion de #448
  à 21 h 17 UTC, VK.1), les registres `eda276a` et `b93a76c`, `7dc5789f` (la
  fusion de
  #450 le 1er décembre à 11 h 42 UTC, hors des points ; 3.74), après `75f38b16`
  (la fusion de #447 le 30 novembre, hors des
  points) et les registres `9711dc7` et `25d967b`, `12a82ac` (la fusion de #446
  le 30 novembre à 8 h 46 UTC, VF.14), après
  celles de #445 à 8 h 45 (`f803ffe`, hors des points) et de #444 à 8 h 32
  (`6aae4bc`, VF.13 ; 3.73), les registres `369bd88`, `a424b0c`, `a2ae663` et
  `9863034`, `4265451` (la fusion de #443 le 29 novembre à 22 h 12 UTC, VF.11),
  après celles de #441 à 21 h 52 (`a3ff027`, VF.12) et de #440 à 21 h 46
  (`e70c467`, VF.10 ; 3.72), les registres `7e98280`, `82c3434` (la fusion de
  #442 à 19 h 44 UTC, la synthèse de VE), les registres `23883a4`, `287dd9a` (la
  fusion de #439 à 18 h 25
  UTC) et celle de #438 (`360ec47`, 18 h 25 aussi ; les suites de VE, 3.71), les
  registres
  `5368c45` et `eb74b32` (la fusion de #433 à 15 h 33 UTC, VE.3), après
  celles de #432 et de #431 (VE.2 et VE.1, 3.71), de 15 h 31 à 15 h 32 UTC, les
  registres `f8bdace` et `b820c6e` (la fusion de #437 à 15 h 28 UTC, la synthèse
  de VD), après `cfef1be` (les registres), `a2bbf77` (la fusion d'un commit du
  mainteneur, `e6b58d1`, 7.77) et `a290939` (la fusion de #434 à 13 h 53 UTC,
  hors des points), après celles de #423 à #430 (VD, 3.70), de 13 h 06 à 13 h 53
  UTC, et de #435 et #436 (VE), à 13 h 03 et à 13 h 50. Avant, il était au
  commit `06216ba` (la fusion de #422 le 28 novembre à 22 h 12 UTC), après
  `339555a`
  (la fusion directe de `master`, avec #407, `AUTHORS`, le 28
  novembre, sur la réponse du mainteneur : 3.69), après `348cda4` (la fusion de
  #421 le 28 novembre à 20 h 40 UTC, la dernière de celles de #416 à #421, VC,
  3.68), suivi des registres de VB (`f235ce9`), après `d993213` (les registres
  de VG),
  `76ccb63` (la fusion de #415 à 20 h 32 UTC, hors des points), `4864869` (la
  fusion de #414 à 20 h 31 UTC, VG, 3.66) et celles de #408 à #411 (VB, 3.67),
  de 20 h 21 à 20 h 26 UTC (`a47a146`). Avant, il était au commit `f684b1a` (la
  fusion de #413 le 27 novembre à 7 h 08 UTC, VA.2), après `f89e6e1` (la fusion
  de #412 à 6 h 45 UTC, VA.1), `cf27dff` (les tâches VK et VL de `TODO.md`, le
  26 novembre, 3.65) et `e226d87` (les registres de #406). Avant, il était au
  commit `bc25407` (la fusion de #406 le 24 novembre à 10 h 20 UTC : `master`,
  la version 5.0.2 publiée, et ses registres), après `13f2705` (les registres de
  #404, 7.67). Avant, il était au
  commit `eeb1f1c` (la fusion de #404 le 24 novembre à 7 h 48 UTC, hors des
  points : GCC 9.3 et 10.2 pour aarch64, qui s'arrêtaient sur une erreur
  interne, et Debian 11 arm64 dans la CI, 3.63), après `ba4028f` (la fusion de
  #403 à 7 h 46 UTC : les registres de 5.0.1, qui fait entrer `master` dans
  `dev` ; `VERSION.txt` y vaut 5.0.1, 7.66). Avant, il était au commit `37cd7c6`
  (la fusion de #401 le 23 novembre à 11 h 22 UTC : l'issue #400, 3.62), après
  `a281719` (le commit de fusion de #399, que `dev` a reçu de `master` le 20
  novembre : même arbre), et avant au commit `56201f1` (la couverture refaite,
  97,6 % des 8 077 lignes de `gaol/`,
  7.62), après `0173d0a` (la fusion de `master` dans `dev` par le mainteneur le
  19 novembre à 11 h 57 UTC, qui n'apporte que `313ef2d` : `dev` n'a ni
  `a3428f2` (#391), ni `f4b691d` (#397), ni `e733f87` (#398), 3.60) et `fd1194f`
  (le PDF du manuel refait, 395 pages, et les registres de #396, 7.61), et avant
  au commit `a30f7dd` (la fusion de #396 le 19 novembre à 11 h 25 UTC, hors des
  points : les sources du manuel pour #392 et #393 (3.59), après les registres
  de #393, `f72b7d3`, `3df7f08` et `8d04887` (7.60)), et avant au commit
  `53db490` (la fusion de #393 le 19 novembre à 9 h 58 UTC, hors des
  points : `gaol_fma()`, le `fma()` calculé avec des entiers pour les mingw-w64
  avant 12 et Cygwin sans FMA, `gaol_fma_upward()` et ses trois chemins rapides,
  `gaol_fma()` exporté dans `gaol` et `gaol_ieee1788` (3.59), après la fusion de
  #395 le 18 novembre à 14 h 48 UTC, `c365e68` (hors des points :
  `performance.yml` pour les seules pull requests vers `dev`, 2.3), et les
  registres de #392, `137c990` (7.59)), et avant au commit `cb2474b` (la fusion
  de #392 le 18 novembre à 11 h 56 UTC, hors des
  points : les mingw-w64 dont le `fma()` et le `round()` sont ceux de leur
  bibliothèque sont acceptés avec `-mfma` (3.58), après les registres de PJ
  écrits d'avance, `2166289` (7.58)), et avant au commit `fc8b9ac` (la fusion
  de #388 le 17 novembre à 21 h 21 UTC, PJ.3 : le
  tableau de couverture du manuel et son PDF, après les registres de #387,
  `9665f49` (7.54)), et avant au commit `8a308a7` (la fusion de #387 le 17
  novembre à 20 h 25 UTC, PJ.8 : les
  traces de `configure-clean` et le dossier `todo-notes/`, après les commits
  directs du manuel et de la couverture, `c46a6a2` à `5d07c3a` (7.53), et les
  registres de #386, `608af36` (7.52)), et avant au commit `e30d8bd` (la fusion
  de #386 le 17 novembre à 12 h 12 UTC, hors des
  points : les expressions sortent de `gaol` et de `gaol_ieee1788`, après les
  registres de #385, `c7f79f3` (7.51)), et avant au commit `a6189a0` (la fusion
  de #385 le 17 novembre à 10 h 00 UTC, hors des
  points : la suppression d'`expr_visitor`, après les registres de
  `configure-clean`, `819e25d` (7.50)), et avant au commit `67f7073` (la fusion
  de #383 le 17 novembre à 8 h 48 UTC, la couverture
  et le PDF de PJ, après celle de #382 à 8 h 31 UTC, la tâche PH, et les
  registres de leur préparation, `74409aa` (7.48)), et avant au commit `9a2a88b`
  (la fusion de #381 le 16 novembre à 22 h 09 UTC, après celle
  de #380 à 22 h 07 UTC, les deux pull requests de la tâche PZ, après les
  registres de la tâche PX, `3d0616e` (7.45)), et avant au commit `9e36147` (la
  fusion de #379 le 16 novembre à 20 h 39 UTC, la dernière pull request de la
  tâche PX, après les registres de la tâche PY, `1307cf9` (7.44)), et avant au
  commit `41fa78a` (la fusion de #378 le 16 novembre à 17 h 45 UTC, la dernière
  pull request de la tâche PY, après les registres de la tâche PX, `9e257be`
  (7.43), et ceux de PY.12, `7205e5c` (7.42), qui suivent la fusion de #377 à 7
  h 23 UTC, `a42d016`, la dernière des trois pull requests de PY.12, #375 à
  #377, fusionnées de 7 h 19 à 7 h 23 UTC (2.3, 3.44, 4 et 7.42), après la
  fusion de #353 à 7 h 16 UTC, `14f93d3`, la dernière des six pull requests de
  la tâche PX, #351 à #355 et #372, fusionnées de 13 h 27 à 22 h 15 UTC le 15
  novembre et à 7 h 16 UTC le 16 (2.3, 3.45, 4 et 7.43), et les registres de la
  tâche PY, `1bfca77` (7.41), qui suivent la fusion de #368 le 15 novembre à 21
  h 58 UTC, `1efa1c4`, la dernière des quatorze pull requests de la tâche PY,
  #356 à #368 et #370, fusionnées de 13 h 31 à 21 h 58 UTC (2.3, 3.43, 4 et
  7.41), après la fusion de #352 à 13 h 29 UTC, `1f901d9`, PX.2, et les
  registres de la tâche PW, `40c328a` (7.40), qui suivent la fusion de #349 le
  14 novembre à 22 h 18 UTC, `ebf2efd`, la dernière des treize pull requests de
  la tâche PW, #337 à #349, fusionnées de 21 h 01 à 22 h 18 UTC (2.3, 3.42 et
  7.40), après les registres de #336, `8780a1c` (7.39), et la fusion de #336 à
  18 h 28 UTC, `89cd896`, hors des points : la CI regroupée, après les registres
  de la tâche PV, `e3acf0a` (7.38), et la fusion de #335 à 14 h 53 UTC,
  `773d6a1`, la tâche PV, après les registres de la tâche PU, `079687e` (7.37),
  qui suivent la fusion de #334 le 13 novembre à 22 h 09 UTC, `998e61c`, la
  dernière des douze pull requests de la tâche PU, #323 à #334, fusionnées
  depuis 16 h 43 UTC après les registres de ses décisions, `07dca51` (7.36), et
  ceux de #319, #321 et #322, `03f3783` (7.35), eux-mêmes après la fusion de
  #322 à 10 h 53 UTC, `f7046b9`, les registres de la relecture, `5d047c0` et
  `474a7c6` (7.34), et la fusion de #319 à 10 h 17 UTC, `45efbd1`) ; elle a
  les notes de travail, comme `master` depuis #390. **`configure-clean`**, la
  branche des versions, est supprimée le 17 novembre (3.50) : elle était au
  commit `83e2f69` (la fusion de #321 à 10 h 52 UTC, qui en retire les notes).
  Les deux partent de `9d59e0c` (7.33), après `f006421` (la fusion de #318 le 12
  novembre à 19 h 56 UTC, après celle de #317 à 17 h 31 UTC (`9cd5113`), après
  celle de #316 à 15 h 30 UTC (`1afb90a`), après celle de #315 à 15 h 20 UTC
  (`df680fe`), le commit direct `7745279` (7.30), la fusion de #314 à 12 h 42
  UTC (`2b5e4f9`), celle de #313 à 12 h 31 UTC (`7949b41`), le commit direct
  `7528253` (3.33), la fusion de #312 à 7 h 53 UTC (`269c12e`), le commit direct
  `f27c6c2` (3.32), celle de #309 le 11 novembre à 22 h 16 UTC, le commit direct
  `be73e24` (8.1), et celles de #311 à 21 h 36 UTC (`d326846`), de #310 à 21 h
  08 UTC (`d8c2699`), de #308 à 21 h 05 UTC (`13582c3`), de #307 le 10 novembre
  à 21 h 04 UTC (`6ef18d7`) et de #306 à 17 h 55 UTC (`99229cc`), de #305 à 8 h
  52 UTC (`39ce501`), de #302 le 9 novembre à 22 h 03 UTC, de #301 à 23 h 09, de
  #300 à 21 h 38, de #298 à 20 h 44 et de #299 à 20 h 31 le 8, et de #297
  (`5392bbc`) à 19 h 38 UTC, qui suit celles de #295 et de #296 et le commit
  direct `634e3e1` du 8 novembre, 7.21, qui suit la fusion de #294 le 7 novembre
  à 21 h 17 UTC, elle-même après celles de #217 le 28 octobre, de #218, #219,
  #222, #223 et #225 le matin du 29, de #220, #224 et #227 à #231 de 18 h 04 à
  18 h 19 UTC, de #232, #234 et #235 de 19 h 55 à 19 h 57, de #236 à 23 h 42, de
  #237 et #238 le 30 octobre à 11 h 04, de #245, #242 et #249 de 19 h 57 à 20 h
  07, de #263 à #274 de 20 h 24 à 20 h 40, de #275 à 21 h 10, de #262, #250,
  #239 et #248 de 21 h 13 à 21 h 32, de #276 à 21 h 37, de #279 le 31 octobre à
  9 h 32, de #280 le 2 novembre à 19 h 36, de #282 le 3 novembre à 11 h 38, de
  #283 et de #284 à 11 h 40 et 11 h 41 et de #281 à 16 h 51, de #285 le 4
  novembre à 8 h 22, de la branche `std-exceptions` (`221c8d4`), de #287 à 19 h
  12, de #288 à 19 h 19, puis, le 5 novembre, de #289 à 9 h 02, de #290 à 9 h
  32, de #291 à 9 h 56, de #293 à 10 h 02 et de #292 à 10 h 08 (`130acea`) ;
  l'import de CORE-MATH `0b2ae6d1` est du 27 octobre, voir 7.6 à 7.10). Les pull
  requests des corrections vont vers `dev`, la base du développement depuis le
  13 novembre (3.38) ; `master` (GAOL 4.3.2, plus deux commits de
  `.claude/CLAUDE.md` et leur retrait par la pull request #384, fusionnée le 17
  novembre à 9 h 42 UTC) n'a bougé qu'à la version, le 17 novembre à 22 h 20
  UTC, par #390 (point Y : `dev` → `master`, *décidé le 12 novembre* pour
  `configure-clean`, le 17 pour `dev` : 3.50 ; `MATH-CORE` est supprimée :
  3.32). Au 3 décembre, #458, #453 et #454 (hors des points ; 2.3 et 3.75) sont
  fusionnées, et #455 à #457 et #459 à #461 sont ouvertes. Au 2 décembre, #448
  et #449 (VK ; 2.3 et 3.75) et #451 et #452 (hors des points, 2.3 et 3.75)
  étaient
  fusionnées, aucune n'étant ouverte. Au 1er
  décembre, #450 (hors
  des points ; 2.3 et 3.74) était fusionnée, et #448 et #449 ouvertes. Au 30
  novembre, #444 à #446 (VF.13, VF.14 et,
  hors des points, #445 ; 2.3 et 3.73) et #447 étaient fusionnées, aucune
  n'étant ouverte.
  Au 29, #423 à #430 (VD, 2.3 et 3.70), #434 (hors des points),
  #437 (la synthèse de VD), #431 à #433 (VE, 2.3 et 3.71), #435, #436, #438 et
  #439 (les suites de VE), #442 (la synthèse de VE) et #440, #441 et #443
  (VF.10, VF.12 et VF.11, 2.3 et 3.72) étaient fusionnées, aucune n'étant
  ouverte. Au 28,
  #414 et #415 (VG et l'index du manuel, 2.3 et 3.66), #408 à #411 (VB, 2.3 et
  3.67), #416 à #421 (VC, 2.3 et 3.68) et #422 (la synthèse, 2.3 et 3.69)
  étaient fusionnées, comme, le 27 novembre, #412 et #413 (VA, 2.3 et 3.65) :
  aucune n'était ouverte ; avant, aucune n'était ouverte : #373
  (hors des points : le diagnostic du contrôle de `pow(x, [2])` de
  `tests/arithmetic.cpp`) est dans
  `dev` par le commit de fusion `cc81735`, que GitHub a fait le 15 novembre à 22
  h 50 UTC sans marquer la pull request fusionnée, et le mainteneur l'a fermée
  le 16 à 7 h 15 UTC (2.4) ; #351 à #355 et #372 (la tâche PX) sont fusionnées,
  leurs registres faits (2.3, 3.45 et 7.43), puis #379 (le reste de PX.3) à 20 h
  39 UTC (2.3, 3.46 et 7.45), puis #380 et #381 (la tâche PZ) à 22 h 07 et 22 h
  09 UTC (2.3, 3.47 et 7.46), puis #382 (la tâche PH) et #383 (la couverture de
  PJ) le 17 novembre à 8 h 31 et 8 h 48 UTC (2.3, 3.49 et 7.49), alors que ceux
  de #350 (une suite de PW.6, fusionnée le 15 novembre à 7 h 37 UTC) ne le sont
  pas. Le mainteneur a fusionné #165 à #167,
  #169 à #174, #176 et #180 à #184 les 23 et 24 octobre, et #186 à #194, #196 et
  #197 le 25 octobre, #199, #200 et #201 le 26 octobre, #202 à #205 le 27, #206
  à #210, #212, #213, #215 et #216 le 28 (#216, hors des points : le tableau des
  lignes longues sur ARM 64 bits, à la fin de `performance.md`), #217 le 28 à 23
  h 19 UTC, #218, #219, #222, #223 et #225 le 29 au matin, #220, #224 et #227 à
  #231 le 29 de 18 h 04 à 18 h 19, #232, #234 et #235 le 29 de 19 h 55 à 19 h
  57, #236 le 29 à 23 h 42, #237 et #238 le 30 à 11 h 04, #245, #242 et #249 le
  30 de 19 h 57 à 20 h 07, #263 à #274 (les textes de la version) le 30 de 20 h
  24 à 20 h 40, #275 à 21 h 10, #262, #250, #239 et #248 de 21 h 13 à 21 h 32 et
  #276 (macOS 27 à la place de macOS 14) à 21 h 37 ; #279 a été fusionnée le 31
  à 9 h 32 par la session, sur la demande explicite du mainteneur ; #280 (les
  restes de la tâche PI) l'a été le 2 novembre à 19 h 36 par le mainteneur,
  puis, le 3 novembre, #282 (`HOUSE_RULES.md` : les outils de la machine sont
  dans `process.md` §6.1, hors des points) à 11 h 38, #283 (les en-têtes de
  CORE-MATH dans `gaol/math/`, `3rd/math-core` réduit à binary64) et #284 (les
  opérateurs de `gaol_ieee1788`) à 11 h 40 et 11 h 41 (2.3 et 3.14), et #281
  (les cas des tests d'IBEX et de Codac, hors des points) à 16 h 51, toutes par
  le mainteneur, puis, le 4 novembre, #285 (hors des points : les exceptions de
  la bibliothèque standard, la tâche PL) à 8 h 22, par le mainteneur ; ses
  suites sont fusionnées sans pull request (`221c8d4`, 3.15 et 7.14), puis #287
  (hors des points : `pownRev` pour p ≤ 0 par `nth_root_rel`) à 19 h 12 (2.3 et
  3.16), puis #288 (hors des points : `compoundm1` de la norme IEEE 1788-2015,
  Table 10.5, les bornes les plus serrées, en entiers) à 19 h 19 (2.3 et 3.18),
  puis, le 5 novembre, #289 (hors des points : la synthèse de #283 à #288, avec
  le PDF du manuel) à 9 h 02, #290 (hors des points : `overlap` d'IEEE
  1788-2015) à 9 h 32, #291 (hors des points : la tâche PN, `TODO_fin.md`,
  supprimé le 8 novembre (3.25), et `STEP.md`) à 9 h 56 et #293 (hors des points
  : `d * x` calculé comme `x * d`) à 10 h 02 UTC, et #292 (hors des points : les
  boucles de relations de la tâche PK dans `rounding_direction`) à 10 h 08 UTC
  (2.3, 3.17 et 3.21), puis, le 7 novembre, #294 (hors des points : le manuel de
  GAOL v5 dans le style de la thèse du mainteneur, avec son PDF et les
  corrections de `doc/` qu'il a trouvées) à 21 h 17 UTC (2.3 et 3.23), puis, le
  8 novembre, #295 (PS.2 : le texte de `doc/simd.md` et du manuel sur les
  puissances entières de NEON, avec le PDF) à 17 h 21 UTC, #296 (la suite de la
  tâche PM : le cas (b) documenté) à 17 h 29 et #297 (la tâche PS) à 19 h 38 UTC
  (2.3, 3.25, 3.26 et 3.27), puis, le 9 novembre, #302 (la tâche PP : le cas N1
  M de `div_rel()` en SSE2) à 22 h 03 UTC et, le 10, #305 (hors des points : six
  `friend` de `interval` retirés) à 8 h 52 UTC et #306 (hors des points :
  `gaol_interval_core.h` allégé, ses aides dans `gaol_interval_detail.h`) à 17 h
  55 UTC et #307 (hors des points : les en-têtes de tous les fichiers sur un
  même modèle) à 21 h 04 UTC (2.3, 3.28, 3.29 et 7.25 à 7.27), puis, le 11
  novembre, #308 (hors des points : `gaol_interval_core.cpp` découpé par
  domaine) à 21 h 05 UTC, #310 (du mainteneur : `.gitignore`, et l'en-tête
  `<stdint>`, qui n'existe pas) à 21 h 08, #311 (hors des points : `<cstdint>`)
  à 21 h 36 et #309 (hors des points : `make dist` dans les trois builds, le
  workflow Release des paquets) à 22 h 16 UTC (2.3, 3.30, 3.31 et 7.28), puis,
  le 12 novembre, #312 (hors des points : la CI sans `MATH-CORE`, `numbers` à
  600 et à 900 s dans deux jobs de macOS avec les sanitizers,
  `compile_commands.json` hors de l'archive de CMake) à 7 h 53 UTC, par la
  session, sur la demande explicite du mainteneur (2.3, 3.32 et 7.29), puis #313
  (hors des points : les textes qui citent macOS 14 et un commentaire de
  `CMakeLists.txt`) à 12 h 31 UTC et #314 (hors des points : les textes de #279
  à #312 dans `doc/differences.md` et le `ChangeLog`, trois passages du manuel
  avec son PDF) à 12 h 42 UTC, par le mainteneur (2.3, 3.33 et 7.30), puis #315
  (PJ.1 : le rapport de couverture, 95,1 %) à 15 h 20 UTC et #316 (PJ.2 : les
  temps remesurés, le manuel et son PDF) à 15 h 30 UTC, puis #317 (la suite de
  #316 : le tableau de Visual C++ et de clang-cl, `x.midpoint()`) à 17 h 31 UTC,
  puis #318 (PJ.7 : les restes de la synthèse de #283 à #288, quatre entrées de
  CI au `ChangeLog`) à 19 h 56 UTC, par le mainteneur, avant la fin de leur CI
  (2.3, 3.34, 3.35, 7.31 et 7.32). Le 13 novembre, il a fusionné #319 et #322
  dans `dev` et #321 dans `configure-clean` (2.3, 3.38 et 7.35), puis les douze
  pull requests de la tâche PU, #323 à #334, de 16 h 43 à 22 h 09 UTC (2.3,
  3.39, 4 et 7.37), puis, le 14 novembre, #335, la tâche PV, à 14 h 53 UTC (2.3,
  3.40, 4 et 7.38) et #336 (hors des points : les jobs de la CI regroupés, 207
  en 59, et la correction de `x += d` avec `-flto`) à 18 h 28 UTC (2.3, 3.41 et
  7.39), puis, le même soir, les treize pull requests de la tâche PW, #337 à
  #349, de 21 h 01 à 22 h 18 UTC (2.3, 3.42, 4 et 7.40), puis, le 15 novembre,
  les quatorze pull requests de la tâche PY, #356 à #368 et #370, de 13 h 31 à
  21 h 58 UTC (2.3, 2.4, 3.43, 4 et 7.41), puis, le 16 novembre, #375 à #377, le
  reste de PY.12, de 7 h 19 à 7 h 23 UTC, et #378, les boucles de `tests/`, à 17
  h 45 UTC (2.3, 3.44, 4, 7.42 et 7.44), puis, les 15 et 16 novembre, les six
  pull requests de la tâche PX, #351 à #355 et #372, de 13 h 27 UTC le 15 à 7 h
  16 UTC le 16 (2.3, 3.45, 4 et 7.43), puis #379 (le reste de PX.3 : les bornes
  qui sont des doubles et les derniers `TEST_EQ`) le 16 novembre à 20 h 39 UTC
  (2.3, 3.46, 4 et 7.45), puis #380 (la tâche PZ : le manuel,
  `doc/differences.md` et le PDF) à 22 h 07 UTC et #381 (le `ChangeLog` de PZ.5)
  à 22 h 09 UTC, par le mainteneur, avant la fin de leur CI (2.3, 3.47, 4 et
  7.46), puis #382 (la tâche PH : trois commentaires de GAOL, `3rd/README.md`,
  `doc/compare/`) à 8 h 31 UTC et #383 (PJ : la couverture du 17 novembre, le
  manuel et son PDF) à 8 h 48 UTC, par le mainteneur, la CI de leurs têtes au
  vert (2.3, 3.49, 4 et 7.49). #168, #195, #211, #214, #221, #226, #233, #369 et
  #373 (dont le contenu
  est dans `dev` : 2.4) sont fermées sans fusion, et, du 30 et du 31 octobre,
  #240, #241, #243, #244, #246, #247, #251 à #261, #277 et #278, puis #286, le «
  Revert » de #285 fermé onze secondes après son ouverture (2.4). Les tâches PA,
  PB, PC, PD, PE, PF, PG, PH, PI, PL, PP, PS, PU, PV, PW, PX, PY, PZ et VA à VE
  sont faites, VG est close (3.66)
  (PE : #200 et #204 pour le 95, #201 pour le 92, #205 pour le 3, #202 pour le
  4, #204 pour le 5, #203 pour le 6 ; PF : #206 pour le reste du 108, #209 pour
  le 109, #210 et #215 pour écrire seulement si ça change, #208 pour
  l'alignement de la pile 32 bits, #207 pour le contrôle de l'assembleur de
  x86-64 ; PG : la division du chemin AVX-512, le 106 a : #191 à #194 ; puis
  #217 pour le seuil de la liste, #218 pour `set_rounding()`, #219 pour le noyau
  de `pown` de NEON, #222 et #224 pour `nth_root(x, -2)` et `sqrt()`, #223, #227
  et #228 pour le contrôle de l'assembleur avec GCC, #225 pour le quotient NEON,
  #220 pour la ligne `x / d`, #229 pour la grille de `diffarith`, #230, #232,
  #234 et #235 pour les écarts de GCC avec Clang, #231 pour les masques
  d'exceptions de `pow_rel()`, #236 pour `max(x, y)` et `min(x, y)`, #237 et
  #238 pour le banc, #242 et #245 pour `inverse()` de NEON et son test, #248,
  #249 et #250 pour `interval(l, r)`, `x * y` et `x op= d` de NEON, #239 pour
  `max` et `min` de NEON raccourcis, #262 pour le bruit de placement de Visual
  C++ arm64, #279 pour `x <= y` ; PI : #263 à #274 pour la synthèse de
  `doc/differences.md` et du `ChangeLog`, #275 pour les phrases fausses hors de
  ces deux documents, #280 pour leurs restes ; PL, hors des points de `TODO.md`
  : #285 pour les exceptions de la bibliothèque standard, puis la fusion
  `221c8d4` pour ses suites ; hors des points aussi, #287 pour `pownRev` avec p
  ≤ 0, #288 pour `compoundm1` (3.18), #289 pour la synthèse de #283 à #288, #290
  pour `overlap`, #291 pour la tâche PN (3.19 et 3.20), #293 pour `d * x`
  (3.21), #292 pour les boucles de relations de PK (3.17) et #294 pour le
  manuel, dont le PDF est le point PJ.5 : 3.23) ; PS, les huit textes faux ou
  périmés du code et de la documentation : #295 pour le texte de NEON (PS.2) et
  #297 pour les huit articles, avec deux boucles de plus dans `core_math` (3.27)
  ; PU, les bornes, les refus de compilation et les plantages de la relecture du
  13 novembre : #323 à #334, une par point (2.3, 3.39 et 4) ; PV, le lecteur de
  chaînes et les expressions de la même relecture : #335, les six points en une
  seule pull request sur la demande du mainteneur (2.3, 3.40 et 4) ; PW, les
  builds et la CI de la même relecture : #337 à #349, une par point, plus #349
  pour les versions Mach-O (2.3, 3.42 et 4) ; PY, les textes faux hors du
  manuel, le code mort et les avertissements de la même relecture : #356 à #368
  et #370, une par point, puis #375 à #378 pour les conversions inutiles et les
  boucles flottantes (l'issue #371) (2.3, 3.43, 3.44 et 4) ; PX, les tests sans
  dents de la même relecture : #351, #352, #353, #354 et #355, une par point,
  plus #379 pour ce qui restait de PX.3 (les bornes qui sont des doubles et 57
  `TEST_EQ`) et #372 pour `==` et `!=` entre intervalles et le test
  `interval_ieee_basic`, que le mainteneur a demandés (2.3, 3.45, 3.46 et 4) ;
  PZ, le manuel, `doc/differences.md`, le `ChangeLog` et le PDF de la même
  relecture : #380 et #381 (2.3, 3.47 et 4) ; PH, les textes de GAOL que les
  vérifications des signalements rendent faux : #382 (2.3, 3.49 et 4) ; PK, un
  `FE_INVALID` de Clang avec
  les intervalles FPU, est close sans code, non reproduite avec les drapeaux de
  GAOL (3.17), ses boucles de relations étant entrées dans `rounding_direction`
  par #292 ; PM, le cas (b) de 12.12.7 (les littéraux aux bornes calculées), est
  close sans code le 8 novembre : on la documente seulement, par #296, fusionnée
  le même jour (3.26) ; PQ, les deux petits changements décidés le 8 novembre,
  est faite par #298 et #299, PT, les relevés et les vérifications jamais faits,
  par #301, #303 et #304, et PP, le FIXME de `div_rel` en SSE2, par #302 (2.3) ;
  le tableau de Clang 21 est remesuré par #316 (PJ.2, 3.34) ; PJ, la
  publication, est faite par #383 (la couverture, le manuel), #388 (le tableau
  de couverture), #390 (`dev` dans `master`), #391 (les registres), #397 et #398
  (les paquets de la Release) et #399 (les corrections de la relecture complète
  des 19 et 20 novembre), puis l'étiquette `v5.0.0` et sa Release (3.36, 3.56,
  3.57, 3.60 et 3.61) ; VA, les deux défauts du code de la relecture des 19 et
  20 novembre : #412 et #413 (2.3, 3.65 et 4) ; VB, le build CMake : #408 à
  #411 (2.3, 3.67 et 4) ; VC, les tests qui protégeaient moins que ce qu'ils
  disaient : #416 à #421 (2.3, 3.68 et 4) ; VD, la CI : #423 à #430 (2.3, 3.70
  et 4) ; VE, les exemples : #431 à #433 (2.3, 3.71 et 4) ; VF.10 à VF.12 :
  #440, #443 et #441 (2.3, 3.72 et 4) ; VF.13 et VF.14 : #444 et #446 (2.3, 3.73
  et 4) ; VK, aucune option pour le code qui utilise GAOL : #448 et #449 (2.3,
  3.75 et 4) ; VG, close le 28 novembre, #414 (3.66).
  Restent les signalements de PH (dans leurs issues et
  `TODO_AFTER.md` 2.6, 3.48 et 3.49 ; ses textes de GAOL sont faits par #382),
  le ménage de la fin (`TODO_AFTER.md` 1.6 ; 1.7, l'annonce à Frédéric Goualard,
  et 1.8, la licence des cas d'IBEX et de Codac, sont retirés par le mainteneur
  le 29 novembre, 7.77), et les tâches VF, VH à VJ et VM
  de `TODO.md` : VF, VH et VI, les constats de la relecture des 19 et 20
  novembre que #399 ne corrige pas (3.61), VJ, les restes de l'issue #400
  (3.62), et VM (3.75) ; VL (3.65) est retirée le 2 décembre (3.76). Le 8
  novembre, `TODO_fin.md` (la relecture du 4 novembre) est réparti dans les
  trois registres et supprimé (3.25).
- **Les intervalles de chaque build** (décidé le 25 octobre, #192 à #194) : NEON
  sur tout processeur ARM 64 bits avec tous les compilateurs (GCC, Clang,
  AppleClang, clang-cl, Visual C++, MinGW-w64, MSYS2), SSE2 sur tout processeur
  x86 avec tous les compilateurs (sur Windows 32 bits, GCC et Clang avec
  `-faligned-new=8`, Visual C++ et clang-cl avec des bornes en deux `double`),
  le chemin AVX-512 par-dessus SSE2 avec `GAOL_PRESERVE_ROUNDING`, où le
  compilateur et la machine le permettent, et le FPU seulement où l'on n'a pas
  le choix (ARM 32 bits, POWER, s390x, RISC-V...) ou quand on le demande
  (`GAOL_SIMD=OFF`, qui vaut aussi pour NEON depuis #200 : `GAOL_ARM64` n'est
  plus une option). Un build universel de macOS (CMake, autotools, meson,
  plusieurs architectures) prend NEON pour arm64 et SSE2 pour x86_64, sans FMA
  ni AVX-512.
- **Les options** (décidé le 26 octobre, #200) : les trois builds ont les
  mêmes, `GAOL_PRESERVE_ROUNDING`, `GAOL_SIMD`, `GAOL_COVERAGE`, `WITH_TESTS`,
  `WITH_EXAMPLES`, `BUILD_SHARED_LIBS`, `CMAKE_BUILD_TYPE`, le code indépendant
  de la position et `CMAKE_OSX_ARCHITECTURES`, avec la bibliothèque statique par
  défaut ; les instructions FMA, le chemin AVX-512, l'entier 128 bits et le
  débogage sont décidés par des tests de la configuration, les anciennes
  options restant des réglages des développeurs (`doc/building.md`).
- **Branches** : GitHub a `dev` et `master` (`configure-clean` y est supprimée
  le 17 novembre : 3.50 ; `MATH-CORE` l'est le 11 novembre à 22 h 01 UTC, sa
  pointe dans `configure-clean`, ce que le mainteneur confirme le 12 : 8.1),
  avec les branches des pull
  requests ouvertes ; celles des pull requests jetables fermées
  (`experiment-pg*`, `todo-pg-xle-exfirst`) et les fusionnées sont supprimées
  depuis le 11 novembre (8.1), leurs commits restant sous `refs/pull/<n>/head` ;
  les branches fusionnées sont supprimées en local.
- **Aucune borne fausse n'est connue** : sur environ 1,3 million de puissances
  entières, 550 000 `pow` réels, 600 000 autres opérations et 760 lectures de
  nombres (relecture du 14 octobre, revérifiée le 18 octobre à `4eaf69a`), tout
  résultat contient la valeur exacte. Une exception possible : un programme qui
  met lui-même `FPCR.AH` sur arm64, où `x / y` des intervalles NEON a donné des
  bornes différentes sur des runners arm64 de la CI le 25 octobre (Ubuntu) et le
  28 octobre (Windows, MSYS2 CLANGARM64), dont une borne inférieure NaN (issue
  #198, cause non trouvée). La relecture du 13 novembre a trouvé des résultats
  vides alors que l'intervalle contient des solutions, dans `acos_rel()`,
  `asin_rel()` et `atan_rel()` (tirés au hasard, 60 229 cas sur 800 000 pour
  `acos_rel` et 373 336 sur 1 600 000 pour `asin_rel`), corrigés par #323, et
  des bornes au plus près sur une cible sans unité flottante (Debian armel, sous
  qemu), où GAOL s'arrête depuis #331. Le texte d'une borne écrite avec le
  `snprintf()` de `msvcrt.dll` (MinGW-w64 avec `__USE_MINGW_ANSI_STDIO` à 0)
  pouvait être du mauvais côté de la valeur (PV.4, plausible, aucune cible de la
  CI) : #335 écrit alors une borne plus large, mais sûre.
- **Issues ouvertes** : les issues « À communiquer… » #125 (CORE-MATH), #126
  (GCC), #127 (mingw-w64), #129 (ITF1788), #130 (Boost.Interval), #131
  (Microsoft), #134 (gmpy2), #136 (benchmark de Tang et al.) et #175 (Cygwin),
  dont rien n'est envoyé (#135, musl, et #137, libieeep1788, sont fermées le 17
  novembre : 3.50 ; #132, Apple, #133, LLVM/Clang, et #138, glibc, le sont aussi,
  à 9 h 28 UTC, sans commentaire) ; #67
  (décorations, reportée indéfiniment le 22 octobre) ; #198 (`x / y` des
  intervalles NEON avec `FPCR.AH`, remarqué pendant la tâche PD, revenu le 28
  octobre sur Windows arm64) ; #374 (le
  rapport pour GCC du défaut de GCC 12.2 pour aarch64, 3.48) ; #394 (le défaut
  de GCC 14.2, 15.3 et 16.2 pour x86 32 bits, `_BitInt(128)`, 3.59) ; et les
  trois registres #177, #178 et #179. #128 et #389 (l'annonce à Frédéric
  Goualard) sont fermées, le 18 octobre et le 23 novembre, par le mainteneur
  (l'article 1.7 de `TODO_AFTER.md` est retiré : 7.77) ; le brouillon est dans
  Gmail. #107 (`parse_interval(nullptr)`, corrigé par #147) et #159
  (rapport d'état du 21 octobre, périmé) ont été fermées le 24 octobre, et #185
  (le masquage des exceptions autour de CORE-MATH, gardé) le 25 octobre.

## 2. Les pull requests

### 2.1 Fusionnées avant le 30 septembre

Seize pull requests : #31 (7, `atanh([1, x])`), #32 (14, `what()`), #33 (44,
CPack), #34 (Debian 12 arm64), #35 (29, locale à virgule dans la CI), #36 (9,
`tan`), #37 (1, `pow_standard()`), #39 (5, `-ffinite-math-only`), #40 (11,
lecteur et DAZ), #41 (10, `hausdorff()`, `nb_fp_numbers()`), #42 (18, lecture
sous locale à virgule), #43 (13, point écrit sous une forme relisible), #44 (42,
Python du Store), #45 (43, `VERSION.txt` avec BOM), #46 (15, `operator>>` sur
une ligne vide), #47 (24, `is_empty()` et exceptions flottantes). Puis #48 (CI
Windows, MinGW-w64 et `libstdc++-6.dll`), fusionnée le 30 septembre à 7 h 24
UTC, non avant.

Avant elles, du 18 au 28 septembre, #15 à #28 et #30, que cette section ne
citait pas (`STEP.md` les classe, étapes 1, 3, 9, 10 et 12) : #15 à #24 (le 18
septembre) dans `master`, pour GAOL 4.3.1 (le back end libm, CRlibm dans la CI,
les fonctions trigonométriques et hyperboliques de CORE-MATH, `nth_root` et les
puissances entières par produits exacts, `acos_rel`, `asin_rel` et `atan_rel`,
`doc/compare` refait, le manuel de GAOL 4 qui compile) ; puis, vers
`MATH-CORE`, les pull requests #25 (le 26 : le lexeur flex réentrant et le
parser bison pur), #26 (le 26 : meson compile le lexeur et le parser commités),
puis #27 (le 27 : les constantes de GAOL initialisées à la compilation), #28 (le
27 : le sens d'arrondi vérifié une fois par opération) et #30 (le 28 :
`interval(const char*)` retiré, `textToInterval()` à la place).

La PR #29 (`configure-clean` → `MATH-CORE`) a été fermée sans fusion le 2
octobre. Chemin décidé le 3 octobre (point 34) : une fois `configure-clean`
fini, la fusionner dans `MATH-CORE`, puis `MATH-CORE` dans `master`, puis
étiqueter `v5.0.0`.

### 2.2 Le travail du 30 septembre

Chaque branche est faite à partir de `configure-clean`, validée en local (builds
SSE2, FPU et Clang 18, tests de non-régression dont on a montré qu'ils échouent
sans la correction), relue par un relecteur indépendant dont les points
bloquants sont corrigés, puis poussée. Les commits sont au nom de Jordan08, font
une ligne, et n'ont pas de `Co-Authored-By`.

| Branche | Point | Ce qui est fait | État |
| --- | --- | --- | --- |
| `configure-clean` (6 commits directs) | 39, 42, 43 | `examples.md` ne dit plus que tous les exemples du manuel sont justes (Goldstein-Price) ; étape de CI qui lance `meson setup` sans Python dans le `PATH` ; `VERSION.txt` lu avec les mêmes règles par CMake, meson, autoconf et configure (blancs, octet NUL refusé, UTF-16 nommé, CMake 3.14 à 3.16) ; `gaol.pc.in` ; `.claude/CLAUDE.md` | poussé |
| `todo-24b-quiet-empty-operands` | 24 (suite) | plus aucune des 150 opérations de l'interface ne lève FE_INVALID sur un opérande vide ; tests en processus fils sous `feenableexcept(FE_INVALID)` | **#50, fusionnée** |
| `todo-06b-mingw-msvcrt-refused` | 6 (suite) | sur x86-64, refus de tout mingw-w64 avant 12 ou lié à msvcrt (`!defined(_UCRT)`), avec la vraie raison (`fma()` et `round()`) partout ; job de CI MSYS2 MINGW64 refusé ; test de `fma()` et `round()` à l'exécution | **#51, fusionnée** |
| `todo-39-goldstein-price` | 39 | exemple 16 au style du fichier, temps en ms, provenance des valeurs (sympy, mpmath) | **#53, fusionnée** |
| `todo-06-fegetround-mxcsr` | 6 | relu ; **`cbrt.c` corrigé** : sous MinGW-w64 x64, `get_rounding_mode()` rendait 0x800 au lieu de 0 à 3, et `nth_root(x, 3)` ne contenait pas la racine cubique en sept cas, y compris avec les toolchains acceptées ; `configure-clean` (avec #51) fusionné dedans | **#54, fusionnée** |
| `todo-40-small-errors` | 40 | commits de l'agent interrompu vérifiés et complétés ; `GAOL_NODISCARD` prend `[[nodiscard]]` avant C++17 avec GCC 7+ et Visual C++ 16.4+ ; `chi()` du vide écrit `nan` ; commentaire `jail_parser.h` | **#55, fusionnée** |
| `todo-31-upstream-patches` | 31 | `3rd/README.md` : six correctifs contre le master de CORE-MATH, vérifiés ; la glibc n'a aucun de ces défauts ; rien n'est envoyé | **#56, fusionnée** |
| `todo-16-display-formats` | 16 et 13 | formats largeur et centre (milieu et rayon d'IEEE 1788), `[empty]`, `intervalToText` littéral ; un intervalle ponctuel s'écrit `[a]` (un zéro `[0]`) ; sous une locale à virgule, un point garde ses deux bornes ; en Debug, la partie aléatoire de son test est réduite (elle dépassait 300 s sous Visual C++) | **#57, fusionnée** |
| `todo-status` | — | `TODO.md` à jour (avancement, décisions, points 45 à 48, 172 questions ouvertes des PR #31 à #57), rapports dans `todo-notes/2026-09-30/` | poussé ; ramené le 4 octobre dans `todo-notes/` de `configure-clean` (son `TODO.md` est `todo-notes/TODO-todo-status.md` du commit 16a2f60), branche supprimée |

`master` a reçu `.claude/CLAUDE.md` : commits au nom de Jordan08, messages d'une
ou deux lignes, jamais de `Co-Authored-By`.

Le soir du 30 septembre, tous les commits de la journée ont été remis au nom de
Jordan08 (auteur et committer), sans changer leur contenu, et les branches ont
été repoussées en force. Les anciennes et nouvelles empreintes sont dans
[`todo-notes/2026-09-30/hashes.txt`](https://github.com/Jordan08/GAOL/blob/16a2f60/todo-notes/2026-09-30/hashes.txt)
(commit 16a2f60). La PR #52, ouverte par erreur de la branche de la session vers
`master`, est fermée.

### 2.3 Fusionnées depuis le 30 septembre

Une pull request par ligne, dans l'ordre où l'issue #49 les a tenues. Les points
(lettres et numéros) sont ceux de la section 4 et 5.

- #50
- #51 et #53 à #57 (travail du 30 septembre)
- #58 (CI après #50 et #57)
- #59 (clang-cl)
- #60 (armhf)
- #61 (`pow(x, n)` pour n grand)
- #62 (flush-to-zero et denormals-are-zero)
- #63 (`pow(x, y)` exact aux coins ; son test a révélé trois défauts de
  CORE-MATH sous GAOL, corrigés dans la même pull request : sous Visual C++,
  `NAN` et `INFINITY` de l'UCRT, produits de `1e+300` que `/fp:strict` calcule
  à l'exécution, d'où −0 vers le bas entre 2^-1075 et environ 2^-947, ces deux
  valeurs étant lues depuis leurs bits dans `gaol/core_math_port.h` ; sur
  Windows 32 bits, la racine carrée de la bibliothèque C, arrondie au plus près
  dans toutes les directions, remplacée dans les sources de CORE-MATH par celle
  de SSE2 (`_mm_sqrt_sd`) ; sur ARM 32 bits, `exact_pow()` de `pow.c`
  convertissait un entier de 54 bits avec `__aeabi_l2d`, qui arrondit au plus
  près, d'où une borne supérieure sous x^y, corrigé en deux moitiés exactes et
  une addition, marqué `/* GAOL */`, le correctif 7 de `3rd/README.md`)
- #71 (point C : `operator<<` 30 à 45 % plus rapide, et les formats d'affichage
  décidés le 3 octobre)
- #72 et #73 (point K : `GAOL_INFINITY` est
  `std::numeric_limits<double>::infinity()`, clang-cl refusé sans `/fp:strict`,
  clang-cl de Visual Studio 2026 x86, x64 et arm64 dans la CI)
- #74 (point L : la locale à virgule vérifiée dans chaque job, `push` sur les
  branches principales seulement, Ubuntu 24.04 pour 22.04, badges)
- #75 (`make distclean` rend les sources telles que git les a)
- #76 (point J : `gaol::sin(0.5)` compile, en-têtes publics nettoyés, macros
  préfixées `GAOL_`, `-Wall -Wextra -Werror` dans la CI)
- #77 (les constantes `double` de `gaol_port.h` retirées de l'interface)
- #78 (plus de `-lm` explicite : le compilateur C++ lie la bibliothèque
  mathématique que GAOL appelle toujours)
- #79 (`TODO.md`, `process.md` et `todo-notes/` hors de l'archive des sources de
  CPack)
- #81 (les outils qui ont vérifié `pow` au point 1, nettoyés, dans
  `tests/tools/pow/`)
- #82 (hors des points ; fusionnée le 4 octobre à 21 h 43 UTC : l'oracle de
  `strictPrecedes` de `tests/other_functions.cpp` compare les bornes par
  `lt1(au, bl)`, et `tests/ieee1788.cpp` vérifie `pown([-1, 2], 3)` et trois
  appels à `pow`, à exposant intervalle, entier et fractionnaire, selon IEEE
  1788 ; GCC 9.4 en SSE2 et en FPU, Clang 18 en SSE2)
- #83 (point D, anciens 24 et 62 : plus aucune exception flottante sur les 7 746
  cas choisis pour en lever, NaN donnés par le programme, `0 × oo`, `pow` à
  exposant extrême, `div_rel`, boucles vectorisées, `midpoint()` de `[DBL_MAX]`,
  `GAOL_PRESERVE_ROUNDING` ; et leur documentation)
- #84 (point D, ancien 21 : un entier de tout type, sauf `bool`, pris tel quel
  par les constructeurs, `=`, `&=`, `|=`, l'arithmétique, les relations,
  `set_contains()`, `expression(n)`, `numsToInterval()` et `isMember()`, le plus
  petit intervalle qui le contient au-delà de 2^53 ; `gaol::pow(x, n)` et
  `pown(x, n)` pour tout entier ; les fonctions internes dans `gaol_detail`
  plutôt que `gaol_core::detail`)
- #85 (point D, suite du 21 : `nth_root(x, q)`, `rootn(x, q)`, `pownRev(c, x,
  p)` et les puissances d'expressions pour tout entier, les racines d'ordre
  au-delà des `unsigned` encadrées par `pow`)
- #86 (point H, anciens 23, 36 et 48 : `cancel_minus` et `cancel_plus` exacts
  quand GCC à `-O3` déplaçait les termes de leur TwoSum,
  `gaol::restore_rounding()` appelable autant de fois que voulu, la garde
  `gaol_core::rounding_guard` qui protège le lecteur, `operator<<` et
  `intervalToText()` d'un `std::bad_alloc` qui laissait l'arrondi au plus
  proche, et la section « What the upward rounding does to the program » de
  `doc/using.md` achevée : le coût de `GAOL_PRESERVE_ROUNDING` mesuré et les
  mesures TwoSum et TwoProd en arrondi dirigé dans l'exemple 13 ; le 27 par #88
  et la partie manuel, au point I)
- #87 (point D, les en-têtes : `GAOL_PUBLIC`, vide sous Visual C++, au lieu de
  `__GAOL_PUBLIC__` ; `gaol` nomme un par un les noms de `gaol_core` : ceux de
  GAOL 4, dont `NaN_val`, et les nouvelles fonctions sur les intervalles,
  `restore_rounding()` et `exact_string()`, pas les internes ;
  `gaol_allocator.h` supprimé ; plus de cast à la C dans les en-têtes installés)
- #88 (point H, ancien 27 : AVX-512 embedded rounding for +, -, *, /, sqrt)
- #89 (point M : commentaires de `tan`)
- #90 (point S : `what()` donne le nom de la classe sans explication, un
  pointeur nul n'est pas une explication)
- #91 (point G : `-ffinite-math-only` refusé, avec un remède dans les deux
  messages ; tests `refused_*` dans les trois builds ; `-Ofast` sous
  `-fno-fast-math` documenté ; suivi de c7915a7 et ccf694a, entrés sans pull
  request : le remède est de redonner tous les drapeaux de GAOL, Clang coupant
  `-frounding-math` sous `-ffast-math` et `-Ofast`)
- #92 (point R : `hausdorff()` rend +oo avant de vérifier le sens d'arrondi
  quand une borne n'est infinie que d'un côté, 2,5 à 4,4 fois plus vite dans ce
  cas ; `atanh_rel` comparé à ses bornes infinies)
- #94 (point N : `cpack_stale_configure` passe avec ccache dans `CC` et un Ninja
  hors du `PATH`, ce que vérifie un job de `linux.yml`, et se dit ignoré sans
  `sh` ou sans liens symboliques ; `package_source` reconfigure après un
  changement de version de `VERSION.txt`, avec les générateurs Makefile aussi ;
  `CPACK_VERBATIM_VARIABLES`, sans lequel CMake 3 avertissait et CMake 4
  relisait `CPACK_SOURCE_IGNORE_FILES` sans ses barres obliques inverses)
- #93 (point T : le maximum de Goldstein-Price, qu'aucun double ne contient, lu
  avec `textToInterval` dans les exemples 03 et 06, qui vérifient l'image réelle
  ; l'exemple 16 garde la mise en page de GAOL 4 dans `main()`, ses constantes
  suivant le style des autres exemples ; `examples/CMakeLists.txt` dit que les
  trois builds compilent les seize exemples ; les phrases d'`examples.md` qui
  donnaient comme ouverts les 29 formatting slips, `chi([0,0])`, les 400 bits et
  `[[nodiscard]]` en C++17 seulement marquent ce qui est corrigé))
- #96 (point V : `gaol::lexicographic_less`, un foncteur d'ordre total strict
  pour les conteneurs de la bibliothèque standard, l'ensemble vide d'abord puis
  les intervalles par leurs bornes ; `<` est `strictPrecedes` d'IEEE 1788 et
  n'en est pas un : `std::sort` avec `<` lit au-delà de la fin d'un vecteur
  contenant un intervalle vide, vérifié sous AddressSanitizer, et un `std::set`
  avec `<` perd les intervalles qui se chevauchent ; la spécialisation de
  `std::less` n'est pas faite, le mainteneur ayant décidé de ne pas la faire
  (#70, fermée le 19 octobre), et la mise en garde est venue avec le point I,
  par #140)
- #95 (point O : GAOL sous-projet meson, avec `add_project_arguments` et les
  drapeaux de `gaol.pc` dans `gaol_dep`, vérifié par `tests/meson_subproject` ;
  le Release par défaut dans les trois builds, aussi en sous-projet, CORE-MATH
  n'étant pas optimisé par CMake sans type de build ; `enable-debug` et
  `GAOL_DEBUG` ; la macro `GAOL_DEBUG(lvl, cmd)` renommée `GAOL_DEBUG_VERBOSE` ;
  `pipefail` dans les workflows ; le Python du Microsoft Store, la raison de
  C++17 des tests, les `open()` de `meson.build`)
- #97 (point U : les tests de compilation qui doivent échouer, `refused_*` et
  `nodiscard_discard_*`, compilent une copie de leur source refaite et touchée
  avant le build, et ne restent plus en échec après un en-tête ou une source
  rétablis avec leur ancienne date ; `test_input()` ne cache plus l'exception de
  `<-inf,-inf>` et ses six vérifications suivantes tournent ;
  `manual/check_examples.py` vérifie que les 88 exemples du manuel impriment ce
  qu'il montre, dans un job de `linux.yml` ; la sortie hexadécimale de
  `interval(0.1)` du manuel ; le commentaire du format hexadécimal ;
  `doc/tests.md` à 80 colonnes ; et, décidé pendant le travail, les tests et les
  exemples compilent et passent sans exceptions, vérifiés par deux jobs de
  `build-systems.yml`)
- #100 (point Q, anciens 4 et 45 : sous denormals-are-zero, les fonctions qui
  comparent des bornes sans calculer, le constructeur à deux bornes, les
  relations, `&`, `|`, `max`, `min`, `abs`, `sign`, `mig`, `mag`, les arrondis à
  un entier, `is_canonical`, `feven`, `nb_fp_numbers`, `inf` et `sup`, comparent
  les bornes par leurs bits là où elles se comparent égales et arrondissent un
  sous-normal d'après ses bits ; l'écriture, `midpoint()`, `split()` et `chi()`
  effacent les modes ; le chemin AVX-512, dont l'arrondi porté applique FTZ,
  calculait `x - y` après avoir rétabli FTZ avec Clang 18 et
  `GAOL_PRESERVE_ROUNDING` ; une borne sous-normale écrite vers l'extérieur là
  où GAOL ne peut pas effacer les modes, Visual C++ pour ARM64 ; le coût de la
  sonde mesuré sur 68 jobs de la CI, aussi long avec un sous-normal)
- #99 (point P, anciens 25 et 30 : les outils `width_enclosure()`, `inflate()`,
  `interval::midrad()`, `bisect(ratio)`, `is_bisectable()`, `hull()`,
  `intersect()` et `gaol_ieee1788::mulRevToPair` ; le littéral `_iv` de
  `gaol/gaol_literals.h` ; `erf` et `erfc` ; les réciproques d'`atan2`
  (`atan2Rev1`, `atan2Rev2`), de `pow(x, y)` (`powRev1`, `powRev2`), de `max`,
  `min`, `sign` et `floor` ; ITF1788 dans `doc/compare/`, 7 202 des 9 542 cas
  réussis sans aucun bogue, le banc d'essai de Tang et al. (2021),
  Boost.Interval et un test d'encadrement ; et, trouvés par la CI ou la
  relecture : `gaol_ldexp()` pour CORE-MATH, les `ldexp()` de l'UCRT et de macOS
  étant faux dans les arrondis dirigés, les drapeaux de MXCSR sous Windows 32
  bits, `read_in_branch()` contre les opérations calculées avant leur test par
  Clang et AppleClang pour ARM 64 bits, les tables de `tests/reverse.cpp` en
  données `constexpr` pour GCC 12 sur armhf)
- #103 (`.continue/rules` retiré)
- #105 (point E, anciens 12, 40 et 45 ; #98 : les longues sommes ne débordent
  plus la pile, chaque opération calculée dès sa lecture, l'évaluation et la
  destruction des expressions par des boucles, l'imbrication bornée à 10 000
  entrées ; un `std::string` lu en entier, un NUL n'étant le caractère d'aucun
  lexème, et une chaîne de plus de 2^32 caractères plus lue comme ses premiers ;
  `std::bad_alloc`, et tout libéré, quand flex, bison, le lexeur ou une action
  ne peuvent pas allouer, flex appelant `exit(2)` ; sans exceptions, un appel
  faux fait échouer la lecture ; `<a, b>` comparé par les bits sous
  denormals-are-zero ; le Doxygen de `parse_interval()`)
- #108 (le parser régénéré avec bison 3.8.2, celui d'Ubuntu 26.04)
- #109 (`process.md` : l'arbre GAOL_V9, les outils d'Ubuntu 26.04, l'état au 12
  octobre)
- #110 (un job de la CI, `meson-oldest` de `build-systems.yml`, pour meson
  0.53.2, la plus ancienne version que prend le build meson)
- #111 (point A, anciens 31, 6, 56, 3 et 47 : le correctif 6 de CORE-MATH en
  entier dans `cbrt.c`, `rsqrt.c` et `asinpi.c`, qui rend Cygwin juste, et un
  job de la CI qui donne à CORE-MATH les `FE_*` de Cygwin ; les masques de
  `sinpi.c` et `log1p.c` ; `GAOL_RND_MINGW_FENV_ONLY` supprimé ; mingw-w64 pour
  ARM refusé avant 12 ou sans `_UCRT` ; la racine carrée de SSE2 sur tout x86 32
  bits ; les commentaires du sens d'arrondi ; dans `3rd/README.md`, le correctif
  1 étendu à `expm1q.c` et `atan2l.c`, le 6 à `powl.c`, le 4 fait en amont)
- #112 (`process.md` : `configure` régénéré par `autoconf` seul quand seul
  `configure.ac` change ; `check_branch` prend l'arbre courant)
- #113 (chaque ligne changée de CORE-MATH marquée `/* GAOL */`, sans changer un
  octet du code compilé)
- #114 (point F : les noms de fonctions lus quelle que soit la locale, pliés en
  ASCII ; les tests de `numbers` sous les modes qui mettent les sous-normaux à
  zéro aussi sur ARM, vérifiés une fois par #116, jetable ; les textes
  d'`operator>>`, `\option{-Ofast}`, les commentaires du lexeur)
- #115 (`process.md` : `GAOL_V8` et `GAOL_V9` se valent, le mainteneur ouvre les
  pull requests quand le jeton de `gh` ne le peut pas)
- #117 (point B, première des trois pull requests : une seule vérification du
  sens d'arrondi par appel des puissances entières de `pow`, de `nth_root(x, q)`
  pour q < 0, d'`acosh_rel()`, `asinh_rel()`, `atanh_rel()`, `nth_root_rel()` et
  de `modulo_k_pi()` ; |q| sans dépassement dans `nth_root(I, INT_MIN)` ; la
  garde de `[±oo]` de `gaol_pow_hybrid()` gardée, avec un test SSE2)
- #118 (point B, deuxième des trois pull requests : `pow(x, y)` aux coins de
  toute boîte, avec les limites 0 et +∞ là où la base est 0 ou +∞ ou l'exposant
  infini, au lieu d'exp(y log x), les bornes les plus étroites partout et une
  seule vérification du sens d'arrondi ; `gaol_ieee1788::pow` vide pour un
  exposant `[±oo]` ; `nth_root(I, long long)` et `nth_root(I, unsigned long
  long)` ; `GAOL_RND_KEEP()` d'un intervalle par ses deux bornes ;
  `fast_modulo_k_pi()` retirée ; `doc/compare/performance.md` relancé en entier
  sous Ubuntu 26.04.1 ; la variable `upward` de `tests/rounding_direction.cpp`,
  affectée sans être lue avec `GAOL_PRESERVE_ROUNDING`, que GCC 15 refusait en
  `-Werror` (la question 4 de #87), n'est plus déclarée que sans la
  préservation : `19673169`)
- #119 (suites de l'audit du 13 octobre : les commentaires du chemin AVX-512,
  l'ancien 9 dit mesuré dans le commentaire de `cos_or_sin()` et
  `doc/accuracy.md`, `<a, b>` comparé par ses bits dans `doc/using.md`, le
  manuel et `doc/tests.md`, l'état de `process.md`)
- #120 (point Z : les options de `gaol/gaol_configuration.h` et les macros de la
  cible toujours définies, à 0 ou 1, dans les trois builds, et `-Wundef` dans
  `headers.sh` ; `bisect(ratio)` par les `quiet_*` de `gaol_detail`)
- #121 (point B, troisième des trois pull requests : `pown` aux bornes les plus
  serrées de tout signe dans les `int`, les deux coins à la fois par des
  produits exacts et une borne d'erreur prouvée d'avance, x^-n par l'inverse
  corrigé, x^2 égal à `sqr(x)`, x^3 en 4,9 ns contre 8,8 avec GAOL 4.2.3 ; le
  `pow` de CORE-MATH au-delà des `int` (`gaol_pown_ll()`), et pour les
  expressions au-delà de 2^53 ; les deux espaces de noms, `gaol` et
  `gaol_ieee1788`, dans la documentation ; `doc/compare`, ITF1788 et tang2021
  relancés avec Clang 21 sous `gaol_ieee1788`, avec deux défauts de gmpy2 2.2.1
  contournés ; plus d'exception de division par zéro dans la division et
  l'inverse SSE2 d'un diviseur à borne nulle, ni dans l'inverse FPU sous
  AppleClang)
- #123 (les tests compilés avec `-Wno-psabi` là où le compilateur l'accepte,
  dans les trois builds, les trois projets de test et `.github/scripts/tests.sh`
  : plus de notes de GCC sur le passage des arguments dans les journaux de la CI
  d'armhf, d'aarch64 et de ppc64le ; ni la bibliothèque, ni `gaol.pc`, ni les
  exemples ne reçoivent l'option)
- #122 (point AA : Shekel 5 en 263 ns au lieu de 358 dans le banc de
  `doc/compare` sur le Xeon E3-1220 v6, contre 274 avec GAOL 4.2.3, sans qu'une
  borne change ; `sqr()` des intervalles SSE2 d'un seul produit, les `uipow_*`
  retirés ; `+`, `-`, `/` et les opérateurs avec un double vers le chemin
  AVX-512 en appel terminal ; ce chemin décidé à la configuration
  (`GAOL_AVX512_ARITHMETIC`), jamais en compilation croisée ni avec GCC pour
  Windows, `gaol_core::avx512_arithmetic` retiré ; `gaol::init()` arrête avec un
  message un programme lancé sans AVX-512 ; `enable-prefer-avx512` de meson en
  `combo` `auto`/`true`/`false`)
- #124 (point ZZ, la vitesse de `+ - * /` et `sqr()`, et point AG : Shekel 5 en
  108 ns contre 189 avec GAOL 4.2.3 dans le banc de `doc/compare` sur
  l'i7-1185G7 ; les opérateurs des intervalles SSE2 par des fonctions de la
  bibliothèque qui prennent les bornes dans un registre, `*`, `/` et `sqr()`
  sans `switch` sur les signes ; le chemin AVX-512 pour `sqr()`, les puissances
  entières et `sqrt()` ; `GAOL_RND_ENTER()` qui n'écrit que MXCSR avec
  `GAOL_PRESERVE_ROUNDING` sur x86-64 avec FMA ; dix lignes de `+ - * /` au banc
  et une colonne « rounding direction preserved » ; les avertissements de la CI
  corrigés ; le point AI de `TODO.md`)
- #139 (`atanh([1])` et `atanh([-1])` dans les cas particuliers de
  `doc/compare/special_cases.md`, reste de l'ancien 7 : 290 cas au lieu de 288,
  les anciens n° 126 à 288 devenus 128 à 290 dans la table, le texte et les
  décomptes ; GAOL v5 sous les deux jeux de noms et libieeep1788 rendent ∅,
  filib++ [MAX, +oo] et [-oo, -MAX], Boost.Interval [+oo] et [-oo], PROFIL/BIAS
  abandonne)
- #140 (points I et AF : un premier programme dans `README.md` et
  `examples/tutorial.md` (quatre programmes) ; dans le manuel (« Common errors
  », onze sous-sections, huit exemples de plus, 111 vérifiés par
  `check_examples.py`) et dans `doc/using.md`, les pièges, la table des noms
  d'IBEX, Codac, C-XSC et Boost.Interval avec le sens de `<`, `<=` et `==`, la
  mise en garde contre `<` pour `std::sort`, `std::set` et `std::max` avec
  `gaol::lexicographic_less`, les opérations qui laissent le sens d'arrondi tel
  qu'elles l'ont trouvé, « What the upward rounding does to the program » et
  `restore_rounding()` dans le manuel, le coût de `GAOL_PRESERVE_ROUNDING`
  remesuré (1,3 à 1,7 fois avec le chemin AVX-512, 3,7 à 8 fois sans lui) ; les
  textes qui contredisaient le code (96 à 103) corrigés, le 101 l'étant déjà ;
  les commentaires `inverse()` résolus)
- #141 (la macro `GAOL_USING_ASM`, que plus aucun code ne lisait depuis la
  suppression de `f_negate()` par a6786af, et ses options `GAOL_ASM`,
  `--enable-asm` et `enable-asm` supprimées, avec
  `GAOL_HAVE_ROUNDING_MATH_OPTION`, que rien ne lisait non plus, et les
  commentaires qui citaient `gaol_opposite()` ; les objets de la bibliothèque
  sont les mêmes avant et après, 137 jobs verts)
- #143 (point AO, ancien 127 : la phrase « les macros que lisent les sources de
  GAOL, et rien d'autre » dit maintenant lesquelles des macros de la
  configuration les sources ne lisent pas ; les macros restent, décidé le 19
  octobre)
- #144 (point AB, ancien 77 : `pow` d'une puissance proche du plus grand double,
  y·log(x) de 709,78263 à 709,78267, ne lève plus l'exception d'opération
  invalide que la première phase du `pow` de CORE-MATH levait en calculant ∞ − ∞
  ; `RHO2` de `exp_1()` abaissé au plus grand double tel que rh·`INVLOG2` ≤
  4194303,5 − 2^−31, une ligne marquée `/* GAOL */`, décrite dans
  `3rd/README.md` comme correctif 8 à proposer en amont ; `core_math` et
  `rounding_direction` échouent 28 et 20 fois sans la correction, 137 jobs
  verts)
- #145 (point AE, ancien 90 : les deux vérifications qui refusent Clang pour ARM
  32 bits et un compilateur qui dit de `-frounding-math` « overriding currently
  unsupported rounding mode on this target » portent sur le compilateur C, qui
  compile CORE-MATH, comme sur le compilateur C++, dans les trois builds :
  `configure.ac` (macro `GAOL_REFUSE_COMPILER`) et `configure`, `meson.build`,
  `CMakeLists.txt` ; `configure` garde les `CFLAGS` et `CXXFLAGS` de
  l'utilisateur pour ces tests, comme CMake et meson ; les jobs `clang-arm32` de
  `containers.yml` et `clang-14-arm64` de `linux.yml` vérifient les neuf refus,
  le C seul, le C++ seul et les deux, par les trois builds ; 137 jobs verts)
- #146 (points AI.106 et AI.107 : des intervalles NEON pour arm64, sur le modèle
  des SSE2 (`gaol/core/gaol_interval_neon.h` et `.cpp`), choisis par
  `GAOL_ARM64` (CMake), `--enable-arm64` (configure), `enable-arm64` (meson) et
  la macro `GAOL_USING_NEON_INSTRUCTIONS`, indépendants de `GAOL_SIMD` ; le
  registre FPCR lu par `mrs` et écrit par `msr` seulement s'il change,
  `GAOL_PRESERVE_ROUNDING` de 39 à 27 ns par opération sur un M2, `x - y`, `x *
  y`, `x / y`, `sqr` et `sqrt` de 1,3 à 4 fois plus rapides ;
  `tests/arithmetic.cpp` (environ 1,5 million de vérifications contre une
  référence en doubles du processeur), l'outil `tests/tools/arith`,
  `check-intervals.sh` et des jobs arm64 qui gardent le code FPU couvert ; plus
  de 40 mutations tuées, trois survivantes expliquées)
- #147 (point AD, ancien 114 : `parse_interval(nullptr)` rend `false` au lieu de
  lire le pointeur nul avec `strlen()` et de planter, sans exception et sans
  toucher à l'intervalle, avec les deux jeux de noms ; une note dans le
  commentaire Doxygen de `gaol_parser.h` ; `null_pointer()` de
  `tests/expressions.cpp`, qui meurt sur SIGSEGV sans la correction ; 145
  contrôles verts)
- #148 (point AI, ancien 106 pour Visual C++ et clang-cl x64 : les intervalles
  SSE2 par défaut avec `cl` et clang-cl (`CMakeLists.txt`, `meson.build`,
  `gaol_interval_sse.cpp` qui compile avec Visual C++ : plus de masque
  `m128d_02mask` ni `m128d_20mask`, plus d'`asm` ni d'attribut), les noyaux
  `add_bounds()` et les autres en `__vectorcall` (`GAOL_VECTORCALL`) ; le chemin
  AVX-512 de `GAOL_PREFER_AVX512` avec `cl` (`cpu_runs_avx512f()` par `cpuid` et
  `xgetbv`, l'ordre des opérations tenu par des accès `volatile` et des appels,
  faute d'`asm`) et avec clang-cl ; les défauts propres à `cl` que la CI et
  Compiler Explorer ont montrés, corrigés (`mid()` d'une borne énorme,
  `_mm_storeh_pd()` mal compilé qui vidait `pow`, l'ordre de l'AVX-512 avec
  `GAOL_PRESERVE_ROUNDING`, `/W4`, le calcul de référence d'un test de
  `div_rel`) ; cinq jobs de `windows.yml` exécutent le chemin AVX-512 sous Intel
  SDE, les exécuteurs n'ayant pas AVX-512 (`.github/scripts/sde-tests.sh`, 26
  programmes de test chacun) ; dans la CI, la ligne de 13 opérations de 100 à
  168 ns à 37-49 ns ; 157 contrôles verts)
- #149 (points AD.83 et AD.84 : `[l, u]` est vide quand l est au-dessus de u,
  aussi pour des nombres qui ne sont pas des doubles et qui tombent entre les
  mêmes deux doubles, comparés exactement dans les quatre bases et derrière des
  signes (`[9007199254740993, 9007199254740992]` donnait [2^53],
  `[1.00000000000000001, 1]` donnait [1]) ; pi contre un autre nombre, un nombre
  loin au-delà des doubles et les bornes calculées restent non départagés (le
  littéral est alors l'intervalle des doubles autour) ; `<a, b>` refuse une
  borne qui n'est pas un double (`<0.1, 0x1.9999999999999p-4>` donnait
  [0x1.9999999999999p-4]) ; le second argument de `nth_root`, `pown` et `rootn`
  lu dans un texte peut être un entier de tout double, un `long long` saturé à
  ±(2^63 − 2) ; `gaol_parser.h`, le manuel, `doc/accuracy.md`, `doc/tests.md` et
  `doc/using.md` à jour ; `expressions` échoue 7 201 fois sur 18 187
  vérifications sans la correction ; `compare_numbers()` conforme à
  l'arithmétique rationnelle sur 120 000 couples, et sur environ 500 000 pour
  une seconde relecture ; quatre jobs de Windows ont échoué un temps (un
  `std::string` du contexte de la lecture, que le compteur d'allocations du test
  ne voit pas quand la bibliothèque C++ est dans une DLL), puis 146 contrôles
  verts)
- #150 (point AI.106 pour ARM 32 bits avec GCC, en partie :
  `GAOL_PRESERVE_ROUNDING` lit FPSCR par `vmrs` et l'écrit par `vmsr` seulement
  s'il change, au lieu de `fegetround()` et `fesetround()`
  (`GAOL_RND_FPSCR_DIRECT`, macro interne documentée ; `GAOL_RND_DIRECT`
  généralise le code de #146 à FPCR et à FPSCR) : dans la CI, sur Debian 13
  armhf, `x + y` de 48,0 à 22,5 ns, `x * y` de 57,6 à 33,6 et la ligne de 13 `+ - *
  /` de 668 à 349 ns, sans effet hors de la préservation ; le job
  `control-register-performance` de `containers.yml` et
  `.github/scripts/performance-ab.sh` et `compare-performance.py`, qui mesurent
  deux builds alternés ; les tests de FPCR portés à FPSCR (DN, bits de piège,
  opérations à résultat exact, la séquence où le programme écrit le registre,
  `cancel_minus` et `cancel_plus`) ; et, trouvé à la relecture, un défaut qui
  touchait aussi arm64 depuis #146 : avec GCC (bogue 34678) et avec Clang sous
  Linux, `width()` d'un intervalle construit dans la fonction et `bisect(ratio)`
  calculaient avant l'écriture du registre de contrôle, donc dans le sens du
  programme (la largeur de `[1, 2^53 + 2]` donnait 2^53), corrigés par
  `rnd_reread()`, le test échouant sans la correction sur les jobs arm64 GCC et
  Clang ; trois relecteurs indépendants, et l'assembleur de la bibliothèque
  entière parcouru avec les GCC croisés pour AArch64 et ARM 32 bits ; 147
  contrôles verts)
- #151 (points AB 78 et 80 : `cancel_minus` et `cancel_plus` ne lèvent plus
  l'exception d'opération invalide près du plus grand double. Une différence de
  bornes au-delà de DBL_MAX donnait une somme infinie, dont le TwoSum calculait
  inf − inf (78) ; la relecture a trouvé le même défaut avec une somme finie à
  mi-chemin de deux doubles, arrondie de 2^970 en s'éloignant (`s - b` valait
  DBL_MAX + 2^970, infini), qui donnait NaN et `[-oo, +oo]` pour deux boîtes de
  largeurs égales. `two_sum()` : e = 0 pour une somme infinie, puis le Fast2Sum
  de Dekker avec l'opérande de plus grand module en premier ; table de 9 cas
  dans `tests/rounding_direction.cpp`, qui échoue 19 fois sur 522 361
  vérifications avec les sources de `configure-clean` (GCC 13.3 et Clang 18) ; 2
  millions de tirages comparés à l'arithmétique entière exacte, sans borne
  fausse ni `FE_INVALID`. `1/[0, 1]` retiré de `doc/using.md` et du manuel, qui
  le donnaient en exemple de division par zéro (80) ; 146 jobs verts)
- #152 (point AI, anciens 106 et 108 : les intervalles SSE2 sur Windows 32 bits
  avec GCC et Clang (MinGW-w64, MSYS2), que les trois builds écartaient parce
  qu'un `std::vector` d'intervalles y plantait au premier `movaps` (le runtime C
  de Windows 32 bits aligne `new` sur 8 octets, GCC croit à 16) :
  `-faligned-new=8` donné à la bibliothèque et au code qui l'utilise
  (`gaol::gaol`, `gaol.pc`, `gaol_dep`), et `gaol/gaol_config.h` qui refuse les
  intervalles SSE2 sur Windows 32 bits sans `__cpp_aligned_new` ; un compilateur
  qui ne prend pas l'option, et Clang avec son pilote GNU pour une cible de
  Visual C++, gardent les intervalles FPU ; Visual C++ et clang-cl y gardent les
  intervalles FPU (leur `/Zc:alignedNew` ne suffit pas, seul C++17 allume le
  `new` aligné), décidé le 20 octobre ; `test_heap_alignment` de
  `tests/misc.cpp`, qui échoue au lieu de planter sans le drapeau, et trois
  tests de refus ; les jobs MinGW-w64 x86 (12.2, 13.2, 14.2 et 15.2) passent
  avec le drapeau ; la vitesse n'est pas mesurée)
- #154 (point AN, ancien 126, issue #101 : les pistes SIMD et FMA évaluées dans
  `doc/simd.md`, sans changer un calcul : ce que GAOL calcule avec des vecteurs
  par build, où va le temps d'un programme (sur les six exemples qui résolvent
  quelque chose, l'arithmétique pèse 28 % du temps, les fonctions élémentaires 4
  % et le code hors de GAOL 62 %), le sens d'arrondi porté par l'instruction
  processeur par processeur (seuls x86 avec AVX-512 et RISC-V l'ont), ce que
  donnent les compilateurs (`#pragma STDC FENV_ROUND` est ignoré par GCC et
  Visual C++ et « non supporté » par Clang, sans erreur), un verdict par piste ;
  le `// TODO: Rewrite as many functions as possible to use SIMD instructions`
  de GAOL 4 dans `gaol/core/gaol_interval_core.cpp` remplacé par ce que l'étude
  trouve ; deux relectures indépendantes, leurs erreurs corrigées)
- #155 (point AL, ancien 118 : `process.md` mis à jour. Au §6.1, le paragraphe
  du 12 octobre sur une machine Ubuntu 24.04 est retiré, « Vérifie donc les
  versions au début du travail » est gardé ; au §7.3, `git switch --no-track -c`
  (des commits de branche étaient arrivés directement dans `configure-clean` le
  6 octobre, c7915a7 et ccf694a) ; au §6.2 et dans `HOUSE_RULES.md`,
  `-DGAOL_ARM64=OFF` avec `-DGAOL_SIMD=OFF` pour la variante FPU, qui prend
  sinon NEON sur arm64 ; l'en-tête devient un renvoi au §12, refait au 20
  octobre avec les commandes qui montrent les pull requests ouvertes et les
  branches distantes. Au-delà du point, les §2 et §9 sont mis en accord avec
  `TODO.md` et les issues #49 et #142 tels qu'ils sont tenus depuis le 18
  octobre (la renumérotation, les sections « Remarqué par #NN, à trier », le
  repli par l'API REST quand `gh pr edit` échoue). Relecture indépendante sans
  point bloquant, ses remarques reprises ; 145 jobs verts)
- #156 (point AI, ancien 108 : x86 32 bits, les registres de contrôle x87 et SSE
  lus en ligne, sans `fegetround()`, qui coûtait environ 80 ns avec Visual C++
  pour x86. `fnstcw` et `stmxcsr` dans une seule instruction ou un seul bloc
  `__asm` (`gaol_read_x86_control()`), sur tous les processeurs x86 32 bits ;
  `round_upward_if_needed()` compare l'état lu et n'écrit que le registre qui
  n'est pas vers le haut, MXCSR une seule fois pour le sens et les modes ; avec
  `GAOL_PRESERVE_ROUNDING`, une opération lit les registres une fois et ne remet
  que ce qui diffère. Les décisions sont des fonctions de `gaol_core` qui ne
  touchent pas au processeur, vérifiées sur des registres simulés
  (`tests/rounding_direction.cpp`, 31 744 vérifications, qui tournent aussi sur
  arm64) : 46 mutations de `gaol/gaol_fpu.h`, toutes tuées. Un job de plus
  (Visual Studio 2026 x86 Release, direction préservée). Aucun temps n'est
  promis, la machine de travail n'ayant ni Windows ni x86 : le gain se lit dans
  la CI. Un relecteur indépendant, sans point bloquant, ses remarques reprises ;
  147 jobs verts)
- #158 (point AC, ancien 81 : `nth_root(x, n)` et `rootn(x, q)` d'un x sous
  2^-1020, sous-normaux compris, ont des bornes à 2 doubles au plus des plus
  serrées, comme ceux des autres x ; `nth_root([2^-1074], 33)` était à 1 983
  doubles de la borne inférieure la plus serrée et à 28 785 de la supérieure
  (3,5·10^8 et 6,9·10^8 pour n = 65). Pour x < 2^-1020 (`tiny_root_argument`),
  les preuves prennent des puissances mises à l'échelle (`ipow_hi_scaled()`,
  `ipow_lo_scaled()`, `compare_scaled()`), jamais sous-normales, avec les mêmes
  produits dans le même ordre ; les recherches sont des gabarits sur le type de
  preuves, choisi une fois, si bien que les x ordinaires gardent le code
  d'avant, bit à bit. `roots_of_tiny_numbers()` de `tests/arithmetic.cpp` échoue
  17 fois sur 3 123 027 vérifications avec les sources de `configure-clean` ; 25
  440 couples (x, n) et (x, q) comparés aux bornes les plus serrées exactes,
  sans borne qui n'encadre pas. La promesse « les plus serrées ou un double
  au-delà » est corrigée dans le commentaire de `newton_root()` et dans
  `doc/accuracy.md` : 2 doubles, 4 pour `rootn(x, q)` avec q < 0, pour tout x.
  Deux relectures indépendantes, leurs remarques reprises ; 158 jobs verts)
- #157 (point AI, ancien 106, intervalles FPU : des noyaux scalaires sans
  branche sur les signes pour `x * y` (huit produits), `x / y`, `x % y` et
  `sqr(x)` (`gaol/core/gaol_interval_fpu.cpp`), et `x - y`, qui lit ses bornes
  après `GAOL_RND_ENTER()` et prend le temps de `x + y` (3,62 à 1,18 ns), pour
  les builds sans intervalles SSE2 ni NEON : ARM 32 bits, POWER, s390x, RISC-V,
  Visual C++ et clang-cl en x86 32 bits et en arm64, MinGW-w64 en arm64,
  `GAOL_SIMD=OFF` et `GAOL_ARM64=OFF`. Sur un M2, `x * y` de signes aléatoires
  de 12,4 à 3,3 ns (16 384 opérandes), `x / y` de 9,3 à 3,2, `sqr` de 5,9 à 1,8,
  Shekel 5 de 298 à 138 ns ; dans la CI, en deux builds alternés (branche
  d'expérience `exp-157-ab`, outils de #160), `x * y` de signes aléatoires de
  1,23 à 3,47 fois plus rapide sur neuf configurations. Pertes dites en clair et
  acceptées : une ligne de sept `*` de signes prévisibles prend 50 % de temps de
  plus sur le M2 (0,58 de la vitesse d'avant avec GCC sur Ubuntu et 0,57 avec
  clang-cl arm64 dans la CI), le quotient avec Visual C++ arm64 (0,82), le carré
  avec Clang sur Ubuntu et clang-cl arm64 (0,85 et 0,84), la ligne de treize
  opérations avec le sens préservé sur Visual C++ x86 (0,53), et rien de gagné
  avec `GAOL_PRESERVE_ROUNDING`. Le signe d'une borne nulle d'un produit n'est
  pas spécifié avec la FPU : la CI a trouvé que GCC 13 pour POWER9 compile le
  maximum en `xsmaxcdp`, qui rend le premier de deux zéros de signes opposés,
  d'où un test réduit à SSE2 et à NEON pour le produit. Sur 2 390 612 lignes de
  `tests/tools/arith` (23 bornes spéciales, quatre sens d'arrondi), aucune ligne
  où les bornes ou les indicateurs `FE_INVALID` et `FE_DIVBYZERO` diffèrent de
  l'ancien code, et 36 332 au signe d'un zéro près. Une relecture indépendante,
  sans point bloquant ; 159 contrôles verts)
- #160 (points AI.111 et AI.115 : le banc A/B de la CI,
  `.github/workflows/performance.yml`, qui construit et mesure dans le même job
  la base d'une pull request (le premier parent de son commit de fusion) et sa
  tête, en trois passages alternés, sur Ubuntu 24.04 (GCC, Clang, GCC avec
  `GAOL_PRESERVE_ROUNDING`), macOS 26 arm64, Visual Studio 2026 (x64, x86, x64
  avec la direction préservée) et MSYS2 (UCRT64, CLANG64), avec
  `.github/scripts/performance-ab.sh` et `compare-performance.py` généralisés de
  #150 (un tableau base / pull request / rapport dans le résumé du job, aucun
  temps ne fait échouer un job) et un test des outils de 19 tests ; `make perf`
  lance les dix lignes de `run_lines.sh` dans les trois builds et sur macOS, et
  l'outil de la CI les compare ; trois affirmations fausses trouvées par la
  relecture indépendante, corrigées ; `performance.yml` a réussi sur #160, #162,
  #163 et #164)
- #161 (point AI, ancien 112 : un second `cmake` dans le même dossier ne fait
  plus passer `GAOL_PREFER_AVX512` de ON à OFF sous `GAOL_PRESERVE_ROUNDING`
  (l'entrée garde la valeur dérivée, l'entrée interne
  `GAOL_PREFER_AVX512_DERIVED` la note, une valeur donnée reste jusqu'à
  `-UGAOL_PREFER_AVX512`) ; `tests/prefer_avx512_reconfigure.cmake` configure
  plusieurs fois le même dossier, échoue avec le `CMakeLists.txt` de
  `configure-clean`, et quatre mutants de la correction sont tués (CMake 3.14.7
  et 4.4.3, et 3.20.5 et 3.28.4 par le relecteur) ; les descriptions de l'option
  disent « +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and
  -1 » dans `CMakeLists.txt`, `meson_options.txt`, `configure.ac`, les trois
  gabarits de `gaol_configuration.h`, `doc/building.md`, `doc/three-builds.md`,
  le manuel et l'exemple 13 ; `configure` édité à la main, qu'autoconf 2.72
  régénère à l'identique (vérifié le 23 octobre) ; le test des bits du signe de
  zéro de `x * d` n'est pas fait)
- #162 (suite du point AN, d'après #154 : `pow(x, 2)` d'un intervalle passe par
  `sqr(x)` sous toutes ses formes (`pow(x, 2)`, `2u`, `2.0`, `[2]`, `gaol_pown`,
  `gaol_pown_ll`, `gaol_ieee1788::pown` et `pow`), 1,7 ns au lieu de 5,3 avec
  NEON et 2,2 au lieu de 5,2 avec la FPU sur un M2 (3,3 et 2,5 fois), l'exemple
  Goldstein-Price de 77 à 50 ms avec NEON ; `interval::sqr_upward()`, le corps
  de `sqr` sans son contrôle du sens d'arrondi, dans les trois builds,
  `pown_checked()` pour les autres puissances, et la branche K = 0 de
  `pown_bound()`, devenue inatteignable, supprimée ; 14 010 384 cas par build
  comparés bit à bit à l'ancienne bibliothèque : aucune différence de valeur, le
  signe d'un zéro de la borne basse change (c'est celui de `sqr(x)` de chaque
  build) et les indicateurs sont ceux de `sqr` ; `power_two_is_sqr()` de
  `tests/arithmetic.cpp` (6 695 700 vérifications, 615 832 échecs sans le
  routage) ; le texte de #154 (« +0 avec `pow` et −0 avec `sqr` ») était inexact
  pour NEON et FPU, `doc/simd.md` corrigé ; une relecture indépendante, sans
  point bloquant)
- #163 (point AI, ancien 110 : GCC pour Windows x86-64 reçoit `-mfma
  -mprefer-vector-width=128` dans les trois builds (`-mfma` seul laisse GCC
  vectoriser avec des registres de 256 bits sur une pile que l'ABI de Windows
  x64 n'aligne que sur 16 octets : bogue 54412 de GCC), si bien que CORE-MATH
  n'appelle plus un `fma()` logiciel ; sur MSYS2 UCRT64 (GCC 16.2), `pow(x, 3)`
  de 52,3 à 8,7 ns, `log` de 106,4 à 33,6, `cos` de 260,5 à 55,4.
  `.github/scripts/check-gcc-windows-fma.sh` fait échouer la CI si un objet a
  une instruction `%ymm` ou `%zmm` ou si les `vfmadd` manquent (0 ligne `%ymm`
  sur 79 objets dans la CI de la pull request). Quatre entrées de plus du job
  MSYS2 exécutent le chemin de `GAOL_PRESERVE_ROUNDING` avec mingw-w64 et ont
  montré deux défauts d'avant la pull request, avec mingw-w64 13 et plus sur
  x86-64 : `fesetround()` efface les six indicateurs de MXCSR (`gaol::cleanup()`
  et `restore_rounding()` aussi, même sans la préservation) et `fegetround()`
  joint par OU les champs RC des deux unités ; `gaol/gaol_fpu.h` lit et écrit
  désormais lui-même les registres (`GAOL_RND_MINGW64_X87`), et
  `tests/rounding_direction.cpp` compare l'unité x87, les indicateurs depuis les
  six directions, `cleanup()` et `restore_rounding()` (de 1 à 687 messages
  d'échec selon l'entrée sans la correction). Deux relectures indépendantes,
  dont les corrections qui les ont suivies n'ont pas été relues ; 163 contrôles
  verts)
- #164 (point C, textes, tests et ménage : la phrase « 4 doubles on the special
  cases » de `pow` supprimée de `doc/accuracy.md` (117) ; l'entrée « not tested
  » des compilateurs refusés du manuel reformulée (119) ; le piège de `namespace
  gaol { }` ajouté aux pièges de « Common errors » de `doc/using.md` et du
  manuel (120) ; un signe collé à un nombre incertain documenté, une espace
  étant nécessaire (87) ; la lecture quadratique en le nombre de chiffres
  documentée (88) ; le format `agreeing` d'un intervalle ponctuel documenté, un
  zéro s'écrivant `[0]` dans tous les formats (89) ; `tests/refused_options.sh`
  sonde le compilateur avec `-dM -E -x c++ /dev/null` et échoue au lieu de se
  dire sauté quand les en-têtes manquent (91) ; `GAOL_RND_SSE_REGISTER` ajouté
  aux `MACROS` de `.github/audit/compare.py` (94) ; `.continue/` ajouté au
  `.gitignore`, avec un commentaire (121) ; `gaol_performance` compilé en C++14
  dans les trois builds (122) ; et le C4702 de #148 : les `return`
  inatteignables après `gaol_ERROR()` retirés de `textToInterval()`, un job «
  Visual Studio 2026 x64 Debug, /W4 /WX » ajouté à `windows.yml`, `/wd4702` pour
  le parser bison dans `CMakeLists.txt` ; une relecture indépendante, sans point
  bloquant ; 173 contrôles verts)
- #165 à #167, #169 à #174 : voir le tableau de 2.5 (fusionnées les 23 et 24
  octobre)
- #176 (suite de #173, décidée le 24 octobre : le job Cygwin de `windows.yml`
  n'essaie plus les générateurs de CPack. L'étape avait servi à mesurer : CPack
  échoue avec TGZ, TBZ2 et ZIP sur le lien symbolique `README`, ce qui est écrit
  dans `doc/building.md`, `doc/three-builds.md` et l'issue #175 ; le test
  `cpack_stale_configure` dit déjà, par lui-même, quand CPack ne peut pas faire
  l'archive ; sans relecture indépendante, quinze lignes d'une étape informative
  ; fusionnée le 24 octobre)
- #180 (point AP, ancien 128 : un pointeur nul donné à `gaol::textToInterval()`
  (une chaîne ou deux, à l'une ou l'autre place), à
  `gaol_ieee1788::textToInterval()` et à `exactToInterval()` lève
  `input_format_error` ; ces fonctions prenaient un `const std::string&`,
  construit à l'appel avant GAOL, ce que le standard laisse indéfini
  (`std::logic_error` avec libstdc++). Des surcharges `const char*` (quatre pour
  `gaol`, deux en ligne pour `gaol_ieee1788`), y compris pour
  `gaol_ieee1788::textToInterval()`, qui rend le vide pour un texte mal formé :
  un pointeur nul est un appel faux, non un texte mal formé. `null_text()` de
  `tests/expressions.cpp` (onze appels ; 11 vérifications échouent sur 18 201
  sans les surcharges). Le test `numbers` du job « Debian 12 Bookworm arm64 »
  dépassait 300 s : un défaut de GCC 12.2 sur aarch64 (`precisions[]` de
  `decimal_output()` mal lu) que le choix de la nouvelle surcharge par les
  appels de `tests/numbers.cpp` faisait apparaître ; reproduit sans matériel ARM
  avec le GCC croisé 12.2 et qemu-user (68 s contre plus de 280 s), contourné
  par une vingtaine de `textToInterval(std::string(...))`, gardé sur décision du
  mainteneur. Une relecture indépendante, un point bloquant (le manuel ne
  compilait pas : `std::logic_error` sans `\_`), corrigé ; 192 contrôles verts ;
  fusionnée le 24 octobre)
- #181 (point AP, question de #147 : un `file` nul dans les trois constructeurs
  de `gaol_exception`, dans `gaol_warning()` et dans `gaol_error()` s'écrit «
  (unknown file) », et un message nul de `gaol_warning()` et de `gaol_error()`
  est un texte vide (décidé le 24 octobre, après l'ouverture). Avec libstdc++ un
  pointeur nul écrit sur un flux le met à l'état `bad`, et les diagnostics
  suivants étaient perdus ; `file()` n'est plus jamais nul pour les classes de
  GAOL. Les deux aides, `gaol_detail::known_file()` et `known_text()`, sont
  définies une fois, en ligne, dans `gaol/gaol_common.h` (d'abord dans un espace
  de noms anonyme de chaque source, déplacées à la demande du mainteneur).
  `says<Exception>()` et `null_pointers_in_diagnostics()` de
  `tests/expressions.cpp` : 9 vérifications échouent sur 18 198 sans la
  correction ; une relecture indépendante, aucun point bloquant ; CI verte
  jusqu'au commit 4010b4d, les deux derniers (l'aide dans `gaol_detail`, le
  merge de `configure-clean`) ayant été fusionnés avant que la CI les lance ;
  fusionnée le 24 octobre)
- #182 (points AD.85, AB.79 pour la lecture, et `<a, b>` : le lexeur tient
  l'exposant et ses comptes de chiffres en `long long`, car un `long` de 32 bits
  (Windows, i386, armhf) débordait pour un texte de plus de 536 870 411
  caractères : `"1e"` suivi de 536 870 498 chiffres 9 était lu [0, 2^-1074] au
  lieu de [DBL_MAX, +oo]. Un nombre qui peut dépasser le plus grand double ou
  passer sous le plus petit double normal est comparé exactement à DBL_MAX ou à
  2^-1022 avant d'être donné à `strtod()`, qui n'est plus appelé pour ceux qui
  sont au-delà : la lecture de `1e400`, `1.8e308`, `1e-310` ou `1e-400` ne lève
  plus `FE_OVERFLOW` ni `FE_UNDERFLOW`, bornes inchangées bit à bit (15 536
  textes comparés avec `configure-clean`, dont 11 762 à un calcul exact en
  Python). La lecture près de DBL_MAX garde son temps d'avant (+130 ns pour la
  comparaison) ; celle d'un sous-normal est 3 à 10 fois plus lente (voir
  `TODO.md`, PG). `gaol_literal()` refuse un `<a, b>` dont une borne n'est pas
  un point (`<[0.1], 0x1.9999999999999p-4>`). Tests :
  `readings_above_the_largest_double[]` et
  `readings_below_the_least_normal_double[]` de `tests/rounding_direction.cpp`
  (24 puis 20 vérifications échouent sans la correction, le piège compris sous
  glibc ; avec le piège activé, le processeur signale tout résultat sous-normal,
  même exact, si bien que les produits par 0 ne sont vérifiés que pour le
  drapeau) et `degenerate_bounds()` (21 sur 18 217). Le test de l'exposant de
  512 Mio, qui échouait sans la correction dans un conteneur Debian trixie i386
  (Docker, `long` de 32 bits), est retiré sur décision du mainteneur (1,5 Gio
  sur les jobs Windows x64) : rien ne garde plus le point 85. Fichiers générés
  régénérés après chaque commit (flex 2.6.4, bison 3.8.2). Une relecture
  indépendante, aucun point bloquant (elle a mesuré un temps 8 à 12 fois trop
  long pour `1.7e308` dans la première version, corrigé) ; 192 contrôles verts,
  dont un job MinGW relancé pour une erreur de l'exécuteur ; fusionnée le 24
  octobre)
- #183 (point AC, ancien 82 : `pow_rel` et `pow_exponent_rel` (`powRev1` et
  `powRev2`) rendent l'ensemble vide quand la puissance, l'exposant ou la base
  est `[+oo]` ou `[-oo]`, que seuls les intervalles construits à partir d'un
  registre SSE2 ou NEON peuvent être : `powRev1([+oo], [2])` rendait `[1, 1 +
  2^-52]`, `powRev2([+oo], [2])` `[0, 2^-1074]`, `powRev1([2], [+oo])`
  `[DBL_MAX, +oo]` et `powRev1([-oo], [0, 1])` `[1, +oo]`, là où `pow(x, [±oo])`
  est vide. `holds_no_real()`, qui reprend le test de `pow_standard_upward()`,
  est appelée pour la puissance K et l'exposant J dans `pow_rel_upward()`, pour
  K et la base H dans `pow_exponent_rel_upward()`, après les tests de l'ensemble
  vide ; le x (ou le y) à trouver n'a pas de garde, qui serait redondante (22
  050 appels sans aucune garde, par le relecteur).
  `pow_reverse_infinite_arguments()` de `tests/reverse.cpp` (`[+oo]` et `[-oo]`
  aux trois places, huit valeurs pour chacun des deux autres arguments,
  `pow_rel`, `pow_exponent_rel`, `powRev1` et `powRev2` avec et sans x) : 287
  vérifications échouent sur 1 399 741 sans la correction, et le relecteur a
  rendu chaque garde inactive tour à tour (35, 173, 34 et 65 échecs). Une
  relecture indépendante (GCC 15 et Clang 18, SSE2 et FPU, mutations), aucun
  point bloquant, trois remarques corrigées (la garde de l'inconnue, un sujet de
  commit et un commentaire inexacts) ; la branche NEON du test est compilée pour
  arm64 avec un simulacre de `interval(float64x2_t)`, non exécutée ; 191
  contrôles verts ; fusionnée le 24 octobre)
- #184 (point AB, ancien 79 pour les fonctions, et la phrase d'introduction des
  exceptions flottantes de `doc/using.md` et du manuel : `FE_OVERFLOW` et
  `FE_DIVBYZERO` ne sont plus levés pour un résultat sans borne infinie,
  l'ensemble vide compris, par `sqrt`, `nth_root` (ordres jusqu'à 2^32), `atan`
  (Visual C++), `sqrt_rel`, `nth_root_rel`, `sin`, `cos`, `tan`, `div_rel`,
  `atan_rel`, `atan2_rel_x`, `atan2_rel_y`, `atanh_rel`, `pow_rel` et
  `pow_exponent_rel`. Une sonde, hors dépôt, de 131 formes sur des opérandes
  tirés près de `DBL_MAX`, de 2^k et des sous-normaux a trouvé 20,3 millions
  d'appels fautifs avec `configure-clean` (SSE2, GCC 15), dans 34 formes, dont
  `pow_rel`, `pow_exponent_rel`, `atanh_rel` et `nth_root` d'ordres jusqu'à 2^32
  que le point ne nommait pas ; après, aucun avec les intervalles SSE2, les
  intervalles FPU et le chemin AVX-512, et l'empreinte des bits des bornes de
  chacune des 131 formes est celle de `configure-clean` (au signe d'un zéro
  près). Corrections de `gaol/core/gaol_interval_core.cpp` : des quotients et
  des produits saturants (`quotient_up_sat()`, `quotient_dn_sat()`,
  `product_up_sat()`, `product_dn_sat()`, `quotient_sat()`) pour `div_rel` (le
  corps des intervalles FPU et NEON devient `div_rel_upward()` ; les intervalles
  SSE2 gardent leur code vectoriel, avec un test fait dans les registres),
  `atan2_rel_x`, `atan2_rel_y` et l'amorce de `pow_rel` ; les racines mises à
  l'échelle par des puissances exactes de 2 au-dessus de 2^1000
  (`square_down_below()`, `square_up_equals()`, `cube_up_equals()`,
  `scaled_proofs`), non par le produit fusionné `fma(u, u, -v)` que proposait le
  point, qui aurait dépendu de l'instruction ou de son émulation ; `((p -
  x)/p)/n` dans Newton ; `sqrt()` NEON par le chemin générique au-dessus de
  2^1000 ; la demi-largeur `0,5 Ir + 0,5 Il` pour `sin` et `cos` ;
  `tan([DBL_MAX])` sans calcul ; `atanh_rel()` qui pose `±oo` sans appeler
  `atanh(1)` (`atanh()` garde son drapeau, la borne est infinie) ; `atan_lo()`
  et `atan_hi()` qui rendent les bornes de pi/2 à partir de |x| = 2^54, car
  `cr_atan()` de CORE-MATH calcule `x + x` pour un NaN et déborde avec Visual
  C++ à partir de 2^1023 ; pour `pow_rel` et `pow_exponent_rel`,
  `pow_up_without_overflow_exception()` (le seul endroit de la bibliothèque qui
  masque des exceptions, pour les puissances dont le log2 est à 10^-9 de 1024 :
  MXCSR sur x86, `<cfenv>` ailleurs) et un raccourci de `pow_rounded_up()` pour
  une puissance inférieure à 1 et |y| au moins 2^450 (`cr_pow()` calcule `rh *
  rh`, qui déborde à partir de |rh| = 2^512). `doc/using.md` et le manuel ne
  disent plus qu'une borne infinie vient d'une division par zéro ou d'un
  débordement (`1/[0, 1]` n'a aucun drapeau depuis #121), gardent `log([0, 1])`
  et `[1e308]*10`, et listent les fonctions corrigées ; `doc/accuracy.md` dit le
  signe d'un zéro de `div_rel` avec les intervalles SSE2. Tests de
  `tests/rounding_direction.cpp` :
  `flag_functions_raise_no_exception_for_a_finite_result()` (29 appels sur 20
  000 tirages chacun) et `trap_cases()` (24 cas, aux bornes les plus fines, à un
  ou deux doubles près pour trois, sans drapeau et dans un processus fils où
  `feenableexcept()` active les pièges) : 93 252 vérifications échouent sur 1
  135 741 avec les sources de `configure-clean`. Temps : sans changement
  visible, sauf `pow_rel` (348 puis 383 ns, +10 %) et `pow_exponent_rel` (165
  puis 183 ns). Une relecture indépendante (cinq configurations, 144 fonctions,
  empreintes sur 1,5 million de tirages par fonction), aucun point bloquant,
  quatre remarques corrigées (dont un test scalaire qui coûtait 13 % à
  `div_rel`). La CI a demandé quatre commits de plus : `same_interval()`
  inutilisée (AppleClang `-Werror`), `fesetenv()` de MinGW-w64 12 à 14 qui
  laisse des drapeaux levés et `fesetexceptflag()` qui plante (d'où MXCSR sur
  x86), `atan` avec Visual C++, et le drapeau que MXCSR laissait avec Visual C++
  x86 en Release (d'où `<cfenv>` pour lui) ; une branche jetable,
  `debug-msvc-flags`, a servi au diagnostic ; 192 contrôles verts ; fusionnée le
  24 octobre)

- #186 (point AP, ancien 131 : `add_bounds()`, `sub_bounds()`, `mul_bounds()`,
  `div_bounds()` et `sqr_bounds()`, les noyaux que les opérateurs des
  intervalles SSE2 appellent sur les bornes en registres, étaient déclarés dans
  `gaol_core` avec la visibilité par défaut, dans des en-têtes installés : des
  noms et des symboles de l'espace de noms de l'interface, et un appel ambigu
  pour un programme qui ouvre `gaol_core` et écrit une fonction du même nom et
  du même type. Ils passent dans `gaol_detail`, comme les autres aides internes
  ; ceux des intervalles NEON aussi, la décision Q15a ne nommant que SSE2 («
  très bien », 25 octobre). Les déclarations et les définitions sont entre deux
  `} // namespace gaol_core` et `namespace gaol_core {`, avec un `using
  namespace gaol_core;` dans chaque corps : aucune ligne de calcul ne change,
  chemin AVX-512 compris. `test_kernels_are_not_in_gaol_core` de
  `tests/misc.cpp` déclare des fonctions de même nom et de même type, ouvre
  `gaol_core` et vérifie par `static_assert` que l'appel trouve les siennes (le
  test ne compile pas, appel ambigu, sans le déplacement), puis appelle les cinq
  noyaux sur des bornes exactes en doubles. Une relecture indépendante, aucun
  point bloquant, remarques corrigées (un appel de `sqr_bounds()` non qualifié
  dans la branche AVX-512, une partie du test qui comparait les noyaux à
  eux-mêmes, `std::declval` d'un type vecteur, l'ordre de `doc/tests.md`) ;
  testée en natif sur un Apple M2 (57 tests, `-Werror` sans avertissement) ; 191
  contrôles verts ; fusionnée le 25 octobre)
- #187 (point AP, ancien 129 : `sqrt_bounds()` des intervalles NEON prend la
  partie de x dans [0, +oo] par les bits de signe (`vcltzq_s64` et `vbicq_u64`)
  et non par `vmaxq_f64(…, 0)`, dont un compilateur pouvait permuter les
  opérandes : avec `FPCR.AH` (FEAT_AFP, que GAOL n'efface pas), `FMAX` rend le
  second opérande pour `+0` et `-0`, et `sqrt([-0, r])` aurait eu une borne NaN.
  Identique bit à bit à l'ancien code sur les 9 604 paires de valeurs spéciales
  et 20 millions de paires tirées (programme jetable, sous qemu). Un bloc de
  `tests/rounding_direction.cpp` (aarch64) met `AH` quand le processeur le
  retient et compare les sommes, différences, produits, quotients, carrés et
  racines avec `AH` mis et effacé ; l'Apple M2 et QEMU 7.2 et 8.2 ne retiennent
  pas le bit (le bloc le dit et ne vérifie rien), QEMU 10.0 (`-cpu max`, dans
  une image Debian 13 locale, supprimée ensuite) le retient : 441 paires
  d'opérandes par opération, 0 échec, et 189 vérifications échouent avec les
  opérandes de l'ancien maximum échangés (`sqrt([-0, -0])` rend `[-nan, -0]`).
  `doc/simd.md` et `doc/tests.md` dits. Une relecture, aucun point bloquant,
  plusieurs remarques corrigées ; M2 : 766 654 vérifications de
  `rounding_direction` ; 191 contrôles verts ; fusionnée le 25 octobre)
- #190 (point Q, reste de #146 : `bisect(ratio)` et `is_bisectable()`
  dépendaient du mode FZ de l'appelant pour des bornes sous-normales, que
  flush-to-zero et denormals-are-zero lisent comme des zéros. `is_bisectable()`
  comparait `next_float(left()) < right()` en doubles, sans vérifier la
  direction ni effacer les modes (faux pour tout intervalle aux bornes
  sous-normales, avec ou sans `GAOL_PRESERVE_ROUNDING`) ; `bisect(ratio)`
  refusait un rapport sous-normal comme 0 et, avec `GAOL_PRESERVE_ROUNDING`,
  rétablissait les modes avant de comparer le point de coupe aux bornes (100 099
  coupes fausses sur 200 000 intervalles tirés, sur x86 avec denormals-are-zero
  ; le chiffre de 634 sur ARM n'est pas reproduit tel quel). `is_bisectable()`
  compare les clés entières des bornes (`gaol_detail::bound_key()`, un double
  entre elles si les clés diffèrent d'au moins 2 ; plus de `nextafter()`) ;
  `bisect(ratio)` compare le rapport par `bound_greater()` et `bound_less()`,
  remet le point de coupe dans [l, r] et le décale d'un double
  (`bisect_step_toward()`, par les bits) avant `GAOL_RND_LEAVE()`, et construit
  aussi les deux parties avant (construites après, `[c, r]` de deux sous-normaux
  sortait vide avec GCC 15 ; la cause, probablement une comparaison que le
  compilateur ne sait pas séparée par un changement de mode, n'est pas
  vérifiée). Le test de `tests/rounding_direction.cpp`, dans le bloc des modes
  qui vident les sous-normaux (16 intervalles, 8 rapports de 2^-1074 à 1 −
  10^-9, chaque mode et chaque direction ; référence en multiples de 2^-1074) :
  2 280 vérifications échouent avec les sources de `configure-clean` avec les
  intervalles SSE2, 4 008 avec `GAOL_PRESERVE_ROUNDING`, 808 sur un Apple M2 (un
  état antérieur du test). Une relecture, aucun point bloquant, des sondes
  écrites par elle (350 intervalles, 117 986 vérifications par build), plusieurs
  remarques corrigées ; 191 contrôles verts ; fusionnée le 25 octobre)
- #188 (point AP, ancien 132 : le noyau empaqueté de `pown` (deux voies,
  multiplication-addition fusionnée), qui n'existait que pour SSE2 avec FMA,
  existe pour les intervalles NEON, en `float64x2_t` avec `vmulq_f64` et
  `vfmaq_f64` (`a * b - c` par `vfmaq_f64(-c, a, b)`, la négation étant exacte).
  Bornes identiques bit à bit : le hachage de 4 millions de `pow(x, n)` est
  `494dcfe17924a141` sur x86 et sur aarch64, `diffpow.py` donne 70 500 lignes
  identiques sur un M2, un mutant fait à la main fait échouer `arithmetic`,
  `elementary` et `other_functions`. Le gain est faible, loin du 1,5 attendu :
  `pow(x, 3)` 6,07 / 5,68 ns sur le M2 (1,07), 1,23 avec GCC et 0,90 avec Clang
  sur le Neoverse de la CI (les rangées non touchées y bougent de 5 à 13 %). À
  la demande du mainteneur (25 octobre), les noyaux sont répartis par sorte
  d'intervalles : les opérations des deux voies sont une classe par sorte
  (`pown_scalar_ops` dans `gaol_interval_core.cpp`, qui a aussi le noyau en
  doubles `large()`, `pown_sse_ops` dans `gaol_interval_sse.cpp`,
  `pown_neon_ops` dans `gaol_interval_neon.cpp`, `pown_er_ops` dans
  `gaol_interval_avx512.cpp`), `pown_products<Ops>()` et `pown_powers<Ops>()`
  sont communs et placés avant les inclusions, `pown_large_inline()` est défini
  à la fin du fichier de chaque sorte, et `GAOL_AVX512_TARGET` passe
  d'`avx512.cpp` à `core.cpp`. Après le déplacement : le même hachage pour SSE2
  avec et sans FMA, FPU, AVX-512 avec et sans préservation et NEON ; le banc A/B
  x86 sans changement (6,34 / 6,20 ns) ; Clang 18 avec AVX-512 en `-Werror`.
  `tests/tools/pow/mutate.py` : les mutants disent leur fichier, dix `neon-*`
  sont ajoutés (non lancés : il faut un processeur ARM), trois mutants périmés
  sont remis à jour. Avec `FPCR.AH` mis (QEMU 10.0), le même hachage. Deux
  relectures, aucun point bloquant ; M2 : 57 tests, `-Werror`, `diffpow.py`,
  noyau FPU compris ; 191 contrôles verts ; fusionnée le 25 octobre)
- #189 (point AC, reste du 82 : `interval(const __m128d&)` et `interval(const
  float64x2_t&)` rendent l'ensemble vide pour les voies de `[+oo]` et de `[-oo]`
  (une voie à -oo : `_mm_cmpeq_pd` pour SSE2, les bits pour NEON), qui ne
  contiennent aucun réel et que nul autre constructeur ne fait ; sqr, `pow`,
  `exp`, `div_rel` et `sqrt_rel` les prenaient pour des intervalles. Les 36
  usages internes (les opérateurs, `sqr()`, `rnd_keep()`, les constantes,
  `divide_general()`, `sqrt()`, `pown_large_inline()`, les fonctions de NEON)
  passent par `interval(registre, gaol_detail::unchecked_bounds)`, trouvés en
  marquant provisoirement le constructeur à un argument `[[deprecated]]` et en
  compilant en SSE2, en SSE2 avec AVX-512 et pour NEON (compilation croisée),
  refait après chaque fusion ; les gardes de #183 restent le filet. Coût de la
  garde pour qui construit depuis un registre : 1,086 ns avec et sans (x86), les
  opérateurs à 1,00 sur le M2. `tests/elementary.cpp` : le registre de `[+oo]`
  et de `[-oo]` est vide et six fonctions (`gaol_ieee1788::pow`, `gaol::pow`,
  `sqr`, `exp`, `div_rel`, `sqrt_rel`) le sont aussi, les registres des
  intervalles qui existent sont gardés, une voie à -oo et l'autre finie donne le
  vide ; 13 vérifications échouent sans la garde ; `elementary` et `reverse`
  bâtissent `[+oo]` avec le constructeur sans garde pour continuer d'éprouver
  les gardes de #183. GCC 12.2 sur aarch64 lisait de mauvaises valeurs dans une
  boucle sur un tableau de structures du test (`-O2` et `-O3`) : une fonction
  par cas. Une relecture, aucun point bloquant, plusieurs remarques corrigées ;
  M2 : 57 tests dans trois builds, banc A/B entre 0,98 et 1,03 ; conflits de
  texte avec #186 puis #188 résolus en fusionnant `configure-clean` ; 191
  contrôles verts (un job macOS 14 Rosetta a échoué une fois sur `arithmetic`,
  `gaol_ieee1788::pow(x, [2])` attendu vide, et est passé à la relance) ;
  fusionnée le 25 octobre)
- #191 (point PG.6, la division du chemin AVX-512 : `er_div_low()`,
  `er_div_high()` et `er_div2()` de `gaol/core/gaol_interval_avx512.cpp` font
  une ou deux divisions scalaires à arrondi intégré (`vdivsd {ru-sae}`) là où
  trois endroits divisaient encore en 512 bits : `fast_div_by()` (`x / d` et `x
  /= d`), les 14 divisions de `div_unguarded()` (l'aiguillage d'un diviseur qui
  contient 0) et le `1/h` des puissances négatives (`pown_er_ops::div`) ; plus
  aucune division de 512 bits dans la bibliothèque. La description de PG.6 et
  `doc/simd.md` disaient que l'idée n'avait pas été essayée pour `/` : le `x /
  y` de l'interface, `div_bounds()`, la faisait depuis cf60ef6. Bornes
  identiques bit à bit : le hachage de 4,3 millions de résultats (`x / y`, `x /
  d`, `x /= d`, `pow(x, n)` pour onze exposants négatifs, les quatre sens, FTZ
  et DAZ effacés et posés, MXCSR compris) est `fdfc6b07716f6333` avant et après,
  et celui sans MXCSR est celui du build SSE2 ; cinq mutants du code changé sont
  tués par les tests existants ; dix des 14 divisions de `div_unguarded()` ne
  sont pas atteignables par l'interface, leur égalité repose sur l'algèbre des
  voies (relue). Mesures (i7-1185G7, Clang 21, `GAOL_PRESERVE_ROUNDING=ON`,
  meilleur temps) : `x / d` de 3,62 à 2,76 ns pour d > 0 (0,76), de 3,66 à 3,01
  pour d < 0, `x /= d` de 3,64 à 2,82 ; les diviseurs avec 0, les puissances
  négatives et les témoins au bruit près. Le banc A/B de la CI n'a aucune ligne
  `x / d` ; ses lignes bougeaient de 30 % pour un `add_bounds()` identique octet
  pour octet, dont seule l'adresse changeait (l'effet de placement du 105), et
  `-falign-functions=64` pour les deux builds ramène tout entre 0,98 et 1,03.
  Une relecture indépendante, aucun point bloquant, des phrases de `doc/simd.md`
  corrigées ; CI verte ; fusionnée le 25 octobre)
- #192 (point PG.106 a, puis, à la demande du mainteneur, NEON avec tous les
  compilateurs de l'arm64 : `GAOL_NEON_MSVC` (`cl` pour `_M_ARM64`) ouvre la
  condition de `gaol/gaol_config.h` qui refusait NEON ; `cl` n'a pas d'asm sur
  ARM64, FPCR est lu et écrit par `_ReadStatusReg(ARM64_FPCR)` et
  `_WriteStatusReg()`, avec `_ReadWriteBarrier()` avant et après l'écriture
  (`fpcr_get()` et `fpcr_set()`), et `reread_bounds()` et
  `rnd_keep(float64x2_t)` n'ont pas d'asm (des `double` volatils) ; clang-cl et
  le Clang de MinGW-w64 et de MSYS2 lisent et écrivent FPCR par l'asm GNU comme
  sous Linux (condition `__aarch64__ && __ARM_NEON && (__GNUC__ || __clang__)`,
  le `static_assert` des valeurs `FE_*` retiré sous Windows). Les trois builds :
  une sonde pour `cl` et une pour les autres compilateurs avec CMake et meson,
  la ligne `#error` de configure retirée (`configure` régénéré, 11 lignes). Le
  `mid()` de NEON reprend le contournement des intervalles SSE2 et FPU,
  `rnd_keep()` des moitiés : `cl` (`/O2 /fp:strict`) réécrit `(-.5)*l + .5*r` et
  `mid([2^-1074, DBL_MAX])` rendait le point `DBL_MAX/2` (trouvé par les jobs
  arm64 de la CI). Les opérations NEON de Visual C++ effacent FZ et FIZ, ce que
  ses intervalles FPU ne faisaient pas. Tests : FPCR lu et écrit pour les trois
  cas, le test de FIZ tourne pour `cl`. CI : les jobs arm64 attendent `neon`, et
  six jobs de plus (Visual Studio 2026 arm64 avec la direction préservée, FPU,
  clang-cl arm64 FPU, MSYS2 CLANGARM64 avec et sans la direction préservée,
  meson Visual Studio 2026 arm64). Banc A/B (runners arm64 de GitHub, FPU puis
  NEON, ns) : Visual C++ `x + y` 2,30 à 1,43, `x * y` 10,77 à 5,39, `x / y`
  10,08 à 5,40, `sqrt` 22,99 à 7,24, ligne de 15 `+` 43,13 à 13,26 ; clang-cl `x
  * y` 5,71 à 5,19, `x / y` 4,38 à 5,36 (il perd : voir PG.8 de `TODO.md`, fait
  par #225, et #195), `sqrt` 11,02 à 5,65. Un script de modification de
  `meson.build` y avait inséré une copie de 300 lignes (775 à 1097), que meson
  exécutait en dernier
  (clang-cl et MinGW-w64 seraient restés en FPU sans qu'aucun job le voie) :
  trouvée par le relecteur. Deux relectures indépendantes ; GCC 12.2 croisé sous
  qemu (`rounding_direction`, `misc`, `arithmetic`), un Apple M2 par la session
  MACarm2 (55 tests sur 55 en défaut, avec `GAOL_PRESERVE_ROUNDING=ON` et
  `-Werror`), MSVC 19.44 et 19.51 pour ARM64 par Compiler Explorer (bibliothèque
  et cinq tests compilés, assembleur des noyaux lu : `msr FPCR` précède la
  première opération flottante, qui précède la restauration) ; 198 contrôles
  verts ; fusionnée le 25 octobre)
- #193 (SSE2 sur Windows 32 bits avec Visual C++ et clang-cl, à la demande du
  mainteneur : les bornes d'un intervalle sont rangées dans
  `gaol_detail::unaligned_xmm`, deux `double` d'alignement 8 chargés par
  `_mm_loadu_pd` et rangés par `_mm_storeu_pd`, qui se convertit en `__m128d` et
  depuis lui (les 200 emplois de `xmmbounds` et de `get_xmminterval()` ne
  changent pas) ; la macro `GAOL_SSE2_UNALIGNED_STORAGE` (`gaol/gaol_config.h`)
  le décide d'après la cible (`_WIN32` sans `_WIN64`, `_MSC_VER`, SSE2), et un
  réglage de développeur de CMake la pose pour Linux, où deux jobs de
  `linux.yml` passent toute la suite de tests dans cette forme ; les allocateurs
  de classe (16 octets) n'existent plus dans cette forme et l'`#error` « le
  compilateur doit demander de la mémoire alignée » ne vaut plus pour elle.
  `GAOL_VECTORCALL` vaut `__vectorcall` sur x86 32 bits aussi. Un défaut trouvé
  en chemin par le job x86 avec la direction préservée : `cl` renvoie un
  `double` dans ST0 et le calcule sur l'unité x87 (le `fdiv` de
  `quotient_sat()`), dont la direction restait fausse ; `GAOL_RND_ENTER_SSE()`
  et `GAOL_RND_LEAVE_SSE()` deviennent les macros complètes avec Visual C++ pour
  x86. Le test `test_intervals_aligned_on_8_bytes` de `tests/misc.cpp` a des
  dents (un chargement aligné fait mourir le programme par SIGSEGV) ; coût du
  stockage en deux `double` sur x86-64 : aucune ligne hors du bruit (0,91 à
  1,11). Banc A/B de la CI (Windows 32 bits, FPU puis SSE2, ns) : Visual C++ `x
  * y` 10,65 à 9,38, ligne de 15 `+` 206,0 à 123,4, ligne de 13 `+ - * /` 215,2
  à 112,7 ; clang-cl `x * y` 9,72 à 7,66, ligne de 15 `+` 183,8 à 100,6 ;
  `__vectorcall` sans différence au-delà de 5 %. Les trois builds : CMake et
  meson ne laissent plus SSE2 de côté pour ces compilateurs, configure accepte
  le Clang pour une cible de Visual C++ sans lui donner `-faligned-new=8`, et
  l'audit des trois builds compare la macro. Une relecture indépendante (201
  emplois lus), aucun point bloquant ; MSVC 19.44 et 19.51 pour x86 par Compiler
  Explorer (compilation seulement, l'exécution échoue avec 0xC000007B) ;
  conflits de texte avec #192 résolus en fusionnant `configure-clean` ; CI verte
  sur le dernier commit ; fusionnée le 25 octobre)
- #194 (le build universel de macOS, à la demande du mainteneur :
  `CMakeLists.txt` le reconnaît (plusieurs architectures dans
  `CMAKE_OSX_ARCHITECTURES`), saute les sondes, qui échouaient pour l'une des
  architectures, et pose `GAOL_UNIVERSAL_SSE2` et `GAOL_UNIVERSAL_NEON` ;
  `cmake/gaol_configuration.h.in` les change en `GAOL_USING_SSE2_INSTRUCTIONS`
  et `GAOL_USING_SSE3_INSTRUCTIONS` (`__x86_64__`) et en
  `GAOL_USING_NEON_INSTRUCTIONS` (`__aarch64__`) : le préprocesseur de chaque
  tranche choisit, sans drapeau. Le fusionné multiplie-addition et le chemin
  AVX-512 restent éteints (leurs sondes échouent pour une architecture) ;
  configure et meson ne font pas de build universel (documenté). Avant, les deux
  tranches calculaient avec le FPU sans que rien le dise. Nouveau job `macOS 26
  universal (arm64 and x86_64)` : les macros de chaque tranche relues par `c++
  -arch ... -dM -E`, 41 tests en natif, 29 programmes de test de la tranche
  x86_64 sous Rosetta, un par un (`arch -x86_64 ctest` échoue avec le `ctest`
  d'Homebrew, arm64 seul), et la première ligne de `gaol_performance` pour
  chaque tranche. Un relecteur indépendant, aucun point bloquant ; un Apple M2
  (MACarm2) : le build universel passe, `lipo` dit `x86_64 arm64`, la tranche
  x86_64 y est compilée et liée seulement (Rosetta n'y est pas installé) ; Linux
  x86-64 et GCC 12.2 croisé sous qemu après la fusion de `configure-clean` ; CI
  verte sur le commit qui précède cette fusion, qui a eu lieu quand la CI du
  commit de fusion n'avait pas commencé ; fusionnée le 25 octobre)

- #196 (tâche PD, première des deux pull requests : le point 130 et des restes
  de textes. `process.md` : l'en-tête porte une date et un commit (décidé le 22
  octobre, Q9c), le §6.1 une phrase pour une machine sous Ubuntu 24.04 (Q9a), le
  §4.11 « Clang 21 (depuis le 13 octobre) » et la colonne avec la direction
  préservée de `doc/compare/performance.md`, le §9 et le §3.4 disent que
  l'en-tête et le §12 se mettent à jour avec les registres, et cinq pièges de
  plus au §11 (le compteur d'allocations de `tests/expressions.cpp` avec une DLL
  de Windows, #149 ; l'`asm volatile` du registre de contrôle et le test qui
  construit son intervalle dans la même fonction, #150 ; le script qui duplique
  300 lignes de `meson.build`, #192 ; Visual C++ pour ARM64, #192 ;
  `arch -x86_64 ctest` et `! grep` sous `bash -e`, #194), dont trois énoncés de
  `TODO.md` corrigés après la relecture (`! grep` ne fait échouer l'étape que
  s'il n'est pas sa dernière commande, 22 caractères dans l'objet pour libc++,
  l'`asm` avec « memory » ordonné avec la mémoire). `doc/accuracy.md` ne cite
  plus `interval(sl, su)`. Le build par défaut de `run.sh` s'appelle « default »
  (SSE2 sur x86, NEON sur arm64) dans `itf1788.py`, `itf1788.md`,
  `doc/compare/README.md` et `tang2021.md`, sauf où une phrase décrit une mesure
  faite sur x86. Une relecture indépendante, un point bloquant (`! grep`),
  corrigé ; les trois derniers commits (§4.11 deux fois, libellés de
  `tang2021.md`) n'ont pas été relus. Le job « Ubuntu 26.04 arm64 Clang » a
  échoué au premier passage, sur le bloc `FPCR.AH` de `rounding_direction`, puis
  est passé à la relance (issue #198) ; fusionnée le 25 octobre, avant la fin de
  sa CI)
- #197 (tâche PD, seconde pull request : le point 7 de la tâche, les mutants de
  `tests/tools/pow/mutate.py`. Les cinq mutants qui ne s'appliquaient plus
  (`std-empty-y-unchecked`, `std-infinite-exponent-unchecked`,
  `corner-lower-not-exact`, `corner-upper-no-limit`, et `er-division-downward`
  depuis #191, que `TODO.md` ne comptait pas) suivent le code de #183
  (`holds_no_real()`), de #184 (`quiet`) et de #191 (`er_div2()`) ;
  `std-empty-y-unchecked` est équivalent parce que ses deux seuls appelants
  rendent le vide avant d'appeler `pow_standard_upward()`, le texte de
  `survives` qui disait que `rounding_direction` le tue est réécrit ; quatre
  mutants de plus pour `er_div_low()`, `er_div_high()` et `er_div2()`, tués par
  `arithmetic` (104 mutants). Les dix `neon-*` ont tourné sur l'Apple M2 par la
  session MACarm2 : 8 tués, 2 équivalents, aucun survivant. Deux mutants ne
  tenaient qu'à 1 et 5 vérifications d'`arithmetic` (`powers-of-c`,
  `inverse-first-order`, leurs jumeaux de SSE2, d'AVX-512, du FPU et de NEON),
  d'où deux changements de `tests/arithmetic.cpp` : le tableau des grandes
  puissances négatives passe de 6 à 46 lignes (bornes de mpmath ; le script
  `tests/tools/pow/negative_power_rows.py` les écrit et le relecteur en a
  recalculé 40 sur 40 sans mpmath, en rationnels exacts), et 12 736 points de
  plus pour `pow([-c], n)` (c à 16 doubles de 1, n de 2 à 200). Avant, après :
  `inverse-first-order` 5 puis 44 vérifications en échec, `powers-of-c` 1 puis 5
  (un point de la grille, c = 1 + 2^-51 et n = 21, était déjà dans la boucle
  existante ; des tirages au hasard et une grille jusqu'à 64 doubles de 1 n'en
  donnaient pas plus). `arithmetic` passe sans mutant en SSE2 avec FMA, AVX-512,
  FPU et NEON, avec GCC 15.2, Clang 18 et Apple clang 21, et en
  `-Wall -Wextra -Werror`. Deux relectures indépendantes, aucun point bloquant ;
  la marge « 2^8 fois 2K » du commentaire était fausse pour n < 0 (au moins 13
  fois 2K avec `pown_bound_inverse()`), corrigée ; les quatre mutants de
  `er_div` (`20ec5f8`), ajoutés après la première relecture, n'ont pas eu de
  relecteur : chacun est tué par les tests ; fusionnée le 25 octobre, avant la
  fin de sa CI)
- #199 (hors des tâches, à la demande du mainteneur : les neuf fichiers
  `gaol_interval_core.*`, `gaol_interval_neon.*`, `gaol_interval_fpu.*`,
  `gaol_interval_sse.*` et `gaol_interval_avx512.*` passent de `gaol/` à
  `gaol/core/` (`git mv`, renommages reconnus à 98-100 %), sans qu'une ligne de
  calcul change. Les includes (`"gaol/core/gaol_interval_core.h"`...), les trois
  builds (CMake : `GAOL_SOURCES` et une liste `GAOL_CORE_HEADERS` ; autotools :
  `gaol/Makefile.am`, avec `gaol/Makefile.in` régénéré par automake 1.18.1 ;
  meson : `gaol/meson.build`), `.github/scripts/headers.sh` et tous les chemins
  `gaol/gaol_interval_{core,neon,fpu,sse,avx512}` des commentaires, de la
  documentation, des tests, des outils (`tests/tools/pow/mutate.py`), de la CI
  et des registres deviennent `gaol/core/...`. Les quatre en-têtes
  `gaol_interval_{core,fpu,neon,sse}.h` sont installés dans `include/gaol/core/`
  (avant : `include/gaol/`), comme ceux du parser dans `include/gaol/parser/`,
  sans en-tête de renvoi. `gaol_interval_fpu.cpp` rejoint les trois autres
  `.cpp` inclus dans l'`EXTRA_DIST` de `gaol/meson.build`. Le lexeur et le
  parser, régénérés, sont identiques. En local : CMake SSE2 avec tests et
  exemples, 61 sur 61 ; CMake FPU et chemin AVX-512, la bibliothèque ; meson, 29
  réussis et 2 sautés ; autotools, `make check` réussi et `make distclean` sans
  reste ; les mêmes 23 en-têtes installés par les trois builds, `headers.sh`
  sans échec sur chacun. Pas de relecture indépendante (demande du mainteneur) ;
  `check_branch` échoue sur `doc/differences.md`, que le mainteneur a gardé,
  avec les registres, dans la pull request ; 47 lignes passent 80 colonnes,
  laissées ; 201 jobs verts sur le dernier commit de la branche, NEON, Windows
  et macOS compris ; fusionnée le 26 octobre)
- #200 (hors des tâches, à la demande du mainteneur : les trois builds ont les
  mêmes options, celles de l'utilisateur, et le reste est décidé par des tests
  qui compilent et exécutent. Les options : `GAOL_PRESERVE_ROUNDING`,
  `GAOL_SIMD` (SSE2 sur x86, NEON sur ARM 64 bits, le FPU sinon ; `GAOL_ARM64`,
  `--enable-arm64` et `enable-arm64` ne sont plus des options), `GAOL_COVERAGE`
  (`--enable-coverage` et `make coverage` pour configure, `enable-coverage` et
  `ninja gaol-coverage` pour meson, `coverage` étant réservé par meson),
  `WITH_TESTS`, `WITH_EXAMPLES`, `BUILD_SHARED_LIBS` (la bibliothèque statique
  est le défaut des trois builds : configure et meson construisaient les deux),
  `CMAKE_BUILD_TYPE`, le code indépendant de la position, et
  `CMAKE_OSX_ARCHITECTURES` (le build universel de macOS aussi avec autotools et
  meson, par `-arch` plusieurs fois dans les drapeaux). Décidés par la
  configuration : les instructions FMA (prises quand la machine exécute un
  programme compilé avec elles ; en compilation croisée, laissées de côté sauf
  `-DGAOL_MACHINE_RUNS_FMA=1`, `gaol_cv_machine_runs_fma=yes` ou
  `-Dmachine-runs-fma=true`, et de même pour AVX-512), le chemin AVX-512 (il
  suit `GAOL_PRESERVE_ROUNDING` : les quatre builds mesurés dans `doc/simd.md`
  donnent, sur un i7-1185G7 à demi-largeur, une médiane de 2,80 avec la
  direction préservée et de 0,83 sans), l'entier 128 bits (les deux moitiés
  seulement sans type du compilateur) et le débogage (le type `Debug`). Les
  anciennes options restent comme réglages des développeurs : lues avec
  `DEFINED` par CMake, sans aide dans `configure --help`, marquées
  `[developers]` par meson ; `--enable-optimize` est supprimée. Le test
  `automatic_configuration` remplace `prefer_avx512_reconfigure` et échoue sur
  l'ancien `CMakeLists.txt` à six endroits ; le test d'exécution de FMA de
  Visual C++ et de clang-cl exécute l'intrinsèque `_mm_fmadd_sd` au lieu
  d'appeler `std::fma` ; l'audit des trois builds est inchangé. Les workflows
  passent de `GAOL_ARM64=OFF` à `GAOL_SIMD=OFF`, deux jobs « bibliothèque
  partagée » et deux jobs de build universel de macOS s'y ajoutent. Une
  relecture indépendante, aucun point bloquant, tous ses constats corrigés
  (`range()` de meson 0.58, le manuel et des commentaires, CORE-MATH sans les
  compteurs de gcov avec CMake, une entrée d'un ancien répertoire de build,
  `make coverage` sans `--enable-coverage`). En local : CMake (défaut, direction
  préservée, FPU, Clang 18, Debug avec ASan et UBSan, `-Werror` avec GCC et
  Clang) à 100 % ; autotools et meson, avec installation, `headers.sh` et
  `tests.sh` ; `make coverage` 94,1 % et `ninja gaol-coverage` 94,0 %. Le
  premier passage de la CI a trouvé deux défauts de meson (`has_header()` lance
  le préprocesseur, que clang refuse avec plusieurs `-arch`, et le test
  `automatic_cleanup` avec la bibliothèque partagée), corrigés ; 206 jobs verts
  sur le dernier commit, les trois builds universels de macOS compris ;
  fusionnée le 26 octobre à 18 h 45 UTC)
- #201 (hors des tâches ; le point 92 de `TODO.md`, ancien AE : les sources C de
  CORE-MATH reçoivent les mêmes drapeaux avec CMake, autotools et meson,
  `-std=gnu99`, `-msse2 -msse3` là où les intervalles SSE2 sont pris,
  `-fvisibility=hidden`, et `-ffloat-store` du C avec configure ; avant, CMake
  seul donnait les deux premiers, configure laissait la norme au compilateur
  (C23 avec GCC 15) et meson prenait `gnu11` ; l'audit des trois builds compare
  maintenant un source C de CORE-MATH, `sin.c` (`make_probe.py c`, la commande
  de compilation du C lue dans `compile_commands.json` et dans `make -n -C 3rd`,
  drapeaux, norme, optimisation et macros comparés) ; il échoue contre les
  sources de #200 (`C: __STDC_VERSION__`, `C: -msse2`, `C: standard`...) et
  passe avec GCC 15 et Clang 21 ; une bibliothèque partagée exporte les mêmes 38
  symboles avec les trois builds ; sur décision du mainteneur,
  `doc/differences.md` et `ChangeLog` disent aussi ce que #200 a changé aux
  options ; sans relecture indépendante (la description l'offrait « si le
  mainteneur le veut ») ; 205 jobs verts sur le dernier commit ; fusionnée le
  26 octobre à 21 h 03 UTC)
- #202 (hors des points numérotés ; le point 4 de la tâche PE, les remarques des
  outils de #160 : les 34 remarques d'actionlint 1.7.12 sur les workflows, dont
  un faux positif, `suppress-deprecation-warnings` de `msys2/setup-msys2`, que
  `.github/actionlint.yaml` écarte avec sa raison, et les 101 de shellcheck 0.11
  sur les scripts, 12 de `.github/scripts/` et 89 de `doc/compare/code/` ; aucun
  comportement ne change : les listes de drapeaux que le shell doit découper
  portent un `# shellcheck disable=` avec la raison, la boucle `for` remplace
  `ls | grep` dans le contrôle des bibliothèques installées (sauf celui du job
  MSYS2 de `build-systems.yml`, `! ls "$prefix/lib" | grep "^lib" | grep -v
  "^libgaol"`, qui reste : c'est la dernière commande de son étape, dont elle
  donne le statut), et `.shellcheckrc` lit un script avec ceux qu'il charge ;
  `doc/tools.md` dit comment lancer les deux outils ; sans relecture
  indépendante (la description l'offrait « si le mainteneur le veut ») ; 185
  jobs verts sur le dernier commit ; fusionnée le 27 octobre à 8 h 39 UTC)
- #203 (hors des points numérotés ; le point 6 de la tâche PE, la relecture
  indépendante des commits `704ca0c`, `e80b6f0`, `1de1df0` et `15399b5`, faite
  par un sous-agent sans le contexte de la session : aucun point bloquant, six
  constats mineurs corrigés : `rounding_direction.cpp` suit les bits de l'x87
  autres que RC (`x87_other_bits()`) après `cleanup()` et `restore_rounding()`
  et règle la direction avant de lever les indicateurs de MXCSR, deux phrases
  que les journaux de la CI contredisaient, « la direction d'aucune »
  (`gaol_fpu.h`, `doc/using.md`), les valeurs de `FE_*` de mingw-w64 13 et
  plus, les onze « point 110 de `TODO.md` » devenus AI.110 ; deux mutants
  tués sur une copie où le chemin de mingw-w64 est forcé sur Linux ; 205 jobs
  verts sur le dernier commit ; fusionnée le 27 octobre à 8 h 41 UTC)
- #204 (hors des points numérotés ; le reste du point 95 de la tâche PE et le
  point 5 : la sonde de la cible AVX-512 lie avec autotools (`AC_LINK_IFELSE`,
  `configure` régénéré par autoconf 2.72) et avec meson (`links()`), comme avec
  CMake, parce que `__builtin_cpu_supports` demande `__cpu_model` à l'édition
  de liens ; CMake essaie aussi le compilateur C avec les drapeaux de FMA
  (`check_c_source_compiles`, qui exige `__FMA__` ou `__ARM_FEATURE_FMA`, et
  `check_c_compiler_flag(/arch:AVX2)` avec Visual C++ et clang-cl) et, s'il
  les refuse, laisse les instructions de côté avec un message ; une étape de
  plus de `tests/automatic_configuration.cmake` donne à CMake un compilateur C
  qui refuse le premier drapeau de FMA pris (le premier essai, qui ne
  refusait que `-mfma`, a fait échouer les quatre jobs armhf, où le drapeau
  est `-mfpu=neon-vfpv4`), et échoue contre l'ancien `CMakeLists.txt` ; la
  sonde liée de la cible AVX-512 n'a pas de dents, aucune chaîne de la machine
  ne compile sans lier ce programme ; le commentaire de `CMakeLists.txt`
  « fixed for GCC 17 only » cite le commit `8aaa5f6e6207` du bogue 54412 de
  GCC ; sans relecture indépendante (la description l'offrait « si le
  mainteneur le veut ») ; 205 jobs verts sur le dernier commit ; fusionnée le
  27 octobre à 8 h 44 UTC)
- #205 (hors des points numérotés ; le point 3 de la tâche PE, les jobs qui
  manquent de #152, #173, #174, #193 et #194 : MSYS2 MINGW32 avec autotools,
  meson et l'audit des trois builds, Cygwin avec autotools et meson et un Debug
  complet, Clang pour la cible de Visual C++ avec le pilote de GCC (CMake x64 et
  x86, meson x64 et x86, autotools x64), les trois builds universels de macOS
  sur macOS 15 et 26, le générateur d'Xcode avec la liste `arm64;x86_64` et sans
  liste ; ils ont trouvé quatre défauts, corrigés dans la même pull request : le
  `fma()` de msvcrt dans les tests compilés sans `-mfma` (44 des 100 000
  vérifications de `fma` de `tests/arithmetic.cpp` ; `tests.sh` donne partout
  les Cflags du `gaol.pc` installé), le C++14 que demande la bibliothèque
  standard de Visual C++ (`CMAKE_CXX_STANDARD 14`, `GAOL_CXX_STD` de
  `configure.ac`, `cpp_std=c++14` des seules bibliothèques avec meson), le
  `unistd.h` du lexeur pour un compilateur qui simule Visual C++
  (`cmake/msvc/unistd.h`, `GAOL_MSVC_CPPFLAGS`, `clang_msvc` de `meson.build`,
  bibliothèque statique) et l'architecture du générateur d'Xcode sans liste
  (CMake lui donne celle de la machine) ; sur décision du mainteneur du 27
  octobre, `gaol/gaol_config.h` refuse mingw-w64 12 ou plus pour x86 32 bits lié
  à `msvcrt.dll` (MSYS2 MINGW32) sans `-mfma`, comme msvcrt sur x86-64, et un
  job de CI (`msys2-refused`, paramétré par `msystem`) vérifie le refus, dont
  les dents sont les macros d'un mingw-w64 32 bits simulé sur Linux (accepté
  avant, refusé après) ; la version 11 reste acceptée sans FMA, pour garder le
  job « MinGW-w64 13.2.0 x86 Release, no FMA » (question ouverte de la pull
  request : voir `TODO_AFTER.md`) ; pas de job autotools avec Clang vers MSVC en
  x86 (décidé le 27 octobre) ; relue par un agent indépendant, sans risque pour
  les bornes, ses constats corrigés (la branche en retard sur
  `configure-clean`, le `-std=c++14` de meson en argument de projet, la
  documentation et des commentaires, la bibliothèque partagée de CMake) ; 222
  jobs verts sur le dernier commit ; fusionnée le 27 octobre à 11 h 18 UTC)
- #212 (hors des points numérotés ; la suite de l'import de CORE-MATH
  `0b2ae6d1` : `cos.c` réécrit par l'amont et porté sur `gaol_u128`, que le
  reste de `tests/core_math.cpp` ne peut pas voir puisqu'il compare CORE-MATH à
  lui-même ; `cos_accurate_path()` prend 45 arguments du chemin précis
  (`cos_large_accurate()`), choisis pour atteindre les branches : la réduction
  de l'argument, `i1` sous 32, égal à 32 et au-dessus, les trois façons de
  combiner `cos(z) cos(r)` et `sin(z) sin(r)`, les 17 plages de la table de
  1/(2π) au-delà de 2^31 et les quatre arguments que `exceptions()` arrondit à
  part, avec leurs deux signes ; `gaol_cr_cos(x)` dans les quatre sens doit
  donner les arrondis de cos(x) calculés à part avec mpmath à 4 000 bits, et
  `cos(interval(x))` doit être `[RD, RU]` ; 0,57 % des arguments de 2^-13 à 2^31
  prennent ce chemin dans chaque arrondi ; les outils de `tests/tools/cos/`
  (`accurate_values.py`, qui recalcule les lignes, et `mutate.py`, qui met une
  erreur à la fois dans une ligne `/* GAOL */` de `cos.c`) ; dents : 17 erreurs
  mises une à une, le test en voit 15, avec le type natif comme avec les
  moitiés forcées, et les deux autres sont équivalentes ou changent le reste de
  2^-128 ; limite : une faute de moins de 2^-70 environ en relatif échappe ;
  relue par un agent indépendant, sans point bloquant, qui a recalculé les 45
  lignes à 3 000 et 5 000 bits et mis 37 erreurs (29 vues, les 8 autres sous
  2^-70 ou équivalentes) ; ses constats corrigés (le texte de `3rd/README.md`,
  le script des valeurs, des commentaires, `doc/tests.md`) ; vérifiée avec GCC
  15.2, les moitiés forcées, le FPU, Clang 18, ASan et UBSan et Debian i386 ;
  221 jobs verts sur le dernier commit ; fusionnée le 28 octobre à 8 h 51 UTC)
- #213 (le point PH.1 de `TODO.md`, hors des points numérotés : les
  contournements de `cr_pow()` que l'amont a rendus inutiles par `c01f08c5`, la
  comparaison `<` d'un NaN et le carré `rh * rh` qui déborde ;
  `pow_rounded_up()` ne calcule plus à part les exposants de grandeur extrême ni
  les puissances inférieures à 1 pour |y| ≥ 2^450, et
  `pow_up_without_overflow_exception()` n'a plus la branche de `t ≥ 1100` ;
  reste une seule puissance calculée à part, x^y < 1 avec |y| ≥ 2^1013, qui vaut
  2^-1074 vers le haut, parce que `is_exact()` de `cr_pow()` calcule `y * e` et
  déborde (`FE_OVERFLOW` pour un résultat fini) ; trois cas nouveaux dans
  `trap_cases()` de `tests/rounding_direction.cpp` la protègent (ils échouent
  sans elle) ; dents : avec l'ancien `pow.c`, `rounding_direction` échoue 1 899
  fois sur 1 151 964 vérifications ; comparaison avec la base sur 107 715
  résultats : aucune différence de borne, aucune invalidité (33 345 avec
  l'ancien `pow.c`), et `FE_OVERFLOW` en plus dans 14 642 cas, tous avec une
  borne supérieure infinie, ce que dit `doc/using.md` ; relue par un agent
  indépendant, sans point bloquant, qui a comparé environ 9 millions de sorties
  ; ses constats corrigés (des commentaires, `tests/ieee1788.cpp`,
  `doc/using.md` et le manuel, qui se construit avec le seul « Overfull » de la
  base) ; vérifiée avec GCC 15.2, le FPU, Clang 18, ASan et UBSan (Clang 21 et
  Debian i386 par le relecteur) ; 222 jobs verts sur le dernier commit ;
  fusionnée le 28 octobre à 8 h 53 UTC)
- #206 (le reste du point 108 (AI), PF.1, décidé le 22 octobre (Q8, tout oui,
  #156) ; (a) `gaol/core_math_port.h` donne aux sources de CORE-MATH un
  `fegetround()` qui lit MXCSR (`stmxcsr`) sur x86 32 bits comme sur x86-64, au
  lieu de l'appel de la bibliothèque C (environ 80 ns avec Visual C++ pour x86)
  que `cbrt` et `asinpi` font à chaque appel ; les bornes ne changent pas ; deux
  lignes de plus dans `tests/performance.cpp` (`nth_root(x, 3)` et
  `asinpi(x)`) ; mesure à usage unique par la pull request jetable #214 : Visual
  C++ x86 `nth_root(x, 3)` de 355,3 à 179,4 ns et `asinpi(x)` de 1 005,1 à 793,8
  ns, clang-cl x86 de 324,4 à 119,7 et de 437,5 à 254,8 ns, rien sur Debian i386
  (glibc) ; `core_math_follows_mxcsr()` de `tests/core_math.cpp` : avec l'ancien
  port 8 vérifications échouent sur 2 176 370 ; (b)
  `x86_registers_on_the_processor()` : `read_control()`, `write_x87_control()`
  et `write_mxcsr()` contre les lectures du test dans les six états et avec
  chaque mode de vidage, étendu après coup à quatre jeux des autres bits ;
  dents : dix mutations matérielles faites à la main sur Debian i386, toutes
  tuées ; (c) le job « Visual Studio 2026 x86 Release, rounding direction
  preserved » gardé ; (d) `tests/tools/x86-csr/` réécrit d'après la description
  de #156, dont les fichiers étaient dans le dossier temporaire d'une session
  sur un Mac : `mutants.py` (46 mutants de `gaol_core::x86_*()`, 45 tués par
  `rounding_direction`, un équivalent, 713 s avec 4 cœurs) et `amalgamate.py`
  (un fichier pour Compiler Explorer), l'émulateur `emu/` n'étant pas refait ;
  (e) le repli de `round_upward_if_needed()` avec `fegetround()` retiré, un
  `#error` à sa place ; relue par un agent indépendant : un point bloquant
  corrigé (le test de CORE-MATH était dans `rounding_direction.cpp`, compilé
  contre un GAOL installé qui n'a pas `gaol/gaol_core_math.h` : déplacé dans
  `tests/core_math.cpp`) et des remarques reprises ; vérifiée avec Debian 13
  i386, GCC 15, Clang 18 et 21, ASan et UBSan ; 221 jobs verts sur le dernier
  commit ; fusionnée le 28 octobre à 8 h 31 UTC)
- #207 (le point 5 de PF, la suite de #150 : le contrôle de l'ordre entre
  l'écriture du registre de contrôle et les opérations flottantes dans
  l'assembleur de la bibliothèque, refait pour x86-64 avec GCC et Clang ;
  `tests/tools/asm-order/check_order.py` lit l'assembleur (`-S`, AT&T) par le
  graphe de flot de contrôle, tables de saut comprises, et cherche BEFORE (une
  instruction qui arrondit avant la première écriture), AFTER (après la
  dernière, avec `--preserve`) et BLIND, avec une règle pour les écritures
  conditionnelles de #210 ; 40 compilations de la bibliothèque et de
  `inline.cpp` (GCC 15.2 à `-O2` et `-O3`, Clang 18 et 21, par défaut, direction
  préservée, AVX-512, FPU, sans FMA) : aucune instruction qui dépende du sens
  avant la première écriture ou après la dernière, hors deux constats justes et
  inoffensifs (`pow_up_without_overflow_exception()` et `difference_at_least()`
  avec Clang) ; dents : `--selftest` de 54 cas, et 57 des 63 changements d'une
  ligne du script le font échouer (les six autres sont équivalents) ; ce que
  l'outil ne voit pas est dans son README (le chemin AVX-512, les comparaisons,
  un appelé, une valeur calculée dans le mauvais sens puis employée) : ce n'est
  pas une preuve, le sens est éprouvé par `rounding_direction.cpp` ; aucun
  fichier de la bibliothèque ni des builds ne change ; le `--selftest` tourne
  dans la CI (job `asm-order-selftest` de `linux.yml`) ; relue par un agent
  indépendant : quatre points bloquants corrigés (les tables de saut, la portée
  de AFTER, l'exemption de la sonde, l'AVX-512), les corrections qui ont suivi
  non relues ; un essai unique sur du `-m32` (GCC 14.2), posté en commentaire :
  l'outil n'y vérifie rien ; 201 jobs verts sur le dernier commit ; fusionnée le
  28 octobre à 9 h 19 UTC)
- #210 (le point 3 de PF, écrire seulement si ça change ; avec
  `GAOL_PRESERVE_ROUNDING` et les intervalles SSE2, `GAOL_RND_ENTER_SSE()` lit
  MXCSR une fois et `sse_enter_upward()` ne l'écrit que s'il n'est pas vers le
  haut avec les modes de vidage à zéro, `GAOL_RND_LEAVE_SSE()` par `sse_leave()`
  ne l'écrit que s'il diffère de ce qu'il faut rendre ; `round_upward()`,
  `round_nearest()` et `round_downward()` passent par `x86_set_modes()`, qui
  n'écrit que le registre dont le champ RC diffère et aucun autre bit, les
  constantes et `x86_registers` passant de `gaol_fpu.h` à `gaol_fpu_fenv.h` ;
  les bornes ne changent pas ; mesure (GCC 15.2, i7-1185G7) : `x + y` vers le
  haut de 8,16 à 1,70 ns, `x * y` de 8,34 à 2,47, `sin(x)` de 35 à 29,5, et 0,2
  ns de plus pour un programme au plus proche : le gain n'existe que pour un
  programme qui calcule déjà vers le haut, que le banc A/B de la CI (au plus
  proche) voit neutre ; tests avec des dents : `sse_register_simulated()` (16
  états, cinq jeux d'autres bits, drapeaux levés entre le début et la fin),
  `round_functions_change_the_direction_only()` sur le processeur, 17 mutants de
  `sse_enter_upward()` et `sse_leave()` tous tués (leur fichier est dans #215)
  et deux de `gaol_set_rounding_x86()` ; relue par un agent indépendant, sans
  point bloquant : 8 388 608 états comparés, aucune opération entre `ENTER_SSE`
  et `LEAVE_SSE` ne laisse la direction changée ; ses constats corrigés, dont
  `gaol_fpu_fenv.h`, qui ne se compilait plus seul (`headers.sh`) ; un test
  échoué sous Rosetta, qui garde les masques d'exception à 1 (`0x0000` s'y relit
  `0x1f80`), compare maintenant à ce qu'il relit ; vérifiée avec GCC 15.2, Clang
  18 et 21, ASan, UBSan et Debian i386 ; 221 jobs verts sur le dernier commit ;
  fusionnée le 28 octobre à 10 h 16 UTC)
- #208 (le point 4 de PF, l'alignement de la pile 32 bits, #152 ; sous Windows
  32 bits le système appelle un fil d'exécution ou un rappel avec la pile
  alignée sur 4 octets, que GCC et Clang prennent pour 16 ;
  `test_stack_entered_aligned_on_4_bytes()` de `tests/misc.cpp` appelle une
  fonction qui travaille sur des intervalles locaux par un tremplin en
  assembleur, avec la pile à chacun des quatre alignements de 4 octets : elle
  doit revenir avec les bornes de l'entrée alignée sur 16, et un gestionnaire de
  signal transforme l'arrêt en échec ; dents : forcé sur Debian 13 i386
  (`-DGAOL_TESTS_STACK_ON_4_BYTES=1`, GCC 14.2 `-O2`), il arrête le programme
  pour les trois entrées mal alignées et passe avec `-mstackrealign` ; la CI de
  Windows (`ctest -V` et `grep` de la ligne imprimée) montre que le corps du
  test s'exécute et passe avec MinGW-w64 12.2 à 15.2, clang-cl et Clang pour
  Visual C++ x86 : GCC pour Windows 32 bits ne s'arrête pas avec la pile alignée
  sur 4 octets, où Debian i386 s'arrête, si bien que `-mstackrealign` n'y est
  pas nécessaire d'après ces jobs (une phrase dans `doc/using.md`) ; Clang 18 et
  21 réalignent la pile pour les cibles de Windows, si bien que le test ne peut
  y échouer ; relue par un agent indépendant : un point bloquant corrigé (le
  test n'avait pas de dents contre un tremplin défectueux : il lit maintenant
  l'alignement donné), les quatre commits d'après non relus ; 201 jobs verts sur
  le dernier commit ; fusionnée le 28 octobre à 13 h 24 UTC)
- #215 (hors des points numérotés, la suite de #210 : les 17 mutants de
  `sse_enter_upward()` et `sse_leave()` dans `tests/tools/x86-csr/mutants.py`,
  63 en tout ; #210 ayant déplacé les constantes et les fonctions `x86_*()` de
  `gaol_fpu.h` vers `gaol_fpu_fenv.h`, 14 des 46 mutants de #206 portent
  maintenant sur ce fichier (`file=`) et un quinzième change de texte ; 62 tués
  par `rounding_direction` et un équivalent attendu, 1 000 s avec 4 cœurs ; le
  README dit le SIGFPE de `set-modes-x87-overwritten` et de
  `set-modes-sse-overwritten` ; sans relecture indépendante (un outil de test
  seulement) ; 201 jobs verts sur le dernier commit, après la relance de quatre
  jobs échoués par accident (voir 7.8) ; fusionnée le 28 octobre à 13 h 30 UTC)
- #209 (le point 109 (AI), PF.2 ; `GAOL_RND_ENTER()` et `GAOL_RND_LEAVE()`
  n'écrivent plus que MXCSR avec Visual C++ pour x64 compilé avec `/arch:AVX2`
  (`_MSC_VER` sans `__clang__` et `__AVX2__`), comme avec GCC, Clang et clang-cl
  avec `__FMA__` : plus de `fegetround()`, `fesetround()` ni d'écriture de
  l'unité x87, dont aucun code de GAOL ne se sert pour `cl` x64 ; une macro
  commune `GAOL_FMA_AS_INSTRUCTION` pour cette condition et pour
  `GAOL_POWN_PACKED`, qui ne compilait pas avec Clang pour Visual C++ ou
  clang-cl en `-mavx2` sans `-mfma`, et `GAOL_RND_MXCSR_ONLY` qui dit ce que le
  build a ; les 22,6 ns de clang-cl ne lui sont pas propres : de 17 à 23 ns sur
  les EPYC des exécuteurs de GitHub contre 8 ns sur l'i7-1185G7, pour le détour
  par MXCSR que `x + y` faisait déjà avec `cl` ; le gain est de 60 ns environ
  par appel pour `pow(x, 3)` (91,6 à 29,4 ns), `sqrt()`, `exp()`, `log()`,
  `sin()` et `cos()`, et nul pour `x + y` et `x * y` ; trois inversions du banc
  A/B sans mécanisme (`x / y` et `sqr(x)` de +54 et +48 ns, `x - y` de −41 ns),
  que le contrôle de la pull request jetable #211 ne reproduit pas et qu'un
  décalage seul reproduit sur `x.midpoint()` (de 68,9 à 26,8 ns), attribuées à
  un effet de disposition du binaire, sans preuve ; le test
  `test_rounding_macros_write_mxcsr_alone()` de `tests/misc.cpp` (dents :
  `__FMA__` changé en `__FMA_NOT__` le fait échouer deux fois) imprime
  `GAOL_RND_MXCSR_ONLY is 1`, que les étapes de `windows.yml` pour `cl` et
  clang-cl x64 lisent par `ctest -V` et `grep` (la CI l'a vu) ; la clé du cache
  de la base du banc A/B contient la disponibilité d'AVX-512 ; un seul job de
  plus pour `cl`, le chemin AVX-512 refusé ; relue par un agent indépendant,
  sans point bloquant ; `configure-clean` fusionné dans la branche après #210,
  puis après #208 et #215, avec des conflits de texte seulement, résolus en
  gardant les deux textes ; 221 jobs verts sur 223 sur le dernier commit à la
  fusion (un job macOS 14 arm64 annulé faute d'exécuteur, un en file
  d'attente) ; fusionnée le 28 octobre à 14 h 41 UTC)
- #216 (hors des points : le tableau des lignes longues sur ARM 64 bits, à la
  fin de `doc/compare/performance.md`, que le mainteneur a demandé le 28
  octobre ; trois commits du 25 octobre de la branche `perf-doc-rerun` :
  `run_lines_arm64.sh`, qui construit GAOL V5.0.0, le même avec
  `GAOL_PRESERVE_ROUNDING=ON` et GAOL 4.2.3 (`autoreconf` et
  `--build=arm-apple-darwin` sur macOS, mathlib avec
  `--host=aarch64-unknown-linux-gnu`), la commande `arm64-report` de
  `bench.py`, la colonne « rounding direction preserved » du tableau x86 des
  lignes longues, `gaol5p` dans les `LIBS` de `run_lines.sh` ; les mesures d'un
  Apple M2 de la session MACarm4 (sur secteur, mode économie coupé, charge de
  1,5 à 1,8, les trois tours écartés de 2,4 % au médian et de 8,8 % au plus) :
  GAOL V5.0.0 prend 8,85 à 20,7 ns la ligne (0,6 à 2,5 ns l'opération), GAOL
  4.2.3 de 1,1 à 8,5 fois plus, la direction préservée de 12,5 à 43,7 fois
  plus (25,6 à 31,6 ns l'opération : les deux `msr` de FPCR de 11 ns, les 27 ns
  de `doc/three-builds.md`), les sommes de milieux et de largeurs des trois à
  1,1e-16 près ; `bench.py lines-report` sur `results_lines.csv` rend le
  `performance.md` de `configure-clean` octet pour octet ; le changement de
  `run_lines.sh` (`gaol5p` par défaut sur x86) lu et non exécuté ; ni `gaol/`
  ni les tests ne changent, pas de relecteur indépendant ; 69 jobs verts sur
  201 à la fusion, aucun rouge, la CI n'étant pas finie ; fusionnée le 28
  octobre à 18 h 25 UTC, huit minutes après le début de la CI)
- #217 (le point PG.4, le seuil de la liste du banc A/B, #160 ; *décidé le 24
  octobre* : 1,5 ; `compare-performance.py` écarte une ligne à partir d'un
  rapport de 1,5 et non de 2, au-delà de la dispersion des passages, les mesures
  donnant des rapports jusqu'à 1,17 pour du code identique ; une ligne de
  l'outil, son test et `doc/continuous-integration.md` ; 223 jobs verts ;
  fusionnée le 28 octobre à 23 h 19 UTC)
- #218 (le point PG.10, `set_rounding()` et `set_rounding_and_flush_modes()`
  sans écrire pour rien, la suite de #210 ; *décidé le 28 octobre* : l'étendre ;
  sur x86-64, `get_rounding()`, `set_rounding()` et
  `set_rounding_and_flush_modes()` lisent les deux registres (`x86_registers`,
  `GAOL_RND_X86_DIRECT`, `GAOL_RND_X86_STATE`) et n'écrivent que celui qui
  diffère, Visual C++ pour x64 ne lisant que MXCSR ; les bornes ne changent pas
  ; mesure (GCC 15.2, i7-1185G7) : `x.midpoint()` avec la préservation de 27,9 à
  17,5 ns, `pow(x, 3)` sans FMA de 43,6 à 32,3 ; banc A/B de la CI avec la
  préservation : `x.midpoint()` de 131,2 à 52,3 ns avec Visual C++ x64 (2,51
  fois), de 73,7 à 48,5 avec GCC 13.3, les autres lignes inchangées ; le test ne
  peut pas échouer avec l'ancien code sur glibc (dents : des registres simulés,
  huit mutants, et la mesure) ; relue par un agent indépendant, ses constats
  corrigés ; 223 jobs verts ; fusionnée le 29 octobre à 9 h 41 UTC)
- #219 (le point PG.7, la cause du gain faible du noyau de `pown` de NEON, #188
  ; *décidé le 28 octobre* : la chercher avec la session MACarm4 ; trouvée sur
  un Apple M2 : Clang transforme `vcgeq_f64`, `vcleq_f64` et `vceqq_f64` en
  comparaisons scalaires avec `-frounding-math` ; remplacés par `vcageq_f64` et
  `vcaleq_f64` sur les valeurs absolues, avec un `asm` `"+w"` ; la borne K de
  l'erreur reste l'expression de `pown_bound()` (*décidé le 28 octobre* : NEON
  l'appelle comme les autres intervalles) ; `pow(x, 3)` sans la préservation de
  6,00 à 4,40 ns sur le M2 (n = 3 : 5,84 puis 4,42), avec la préservation de
  0,95 à 0,99 de la base sur les 27 lignes du micro-banc (charge de 1,55 à 2,88,
  au-dessus du seuil de 1,5, écrite telle quelle dans la description ; *décidé
  le 29 octobre* : acceptée) ; deux outils de plus,
  `tests/tools/pow/pownhash.cpp` (l'empreinte FNV-1a des bornes de 4 000 000
  puissances) et `pownedge.cpp` (2 394 000 appels aux limites de la table), dont
  les empreintes sont identiques avant et après (sans la préservation
  `c8fab6e9d5d9e405`, avec `c5cba1a3c6272a56`, `7ac72fc26f92b097`) sur le M2,
  avec GCC 12.2 sous qemu et avec les intervalles SSE2 ; relue par un agent
  indépendant (572 979 200 cas de comparaisons) ; les jobs Visual C++ arm64
  compilent `vcageq_f64` ; 223 jobs verts ; le banc A/B de `performance.yml` de
  la pull request, lu le 8 novembre (PT.2, #303) dans les jobs arm64 d'Ubuntu
  24.04 (NEON, trois passes de la base et de la pull request en alternance dans
  le même job ; `e7e0874`) : avec Clang 18.1.3, `pow(x, 3)` de 14,16 à 9,26 ns
  (1,53, dispersion 1,00, la seule ligne du job à 1,5 ou plus) ; avec GCC 13.3,
  de 9,51 à 9,77 ns (0,97, dispersion 1,00 : pas de gain, 0,26 ns de plus, non
  cherché), ce que disait l'hypothèse de la description (la scalarisation est
  celle de Clang) ; `pow(x, 2)` inchangé (3,14 ns avec Clang, 3,84 avec GCC) ;
  les intervalles FPU avec GCC 13.3, le témoin : `pow(x, 3)` 11,80 ns et
  `pow(x, 2)` 4,75, sans écart ; toutes les autres lignes et les dix lignes
  longues de 0,98 à 1,03 dans les trois jobs ; les jobs de macOS 26, de Visual
  Studio arm64, de clang-cl et de MSYS2 du même banc ne sont pas lus ; fusionnée
  le 29 octobre à 11 h 12 UTC)
- #222 (le point PG.2, le 116 (AI), les écarts de temps sans cause trouvée,
  refaits avec Clang 21 ; *décidé le 28 octobre* : chercher encore ; un seul se
  reproduit, `nth_root(x, -2)` avec `GAOL_PRESERVE_ROUNDING`, de 19,54 à 25,15
  ns après #117 ; la cause : depuis #117 la racine négative d'ordre 2 passe par
  `sqrt_upward()`, le corps scalaire de `sqrt()`, et non plus par le `sqrt()`
  public, qui a un chemin vectoriel ; `nth_root(I, q)` pour n = 2 est de nouveau
  `inverse(sqrt(I))` sur x86-64 avec SSE2 et `GAOL_AVX512_ARITHMETIC`, et sur
  NEON **sans** `GAOL_PRESERVE_ROUNDING` seulement (sur le M2 avec la
  préservation 46,4 puis 67,6 ns : plus lent) ; mesure (i7-1185G7, Clang 21) :
  13,75 à 9,98 ns avec la préservation ; M2 sans la préservation 8,40 à 5,47 ;
  sur le Neoverse N2 de la CI, par la pull request jetable #226 qui donne à la
  base la ligne `nth_root(x, -2)` : 1,57 fois avec GCC 13.3, 1,09 avec Clang 18,
  1,14 avec clang-cl, 1,42 avec Visual C++ arm64 ; une ligne `nth_root(x, -2)`
  de plus dans `gaol_performance` ; les bornes ne changent pas (empreinte de 2
  402 124 appels : `7575b47e09962ecf` avec la préservation, `cf5c5f989d871842`
  sans) ; relue par un agent indépendant (4,8 millions d'évaluations identiques
  à la base) ; un écart accepté (*décidé le 29 octobre*) : le sens d'arrondi
  d'un `sqrt(I)` vide dans le build AVX-512 sans préservation, comme celui de
  `sqrt()` ; la relecture a trouvé que `sqrt(x)` prend 120 ns avec GCC sur un
  processeur Intel, cause traitée par #224 ; 223 jobs verts ; fusionnée le 29
  octobre à 11 h 16 UTC)
- #223 (le tri des constats de l'outil d'assembleur de x86-64 pour GCC, #207 :
  GCC 15.2 donnait 105 à 127 constats `BEFORE` dans huit fonctions
  (`root_end()`, `log_ratio_end()`, les lambdas de `root_of_power_up()`,
  `root_of_power_dn()`, `log_ratio_up()` et `log_ratio_dn()`, `pow_rel_beyond()`
  et `pow_lo<true>()`) que Clang 18 et 21 ne donnent pas ; deux sortes, toutes
  inoffensives : la conversion par `fstpl` de la constante `denorm_min()`
  chargée en nombre étendu (`extended_is_double()` lit les trois mots de la
  constante et l'exempte quand c'est un double exact, derrière un chargement en
  ligne droite), et les estimations de `pow_up_without_overflow_exception()`
  inlinée (les produits et le quotient qui décident du masquage, avec des marges
  de 1e-9 et de 2 %) et les indices de `root_end()` et de `log_ratio_end()` (la
  borne est la même pour tout indice : les tests passent avec les deux indices
  remplacés par des constantes), que `KNOWN` accepte par fonction et par
  mnémonique (`mulsd`, `divsd`, `subsd`) ; 0 constat sur 8 builds de GCC et 8 de
  Clang ; l'auto-test passe de 54 à 103 cas, dont 19 encodages de l'unité x87 et
  19 cas de `KNOWN` appelés directement, et 46 mutants du code nouveau sont tous
  tués ; relue par un agent indépendant, ses constats corrigés dans le second
  commit ; deux sujets de commit de 101 et de 108 caractères, déjà poussés,
  laissés (*décidé le 29 octobre*) ; la question de `KNOWN` (des constats cachés
  dans huit fonctions) a eu pour réponse #231 ; 201 jobs verts ; fusionnée le 29
  octobre à 11 h 18 UTC)
- #225 (le point PG.8, le quotient des intervalles NEON, #192, #195 ; *décidé le
  28 octobre* : compter, puis essayer un noyau ; l'essai jetable #221 a montré
  par le banc A/B du Neoverse N2 qu'un noyau plus court de `divide_upward()`
  gagne : les signes de y sont dits sur des registres généraux (`vgetq_lane_u64`
  des deux voies de y, `0ull - (y_high_bits >> 63)` pour le masque de d) à la
  place de `vcltzq_s64`, `vtstq_u64`, `vandq_u64` et `any_lane()` ; il ne reste
  qu'un branchement, sur la présence d'un zéro dans y ; `x / y` de 5,35 à 3,96
  ns avec Clang 18 (1,35 fois), 1,33 fois avec clang-cl arm64, 1,10 avec Visual
  C++ arm64, `line of 7 /` de 1,20 et 1,17 ; GCC inchangé (0,99) ; l'Apple M2
  sans changement avec #221 (3,43 ns pour les deux noyaux quand y n'a pas de
  zéro, session MACarm4), et un gain de 13 % sur le code fusionné (2,40 puis
  2,09 ns, mesure du 29 octobre en 3.10) ; adoptée malgré cela (*décidé le 29
  octobre*) ; relue par un agent indépendant : un modèle en Python des deux
  versions sur 22 classes de motifs de 64 bits (484 paires) et 2 millions de
  paires tirées, identiques ; un mutant qui lit le signe de d dans la voie basse
  et un qui décale de deux au lieu d'un sont vus par `ctest` (1 143 échecs de
  `arithmetic` pour le second), le second pas par la grille de `diffarith.py`
  d'alors (celle de #229 le voit) ; 223 jobs verts ; fusionnée le 29 octobre à
  12 h 57 UTC)

- #224 (le point PG.2, le 116 (AI) : `sqrt(x)` 16 fois plus lente avec GCC sur
  Intel, trouvée par la relecture de #222 ; avec `-frounding-math`, GCC ne plie
  pas la conversion de `std::numeric_limits<double>::denorm_min()` (une
  constante `long double`) et la fait à chaque emploi, `fldt` puis `fstpl` sur
  x86-64 (un appel de `__trunctfdf2` sur aarch64), et le rangement par l'unité
  x87 d'un résultat sous-normal est une assistance microcode des processeurs
  Intel : 99 ns pour la paire seule sur l'i7-1185G7, 158 à 161 ns sur un Xeon
  (session cloud1, GCC 13.3 ; la machine de cloud1 avait changé, un Xeon de la
  famille 6 modèle 207 et non le Cascade Lake d'avant) contre 0,5 à 1,1 ns pour
  1,0 ; six emplois dans `gaol_interval_core.cpp` remplacés par une constante
  `double_denorm_min` écrite en littéral (les 17 chiffres que Clang donne à
  `__DBL_DENORM_MIN__`) ; `sqrt(x)` de 123,9 à 7,78 ns (15,9 fois), les 30
  autres lignes de 0,95 à 1,03, `nth_root(x, -2)` de 117,9 à 10,2 au banc à part
  ; 80 lignes `fldt` ou `fstp` dans l'assembleur avant, 4 après (sans rapport) ;
  les bornes ne changent pas (empreinte FNV-1a de 1 246 440 appels :
  `c5b10a77f1e44962` avant et après) ; sans effet sur les exécuteurs de la CI,
  des AMD, ni sur ARM (`sqrt(x)` GCC 13.3 14,54 puis 13,36 ns) ; relue par un
  agent indépendant (quatre remarques de texte, dont la cause, le résultat
  sous-normal et non le `long double`, et le garde, qui est #227) ; 223 jobs
  verts ; fusionnée le 29 octobre à 18 h 04 UTC)
- #220 (le point PG.9, les deux parties décidées le 28 octobre : (a) une ligne
  `x / d` dans `gaol_performance`, qui voit les deux `vdivsd {ru-sae}` scalaires
  de #191 (`x / d` de 3,62 à 2,76 ns) que le banc A/B ne voyait pas, rangée
  parmi les lignes du registre de contrôle (`REGISTER_ROWS`) ; (c)
  `div_bounds()` des intervalles SSE2 appelle `er_div2()` au lieu d'écrire à la
  main ses deux `_mm_div_round_sd()` ; le code compilé est le même (assembleur
  de `gaol_interval_core.cpp` identique avec GCC 15.2 et Clang 21, `.text`
  identique octet pour octet avec Clang 18 en cinq configurations) ; un test de
  plus dans `test-performance-tools.py` (20 au lieu de 19) : chaque nom de
  `REGISTER_ROWS` est une ligne de `gaol_performance`, avec des dents ; (b)
  inchangé ; relue par un agent indépendant (3 737 006 résultats de `x / y` et
  `x / d` identiques sous trois modes de `MXCSR`) ; 223 jobs verts ; fusionnée
  le 29 octobre à 18 h 05 UTC)
- #227 (le garde `DENORMAL` de l'outil d'assembleur de x86-64, décidé le 29
  octobre pour #224 : un `fldt` d'une constante non nulle plus petite que
  2^-1022 suivi d'un `fstpl` ou `fstl`, `extended_is_tiny()` en étant le critère
  ; les exécuteurs de la CI étant des AMD, où ce coût n'existe pas, un plafond
  sur `sqrt(x)` ne verrait jamais le retour du défaut, l'assembleur si ; 38
  constats avec GCC 15.2 par défaut, 44 avec la préservation et avec le FPU sur
  les sources sans #224, 0 avec Clang et 0 avec #224 ; l'auto-test passe de 103
  à 130 cas (douze cas d'assembleur et quinze encodages), dont un contrôle que
  le nombre de constats rendu est celui des lignes imprimées (une première
  version avait une mutation que rien ne voyait) ; 14 mutants sur 15 tués, le
  survivant étant équivalent ; sans relecteur indépendant ; 201 jobs verts ;
  fusionnée le 29 octobre à 18 h 08 UTC)
- #228 (le job `asm-order-library` de `linux.yml`, décidé le 29 octobre : un
  seul job de quatre étapes, GCC 13.3 et Clang 18, avec et sans
  `GAOL_PRESERVE_ROUNDING`, qui lance `check_order.py --build` avec tous les
  constats ; la CI ne lançait que l'auto-test ; 0 constat dans les quatre
  configurations sur les sources de #224, `KNOWN` en cachant 62, 96, 7 et 3 ; le
  premier passage a trouvé un défaut de l'outil, de #207 : `--build` relatif
  écrivait l'assembleur dans un chemin que le compilateur, lancé dans le
  répertoire du build, ne trouvait pas (`cc1plus: cannot open
  build-gcc/asm-order/...`), corrigé par `os.path.abspath()` avec un cas de plus
  dans l'auto-test (131), qui a des dents ; reprend les deux commits de #224 ;
  sans relecteur indépendant ; 224 jobs verts ; fusionnée le 29 octobre à 18 h
  12 UTC)
- #229 (la grille de `diffarith`, décidée le 29 octobre : ±0,5, ±2 et ±4 de
  plus, de 23 à 29 bornes, de 278 à 437 intervalles, de 2 390 612 à 5 831 648
  lignes ; le mutant `(bits << 2) != 0` du noyau de `divide_upward()` de #225,
  que `ctest` voyait (1 143 échecs de `arithmetic`) mais pas l'ancienne grille,
  passe de 0 à 51 840 lignes différentes (`/` 25 740, `%` 26 040, `inverse` 60),
  sans faux écart : NEON contre FPU reste fait des seules différences de signe
  de zéro ; 3,4 puis 6,0 s en x86-64 natif, 7 à 21 s sous qemu ; sans relecteur
  indépendant ; 201 jobs verts ; fusionnée le 29 octobre à 18 h 13 UTC)
- #230 (les écarts de GCC avec Clang, `x + y`, `x - y` et `line of 15 +`,
  décidés le 29 octobre ; la cause : `round_upward_if_needed()` développait ses
  écritures de registres dans chaque fonction qui la contient (`add_bounds()`,
  `sub_bounds()`, `midpoint()`, `sqrt()`...), dont les variables locales
  imposent un cadre de pile, et la protection de pile par défaut de GCC d'Ubuntu
  (`-fstack-protector-strong`) y pose et vérifie un canari à chaque opération ;
  `round_upward_with_flush_cleared()` est hors ligne (`GAOL_RND_OUT_OF_LINE`,
  `noinline` avec GCC et Clang) et seule la branche improbable de la sonde
  l'appelle, où elle existe (x86 avec SSE2, ARM 32 bits, ARM 64 bits sans NEON)
  ; GCC 15.2 : `x + y` de 1,74 à 1,35 ns, `x - y` de 1,79 à 1,49, `line of 15 +`
  de 22,7 à 16,0, `line of 15 + and -` de 23,9 à 18,9, FPU avec la préservation
  `x * y` de 29,3 à 19,3 et `x / y` de 32,7 à 18,8 ; le chemin lent ne change
  pas (16,2 puis 16,6 ns avec Clang, 17,0 puis 17,0 avec GCC) ; `.text` +823
  octets sur 1,11 Mo ; Clang ne change pas, mais la nouvelle disposition lui
  donne le défaut de placement que corrige #232 (`line of 15 +` de 13,5 à 23,3
  ns pour un chemin rapide identique octet pour octet) ; les mêmes bornes (la
  même séquence d'écritures) ; relue par un agent indépendant, positive ; un
  sujet de commit de 104 caractères, déjà poussé, laissé ; 223 jobs verts ;
  fusionnée le 29 octobre à 18 h 18 UTC)
- #231 (la réponse à la question de `KNOWN` de #223, décidée le 29 octobre : un
  test ; la couverture (gcov) et les mutants ont d'abord montré que les tests de
  direction atteignent déjà ces fonctions, et que la restitution des masques
  d'exceptions de la section masquée de `pow_up_without_overflow_exception()`
  n'était vue par aucun des 45 tests : les mutants qui laissent les masques mis
  ou le drapeau d'invalidité levé les passaient tous ; `pow_rel()` et
  `pow_exponent_rel()` près de `DBL_MAX` (quatre valeurs, sept exposants, six
  bases) dans le bloc des exceptions activées de `rounding_direction.cpp` :
  `FE_INVALID` reste la seule exception activée et son drapeau n'est pas levé,
  les masques étant lus dans `MXCSR` parce que `fegetexcept()` de glibc ne lit
  que l'unité x87 ; 48 échecs sur 52 pour chacun des deux mutants, 0 avant ; 1
  153 056 vérifications sans échec, avec GCC 15.2 et Clang 21, avec et sans la
  préservation ; trois lignes de plus dans la table des opérations, essayées
  d'abord, n'atteignaient aucune ligne de plus et sont retirées ; 201 jobs verts
  ; fusionnée le 29 octobre à 18 h 19 UTC)
- #232 (l'alignement des fonctions de la bibliothèque, décidé le 29 octobre
  après #230 : `-falign-functions=64` dans la version Release, **pour la
  bibliothèque seule** dans les trois builds (*décidé le 29 octobre* : pas pour
  les tests, les exemples et les bancs) ; CMake par `GAOL_LIBRARY_FLAGS`,
  configure par les substitutions `GAOL_ALIGN_CXXFLAGS` et `GAOL_ALIGN_CFLAGS`
  de `gaol/Makefile.am` et `3rd/Makefile.am`, meson par `gaol_align_cpp_args` et
  `gaol_align_c_args` de `gaol/meson.build` ; `configure` et les `Makefile.in`
  régénérés (process.md 6.3) ; l'audit des trois builds répond « the same
  configuration » avec GCC 15.2 et Clang 21 ; sur la base à jour (3329935, #230
  fusionnée), i7-1185G7, 9 passes : Clang 21 `line of 15 +` de 22,42 à 13,17 ns
  (1,70), `line of 15 + and -` 1,25, `sum16` 1,57, `diff16` 1,52, GCC 15.2 `line
  of 15 + and -` 1,26 et `diff16` 1,23, aucune ligne plus lente ; Xeon (cloud1,
  GCC 13.3 et Clang 18.1.3) : Clang `line of 15 +` de 20,45 à 15,84 (1,29), GCC
  rien ; M2 (MACarm4, Apple clang 21, 21 passes) : neutre sur 29 des 33 lignes
  et sur les 10 lignes longues, `sqr(x)` de 1,49 à 1,27 ns (21 passes sur 21),
  `log(x)` 2,8 % et `max(x, y)` 3 % plus lent (5,46 puis 5,64), sens inverse de
  la mesure sur l'ancienne base, cause non examinée ; `libgaol.a` +0,9 % avec
  GCC, +1,4 % avec Clang sur x86, +2,3 % sur le M2 ; les chiffres que le
  commentaire de `CMakeLists.txt` tient du commit d'origine du drapeau
  (`419650d`, le 29 octobre) et que #297 (PS.5) a gardés, sans renvoi à un point
  qui n'a jamais existé : avec Clang 21, une ligne de 15 additions prend 23,3 ns
  quand les premiers octets de `add_bounds()` (40 octets) tombent en fin de
  ligne du cache des instructions, au lieu de 14,2 ns avec le même code à une
  autre adresse (#230), et avec GCC 15.2 le drapeau « gagne 16,2 contre 17,0 ns
  et 15,8 contre 19,9 » pour une ligne de 15 additions et soustractions ; le
  premier passage de la CI a échoué sur « The builds agree » (le `configure`
  versionné n'avait pas suivi `configure.ac`) ; sans relecteur indépendant ; 225
  jobs verts ; fusionnée le 29 octobre à 19 h 55 UTC)
- #234 (les écarts de GCC avec Clang, `x | y` et `x &= y` des intervalles SSE2,
  décidés le 29 octobre : les bornes de `I` qui remplacent celles de `*this`
  passaient par un tableau relu, que GCC 15.2 compile par `vpextrq`, `vmovdqa`
  et `vpinsrq` ; elles restent maintenant dans le registre (`_mm_move_sd`,
  `_mm_shuffle_pd`), les comparaisons et les bornes ne changent pas ; GCC `x |
  y` de 2,35 à 1,45 ns (1,62), `x &= y` de 1,92 à 1,77 (1,08) ; Clang 21 `x &=
  y` de 1,54 à 1,68 (0,92) et `x | y` où les deux bornes sont remplacées de 1,27
  à 1,54 (+21 %), un recul que le micro-banc ne reproduit pas et que le
  mainteneur a accepté tel quel (*décidé le 29 octobre*) ; une première
  variante, qui relisait les bornes dans le registre pour le test de `&=`,
  ralentissait Clang de 0,4 ns et est abandonnée ; relue par un agent
  indépendant : plus de 200 millions de cas identiques à la base sur les 128
  bits du résultat, les six drapeaux de `MXCSR` et l'opérande, avec GCC et
  Clang, cinq mutants vus ; 223 jobs verts ; fusionnée le 29 octobre à 19 h 56
  UTC)
- #235 (les écarts de GCC avec Clang, `x * y` des intervalles NEON, décidés le
  29 octobre : avec Clang, le noyau de `mul_bounds()` fait deux réductions de
  vecteur par produit (`umaxv` et `fmov`), la seconde calculée avant le
  branchement ; le test de NaN est fait derrière les instructions `asm` vides de
  `reread_bounds()` (une ligne), et l'assembleur de Clang 18, 20 et 21 passe de
  40 à 31 instructions ; `x * y` de 5,29 à 4,11 ns avec Clang 18 sur le Neoverse
  N2 (1,29 fois), 1,32 avec clang-cl, de 2,16 à 1,83 sur l'Apple M2 (session
  MACarm4), GCC et Visual C++ inchangés ; les mêmes bornes que la base (5 831
  649 lignes de `diffarith` sous qemu et sur le M2 avec et sans la préservation,
  1 874 048 appels de `mul_bounds()` pour le relecteur) ; la première variante,
  le test dans une fonction hors ligne (l'essai jetable #233), perdait 15 % avec
  GCC et 8 à 23 % avec Visual C++ : un appel force un cadre de pile ; critère du
  mainteneur : *aucune perte nulle part* ; relue par un agent indépendant ; 223
  jobs verts ; fusionnée le 29 octobre à 19 h 57 UTC)

- #236 (les écarts de GCC avec Clang, `max(x, y)` et `min(x, y)`, décidés le 29
  octobre : un **noyau dédié** aux intervalles SSE2, **une seule pull request
  pour `max` et `min`**, **un noyau NEON dans la même** ; `max()` faisait deux
  appels de `maximum()` (hors ligne, dans `gaol_common.cpp`) puis le
  constructeur de deux bornes, 8,5 ns avec GCC 15.2 et 5,6 avec Clang 21 ; les
  noyaux prennent les deux bornes d'un coup à partir des voies stockées `<-l,
  r>` : SSE2, par un échange de voies sous le masque d'un `cmpgt` (non `minpd`
  et `maxpd`, qui signalent l'invalidité pour un NaN et rendent un zéro pour un
  sous-normal avec `denormals-are-zero`), sur le chemin rapide pour les voies de
  mêmes bits, les zéros de signes opposés (un OR ou un AND des bits de signe) et
  un résultat réduit à un point (le ReLU), le reste allant hors ligne et à froid
  à l'ancien code, qui rend ses bornes dans un registre (rendre un `interval`
  par le pointeur caché mettait un cadre de pile et un canari sur le chemin
  rapide) ; NEON, par la comparaison des voies comme des entiers signés tirés
  des bits (aucune dépendance à `FZ`) et un `vbsl`, le constructeur de deux
  bornes validant le résultat ; une ligne `min(x, y)` dans `gaol_performance` ;
  i7-1185G7 : `max` de 8,50 à 2,32 ns (3,66 fois) et `min` de 8,49 à 2,34 avec
  GCC 15.2, 5,63 à 1,97 (2,86) et 5,64 à 2,00 avec Clang 21, les 42 autres
  lignes de 0,96 à 1,02 ; Xeon de cloud1 (21 passes, deux passages) ×4,1 à ×4,2
  avec GCC 13.3 et ×3,3 à ×3,4 avec Clang 18, aucune ligne sous 0,95 aux deux
  passages ; M2 de MACarm4, sur batterie avec une charge élevée (*décidé le 29
  octobre* : mesurer ainsi), 5,68 à 2,42 ns (2,35 fois) et 5,70 à 2,40, plus
  rapides dans 21 passes sur 21 ; banc A/B de la CI : 1,61 (GCC 13.3) et 1,49
  (Clang 18) sur le Neoverse N2, 2,27 avec Visual C++ arm64, 1,67 avec clang-cl
  arm64 ; les mêmes bornes bit à bit que l'ancienne formule sur environ 180
  millions de cas par bibliothèque pour le relecteur (x86-64, i386 réel, aarch64
  sous qemu) et 38,7 millions (SSE2) et 19,36 millions (NEON, sous qemu et en
  natif sur le M2) pour l'auteur ; deux tests de plus dans `other_functions.cpp`
  : tous les couples d'intervalles de bornes spéciales contre un oracle exact,
  avec les modes qui mettent les sous-normaux à zéro, et tous les couples de
  voies stockées de 18 doubles spéciaux écrites par leurs octets (un NaN dans
  une voie, des bornes à l'envers, une borne infinie...) contre l'ancienne
  formule bit à bit ; 17 mutants du noyau SSE2 sur 18 tués (le survivant ne
  change que le temps) et 12 sur 12 du noyau NEON ; relue par un agent
  indépendant, qui a trouvé que la première version envoyait les voies égales à
  l'ancien code, plus lent que lui de 1,3 à 2,4 ns, et que le test ne voyait pas
  les états bruts : les deux sont corrigés ; l'exception d'invalidité d'un NaN
  signalant avec Clang, que l'ancienne bibliothèque compilée par Clang ne levait
  pas, est acceptée (*décidé le 29 octobre*) ; le premier passage de la CI a
  échoué sur dix jobs (le test utilisait `FlushMode` là où les en-têtes de test
  ne le définissent pas : ppc64le, s390x, riscv64 ; une variable `inf` qui
  masquait une déclaration globale : Visual C++ `/W4 /WX` ; une sauvegarde du
  cache de MSYS2), corrigés dans `de64d94` ; 224 jobs verts ; fusionnée le 29
  octobre à 23 h 42 UTC)

- #238 (`x | y` coupée en deux cellules dans les résumés de la CI, signalé par
  le mainteneur : le tableau de `gaol_performance` est du Markdown que les jobs
  recopient dans `$GITHUB_STEP_SUMMARY`, et le `|` du nom d'une ligne y était lu
  comme une séparation de colonnes ; le tableau écrit `x \| y`,
  `compare-performance.py` lit `\|` comme `|` pour qu'une base écrite avant la
  correction et une tête corrigée soient la même ligne, et
  `test-performance-tools.py` passe à 21 tests, dont le nouveau échoue si cette
  lecture est retirée ; sans relecteur indépendant ; fusionnée le 30 octobre à
  11 h 04 UTC)

- #237 (la tâche PG, « les autres noyaux NEON » : deux lignes de
  `gaol_performance`, `x % y` et `x.inverse()`, pour que `operator%=` et
  `inverse()` des intervalles NEON aient une mesure, aucune ligne ne les
  exécutait (`x / y` passe par `div_bounds()`) ; la bibliothèque ne change pas ;
  i7-1185G7, GCC 15.2 : `x / y` 2,79 ns, `x % y` 4,32, `x.inverse()` 3,81 ; sans
  relecteur indépendant ; fusionnée à 11 h 04)

- #245 (un test NEON de plus, `quotient_on_nan_lanes()` de
  `tests/other_functions.cpp`, trouvé en étudiant `x / y`, `x %= y` et
  `inverse()` : un NaN de sept motifs (calme et signalant, des deux signes, plus
  petite et plus grande charge utile) dans n'importe quelle voie stockée de `x`
  ou de `y`, les autres voies prises parmi 14 doubles spéciaux ; les trois
  opérations doivent rendre les bits de `interval::emptyset()` dans tous les
  modes de vidage de `flush_settings()` ; un mutant de la variante jetable #243
  dont le seuil était décalé de un survivait à toute la suite, à la grille de
  `diffarith` et à la comparaison rapide, et le test le tue (107 640 échecs) ; 2
  999 984 vérifications, 0 échec sur la base et sur neuf constructions de noyaux
  réécrits (GCC 12.2, Clang 21 et 18, sous qemu aarch64) ; un premier essai qui
  vérifiait aussi `pow(y, -1)` échouait sur la base pour la voie `[-0, NaN]` :
  défaut de `pow` sur un état brut, déjà là, non testé ici ; fusionnée à 19 h
  57)

- #242 (NEON `1 / y` et `y.inverse()` par **une seule division** de `-1` par les
  bornes échangées, le test du zéro dit sur les bits des deux bornes dans des
  registres généraux, au lieu de `divide_upward()` et d'une seconde réduction de
  NaN ; empilée sur #237 pour le banc A/B ; M2 de MACarm4 sur secteur (21
  passes, deux séries concordantes) : `x.inverse()` de 2,33 à 1,48 ns (0,635),
  `nth_root(x, -2)` 0,694, `x % y` et `x / y` 1,000, les 32 autres lignes et les
  dix lignes longues de 0,991 à 1,007 ; Neoverse N2 : `x.inverse()` ×1,40
  (Clang), ×2,34 (GCC), ×1,55 (clang-cl) et ×1,91 (Visual C++ arm64) ; 46 à 25
  instructions avec Clang, 52 à 24 avec GCC 12.2 ; mêmes bornes, drapeaux et
  `FPCR` que la base sur 33 millions d'appels d'états bruts de voies et 5 831
  649 lignes de `diffarith` ; relue par un agent indépendant, qui n'a pas pu
  prouver l'équivalence fausse mais a trouvé un trou de test (un NaN dans une
  seule voie, que seul #245 tue : **#245 d'abord**) et des commentaires faux ;
  deux variantes jetables, qui mettent le test de NaN et de zéro sur les bits
  dans `x / y` et `x %= y`, perdent sur le M2 (`x / y` +3 à +4 %, `x % y` +3 à
  +5 %, la ligne de 13 opérations +10 %) : #243 et #244 (2.4) ; fusionnée à 19 h
  59)

- #249 (NEON `x * y` : le test « une borne est un NaN ou une infinité » dit sur
  les bits de l'exposant (`vshrn_n_u64`, puis une réduction), `yc`, `yd` et `xo`
  calculés dans la seule branche rare, et les huit produits du chemin fini par
  `vmulq_laneq_f64` ; contrairement à #235, GCC gagne aussi (45 à 34
  instructions avec GCC 12.2, 44 à 36 avec Clang 18) ; Neoverse N2 : `x * y`
  ×1,42 (Clang), ×1,43 (GCC), ×1,38 (clang-cl), ×1,53 (Visual C++ arm64), les
  lignes de produits ×1,07 à ×1,60 ; M2 : `x * y` 1,82 à 1,52 ns (0,836), `line
  of 7 *` 0,759, 21 passes sur 21, aucune ligne plus lente ; mêmes bits que la
  base sur environ 1,25 milliard d'appels et contre les produits exacts en
  binaire128 (81,6 millions de cas, 0 écart) pour le relecteur ; 26 mutants,
  tous tués sauf deux équivalents ; le relecteur a vu qu'avec `FPCR.AH` mis (non
  pris en charge) le signe d'une borne nulle peut différer, ce que le
  commentaire dit ; fusionnée à 20 h 07)

- #263 à #274 (la **pull request de synthèse** du point Y, en douze pull
  requests empilées, une par thème, *décidé le 30 octobre* : chacune met à jour
  `doc/differences.md` et le premier article du `ChangeLog` (2026-09-27) avec un
  thème, sans toucher au code, et a eu sa relecture indépendante, soit 136
  défauts en tout, tous corrigés (9, 16, 13, 12, 14, 11, 15, 10, 8, 11, 10 et
  7) ; 118 entrées vérifiées contre `configure-clean` : 1/12 (#263) les trois
  builds, leurs options, la version et l'archive des sources (17 entrées) ; 2/12
  (#264) les compilateurs et les plates-formes (11) ; 3/12 (#265) l'interface
  installée : en-têtes, espaces de noms, macros (19) ; 4/12 (#266) les sortes
  d'intervalles (11) ; 5/12 (#267) le sens d'arrondi, les registres de contrôle
  et les modes flush-to-zero (10) ; 6/12 (#268) les exceptions flottantes (4) ;
  7/12 (#269) CORE-MATH et les fonctions élémentaires (9) ; 8/12 (#270)
  puissances et racines (8) ; 9/12 (#271) fonctions d'intervalles, outils et
  résultats corrigés (5) ; 10/12 (#272) la lecture des nombres, des intervalles
  et des chaînes (13) ; 11/12 (#273) l'écriture des intervalles et les messages
  des exceptions (5) ; 12/12 (#274) tests, exemples, documentation et CI (6) ;
  décisions du mainteneur appliquées : Visual C++ et SSE2 dits à l'état présent
  seulement (GAOL 4.2.2 avait déjà SSE2 pour Visual C++), les défauts nés et
  corrigés pendant le développement de v5 gardés, tous les chiffres gardés (PJ
  en remesure certains), le texte complet, `tests.sh` et `make distclean` dans
  le `ChangeLog` seulement ; ce que les relecteurs ont vu sans le corriger est
  dans l'ancien `TODO.md`, tâche PI ; ouvertes puis leurs workflows annulés à la
  main (*décidé le 30 octobre*) ; fusionnées le 30 octobre de 20 h 24 à 20 h 40
  UTC)

- #275 (treizième pull request du point Y, *décidé le 30 octobre* : les phrases
  fausses ou périmées **hors de `doc/differences.md` et du `ChangeLog`** que les
  relecteurs de #263 à #274 ont trouvées, aucune ligne de code ;
  `manual/v5/gaol.tex` (les racines n-ièmes « jusqu'à 2 doubles au-delà, 4 pour
  q < 0 », bison 3.8.2, le blanc requis après le signe d'un nombre incertain,
  `rnd_keep()` et la famille `rounding_state` ajoutés par v5 et absents de la
  4.2.2, `GAOL_PREFER_AVX512` qui n'est plus une option de l'utilisateur, et
  `get_fpu_cw()`, `reset_fpu_cw()`, `f_negate()` et `f_negate_simple()` citées
  comme existantes alors qu'un programme écrit depuis le manuel ne compilait pas
  ; la section « Saving the rounding direction » supprimée), `doc/using.md`,
  `doc/building.md`, `3rd/README.md`, `gaol/core_math_port.h`, des commentaires
  de code, un commentaire de `linux.yml` et `examples/examples.md` (les n° 2, 3,
  5, 7, 8, 10, 12, 15, 17, 19, 21 et 22 marqués Fixed, le 4 et le 20 en partie,
  le 16 comme ambiguïté seulement, chacun reprouvé par un programme sur
  `configure-clean`) ; le préprocesseur donne le même code octet pour octet
  (SSE2 et `GAOL_SIMD=OFF`, avec et sans `NDEBUG`), le manuel se construit (154
  pages, 0 erreur) ; relue (D1 à D9 corrigés) ; fusionnée à 21 h 10)

- #262 (Visual C++ arm64 : `add_bounds()` et `sub_bounds()` chacune dans une
  section de code à elle, `#pragma code_seg(push, ".gadd")` et `".gsub"` pour
  `_MSC_VER && !__clang__ && _M_ARM64` seulement, *décidé le 30 octobre* :
  étudier un correctif du placement ; sur le Neoverse N2 les lignes `x + y`, `x
  - y`, `line of 15 +`, `sum16` et `diff16` bougeaient de 8 à 17 % pour toute
  pull request qui touche la bibliothèque (deux états : `x + y` 1,54 ou 1,43 ns,
  `line of 15 +` 15,3 ou 13,0) ; les cartes du lien (`/MAP`) de huit pull
  requests jetables, #254 à #261, montrent que le lien met les fonctions d'un
  fichier objet l'une après l'autre dans `.text$mn`, alignées sur 4 octets, si
  bien que leur adresse suit la taille de tout ce qui les précède ; avec le
  correctif les deux adresses sont des multiples de 0x1000 avant et après dans
  les quatre pull requests essayées, et les six lignes restent entre 0,98 et
  1,02 ; environ 8 Ko de plus par exécutable ; sans relecteur indépendant ;
  fusionnée à 21 h 13)

- #250 (NEON `interval(d)` et `x op= d` : `finite_double(d)` est
  `quiet_less(fabs(d), +oo)`, **une** comparaison silencieuse au lieu de deux,
  avec `keep_branch()` (un `asm` vide, comme `reread_bounds()`) qui empêche
  Clang 18 à 21 d'en faire un masque ; la variante jetable #251, qui teste `d`
  sur ses bits, va un peu plus vite mais change deux drapeaux (l'invalidité d'un
  NaN signalant, l'opérande dénormalisé sous `FZ`) : **refusée** par le
  mainteneur, #250 garde ceux de la base ; N2 : `x / d` ×1,06 (Clang), ×1,07
  (GCC), ×1,05 (clang-cl), ×1,09 (Visual C++ arm64) ; M2 : 2,27 à 1,92 ns
  (0,846) ; bornes, `FPSR` et `FPCR` final identiques à la base sur environ 303
  millions de cas par version pour le relecteur ; celui-ci a trouvé un trou de
  test, le mutant qui échange l'ordre des deux tests (`IOC` levé pour un `x`
  vide et un `d` NaN signalant) passait toute la suite : `rounding_direction`
  vérifie maintenant, pour NEON, que `x += d`, `-=`, `*=`, `/=` et `%=` d'un `x`
  vide et d'un `d` NaN signalant ne lèvent pas `FE_INVALID` ; le micro-banc de
  `x op= d` demandé à la session MACarm4, dont le résultat n'était noté nulle
  part, est **fait** le 30 octobre (noté le 8 novembre d'après son message) :
  Apple M2, Apple clang 21.0.0, sur secteur avec `lowpowermode 0` (charge de
  1,37 à 1,50), `bench_ctor.cpp` (1 024 appels indépendants, le minimum de 9
  répétitions), 5 alternations dans les deux ordres et la médiane, #250
  (`4c3aee1`) contre la base `ffc875a` (le code objet de `4c3aee1` est celui de
  `786f13b`, mesuré d'abord) ; `x += d`, `-=`, `*=` et `/=` avec un `x` vide
  (1,48 ns, 1,77 pour `/=`) ou un `d` NaN : 1,000 ; avec `x` et `d` finis :
  0,880, 0,879, 0,892 et 0,907 ; aucune ligne au-dessus de 1,03 ; **non
  chronométrés** : `%=`, `x` vide et `d` NaN ensemble (déduit des deux cas
  séparés, jamais vérifié), une chaîne d'appels dépendants et le Neoverse N2 ;
  fusionnée à 21 h 21)

- #239 (NEON `max(x, y)` et `min(x, y)` par des instructions entières sur les
  quatre mots stockés, en plus court que le noyau de #236 (41 à 43 instructions
  dont 28 à 29 sur les registres vectoriels, 33 à 36 dont 0 à 2 avec celui-ci) ;
  l'opérande vide, le premier comme le second, est dit en premier sur les mots :
  15 instructions et aucune branche prise ; les autres cas (bornes à l'envers,
  `-oo` stocké, zéros de signes différents) sont hors ligne et à froid, l'ancien
  code ; **trois variantes** essayées d'abord sur le M2, dont deux perdaient sur
  un opérande vide (F4, 0,78 mais +33 à +65 % ; F3, 0,81 ; F6, 0,94 et neutre ;
  F4b, +6 à +11 % ; le commentaire de fermeture de #241 ajoute pour F6 : N2
  avec Clang 18 0,96, *une perte*), et le mainteneur a gardé **F4b2** (le
  critère est *aucune perte nulle part*), ajoutée à la branche par un second
  commit : M2 0,869 à 0,870 (21 passes sur 21), opérande vide 1,000 à 1,009 ;
  N2 : `max` et `min`
  ×1,93 (Clang), ×1,30 (GCC), ×1,61 et ×1,62 (Visual C++ arm64), ×1,70 et ×1,73
  (clang-cl) ; mêmes bornes que la formule de référence sur 19,36 millions de
  cas sur le M2 et 51 387 136 cas par version pour le relecteur, qui a aussi
  prouvé l'équivalence par un modèle exhaustif de petits flottants (4 × 2^33
  états) ; 38 mutants, 31 tués et 7 équivalents (la vitesse seule change) ; les
  variantes jetables sont #240, #241, #252 et #253 (2.4) ; fusionnée à 21 h 29)

- #248 (NEON `interval(l, r)` par `valid_bounds()`, une comparaison de doubles
  au lieu de trois ; la revue des noyaux NEON (`add`, `sub`, `sqr`, `sqrt`, `x
  &= y`, `x |= y`, `hull`, `x <= y`, `contains`, `midpoint` et les opérations
  avec un double) n'a trouvé un motif réel que pour trois, chacun dans une pull
  request à part : celle-ci, #249 et #250 ; N2 : `interval(a, b)` ×1,80 (Clang),
  ×1,70 (clang-cl), ×1,26 (Visual C++ arm64), `floor(x)` ×1,64 (Clang), `max` et
  `min` ×1,24 ; M2 (troisième version) : `interval(a, b)` 0,551, `floor(x)`
  0,879, `max` et `min` 0,734 ; les trois versions mesurées sur le M2 : la
  première perdait 11,7 à 15,5 % sur les quatre chemins qui rendent l'ensemble
  vide (12 instructions), la deuxième 43 à 48 % sur un NaN (trois `fcmp` en
  série), la troisième 1,000 sur le vide, le NaN et `+oo` ; relue par un agent
  indépendant (71,6 millions de cas, aucune borne fausse, aucun changement de
  `FPCR`) : avec la même variable deux fois GCC ne levait plus les drapeaux de
  la base (corrigé), et un trou de test, le mutant qui accepte `interval(1, -1)`
  (voies `<-1, -1>`, `is_empty()` vrai mais `interval(1, -1) * [2, 3]` donne
  `[-3, 3]`) passait les 26 programmes de test : le test `constructor` le tue ;
  fusionnée à 21 h 32)

- #276 (CI macOS : GitHub retire macOS 14, les deux jobs `macOS 14 arm64` et
  `macOS 14 x86_64 (Rosetta)` passent sur l'exécuteur `macos-27`, *demandé par
  le mainteneur le 30 octobre* ; la pull request dit que si l'étiquette n'existe
  pas encore pour les dépôts publics les deux jobs resteront en attente, et
  c'est ce qui arrive : **aucun exécuteur ne sert `macos-27` le 31 octobre**, ni
  pour #276 ni pour les pull requests suivantes ni pour `configure-clean`, si
  bien que le workflow macOS ne se terminait pas, jusqu'au job arm64 sur
  l'étiquette `xcode-27` (`57650a4`, 1er novembre, 3.12) ; fusionnée à 21 h 37)

- #279 (**`x <= y`** : `certainly_le()`, `certainly_leq()`, `certainly_ge()` et
  `certainly_geq()`, *décidé le 30 octobre* : chercher un ordre sans branche
  pour toutes les plates-formes ; avec GCC 13 sur un Intel, `x <= y` tombait
  dans un état de placement lent (4 à 6 ns contre 1,2 à 1,6, deux sauts à 8
  octets l'un de l'autre), et les deux premières variantes, #246 (les ensembles
  vides d'abord) et #247 (la comparaison des bornes avant les deux tests
  d'ensemble vide), gagnaient sur x86 mais rendaient `x <= y` deux fois plus
  lent avec Clang sur AArch64 (N2 Clang 1,56 à 3,10 et 3,43 ns), et #246
  échouait au job riscv64 ; **F2** : la relation est le OU de quatre tests,
  `GAOL_LIKELY(quiet_less(r, l))`, `GAOL_UNLIKELY(is_empty())`,
  `GAOL_UNLIKELY(I.is_empty())`, puis `GAOL_UNLIKELY(quiet_less_equal(r, l))` et
  l'égalité des bornes tranchée par `bound_tied_less()` ou
  `bound_tied_less_equal()` (`gaol/gaol_port.h`), dans cet ordre quand
  `GAOL_RELATION_BOUNDS_FIRST` vaut 1 (le défaut, 0 sur RISC-V où les ensembles
  vides passent d'abord) ; `GAOL_LIKELY` est nouveau dans `gaol/gaol_config.h` ;
  la disposition des sauts est celle de la base (1 saut pris pour « vrai » et 3
  pour « faux » avec Clang 18 et 21 sur AArch64 ; avec GCC sur x86-64, « vrai »
  ne prend presque aucun saut), contre 2 et 2 pour #246 et #247, que le
  prédicteur du N2 perd ; **un défaut de GCC 14** trouvé en route par la CI de
  l'essai #277 (F1) : quand l'une des bornes comparées est une constante non
  nulle, d'un côté de `<=` ou de `>=`, GCC 14 transforme `quiet_less(r, l) || r
  == l` en la comparaison signalante `r <= l` (`vcomisd`, `fcmpe`, un
  `flt.d`...), qu'il exécute avant les tests d'ensemble vide et donc sur les NaN
  d'un opérande vide : `FE_INVALID`, et `SIGFPE` quand les pièges sont armés ;
  reproduit avec GCC 14.2 sur x86-64, AArch64 et RISC-V (sous qemu), la base n'a
  pas le défaut ; l'égalité est donc tranchée par `quiet_less_equal()`, qui ne
  se transforme pas ; un test de plus dans `tests/rounding_direction.cpp` (`<=`
  et `>=` avec une constante de chaque côté : 30 boucles au lieu de 29,
  `doc/tests.md`) et un job de CI, « Debian 13 Trixie amd64, the relations test
  the empty sets first » (`-DGAOL_RELATION_BOUNDS_FIRST=0`), parce que l'ordre
  livré ne laisse voir un retour à `==` que sur RISC-V (vérifié avec GCC 14.2 :
  le code livré avec la macro à 0, 0 échec ; la variante `==`, 4 échecs) ; relue
  par un agent indépendant, qui n'a pas trouvé de point bloquant : même
  sémantique que l'ancien code sur 40^4 combinaisons de voies (NaN, bornes à
  l'envers, ±0, sous-normaux, ±oo) × 4 modes DAZ/FTZ, 28 configurations, environ
  2,3 milliards d'évaluations, et ses remarques corrigées (la constante peut
  être des deux côtés, les compteurs de compilateurs, la documentation de la
  macro, le job de CI) ; `FE_INVALID` : 0 sur 48 boucles de relations avec GCC
  12 à 15 et Clang 18 et 21 ; **mesures**, `x <= y` de `gaol_performance`, base
  à pull request (ns) : Neoverse N2 Clang 1,56 à 1,04, GCC 1,58 à 1,10, GCC avec
  les intervalles FPU 1,54 à 0,82, armhf 2,84 à 1,67, i386 1,49 à 1,04, Visual
  Studio x64 3,41 à 1,78 et x86 3,73 à 1,98, clang-cl arm64 1,40 à 1,02, Ubuntu
  x86-64 GCC 1,31 à 1,04 et Clang 1,00 à 0,68, MSYS2 1,69 à 1,16 et 1,62 à 1,33,
  macOS 15 x86-64 1,88 à 1,14, macOS 26 arm64 1,51 à 1,11 ; M2 de MACarm4 (sur
  secteur) 1,06 à 0,93 (21 passes sur 21), la réponse « vrai » de 0,90 à 0,38
  (×2,35) ; Xeon de cloud1 (GCC 13.3 et Clang 18, SSE2) : GCC 4,71 à 1,29 ns sur
  `gaol_performance`, mais 0,95 à 1,09 sur un mélange de 1024 intervalles (la
  base de `gaol_performance` quitte l'état de placement lent, ce que l'autre
  banc ne peut pas montrer, binaires non désassemblés), Clang 1,19 à 1,25 sur ce
  mélange et ×2,25 sur les réponses vraies ; **les pertes**, dites dans la pull
  request : un opérande vide prend le chemin long (×1,35 à ×1,57 en temps avec
  GCC 15.2 et Clang 21 sur l'i7-1185G7, ×1,5 sur le M2, jusqu'à ×2,4 sur le M2
  pour `x` vide avec `x < y` ou `x > y`, rapports 0,77 à 0,86 avec GCC et 0,63 à
  0,75 avec Clang sur le Xeon), les bornes égales de `x <= y` (M2 : 1,50 à 2,69
  ns, ×1,8), 65 536 intervalles sur le M2 (`x < y` et `x > y` −10 et −13 %, `x
  <= y` et `x >= y` +4 et +5 %), GCC sur les réponses fausses du Xeon (0,97 à
  0,98) et deux jobs x86 de la CI qui reculent de façon reproductible (Clang
  x86-64 avec les intervalles FPU, 1,11 à 1,31 ; clang-cl x64, 1,33 à 1,52 ;
  sans cause démontrée, la base d'un même job variant de 1,03 à 1,55 ns d'un
  passage à l'autre) ; le mainteneur avait accepté F2 en connaissant le prix de
  l'opérande vide (*décidé le 31 octobre*), puis, les mesures du M2 et du Xeon
  lues avec les autres prix, a demandé de la **fusionner telle quelle** ; les
  essais #246, #247, #277 et #278 sont fermés (2.4) ; fusionnée le 31 octobre à
  9 h 32 UTC, par la session sur cette demande)

- #280 (les restes de la tâche PI, point Y : les « À savoir » de #275 et les « À
  décider » de #263 à #274, tranchés par le mainteneur le 2 novembre ; aucune
  ligne de code de la bibliothèque, un seul fichier de build, la liste
  d'exclusion de CPack) : `HOUSE_RULES.md` (bison 3.8.2), `three-builds.md` et
  `performance.md` (`GAOL_PREFER_AVX512` est un réglage des développeurs),
  `using.md`, `differences.md` et le `ChangeLog` (les chiffres armhf viennent du
  job « Rounding direction preserved, armhf: FPSCR or the C library » de
  `containers.yml`, médianes de trois exécutions qui concordent à 0,1 ns les 30
  octobre et 1er novembre : `x + y` 22,5 ns contre 49 et non 48, une ligne de 15
  additions 318 contre 721 et non 317 contre 706, `midpoint()` 38 contre 63 et
  non 37 contre 60), la puce des traps de `examples.md` (un programme lancé sous
  `feenableexcept()` : `log([0,1])` et `[1e308]*10` meurent, `1/[0,1]` et
  `is_empty()` d'un vide calculé non), l'introduction de `differences.md` (la
  tête de la première puce, et « GAOL 4 » est la 4.2.2 : les 4.3.0 à 4.3.2
  avaient déjà `rnd_keep()`, `get_rounding()` et `MEMFREE()`, vérifié par `git
  grep` sur `5469afd`, `v4.2.3` et `v4.3.0`), trois entrées du `ChangeLog` (les
  littéraux IEEE 1788-2015, `hexa`, `-DGAOL_EXCEPTIONS_ENABLED=OFF`), le chiffre
  « 2 à 12 fois plus long » supprimé, `TODO_AFTER.md` et `TODO_DONE.md` (349 Ko)
  hors de l'archive des sources, deux sorties du manuel en `@outputs` (113
  exemples lus par `check_examples.py` au lieu de 111, les dents montrées en les
  rendant fausses) ; relecture indépendante, 8 points dont 4 de fond, corrigés
  (l'explication fausse de `1/[0,1]`, « Reading a subnormal takes longer » sans
  point de comparaison, l'exception du zéro de `hexa`, la puce de
  `three-builds.md`) ; sa CI : Linux, Windows, Linux containers, Manual,
  Performance et Autotools et meson verts, quatre jobs macOS annulés faute
  d'exécuteur et relancés ; fusionnée le 2 novembre à 19 h 36 UTC par le
  mainteneur)

- #281 (hors des points : les tests de vérification qu'IBEX et Codac exécutent
  sur leurs intervalles, qui sont ceux de GAOL, repris dans la structure de GAOL
  v5, à la demande du mainteneur ; 16 commits) : `tests/test_ibex_codac.cpp`, 3
  905 vérifications en 0,01 s, silencieux sauf les noms en échec et le total
  (`gaol_tests::summary(true)`), en trois sections : `ibex_` (71 des 139 tests
  de `TestInterval`, 182 des 343 enregistrés de `TestArith`, et trois que
  `TestArith.h` n'enregistre pas, `float10`, `sqrt06` et `tan07` ; `tan06` reste
  dehors, son attente, tout ℝ pour tan(−π), est fausse ; 1 393 vérifications),
  `ibexb_` (les contracteurs `bwd_*`, la division `div2` et les distances
  d'IBEX, écrits avec les opérations et les fonctions inverses de GAOL : 197
  cas, 1 306 vérifications) et `codac_` (les tests de Codac 2 `6419940` et de la
  branche `GAOL` du fork `f0d06ff0`, sans les 195 vérifications que les tests de
  GAOL ont déjà : 1 206 vérifications). Chaque résultat de GAOL est comparé à
  l'**encadrement exact** du résultat mathématique, calculé hors de GAOL et des
  projets (fractions exactes, mpmath à 2000 bits), à 0 double près, 2 pour
  `atan2_rel_x` et `atan2_rel_y` comme le dit `doc/accuracy.md` (*décidé*,
  3.13). Les trois scripts de `tests/tools/ibex_codac/` (les cas, l'oracle, le
  générateur des tableaux, `--check`, `--originals` et `--selftest` ; ni dans le
  build ni dans `make test`) recoupent aussi les attentes d'IBEX et de Codac
  avec le résultat exact : 1 940 comparaisons, aucun désaccord au-delà de leur
  tolérance, et 23 attentes d'IBEX à borne entière qui n'est pas celle du
  résultat exact (`tan02` attend [−1, 1], le résultat est ±(1 + 2^-52)). Inscrit
  dans `tests/CMakeLists.txt`, `tests/meson.build`, `tests/Makefile.am` (et
  `Makefile.in`) et `.github/scripts/tests.sh`, avec `doc/tests.md`,
  `doc/tools.md`, `summary(bool only_failed)` de `gaol_tests.h` et la correction
  de son commentaire sur les doubles aléatoires de Codac (qui tire la mantisse,
  l'exposant puis le signe, GAOL l'exposant, le signe puis la mantisse). Une
  première version, une copie littérale des corps de test derrière une couche
  qui imitait IBEX et Codac (`tests/codac_ibex.cpp`), a été refusée le 2
  novembre et réécrite en natif. Deux relectures indépendantes (sous-agents sans
  contexte), la seconde de la version native : une phrase fausse de l'en-tête
  sur les notices des projets, deux entrées de Codac dont une borne d'entrée
  était arrondie au plus proche et non vers le haut, une marge d'un double
  (`limit = 1`) que plus aucune ligne n'utilisait et qui laissait passer une
  borne un ulp trop large (quatre mutants de plus détectés avec `limit = 0`),
  trois tests valides d'IBEX non enregistrés repris, une boucle de `bwd_imod`
  qui ne finissait pas pour un k infini, 526 références recalculées sans écart ;
  sur 36 altérations de GAOL, 26 sont vues par ce test, les autres par
  `arithmetic`, `elementary`, `trigonometric`, `rounding_direction` ou
  `reverse`, sauf le signe du zéro de `midpoint([-1, 1])`, que nul test ne voit
  (*décidé le 5 novembre* : rien à faire, 3.13). Vérifié en local, GCC 13.3 et
  Clang 18 (SSE2, FPU,
  `GAOL_PRESERVE_ROUNDING`, sans FMA, Clang en Debug : 0 avertissement avec
  `-Wall -Wextra -Werror`), autotools (`make check` : 32 tests, 30 PASS, 2 SKIP)
  et meson 1.3.2 et 1.12.1 (30 OK, 2 SKIP). `tests/Makefile.in` : automake
  1.18.1 manquait sur la machine (Ubuntu 24.04, automake 1.16.5 après
  l'installation du mainteneur) ; la différence entre les sorties de la 1.16.5
  pour l'ancien et le nouveau `Makefile.am`, appliquée au fichier de la 1.18.1,
  l'a mis à jour (les 100 lignes qui séparent les deux versions sont les mêmes
  avant et après : 7.12). Les doubles des tableaux, d'abord en hexadécimal, sont
  en décimal, le plus court que le compilateur relit à l'identique, comme dans
  IBEX (*décidé le 3 novembre*) : les mêmes 3 830 nombres, les mêmes 3 905
  vérifications, et les messages d'échec restent en hexadécimal. Hors du sujet,
  `numbers` a 400 s dans les quatre jobs des sanitizers de `linux.yml` (*décidé
  le 3 novembre*), après un dépassement de 300 s dans le job Clang x86_64
  d'Ubuntu 26.04 (109 à 287 s dans les exécutions vertes). Sa CI au commit
  fusionné `6fe4857` : Linux, Windows, Linux containers, Performance, Autotools
  et meson verts, 19 jobs de macOS verts et un annulé faute d'exécuteur (`macOS
  26 Xcode generator`) ; le job armhf de Performance, échoué une fois sur `exec
  format error` (l'émulation du runner), est vert aux commits suivants ;
  fusionnée le 3 novembre à 16 h 51 UTC par le mainteneur)

- #282 (hors des points : la ligne « Tools installed » de `HOUSE_RULES.md`,
  décidée en 3.12) : un commit, 5 lignes ajoutées et 6 retirées de
  `todo-notes/orchestration/HOUSE_RULES.md`, qui renvoie à `process.md` §6.1 au
  lieu de la machine de fin septembre ; sa CI : Linux, Windows, Linux
  containers, Autotools et meson et macOS verts ; fusionnée le 3 novembre à 11 h
  38 UTC par le mainteneur)

- #283 (hors des points : les en-têtes que GAOL a écrits pour compiler CORE-MATH
  réunis dans `gaol/math/`, et `3rd/math-core/src` réduit à `binary64`) : cinq
  commits, 880 fichiers, 262 lignes ajoutées et 115 997 retirées.
  `gaol_double_op.h`, `gaol_u128.h`, `gaol_ldexp.h`, `gaol_roundeven.h` et
  `gaol_core_math.h` vont dans `gaol/math/` par `git mv` (`16d3cef`), puis
  `core_math_port.h` devient `gaol/math/gaol_core_math_port.h` (`63d9052`, avec
  le préfixe `gaol_` des autres ; sa garde d'inclusion, déjà `GAOL_`, ne change
  pas) : les `#include`, les chemins des commentaires et de la documentation
  (dont les 14 commentaires `/* GAOL: u128 is ... */` des sources de CORE-MATH,
  que GAOL y a ajoutés), le `-include` et le `/FI` des trois builds, leurs
  listes d'en-têtes (`CMakeLists.txt`, `gaol/Makefile.am`, `gaol/meson.build`),
  `headers.sh` et `linux.yml` suivent ; `gaol/Makefile.in`, `3rd/Makefile.in`,
  `configure` et le lexer sont refaits avec automake 1.18.1, autoconf 2.72 et
  flex 2.6.4 (l'analyseur de bison 3.8.2 sort identique), leurs diffs ne
  contenant que l'effet du changement. `binary16`, `binary32`, `binary80`,
  `binary128`, `binaryb16` et `generic` sont retirés de `3rd/math-core/src`
  (`7451096` : 830 fichiers, environ 12 Mo ; aucune source de `binary64` n'en
  inclut un fichier et aucune ligne `/* GAOL */` n'y était), avec les phrases de
  `3rd/README.md` et de `doc/tools.md` qui les citaient. Les trois chemins de
  `coverage/README.md` sont corrigés à la main (`99872e2`). Enfin
  `round_ties_to_even()` est définie dans `gaol_interval_core.cpp`, déclarée
  `extern GAOL_PUBLIC` comme `sign_rel()`, et `gaol_roundeven.h` n'est plus
  installé (`777240c` : les trois builds installent 22 en-têtes, au lieu de 23)
  ; la fonction n'est plus en ligne, ce qu'aucun banc ne mesure. Vérifié en
  local après chaque commit : CMake GCC SSE2 et Clang 18 en `-Wall -Wextra
  -Werror` (61 tests sur 61), GCC FPU (58 sur 58), autotools (29 PASS, 2 SKIP)
  puis `make distclean`, qui rend l'arbre, meson (29 OK, 2 SKIP), et
  `headers.sh` et `tests.sh static` sur l'installation (1 269 891 vérifications
  avec `pkg-config`, aucune en échec) ; `headers.sh` échoue quand l'`#include`
  de `gaol_roundeven.h` revient dans le `gaol_interval_core.h` installé. Pas de
  relecteur indépendant. Sa CI au dernier commit `777240c` : Linux, Windows,
  Linux containers, macOS, Autotools et meson et Performance verts ; fusionnée
  le 3 novembre à 11 h 40 UTC par le mainteneur ; décisions : 3.14)

- #284 (hors des points : `gaol_ieee1788` nomme les opérateurs des intervalles)
  : un commit, 2 fichiers, 40 lignes ajoutées et 2 retirées.
  `gaol/gaol_ieee1788.h` reçoit `using ::gaol_core::operator+;` et les six
  autres (`-`, `*`, `/`, `%`, `&` et `|`), avec toutes leurs surcharges ;
  `operator<<` y était déjà. `tests/ieee1788.cpp` appelle chacun par son nom
  qualifié, sur des résultats exacts en doubles (`[1, 2] % [4, 8]` est `[0.125,
  0.5]`) : avec le `gaol_ieee1788.h` de `configure-clean`, `gaol_test_ieee1788`
  ne compile pas (14 erreurs, « `operator+` is not a member of `gaol_ieee1788` »
  et ses six pareilles), avec le changement il passe. Vérifié en local : CMake
  GCC SSE2 et Clang 18 en `-Wall -Wextra -Werror` (61 sur 61) et `headers.sh`.
  Pas de relecteur indépendant. Sa CI : Linux, Windows, Linux containers, macOS,
  Autotools et meson et Performance verts ; fusionnée le 3 novembre à 11 h 41
  UTC par le mainteneur ; décisions : 3.14)

- #285 (hors des points, la tâche PL : GAOL lance les exceptions de la
  bibliothèque standard à la place de ses classes, sur demande du mainteneur ; 5
  commits, 40 fichiers, 1 767 lignes ajoutées et 1 276 retirées) :
  `gaol_exception`, `input_format_error`, `invalid_action_error`,
  `unavailable_feature_error` et `gaol/gaol_exceptions.{h,cpp}` sont supprimés
  (de `CMakeLists.txt`, de `gaol/Makefile.am` et de son `Makefile.in`, refait
  avec automake 1.18.1, de `gaol/meson.build` et de l'en-tête `gaol/gaol`).
  `gaol_ERROR(excep, msg)` lance `excep("fichier:ligne: msg")`, construit par
  `gaol_detail::error_text()`, le fichier sans ses répertoires ;
  `std::invalid_argument` pour une chaîne qui n'est pas un intervalle
  (`textToInterval()`, `operator>>`) et un pointeur nul, `std::domain_error`
  pour `nb_fp_numbers()` avec un NaN, `bisect()` avec un rapport hors de (0, 1),
  un appel refusé dans une chaîne (`nth_root(8, 1.5)`) et `pownRev()` avec p ≤ 0
  (par `gaol_ERROR`, donc avec le fichier et la ligne, et un abandon sans
  exceptions activées, où il lançait un `std::invalid_argument` à lui).
  `gaol_ieee1788::textToInterval()` n'attrape que ces deux classes (un
  `std::bad_alloc` doit passer). Le lexer et le parser sont régénérés (bison
  3.8.2, flex 2.6.4 : seuls changent les numéros des directives `#line` et
  l'inclusion retirée). Les tests : le bloc `exception_messages` de
  `tests/expressions.cpp` (le type exact par `typeid`, qu'un gestionnaire de
  `std::exception` l'attrape, le fichier, la ligne, l'explication), `gaol_ERROR`
  et `error_text()` directement, `pownRev(c, 0L)` et `pownRev(c, -3)`, et les
  `catch` des autres tests renommés ; la documentation (`doc/using.md`,
  `doc/tests.md`, le chapitre « Error handling » du manuel, `examples/`,
  `doc/compare/code/cases.py`). Avec les sources de `configure-clean`,
  `expressions`, `other_functions` et `numbers` abandonnent sur une exception
  non attrapée, `float_functions` échoue (8 vérifications) et `input_output`
  aussi (1). Une relecture indépendante (sous-agent sans contexte) : six points,
  tous corrigés (`manual/check_examples.py` qui échouait faute d'un `what()`
  sans chemin absolu, quatorze mentions des anciennes classes dans le manuel,
  `cases.py` qui ne compilait plus, `tests/misc.cpp` et `doc/tests.md`, le
  format de `what()` pour le parser et `pownRev`, le traitement des pointeurs
  nuls de `error_text()` non testé). Vérifié en local : CMake SSE2 (62 tests sur
  62), FPU (59 sur 59), Clang 18 (62 sur 62) et sans exceptions (62 sur 62),
  `-Wall -Wextra -Werror` sans avertissement, ASan + UBSan (9 sur 9), autotools
  (30 réussis sur 32, 2 sautés) et meson (30 réussis, 2 sautés), `headers.sh`
  avec GCC et Clang 18 (98 macros), `tests.sh` (1 269 891 vérifications), le
  manuel (0 erreur) et `check_examples.py` (113 exemples sur 113). Sa CI au
  commit `c746b8d` : 225 jobs verts ; fusionnée le 4 novembre à 8 h 22 UTC par
  le mainteneur ; décisions : 3.15.

- Les suites de #285, sans pull request (hors des points ; neuf commits, 12
  fichiers, 219 lignes ajoutées et 52 retirées, sur la branche `std-exceptions`
  de la machine, jamais poussée, fusionnée dans `configure-clean` par `221c8d4`
  à la demande du mainteneur) : (1) `gaol_ERROR` refuse à la compilation une
  classe qui ne dérive pas de `std::exception` : un `static_assert` sur
  `gaol_detail::is_error_class`, avec exceptions comme sans (`<exception>`,
  `<stdexcept>` et `<type_traits>` sont inclus dans les deux cas) ; huit
  `static_assert` de `tests/expressions.cpp` testent le prédicat (vrai pour
  `std::invalid_argument`, `std::domain_error`, `std::bad_alloc` et une classe
  d'un programme ; faux pour un `int`, un `std::string`, une classe qui n'est
  pas une exception et une classe dérivée en privé), et
  `.github/scripts/headers.sh` compile `gaol_ERROR(std::domain_error, ...)` et
  exige que `gaol_ERROR(int, ...)` soit refusé (le `static_assert` retiré d'une
  installation de contrôle, `headers.sh` échoue) ; (2) `examples/examples.md` :
  les classes de GAOL 4 quittent la section 5 et l'annexe B, le numéro 15
  devient « withdrawn » et garde sa place ; (3) `doc/compare/itf1788.md` refait
  (Clang 21, GAOL à `1ad5ccb`, ITF1788 `b6ee1e2`) : 7 283 cas réussis et 12
  échecs, au lieu de 7 285 et 10 ; les deux de plus sont des cas de
  `textToInterval` (`libieeep1788_class.itl`, lignes 136 et 138,
  `[1.0000000000000002,1.0000000000000001]` et sa forme hexadécimale), où GAOL
  rend `[empty]` et ITF1788 attend `[1.0, 1.0000000000000002]` : `itf1788.py`
  les classe « itf-literal » (défaut du cas de test), par une comparaison exacte
  des bornes (`exact_number()`, `crossed_literal()`), et le texte de la section
  12.12.7 de la norme est cité ; `special_cases.md` : une cellule, le zéro signé
  de `pow([−2, 3], [2])` en `gaol_ieee1788` (`[0, 9]` au lieu de `[−0, 9]`) ;
  ces écarts ne viennent pas de #285 (les sources de `configure-clean`, à
  `2a2c416`, donnent les mêmes résultats, mesuré) ; (4) `coverage/` refait :
  94,3 % des 5 466 lignes de `gaol/` (45 tests de CTest, `numbers` lancé à la
  main) ; (5) une relecture indépendante des suites (sous-agent sans contexte),
  dont les remarques sont corrigées : une phrase fausse de `doc/tests.md`, une
  référence de `examples/examples.md` à une section 8 qui n'existait plus, le
  commentaire de `exact_number()`, le commentaire des inclusions de
  `gaol_common.h`, la marque « (GAOL v5) » de `doc/using.md`, des gardes de
  `exact_number()` (plus de 200 caractères, exposants de 5 chiffres), un nom de
  code coupé par `<sup>` et le manque de dents du câblage de la macro
  (`headers.sh`). Vérifié en local avant la fusion : CMake SSE2 (62 sur 62), FPU
  (59 sur 59), Clang 18 (62 sur 62) et sans exceptions (62 sur 62), sans
  avertissement, ASan + UBSan (9 sur 9), `headers.sh` (GCC, Clang 18, sans
  exceptions), `check_examples.py` (113 sur 113), le manuel (0 erreur, un seul
  Overfull, celui d'avant) et `tests.sh` (1 269 891 vérifications) ; autotools
  et meson ne sont pas relancés en local après ces commits (la CI). Sa CI au
  commit de fusion `221c8d4` : Linux (47 jobs), Windows (64), Autotools et meson
  (48), Linux containers (23), macOS (20) et Manual (1), 203 jobs verts ;
  Performance ne tourne pas sur un push. Décisions : 3.15, 7.14.

- #287 (hors des points : `pownRev` pour p ≤ 0, par `nth_root_rel(J, p, I)` pour
  tout entier p, sur demande du mainteneur ; ouverte le 4 novembre à 10 h 10
  UTC, 10 commits, 19 fichiers, 871 lignes ajoutées et 151 retirées) :
  `gaol_ieee1788::pownRev(c, x, p)` prend tout entier p, avec et sans x, et ne
  lève plus `std::domain_error` pour p ≤ 0 : il appelle
  `gaol_core::nth_root_rel(c, p, x)`. Le noyau est dans `gaol_core`
  (`gaol/core/gaol_interval_core.{h,cpp}`), pour que `gaol_ieee1788` et `gaol`
  l'offrent (`gaol` par son `using gaol_core::nth_root_rel`) : une surcharge
  `nth_root_rel(J, int p, I)`, un gabarit pour les autres entiers (`long`, `long
  long`...) et une surcharge `double` supprimée (`= delete` ; un `float` est
  promu en `double`), car un exposant `double` était converti en `unsigned int`.
  Pour p = 0 : I si 1 est dans J, vide sinon. Pour p < 0 : J est coupé en 0,
  chaque partie donne sa racine puis l'inverse (`reciprocal_sat_upward()`, qui
  passe par `quotient_sat()` pour ne pas lever `FE_OVERFLOW` sur un résultat
  fini), l'ordre pair prend les racines et leurs opposés, l'ordre impair les
  parties positive et négative, le tout coupé par I ; deux pièges, le trou de J,
  et le point 0 (une partie dont l'intersection est exactement {0} est écartée,
  avec `gaol_detail::bound_equal()` pour ne pas dépendre de DAZ). Précision,
  assouplie pour p < 0 comme pour les fonctions trigonométriques (3.16) : racine
  puis inverse, jusqu'à 4 doubles du plus serré (4 trouvés pour `[2.25]`,
  p = -127), et les tests tolèrent 2 doubles pour p < 0 ; sur les 18 052 cas
  aléatoires de p < 0 de `nonpositive_pown_rev_cases(20000)`
  (`tests/reverse_values.py`), 12 495 résultats ne sont pas vides, 521 sont à un
  double au-delà des bornes exactes, 25 à deux, aucun au-delà ; p = -1 près de
  2^-1074 sature à ±`DBL_MAX` (valide, pas le plus serré). Les tests :
  `tests/reverse_values.py` écrit 26 cas à la main et n cas aléatoires de p ≤ 0
  (`tests/reverse_values.h` refait) et ne saute plus les cas de p ≤ 0 de
  libieeep1788 (387 cas à 481) ; `tests/reverse.cpp` les compare aux bornes
  exactes (marge 2 pour p < 0), exige que les versions `unsigned` et `int`
  s'accordent pour p ≥ 1 et que le résultat soit vide où l'enveloppe l'est dans
  les cas écrits (le piège de {0}, que la marge cache) ; `tests/ieee1788.cpp` et
  `tests/other_functions.cpp` remplacent les tests de `std::domain_error`
  (p = 0, `pownRev([1, 8], -3)` exact `[0.5, 1]`, les pièges, -5000000001LL,
  `INT_MIN`) ; `tests/misc.cpp` : des `static_assert` pour `int`, `unsigned`,
  `long` et `long long`, et le refus de `double` et de `float` ;
  `tests/rounding_direction.cpp` : 36 appels dans `flag_functions()` (sept de
  plus : p = 0, -1 à -5, `INT_MIN`), et, sous `GAOL_TESTS_SSE`, `nth_root_rel`
  hors des `int` avec les sous-normaux mis à zéro ; le test de
  `tests/expressions.cpp` qui exigeait que `what()` nomme un en-tête est
  supprimé (`pownRev` était le seul `gaol_ERROR` d'un en-tête). Les tests ont
  des dents (mesuré) : sans la coupure de J, 40 échecs ; sans l'écart du point
  0, 10 ; avec un `pownRev` trivial pour p < 0 (tout x), 302 ; avec l'inverse
  simple, 3 579 échecs de drapeaux sur 20 000 cas (`FE_OVERFLOW` pour un
  résultat fini) ; avec `==` à la place de `bound_equal()`, 1 échec, sous DAZ et
  `-DGAOL_PRESERVE_ROUNDING=ON`. La documentation : `doc/accuracy.md` (une ligne
  pour p ≤ 0, les chiffres, la saturation), `doc/using.md`, `doc/tests.md`, le
  manuel (`manual/v5/gaol.tex` : l'entrée de `nth_root_rel`, un exemple),
  `examples/07_contractors.cpp` et `examples/examples.md`.
  `doc/compare/itf1788.md` refait (Clang 21.1.8, ITF1788 `b6ee1e2`) : 9 542 cas,
  7 367 réussis et 22 en échec (7 283 et 12 avant), 466 non fournis ; les 94 cas
  de `pownRev` pour p ≤ 0 s'exécutent : 84 réussissent et 10 sont valides sans
  être les plus serrés. Vérifié en local : CMake GCC SSE2 en `-Wall -Wextra
  -Werror` (62 sur 62) puis les 114 exemples du manuel sur l'installation et
  `headers.sh`, GCC FPU (59 sur 59), Clang 18 (62 sur 62), ASan + UBSan (46 sur
  46), autotools (30 PASS, aucun échec) et meson (30 sur 30), le manuel (un seul
  `Overfull`, celui d'avant) ; relecture indépendante (sous-agent sans
  contexte), dont les remarques sont corrigées : un `==` sensible à DAZ, des
  chiffres de la documentation qu'on ne pouvait pas reproduire, des comptes
  faux. Sa CI au dernier commit `63d4a1c` : Linux (47 jobs), Windows (64),
  Autotools et meson (48), Linux containers (23), macOS (20), Performance (22)
  et Manual (1), 225 jobs verts ; fusionnée le 4 novembre à 19 h 12 UTC par le
  mainteneur (`368446d`) ; décisions : 3.16, 7.15.

- #288 (hors des points : `compoundm1(x, y) = (1 + x)^y - 1` de la norme IEEE
  1788-2015, Table 10.5, la seule fonction recommandée que GAOL v5 ne
  fournissait pas ; ouverte le 4 novembre à 16 h 10 UTC, 11 commits dont la
  fusion de `configure-clean` (`68fd774`), 36 fichiers, 15 484 lignes ajoutées
  et 140 retirées) : fusionnée le 4 novembre à 19 h 19 UTC par le mainteneur
  (`61a432b`), avec `doc/differences.md` et `ChangeLog` écrits dans la pull
  request (décisions : 3.18). Le problème : CORE-MATH n'a pas de `compoundm1` en
  binary64, et `exp(y log1p(x)) - 1` avec les fonctions de doubles multiplie
  l'erreur relative de `log1p` par |y log1p(x)| : sur 300 tirages avec
  `math.expm1` et `math.log1p`, l'écart va jusqu'à 1 100 doubles près du
  débordement (11 pour |y log1p(x)| = 10, 94 pour 100). La fonction :
  `gaol/math/gaol_compoundm1.h` (nouveau, non installé, dans les trois builds)
  calcule la valeur en un point avec des entiers seulement (`gaol_u128_mul64` de
  `gaol_u128.h`, native ou émulée, et le `log1p` de CORE-MATH) : le mode
  d'arrondi, les exceptions et le mode flush-to-zero du programme n'y jouent
  aucun rôle. Trois étapes, de la moins chère à la plus générale. Pour y = -1,
  `reciprocal_m1()` divise les deux entiers de -x/(1 + x) (division scolaire) :
  les bornes sont exactes, la valeur qui est un double comprise, et les valeurs
  construites que les boules ne distinguaient pas (x = ±(2^e + 2^(2e-1)), e de
  -51 à -40) sont les plus serrées. La phase rapide, `compoundm1_fast()`, est en
  virgule fixe sur 64 bits (série de Horner à 17 constantes, `g64()`, à 5 unités
  de 2^-63 ; réduction par un multiple de log 2) avec une erreur relative bornée
  par une constante ρ démontrée en commentaire (de 27 à 200 unités de 2^-63
  selon |t|) : si les bornes autour de la valeur ne contiennent aucun double,
  les doubles voisins sont les plus serrés ; elle règle 95 % des couples pour |y
  log1p(x)| < 0,35, 92 % de 0,35 à 1, 90 % de 1 à 2, 83 % de 2 à 4 et 71 % de 4
  à 8, et répond « faux » hors de son domaine. Les boules, `compoundm1_balls()`,
  ont une mantisse de 128 bits, un exposant et une borne de l'erreur absolue que
  chaque opération augmente : une borne ne peut pas être fausse ; elles prouvent
  les valeurs qui sont des doubles (`power_equals()`) et départagent les doubles
  à moins de 2^-58 l'un de l'autre. `compoundm1(X, Y)` est dans `gaol_core`,
  `gaol` et `gaol_ieee1788`, et dans les deux tables du lecteur de texte
  (`gaol_interval_parser.ypp`, régénéré avec bison 3.8.2 et flex 2.6.4) ;
  l'analyse de la boîte est celle de `pow_standard_upward()` avec les bases
  décalées de 1 (x = -1 est la base 0, x = 0 la base 1), et un point (x et y
  dégénérés) ne calcule qu'un coin. Le coût, mesuré dans la pull request
  (i7-1185G7, GCC 15), des boules seules puis avec la phase rapide : un point de
  x dans (-0,3 ; 0,5) et y dans (0,1 ; 3), 1 974 puis 124 ns ; une boîte des
  mêmes domaines, 1 932 puis 226 ns ; une boîte de x dans (-0,9 ; 10^5) et y
  dans (-30 ; 30), 2 200 puis 1 365 ns. Pourquoi des entiers et pas des doubles
  pour la phase rapide : les transformations sans erreur d'un double-double
  (TwoSum, Dekker) supposent l'arrondi au plus proche, sans précision étendue du
  x87 ni contraction en FMA, alors que GAOL calcule en arrondi vers le haut, sur
  x87 en 32 bits, et avec des compilateurs qui contractent `a*b + c` ;
  `gaol_u128_mul64` donne le produit exact de deux entiers de 64 bits en une
  instruction. Ce qui n'est pas le plus serré : une borne a un double de plus
  quand la valeur est à moins de 2^-111 (relatif) d'un double sans en être un,
  que ni les cas ci-dessus ni la phase rapide (elle règle les couples à plus de
  2^-58 d'un double) ne l'ont réglée : environ une paire sur 10^17 tirée au
  hasard pour les boules seules, moins d'une sur 10^18 avec la phase rapide
  devant, aucune des 5 854 des tests. Les tests : le programme `compoundm1`
  (`tests/compoundm1.cpp`, ses valeurs dans `tests/compoundm1_values.h`, que
  `tests/compoundm1_values.py` génère avec mpmath et des fractions ;
  `doc/tests.md`) fait 248 951 vérifications, des entiers aux boîtes (les boules
  de log(1 + x) et de e^t - 1 contre mpmath à 256 bits, la phase rapide contre
  les boules sur 20 000 couples de 8 domaines avec une erreur du centre sous
  3/10 de ρ, 719 valeurs de x pour y = -1, 5 854 couples contre mpmath à 1 500 à
  7 000 bits et des fractions, 850 boîtes) ; `compoundm1` est aussi dans
  `rounding_direction`, `ieee1788`, `misc`, `expressions` et `other_functions`.
  Les tests ont des dents (mesuré) : chaque mutation de la phase rapide, de la
  division et de la couche des boîtes que la pull request liste les fait échouer
  (de 1 échec pour un chiffre de log 2 à 25 347 pour le signe de `g64`) ;
  survivent une mutation équivalente (k = 57 à 56 dans la division : 55 bits
  suffisent) et trois réductions de ρ qui laissent une marge d'au moins 3 (plus
  sûres). Hors des tests, 27 millions de couples comparés entre la phase rapide
  et les boules (9 distributions, les quatre modes d'arrondi) : aucune
  différence, et sous AddressSanitizer et UBSan sur 3,6 millions. La relecture :
  un sous-agent sans le contexte a relu les deux derniers commits de la phase
  rapide et de la division, refait l'analyse pas à pas et essayé de la casser
  (90 millions de couples entre la phase rapide et les boules, 1,5 million de
  couples contre mpmath à 700 bits, une recherche de la pire erreur : 0,216 de
  ρ, soit une marge de 4,6 ; `reciprocal_m1` contre les fractions sur 38 000
  valeurs) : aucune borne fausse, aucune erreur dans l'analyse. Ses remarques
  sont corrigées dans le dernier commit : des chiffres faux de la documentation
  (719 valeurs de y = -1 et non 2 000, 14 cas de bord et non 13, un quotient de
  57 ou 58 bits, les taux de la phase rapide lus comme cumulés) et des mutants
  survivants qui ne font que refuser des réponses (une régression de vitesse que
  rien ne voyait : la grande branche pour x < -0,92, k = 12, les seuils de
  réponse). Ce que la CI a trouvé, corrigé dans les trois derniers commits (le
  test n'avait jamais tourné sous Visual C++ ni sur arm64) : sous Visual C++
  `/W4 /WX` (4 jobs), deux variables locales `inf` masquaient `gaol_tests::inf`
  (C4459, renommées `infinity`) ; sous Windows arm64 avec les intervalles FPU et
  le mode flush-to-zero, le test « mêmes bornes avec FZ » échouait pour 207
  couples dont x ou y est sous-normal ([0, 0] au lieu de [0, 2^-1074]), un
  sous-normal se comparant à 0 quand FZ est actif : non reproduit (qemu 7.2 ne
  flushe pas les entrées), mais le calcul et la couche des intervalles ne
  comparent plus un double qui peut être sous-normal que par ses bits
  (`dbl_is_zero`, `dbl_is_negative`, `dbl_less`), et le test appelle aussi
  `compoundm1_point()` sous chaque mode, sans le `GAOL_RND_ENTER()` qui efface
  FZ (il échouait de 82 à 90 fois sous denormals-are-zero, sur x86, avec
  l'ancien code : le défaut était réel) ; avec gcovr 8, `gaol_u128_mul64` est
  définie deux fois sur deux lignes (libgaol avec le type 128 bits,
  `tests/u128.cpp` avec les deux moitiés) et gcovr refuse de les fusionner :
  `--merge-mode-functions=merge-use-line-min` dans les trois builds (CMake,
  autotools, meson), la couverture restant de 94,9 % de 6 329 lignes. Vérifié en
  local, avant le rebasage sur `origin/configure-clean` (`7e5a6f1`, sans
  conflit) : CMake SSE2 (63 tests), intervalles FPU (60) et Clang 18 (63),
  `-Wall -Wextra -Werror` avec GCC et Clang 18, autotools (`make check`, `make
  distclean`, `headers.sh` et `tests.sh` sur le GAOL installé), meson, ASan +
  UBSan sur les sept programmes concernés, l'entier 128 bits émulé
  (`-DGAOL_U128_EMULATION=ON`), un vrai x86 32 bits dans Docker (Debian i386,
  GCC 14.2), le manuel (`pdflatex` deux fois, zéro erreur, le seul `Overfull`
  d'avant) et `check_branch` (seuls `ChangeLog` et `doc/differences.md`,
  voulus). Non vérifiable en local : Windows, macOS, arm64, armhf, s390x,
  ppc64le, riscv64, musl, GCC 9, meson 0.53 (la CI les a faits). Sa CI : au
  commit `3f3d14f`, Linux, Windows, Autotools et meson, Linux containers, macOS,
  Performance et Manual verts (225 jobs ; les trois jobs de macOS 26 avaient été
  annulés faute de runners et ont passé après `gh run rerun --failed`) ; au
  dernier commit `68fd774`, fusion de `configure-clean` (#287) dans la branche
  (deux conflits de texte : les listes « non fournies » de `gaol_ieee1788.h` et
  de `gaol.tex`, les deux entrées retirées ; poussée sans réécriture), six
  workflows verts et macOS marqué en échec seulement parce qu'un job, macOS 15
  universal avec meson, n'a eu aucun runner pendant 1 h 12 (commencé à 19 h 18,
  annulé à 20 h 30, sans qu'une étape ait tourné) : le mainteneur a fusionné à
  19 h 19, avant la fin. Dans `ChangeLog` et `doc/differences.md`, la phrase «
  only pownRev for p <= 0 is missing » restait à changer (c'était le travail de
  #287) : #289 le fait.

- #289 (hors des points : la synthèse de #283 à #288, le point 7 de PJ, et la
  régénération du PDF du manuel, le point 5 ; ouverte le 4 novembre à
  21 h 00 UTC, 9 commits, 10 fichiers, 263 lignes ajoutées et 176 retirées, sans
  code) : fusionnée le 5 novembre à 9 h 02 UTC par le mainteneur (`4f01fd4`).
  `doc/differences.md` : les chemins de `gaol/math/` (#283), les opérateurs de
  `gaol_ieee1788` (#284), les classes d'exceptions de GAOL 4 qui disparaissent
  au profit de `std::invalid_argument` et de `std::domain_error`, sans alias,
  avec `what()` de la forme `fichier:ligne: explication` (#285), la couverture
  de 87 % à 94 %, `pownRev` pour p ≤ 0 et le changement silencieux de
  `nth_root_rel(J, p, I)` (#287), et « all the reverse operations of the
  standard are provided » ; `ChangeLog` : les mêmes sujets dans le premier
  article (2026-09-27) ; `todo-notes/synthese.md` : une note disant que les
  classes des anciens rapports n'existent plus. Les paragraphes dont un mot
  change sont refaits à partir de la première ligne touchée, si bien que le diff
  déplace des lignes qui ne changent pas de mots (`git diff --word-diff` ne
  montre que les mots changés). Le manuel : `manual/v5/gaol.pdf` régénéré par
  `manual/build-pdf.sh` avec `pdflatex` de TeX Live 2025 (154 pages, contre 124
  pour le PDF du 28 septembre), 0 erreur, aucun `Overfull \hbox`, `makeindex`
  avec 342 entrées acceptées et aucune rejetée ; dans `gaol.tex`,
  `\cindex{canonical interval}` retiré (l'entrée en conflit), un `\allowbreak`
  pour le seul `Overfull` (22 pt) et les entrées de `operator|` et de
  `operator|=` écrites `\textbar` (le `|` brut commençait un séparateur de
  `makeindex`). La date d'édition du manuel est le 4 novembre 2026
  (`GAOL_V5_UPDATED` de `configure.ac`, `configure` refait par `autoconf` seul,
  `manual/meson.build`) ; le commentaire de `gaol/gaol_common.h` (les classes de
  GAOL 4 étaient dans `gaol`, non dans `gaol_core`) et deux chemins de
  `TODO_AFTER.md` (`gaol/math/gaol_double_op.h`) sont corrigés. Décisions :
  3.21. Relecture : un sous-agent sans le contexte a vérifié chaque affirmation
  du nouveau texte contre le code et contre GAOL 4 (`v4.2.3`) : aucun défaut
  bloquant, sept remarques mineures corrigées (dont l'espace de noms de GAOL 4,
  et « jusqu'à 4 doubles », une mesure et non une garantie). Vérifié en local :
  la différence mot à mot, la largeur des lignes, le manuel, et `meson setup
  -Dwith-doc=true` comme `./configure` écrivent la date du 4 novembre ;
  `check_branch` ne signale que `ChangeLog`, `doc/differences.md` et le PDF,
  voulus ici. Sa CI au dernier commit `857704a` : Linux, Linux containers,
  Autotools et meson, Windows, macOS (20 jobs), Manual et Performance, tous
  verts (les CI des commits d'avant avaient été annulées par les pushes
  suivants). Depuis, #290 et #293 ont changé `gaol.tex` : le PDF est plus vieux
  que sa source (`TODO.md` PJ.5).

- #290 (hors des points : `overlap` d'IEEE 1788-2015, 10.6.4, et les 16 états de
  la Table 10.7, `overlapping_state`, demandés par le mainteneur le 4 novembre ;
  ouverte le 4 novembre à 21 h 09 UTC, 6 commits, 17 fichiers, 740 lignes
  ajoutées et 32 retirées) : fusionnée le 5 novembre à 9 h 32 UTC par le
  mainteneur (`d0b7712`). L'interface est celle que le mainteneur a choisie («
  membre et noms de la norme ») : `enum class gaol_core::overlapping_state` (de
  `bothEmpty`, 0, à `after`, 15, dans l'ordre de la table), exposé dans `gaol`
  et `gaol_ieee1788`, `interval::overlap(I)`, `gaol_ieee1788::overlap(a, b)` et
  un `operator<<` qui écrit le nom de la table. Le calcul compare les entiers
  des bornes (`gaol_detail::bound_key()`), jamais des doubles : aucune exception
  flottante, aucune dépendance au sens d'arrondi. Un point d'intervalle sur une
  borne de l'autre n'est jamais `meets` ni `metBy` (la phrase de 10.6.4). Les
  tests : un oracle de la spécification d'ensembles de la table sur 31 449
  paires (`tests/ieee1788.cpp`), 40 cas de `tests/relations.cpp`,
  `rounding_direction` et le banc ITF1788, où les 48 cas de `overlap` passent
  (7 415 réussis, 418 non fournis). Son dernier commit (`6690ea7`) met `overlap`
  dans `ChangeLog` et dans `doc/differences.md`, par exception à `process.md` §9
  point 5, demandée par le mainteneur le 5 novembre : `check_branch` échoue
  exprès, et la synthèse n'a rien à reprendre. Sa CI au dernier commit : Manual,
  Performance, Linux, Linux containers, Windows, Autotools et meson et macOS
  verts, le dernier job de macOS ayant fini après la fusion. Ses décisions :
  3.22.

- #291 (hors des points : la tâche PN, 3.19 et 3.20 ; ouverte le 4 novembre à
  23 h 52 UTC, 11 commits, 7 fichiers, 1 993 lignes ajoutées et 142 retirées,
  aucun code de la bibliothèque ni des tests) : fusionnée le 5 novembre à
  9 h 56 UTC par le mainteneur (`b438217`). `TODO_fin.md` (ce qui n'est ni fait,
  ni décidé, ni dans `TODO.md`, ni dans `TODO_AFTER.md`, en neuf sections),
  `STEP.md` (tout ce qui est fait, en 27 étapes), le déplacement dans
  `TODO_DONE.md` de ce que `TODO_AFTER.md` donnait encore à faire et qui est
  fait, la correction des incohérences des registres (`TODO_DONE.md`,
  `TODO_AFTER.md`, `process.md`) et, sur les réponses du mainteneur,
  `CPACK_SOURCE_IGNORE_FILES` (`TODO_fin.md` et `STEP.md` hors de l'archive des
  sources : `CMakeLists.txt` et `doc/building.md`). Relue par un sous-agent sans
  le contexte. Sa CI au dernier commit `a6a3ece` : Linux, Linux containers,
  Autotools et meson, Windows et Performance verts ; macOS en échec pour un seul
  job, « macOS 15 x86_64 GCC Debug ASan+UBSan », où `numbers` a dépassé son
  délai de 600 s (« Timeout 600.54 sec », les 45 autres tests passent) : la pull
  request ne change aucun code compilé, et `numbers` est long sous les
  sanitizers (`TODO.md` PJ.1). Décisions : 3.19 et 3.20.

- #292 (hors des points : la tâche PK, 3.17 ; ouverte le 5 novembre à 8 h 12
  UTC, 4 commits dont deux fusions de `configure-clean`, 3 fichiers, 224
  lignes ajoutées et 30 retirées) : fusionnée le 5 novembre à 10 h 08 UTC par
  le mainteneur (`130acea`). Les boucles du banc de PK entrent dans
  `tests/rounding_direction.cpp`, non dans un programme nouveau (`process.md`
  §5) : 34 boucles de relations de plus (`certainly_le()`, `certainly_leq()`,
  `certainly_ge()` et `certainly_geq()` contre un intervalle de constantes, un
  point ou un vide, de chaque côté, et les opérateurs `<=`, `<`, `>=`, `>`
  entre intervalles), 4 boucles qui comptent les paires
  (`GAOL_TESTS_RELATION_COUNT`) et cinq jeux d'opérandes pour chaque boucle,
  dont un sans opérande vide, avec les bornes dans tous les ordres et égales.
  `doc/three-builds.md` dit la cause (sans `-frounding-math`, Clang 18 et 20
  vectorisent ces relations en `vcmplepd`, `vcmpnlepd` et `vcmpnltpd`),
  `doc/tests.md` les boucles. Dents : avec `std::isless()` et
  `std::islessequal()` remplacés par `<` et `<=` dans `gaol_port.h`, 276
  vérifications en échec avant, 352 après (Clang 18 et GCC 13.3, avec et sans
  `-march=native`) ; sans `-frounding-math`, 58 des 64 boucles échouent avec
  Clang 18 à `-O3 -march=native`, mais 7 à `-O3 -mfma` et 1 à `-O3` : la
  seconde épreuve dépend d'AVX, et aucun job de la CI n'est compilé avec
  `-march=native`. Relue par un sous-agent sans le contexte : les boucles du
  vide ne comparaient rien (`interval::emptyset()` est replié à la
  compilation, remplacé par `[c + 1, c]`) et aucune boucle ne voyait deux
  intervalles non vides ordonnés (le cinquième jeu), corrigés. Deux fusions de
  `configure-clean` : la première pour #289 à #291, avec un conflit de
  `doc/tests.md` (la boucle `overlap()` de #290, 31 boucles d'avant, 65
  maintenant), la seconde pour #293. Sa CI au dernier commit `0d05a34` n'était
  pas finie à la fusion : aucun échec, 52 jobs verts, 31 en cours et 119 en
  attente à 10 h 15 UTC. Décision : 3.17.

- #293 (hors des points : la question ouverte de #171, `d * x`, 3.20 ; ouverte
  le 5 novembre à 8 h 24 UTC, 7 commits, 7 fichiers, 132 lignes ajoutées et 32
  retirées) : fusionnée le 5 novembre à 10 h 02 UTC par le mainteneur
  (`f4b2064`). `d * x` et `x * d` donnaient le même ensemble mais pas toujours
  les mêmes bits, le signe d'une borne nulle (avec les intervalles SSE2, x =
  `[+0, -0]` et d = 2,5 : `x * d` = `[+0, -0]`, `d * x` = `[-0, +0]`) ; aucune
  borne n'était fausse, puisque +0 et -0 sont le même nombre. La cause :
  `operator*(double, const interval&)` calculait `interval(d) *= I`, le produit
  de deux intervalles, comme GAOL 4, quand `x * d` prend le noyau des opérations
  avec un double ; il rend maintenant `interval(I) *= d`, et `n * x` d'un entier
  `interval(I) *= n`, avec les bits de `x * d` et de `x * n` pour toutes les
  sortes d'intervalles. L'ensemble ne change pas ; `d + x` avait déjà les bits
  de `x + d` (120 couples), et `d - x`, `d / x` et `d % x` ne sont pas
  commutatives. Les tests : un bloc de `tests/rounding_direction.cpp`, 2 070
  vérifications pour `d * x` et 1 104 pour `n * x` ; sans la correction, 258
  échecs avec SSE2, 216 avec les intervalles FPU et 258 avec le chemin AVX-512,
  aucun avec elle. La documentation : `doc/using.md`, `doc/accuracy.md`,
  `doc/tests.md`, le commentaire de `gaol/core/gaol_interval_avx512.cpp` et le
  manuel (l'entrée `operator*`). Son texte « Pour `doc/differences.md` et
  `ChangeLog` » n'est pas reporté (`TODO.md` PJ.7). Sa CI : au commit de
  l'ouverture (`b99d549`), « Visual Studio 2026 x64 Release, /W4 /WX, AVX-512
  arithmetic » a échoué sur l'avertissement C4459 de Visual C++ (la variable
  locale `largest` du test masquait la globale du même nom), corrigé par
  `7267816` ; à ce dernier commit, Linux, Linux containers, Windows, Manual et
  Performance verts ; macOS, Autotools et meson étaient encore en attente d'un
  exécuteur à 10 h 07 UTC, après la fusion. Décision : 3.20.

- #294 (hors des points : le manuel de GAOL v5 dans le style de la thèse du
  mainteneur, et le PDF du point PJ.5 ; ouverte le 6 novembre à 18 h 28 UTC, 56
  commits, 80 fichiers, 19 784 lignes ajoutées et 7 716 retirées contre
  `configure-clean`) : fusionnée le 7 novembre à 21 h 17 UTC par le mainteneur
  (`1e23540`, tête `f20ad4e`). Le manuel suit la mise en page et le style de la
  thèse (`book` de 12 pt en A4 recto verso, en-têtes « Chapter N - Title »,
  définitions, exemples et remarques numérotés, anglais, « we », un aperçu et
  une Discussion par chapitre) : 15 chapitres, l'introduction, la conclusion et
  deux annexes (la documentation, `COPYING.LIB`), `manual/v5/manual_gaolv5.tex`
  pour la mise en page seule, `manual/v5/chapters/*.tex` et `gaol_def.tex` (le
  préambule et les macros) à la place de `gaol.tex` et de `manual.cls` ; 385
  pages contre 154, `\newinvfive` marquant toujours ce que v5 ajoute. La page de
  titre porte « NOT Just Another Interval Library », « Edition 5.0, 6 November
  2026 » et le copyright de 2002 de l'IRIN. La construction : `-DWITH_DOC=ON`
  ajoute la cible `pdf` de CMake (comme `make -C manual pdf` et `meson compile
  pdf`), qui écrit `manual/Manual_GAOLv5.pdf` dans `manual/` par
  `manual/build-pdf.sh <sources> <build> <PDF>` ; `manual/v4/Manual_GAOLv4.pdf`
  n'a été construit qu'une fois ; le mainteneur a supprimé les deux anciens
  `gaol.pdf` et changé `manual.yml` (le job « Manual » compte les pages des
  trois builds et contrôle les polices). Les relectures : huit sous-agents le 6
  novembre (une centaine de correctifs), puis, le 7, quinze relecteurs
  indépendants du manuel entier avec le code, les tests, les workflows, la norme
  et `doc/` sous les yeux (620 constats : 101 erreurs, 277 corrections, 242
  retouches ; vingt-deux des pires rejoués, tous exacts), appliquées chapitre
  par chapitre, un commit chacun, puis sept relecteurs des seuls passages
  modifiés (environ 210 constats, tous appliqués). Le code, trouvé par ces
  relectures : `rad()` et `width()` du point zéro rendent +0 (IEEE 1788-2015,
  12.12.8) et `bisect()` ne lève plus `FE_OVERFLOW` pour des bornes finies, avec
  leurs tests dans `tests/other_functions.cpp` ; le reste de `gaol/` n'a que des
  commentaires (sept fichiers, 78 lignes ajoutées). La documentation :
  vingt-cinq fichiers de `doc/`, de `README.md`, de `coverage/` et d'`examples/`
  corrigés des erreurs que le manuel avait reprises des pages,
  `doc/differences.md` compris (3.23), parmi lesquelles la valeur par défaut de
  `--enable-preserve-rounding` de GAOL 4 (activée), la phrase sur la licence
  LGPL de CRlibm, que les sources ne soutiennent pas (CRlibm et la glibc sont
  sous LGPL 2.1 ou plus, la glibc s'est vu proposer CRlibm en 2007, et seul musl
  demande une licence permissive, en 2022, pour CORE-MATH). Les mesures refaites
  : le coût de `GAOL_PRESERVE_ROUNDING` et le chemin AVX-512 (le 7 novembre,
  i7-1185G7, Clang 21.1.8, `performance-ab.sh --runs 9 --lines`, médiane de 9
  passes : 0,83 ns sans préservation, le chemin rendant les sept opérations 20 %
  plus longues, et 2,87 avec ; les tableaux 4.2 et 12.2 viennent de la même
  série) ; les temps NEON contre FPU de l'Apple M2 (le 7 novembre au soir, sur
  secteur, par une session sur le Mac : `x + y` 1,15 contre 0,89 ns, `x * y`
  3,25 contre 1,52, `x / y` 3,20 contre 2,07, la ligne de 7 quotients 32,4
  contre 18,4, celle de 13 opérations 47,2 contre 14,7, soit 3,2 fois, au lieu
  de 3,0 dans le tableau des verdicts) ; le quotient NEON d'un Neoverse N2 (le
  paragraphe d'avant c42f95e, 5,36 ns, est remplacé par la CI du 7 novembre : `x
  / y` 3,96 ns avec Clang, 4,04 avec clang-cl, 4,49 avec GCC et 4,92 avec Visual
  C++, contre 4,29 pour les intervalles FPU avec GCC ; `x * y` 2,95 contre 6,37)
  ; la racine cubique de CORE-MATH (`nth_root(x, 3)`, même programme, 1 024
  intervalles tirés comme dans `tests/performance.cpp`) : 41 ns contre 89 avec
  la recherche par bissection sur l'i7-1185G7 (Clang 18) et 24,4 contre 77,0 sur
  l'Apple M2, au lieu des « 50 contre 189 » du manuel, des « 67 contre 179 »
  d'un commentaire du code et des « 58 contre 179 » du message du commit
  `fffb862`, que l'historique garde. `check_branch`, `HOUSE_RULES.md` et
  `process.md` laissent maintenant une branche `manual*` commiter
  `manual/Manual_GAOLv5.pdf` dans son dernier commit, corriger
  `doc/differences.md` et supprimer l'ancien `manual/v5/gaol.pdf`. Le
  commentaire de `.github/workflows/linux.yml` sur le contrôle de l'en-tête NEON
  (`f20ad4e`) a été poussé par SSH : le jeton de `gh` n'a pas la portée
  `workflow`. Les contrôles en local : `cmake --build <build> --target pdf`, 385
  pages, 0 erreur de TeX, 0 référence indéfinie, 7 « Overfull \hbox » de moins
  de 4,1 pt ; `manual/check_examples.py` avec le GAOL installé de la branche,
  116 exemples sur 116 ; la suite de tests (Release, GCC 15), 47 réussis, 2
  sautés ; le job « Manual » rejoué dans `ubuntu:24.04` (385 pages avec les
  trois builds). Sa CI au dernier commit : Linux, Linux containers, Windows,
  macOS, Autotools et meson, Manual et Performance verts (vérifié après la
  fusion). Décisions : 3.23.

- #295 (la tâche PS, point PS.2 : le texte de `doc/simd.md` et du chapitre 12 du
  manuel sur les puissances entières de NEON ; ouverte le 8 novembre à 15 h 15
  UTC, 4 commits, 3 fichiers, 63 lignes ajoutées et 21 retirées contre
  `configure-clean`) : fusionnée le même jour à 17 h 21 UTC par le mainteneur
  (`5bd52a6`, tête `02bc032`). Le paragraphe « The integer powers on NEON »
  disait que le noyau de `pown` gagnait 1,07 fois sur `pow(x, 3)` et expliquait
  ce gain faible par une hypothèse non vérifiée (« perhaps… (not checked) ») :
  il dit maintenant la cause que #219 a trouvée (le noyau n'est que 8 des 125
  instructions d'un appel, le reste est le code qui le précède, que Clang
  allonge avec `-frounding-math`) et les mesures de #219 avec leur portée (le M2
  et AppleClang 21, appels indépendants et dépendants ; ni GCC, ni le Neoverse
  N2, ni Visual C++ et clang-cl pour arm64). « 80 lines » devient « 86 lines ».
  Le PDF du manuel est refait dans le dernier commit (385 pages, 0 erreur, les 7
  « Overfull » de la base). Le relecteur indépendant n'a rien trouvé de bloquant
  ; ses neuf remarques de rédaction sont reprises dans deux commits de plus
  (3.25, 7.22). Sa CI : Manual, Linux, Linux containers, Windows, macOS,
  Autotools et meson verts. Décisions : 3.25.

- #296 (hors des points : la suite de la tâche PM, 3.26 ; ouverte le 8
  novembre à 16 h 17 UTC, 4 commits, 6 fichiers, 33 lignes ajoutées et 8
  retirées contre `configure-clean`) : fusionnée le même jour à 17 h 29 UTC par
  le mainteneur (`7bc3d05`, tête `9905878`). Le cas (b) de 12.12.7 (les bornes
  que le lecteur ne peut pas départager : `pi` et un autre nombre entre les
  mêmes deux doubles, un nombre très au-delà des doubles, des bornes calculées)
  est dit comme tel dans le §10.5 et le §9.1 du manuel, dans la liste « Not
  provided » de `gaol/gaol_ieee1788.h`, dans `doc/differences.md` et dans
  `doc/compare/itf1788.md` : le littéral rend l'intervalle de la borne
  inférieure de l à la borne supérieure de u, sans `PossiblyUndefinedOperation`,
  comme GAOL ne signale aucune exception de la norme. Le relecteur
  indépendant a trouvé que « un intervalle qui contient l et u », écrit
  d'abord, est faux pour l au-dessus de u et une borne calculée (les trois
  mesures de 3.26) : les textes disent la restriction. Le PDF (385 pages) est
  refait deux fois, la seconde après la fusion de #295, dont il avait un
  conflit (7.23) ; 0 erreur, aucune référence indéfinie, les 7 « Overfull » de
  la base. Sa CI : Manual et Performance verts, les autres jobs en file
  d'attente quand le mainteneur a fusionné. Décisions : 3.26.

- #297 (la tâche PS : les huit textes faux ou périmés du code, de la
  documentation et du manuel ; ouverte le 8 novembre à 16 h 35 UTC, 15 commits
  dont trois de fusion avec `configure-clean`, 14 fichiers, 111 lignes ajoutées
  et 55 retirées) : fusionnée le même jour à 19 h 38 UTC par le mainteneur
  (`5392bbc`, tête `75613f7`). Aucune borne ni aucun code compilé ne change :
  les 98 fichiers `.o` et `.a` d'un build ont les mêmes empreintes md5 que ceux
  de la base (mesuré avant le commentaire de tête et le test, qui ne changent
  qu'un commentaire et `core_math`), et `package_source` donne les mêmes 799
  entrées. PS.1 : les en-têtes `gaol_interval_sse.h` et `gaol_interval_fpu.h`
  (le commentaire de tête et le message du `#error`) disent qu'ils sont inclus
  par `gaol_interval_core.h` seul. PS.2 : le commentaire de tête de
  `gaol_interval_core.cpp` cite le noyau FMA de `pown` de NEON avec ceux de SSE2
  et d'AVX-512, le retire de ce qui pourrait gagner et nomme `tan` avec `sin()`
  et `cos()`, comme `doc/simd.md` (même nombre de lignes). PS.3 : « The control
  registers of x86 processors » à la place de « of 32-bit x86 processors » dans
  `doc/using.md` (titre, lien et ancre) et dans la section 4.7 du manuel (le
  label `sec:x86-control-registers` ne change pas). PS.4 : la phrase sur `exp2`,
  `exp10`, `log2` et `log10` passe de la puce d'`elementary` à celle de
  `core_math` dans `doc/tests.md` et au chapitre 14 du manuel, et
  `base_two_and_ten_exact()` de `tests/core_math.cpp` la rend vraie : `exp10(k)
  = 10^k` et `log10(10^k) = k` pour k de 0 à 22 (46 vérifications), `exp2(k) =
  2^k` et `log2(2^k) = k` pour k de −1074 à 1023, les puissances de deux
  subnormales comprises (4 196 vérifications), soit 2 180 702 vérifications dans
  `core_math` au lieu de 2 176 460. Les dents : un point intérieur rendu inexact
  dans les quatre prédicats de `gaol_interval_core.cpp` (`exp10_is_exact()` et
  `log10_is_exact()` en 15, `exp2_is_exact()` en −500, `log2_is_exact()` en
  2^299) fait échouer exactement deux vérifications par boucle, alors que les
  cas qui existaient (six pour 10, neuf pour 2) passaient : ils ne voyaient
  rien. PS.5 : deux renvois faux (« point PG.105 of TODO.md », qui n'a jamais
  existé, devient « #230 and #232 » ; « (TODO.md, point 7) » de
  `tests/ieee1788.cpp` est retiré). PS.6 : le commentaire de
  `tests/CMakeLists.txt` dit 600 s pour `numbers` sous macOS, comme `macos.yml`.
  PS.7 : `examples/examples.md` dit que l'exemple 15 se construit sans
  exceptions, avec les trois options. PS.8 : `TODO_fin.md` est retiré de
  `CPACK_SOURCE_IGNORE_FILES`, de son commentaire et de `doc/building.md`. Le
  PDF du manuel (385 pages, 0 erreur, 7 « Overfull » comme avant) est refait
  dans le dernier commit, comme le mainteneur l'a décidé après la fusion de #295
  ; `check_branch` le signale, comme prévu. Le relecteur indépendant (131 000
  jetons au lieu des 60 000 demandés) n'a rien trouvé de bloquant ; trois de ses
  remarques sont reprises (la ligne 10 de `04_rounding.tex`, des lignes trop
  longues, « `exp10` de 0 à 22 » que le test ne vérifiait qu'en trois points) et
  la quatrième, sur `doc/differences.md` (lignes 1953 à 1955), était fausse
  (vérifié : `gaol_interval_core.cpp` inclut bien les `.cpp` des trois noyaux).
  Sa CI au dernier commit : les sept workflows verts (macOS finit à 19 h 46 UTC,
  après la fusion). Ouvert : la liste de `doc/differences.md` (ligne 2387) des
  fichiers que l'archive laisse de côté ne nomme pas `STEP.md` (PJ.7). Décisions
  : 3.27.

- #299 (le point 2 de la tâche PQ, le test de `<a, a>` avec `hexfloat` ; ouverte
  le 8 novembre à 16 h 47 UTC, 3 commits, 2 fichiers, 57 lignes ajoutées et 1
  retirée contre `configure-clean`) : fusionnée le même jour à 20 h 31 UTC par
  le mainteneur (`36b4f93`, tête `2456f14`). Dans `tests/ieee1788.cpp`,
  `text_of_a_point_interval_in_hexfloat()` : `interval(a)` écrit avec `fixed |
  scientific` et 0, 1, 2, 3, 6, 12, 13 et 20 chiffres, pour 19 doubles (dont les
  sous-normaux et les extrêmes des deux signes), doit être en hexadécimal (`0x`)
  et, relu par `textToInterval`, contenir `a` : deux vérifications de 152 cas.
  Elles réussissent avec GCC 15.2 et Clang 18 (libstdc++ ignore la précision de
  `hexfloat`, donc rien n'est à corriger là) et échouent sur une bibliothèque
  simulée qui limite les chiffres et arrondit au plus proche. Le bloc était
  d'abord dans `tests/numbers.cpp` : la CI a fait échouer 18 vérifications
  existantes du job Debian 12 arm64 (GCC 12.2, le défaut de `process.md` §11),
  reproduites en local sous qemu, puis `numbers` ne se terminait plus quand le
  test des lignes vides était réécrit ; il est donc ailleurs et `numbers.cpp`
  est celui de la base (7.23). Relecteur indépendant seulement après l'échec
  de la CI, comme le mainteneur l'a décidé (73 000 jetons, quatre remarques
  reprises). Sa CI au dernier commit : les cinq workflows verts (vérifié après
  la fusion). Décisions : 3.26.
- #298 (le point 1 de la tâche PQ, `centered_form` ; ouverte le 8 novembre à
  16 h 46 UTC, 4 commits, 17 fichiers, 108 lignes ajoutées et 50 retirées contre
  `configure-clean`) : fusionnée le même jour à 20 h 44 UTC par le mainteneur
  (`0f469e7`, tête `72ec3d4`). `interval::midrad(m, r)` devient
  `interval::centered_form(m, r)` sans alias (38 lignes de 11 fichiers : le
  code, `tests/other_functions.cpp`, `doc/`, `examples/` et les chapitres 3, 5,
  14 et 15 du manuel), et `gaol_ieee1788` reçoit la fonction libre
  `centeredForm(m, r)` (trois vérifications de `tests/ieee1788.cpp`, qui
  échouent sur deux mutants). Le PDF du manuel (385 pages, 0 erreur, les 7
  « Overfull » de la base) est refait dans le dernier commit, à la demande du
  mainteneur, après la fusion de #297 ; `check_branch` admet ce cas avec
  `CHECK_BRANCH_PDF=1`, `HOUSE_RULES.md` et `process.md` §6.2 aussi. Validations
  : CMake SSE2, FPU et Clang 18, `-Werror` avec GCC et Clang 18, autotools,
  meson, le GAOL installé, `manual/check_examples.py` (116 exemples sur 116).
  Le relecteur indépendant (100 000 jetons) n'a trouvé aucune erreur de fond ;
  trois détails (l'alignement d'un exemple, des variables qui en masquaient
  d'autres, un `\hfill\break` gardé pour un « Overfull » de 21 pt). Sa CI au
  dernier commit : les sept workflows verts (vérifié après la fusion).
  Décisions : 3.26.

- #300 (hors des points : la recette de compilation croisée GCC 12.2 pour
  aarch64, demandée par le mainteneur après l'échec de la CI de #299 ; ouverte
  le 8 novembre à 21 h 27 UTC, 2 commits, 5 fichiers, 128 lignes ajoutées et 1
  retirée contre `configure-clean`) : fusionnée le même jour à 21 h 38 UTC par
  le mainteneur (`ac9f130`, tête `d32849c`). `todo-notes/gcc12-aarch64/` : un
  `Dockerfile` (l'image `gaol-bookworm-cross` : Debian 12, GCC 12.2 pour
  aarch64, CMake 3.25, qemu-aarch64 7.2), `cross-test` (construit un programme
  de `tests/` d'une référence git ou de l'arbre de travail, en Release, et le
  lance sous qemu avec un délai) et un `README.md`, une ligne de
  `todo-notes/README.md` et une phrase de `process.md` §11. Essayé : `numbers` à
  `97c76c2` (la première tête de #299), 18 échecs sur 451 806 vérifications,
  comme la CI ; `ieee1788`, 131 901 vérifications, aucune en échec ; `-t 5`,
  code 124 ; la construction de l'image (33 s). Le premier essai de `-W` a
  trouvé un défaut, corrigé dans le second commit. Pas de relecteur
  indépendant, dit dans la description. Sa CI au dernier commit : Linux, Linux
  containers et Windows verts, Autotools et meson et macOS pas finis à la
  fusion.

- #301 (les points 1 et 3 de la tâche PT ; `todo-pt-verif`, ouverte le 8
  novembre à 22 h 04 UTC, 4 commits, 4 fichiers, 32 lignes ajoutées et 2
  retirées contre `configure-clean`) : fusionnée le même jour à 23 h 09 UTC par
  le mainteneur (`7053c74`, tête `8e03c90`). Point 1 : le build meson avec GCC
  13.3 et Clang 18.1 (tests et exemples, avertissements au niveau par défaut
  puis `-Dwarning_level=2`) ne donne plus aucun avertissement avec GCC (les six
  de `tests/rounding_direction.cpp` ont disparu) et en donne deux avec Clang,
  des `-Wsign-conversion` dans `examples/04_centered_form.cpp` (`cell()`) et
  `examples/13_rounding_environment.cpp` (`random_double()`), corrigés par une
  conversion explicite ; les deux exemples impriment la même chose qu'avant (29
  et 50 lignes, comparés à un build de `configure-clean`). Point 3 : une ligne
  pour `width_enclosure()`, `inflate(r)` et `interval::centered_form(m, r)` dans
  `doc/accuracy.md` et dans le chapitre 11 du manuel (le tableau 11.1 et un
  point de « Set operations and numeric functions »), avec les 10 000
  intervalles de `tests/other_functions.cpp` (deux plages de 5 000) ; aucun
  changement de code. Validations : `meson test` avec GCC, 31 réussis et 2
  « Skipped » ; CMake avec GCC en `-Wall -Wextra -Werror`, 63 tests sur 63 ;
  les deux exemples avec Clang 18 en `-Werror` ; le manuel (deux passes de
  `pdflatex`, 0 erreur, les 7 « Overfull » de la base, 378 pages contre 376 :
  la version de TeX Live n'est pas celle de #294, et le PDF n'est pas commité).
  Pas de relecteur indépendant. Poussée par l'API de contenu des outils MCP
  (aucun jeton git), en 4 commits signés `Jordan <jordan.ninin@ensta.fr>` : les
  SHA des blobs des quatre fichiers sont ceux de la copie locale validée ; le
  sujet du premier commit cite les deux exemples et n'en contient qu'un. Sa CI :
  celle de #303, faite sur `7053c74`, est verte (202 jobs sur 202). Décisions :
  aucune ; la description notait pour la synthèse que `doc/differences.md`
  écrivait encore `interval::midrad(m, r)`, renommé `centered_form` par #298.
- #303 (le point 2 de la tâche PT, le banc A/B de #219 sur le Neoverse N2 et
  avec GCC ; `todo-pt2-registres`, ouverte le 9 novembre à 7 h 59 UTC sur
  `7053c74`, 1 commit, `TODO.md` seul, 10 lignes ajoutées et 14 retirées) :
  fusionnée le 9 novembre à 21 h 53 UTC par le mainteneur (`ad96ba7`, tête
  `b14ca3e`). Les résumés des jobs de `performance.yml` du run `40788291535` ne
  se lisaient pas sans compte GitHub : le mainteneur a collé les tableaux de
  trois jobs arm64 d'Ubuntu 24.04 (Clang, GCC, GCC avec les intervalles FPU),
  dont le résultat est dans l'entrée de #219 (ci-dessus). `TODO.md` retire le
  point 2 de PT. Les changements de ce fichier et de `process.md` que donnait
  sa description (`TODO_DONE.md` était trop gros pour l'API de GitHub) ne sont
  écrits que le 12 novembre (7.33). Questions ouvertes de la description, sans
  réponse écrite : noter le point 1 de PT (fait ci-dessus, #301) ; chercher
  `pow(x, 3)` à 0,97 avec GCC, ou le laisser à la mesure de PJ.2.
- #304 (la fin de la tâche PT : `TODO.md` sans PT ; `todo-pt-fin-registres`,
  empilée sur #303, ouverte le 9 novembre à 21 h 43 UTC, 1 commit, `TODO.md`
  seul, 20 lignes ajoutées et 57 retirées) : fusionnée à 21 h 53 UTC par le
  mainteneur, juste après #303 (`bb9f4d7`, tête `fea4200`). L'en-tête de
  `TODO.md` prend `7053c74`, #302 (ouverte par une autre session) y est citée
  comme ouverte, et la tâche PT en sort, ligne du tableau comprise. Les
  entrées de #301, #303 et #304 que donnait sa description pour ce fichier sont
  écrites le 12 novembre (ici, et 7.33).

- #302 (la tâche PP, le `FIXME: replace with SSE code` de `div_rel()` ; ouverte
  le 8 novembre à 23 h 12 UTC, 6 commits dont deux de réparation et la mise à
  jour par fusion de `configure-clean`, 3 fichiers, 165 lignes ajoutées et 9
  retirées contre `configure-clean`) : fusionnée le 9 novembre à 22 h 03 UTC par
  le mainteneur (`9acea90`, tête `d78170d`). Le cas N1 M (K strictement négatif,
  J qui contient 0 dans son intérieur), le seul cas de `div_rel()` en SSE2 écrit
  en scalaire, tient en une `_mm_div_pd(_mm_unpackhi_pd(K, K), J)` et deux
  `_mm_move_sd` pour les infinis, au lieu de deux intervalles scalaires ; la
  marque `FIXME` est retirée, l'autre (`TODO: check existence of stdint.h`)
  reste. Les bornes, les indicateurs d'exception et le sens d'arrondi sont les
  mêmes, bit pour bit, pour 190 486 728 appels (deux fichiers de 4,6 Go
  identiques). Le test `div_rel_negative_by_mixed()` de
  `tests/other_functions.cpp` compare à des quotients exacts : 5 000 tirages de
  K et de J, chacun avec 16 intervalles I, 80 000 vérifications ; il passe aussi
  avec les sources de `configure-clean` (ce n'est pas la correction d'un bogue),
  et neuf mutants non équivalents du nouveau code le font échouer (un dixième,
  qui échange les deux parties, est équivalent). Mesures de la description, sur
  une machine virtuelle (non l'i7-1185G7) : N1 M de 12,97 à 11,01 ns avec Clang
  18, de 11,76 à 11,59 ns avec GCC 13.3 ; refaites sur l'i7, sans gain mesurable
  : 7.25. Pas de relecteur indépendant, dit dans la description ; la branche est
  poussée par l'API de contenu des outils MCP, faute de jeton d'écriture :
  commits signés `Jordan <jordan.ninin@ensta.fr>`. Sa CI au dernier commit : 224
  jobs, tous verts (vérifié après la fusion). Décisions : 3.28.

- #305 (hors des points : six `friend` de `interval` retirés, sur demande du
  mainteneur ; ouverte le 10 novembre à 7 h 53 UTC, 3 commits, 3 fichiers, 34
  lignes ajoutées et 39 retirées contre `configure-clean`) : fusionnée le même
  jour à 8 h 52 UTC par le mainteneur (`39ce501`, tête `5aeea74`). Les `friend`
  de `gaol_uipow`, `sqrt` et `sqrt_rel` (aucun membre privé lu), de `div_rel`
  (le `div_rel` SSE2 lit `K.get_xmminterval()` et `J.get_xmminterval()` au lieu
  de `K.xmmbounds` et `J.xmmbounds`, 46 occurrences) et de `cos` et `sin`
  (`cos_or_sin(-I.left(), I.right())`, le même `double` que `left_internal()`)
  sont retirés ; il reste le `friend` de `sqr` du FPU, qui écrit `res.lb_` et
  `res.rb_`. Mesures (GCC 15.2, i7-1185G7) : les instructions de `cos` et de
  `sin` sont les mêmes avant et après (626 et 454 en SSE2, 650 et 571 avec le
  FPU), celles de `div_rel` SSE2 le sont en nombre (seule la pile change) ; les
  temps de `cos` et de `sin` sont dans la dispersion (de -0,9 % à +5,8 %, les
  plages des 6 runs se recouvrent) ; le hash des bits de `cos`, `sin`, `sqrt`,
  `pow(I, 7)`, `gaol_uipow`, `sqrt_rel` et `div_rel` sur 8 774 886 appels est le
  même (`f3dfe9d101f6f880` en SSE2, `73dfe9d101f6f880` avec le FPU). Validations
  : CMake avec GCC SSE2 (63 tests), GCC FPU (60), Clang 18 (63),
  `GAOL_SSE2_UNALIGNED_STORAGE=ON` (60) et `GAOL_PREFER_AVX512=ON` (63), `-Wall
  -Wextra -Werror`, tous à 100 % ; ni autotools ni meson (aucun fichier de build
  ne change), ni NEON (pas de compilateur croisé). Pas de relecteur indépendant,
  dit dans la description. Sa CI au dernier commit : 224 jobs, tous verts, vus
  avant la fusion. Décisions : 3.28.

- #306 (hors des points : simplifier la structure de `gaol_interval_core.h`, sur
  demande du mainteneur ; ouverte le 10 novembre à 15 h 26 UTC, 3 commits, 12
  fichiers, 457 lignes ajoutées et 394 retirées contre `configure-clean`) :
  fusionnée le même jour à 17 h 55 UTC par le mainteneur (`99229cc`, tête
  `3a4c61f`). Le fichier passe de 3 139 à 2 766 lignes. Premier commit : les
  aides de `gaol_detail` qui ne lisent aucun `interval` (`unaligned_xmm`, la
  balise `unchecked_bounds`, les traits des entiers avec `bounds_in_order()`,
  `text_in_message()`, la macro `GAOL_FPU_SCALAR`, `keep_ordered()` de l'ARM 32
  bits et de POWER9) vont dans `gaol/core/gaol_interval_detail.h`, un en-tête
  installé qui compile seul, ajouté aux trois builds (`CMakeLists.txt`,
  `gaol/Makefile.am` avec son `Makefile.in` régénéré par automake 1.18.1,
  `gaol/meson.build`) ; `gaol_interval_core.h` ne rouvre plus que deux fois
  `namespace gaol_detail`, au lieu de cinq. Deuxième commit : `x + y`, `x - y`,
  `x * y` et `x / y` de deux intervalles passent dans `gaol_interval_sse.h`,
  `gaol_interval_neon.h` et `gaol_interval_fpu.h`, et leur `#if / #elif / #else`
  quitte `gaol_interval_core.h`. Troisième commit : deux entrées du job
  `warnings` de `linux.yml` (GCC et Clang d'Ubuntu 26.04 sur x86_64 avec
  `-DGAOL_SSE2_UNALIGNED_STORAGE=ON`, la forme de Visual C++ et de clang-cl sur
  x86, avec une étape qui vérifie que la configuration a cette forme) et
  `doc/continuous-integration.md`. Le texte déplacé est le même : en comparant
  les multi-ensembles de lignes (blancs ignorés) avant et après, ne diffèrent
  que les `#if`, `#else`, `#endif` et `namespace` des blocs déplacés, des
  commentaires réécrits et l'en-tête du nouveau fichier ; les 10 objets de la
  bibliothèque (GCC 15.2) sont identiques octet pour octet contre
  `configure-clean`, en SSE2 et en FPU (mesuré avant la correction du défaut 1
  de 7.27, qui n'entre dans aucune de ces deux configurations). Validations en
  local : CMake avec `-Wall -Wextra -Werror`, GCC SSE2 (63 tests), GCC FPU (60)
  et Clang 18 (63) ; autotools (31 réussis et 2 ignorés, puis 16) et meson (31
  réussis, 2 ignorés), la même liste d'en-têtes installés dans les trois,
  `headers.sh` sur les trois installations, `tests.sh` avec le GAOL installé (1
  425 585 vérifications, aucune en échec) ; NEON, GCC 12.2 pour aarch64 sous
  qemu (`todo-notes/gcc12-aarch64/cross-test`) : `arithmetic`,
  `arithmetic_operators` et `ieee1788` sans échec ;
  `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` (43 tests, sauf `numbers`). Non vérifiables
  en local, vus par la CI seule : l'ARM 32 bits, POWER9, s390x, riscv64, Visual
  C++ et clang-cl. Relecteur indépendant (un sous-agent sans contexte) : deux
  défauts, 7.27. Sa CI au dernier commit : 226 jobs, 222 verts et 4 annulés de
  macOS sans avoir eu d'exécuteur, un manque d'exécuteurs et non une régression
  (7.27). Celle du commit de fusion (`99229cc`, les cinq workflows de `push`) :
  204 jobs, tous verts. Décisions : 3.29.

- #307 (hors des points : un même modèle pour l'en-tête de tous les fichiers,
  sur demande du mainteneur ; `uniform-file-headers`, ouverte le 10 novembre à
  17 h 52 UTC, 14 commits, 321 fichiers, 2 342 lignes ajoutées et 1 569
  retirées contre `configure-clean`) : fusionnée le même jour à 21 h 04 UTC par
  le mainteneur (`6ef18d7`, tête `cd3d957`). Le modèle a trois champs dans tous
  les langages : les lignes `Copyright (c)`, la ligne `By:` et la phrase de
  licence, qui renvoie à `COPYING.LIB` (l'ancienne renvoyait à un `COPYING`
  absent) ; 311 fichiers portent la ligne `By:`, dont 63 qui n'avaient aucun
  en-tête. Frédéric Goualard est nommé dans les 70 fichiers qui ont de son code
  ou de son texte (GAOL 4, `v4.2.3`), Jordan Ninin seul dans 235 fichiers,
  Raphaël Chenouard dans les six fichiers de meson qu'il a écrits ; plus
  d'adresse électronique ni de paragraphe d'historique.
  `gaol_interval_neon.h`, `gaol_interval_neon.cpp`, `gaol_interval_detail.h`
  et `gaol_ieee1788.cpp` passent à Jordan seul (*décidé par le mainteneur*).
  Seule modification de code : chacun des trois fragments ferme `gaol_core` à
  sa fin, et `gaol_interval_core.cpp` le rouvre après l'inclusion. Le lexer et
  le parser sont régénérés (flex 2.6.4, bison 3.8.2), comme les `Makefile.in`
  (automake 1.18.1) et `configure`, dont l'`AC_COPYRIGHT` reprend les quatre
  lignes de copyright de `configure.ac` ; `README.md` et `process.md` (4.10)
  donnent le modèle ; le message d'erreur d'exemple de `doc/using.md` et du
  chapitre 13 du manuel passe de `gaol_interval.cpp:48:` à `:43:` (le PDF n'est
  pas refait : PJ.5). Validations en local : CMake GCC SSE2 (63 tests), FPU
  (60), Clang 18 (63), `-Wall -Wextra -Werror` ; autotools (31 réussis, 2
  ignorés, 16 exemples) et meson (31, 2 ignorés) ; `headers.sh` et `tests.sh`
  sur le GAOL installé (1 425 585 vérifications) ; NEON par GCC 12.2 pour
  aarch64 sous qemu (131 901 vérifications) ; le PDF du manuel, 387 pages,
  même texte hors les trois `:48:`. Deux relecteurs indépendants. Sa CI à la
  tête : 227 jobs, 214 verts et 13 jobs de Performance en échec à la
  construction de la base (`base/gaol/core/gaol_interval_core.cpp:960` :
  `'interval_format' does not name a type`), cause non cherchée par la session
  qui écrit ces registres ; celle du commit de fusion (`6ef18d7`, les cinq
  workflows de `push`) : 205 jobs, tous verts. Ses points ouverts, tranchés par
  le mainteneur, sont dans sa description (les années des en-têtes ajoutés
  gardées, les chapitres 02, 10, 11, 12, 14 et 15 à Jordan seul avec la phrase
  `Based on the manual of GAOL 4…`, pas de contrôle du modèle en CI). Rien pour
  `doc/differences.md` ni le `ChangeLog`, dit sa description. Ses registres sont
  faits le 11 novembre, avec ceux de #308 à #311 (7.28).

- #308 (hors des points : le point 1 de la revue d'architecture du 10
  novembre, découper `gaol/core/gaol_interval_core.cpp` par domaine ;
  `core-split-domains`, ouverte le 10 novembre à 23 h 24 UTC, 12 commits, 59
  fichiers, 8 129 lignes ajoutées et 7 355 retirées contre `configure-clean`) :
  fusionnée le 11 novembre à 21 h 05 UTC par le mainteneur (`13582c3`, tête
  `aa2c1b6`). Les fragments inclus (`gaol_interval_{sse,neon,fpu,avx512}.cpp`,
  `gaol_intervalf.cpp`, `gaol_interval2f.cpp`) deviennent `*_impl.h`
  (`505f1a5`) ; le fichier de 7 306 lignes devient sept sources (`f5d04c1`) :
  `gaol_interval_core.cpp` (les membres, + - * / et `sqrt` de chaque sorte
  d'intervalles, le noyau des puissances entières, `max`, `min`, `abs`, `fma`,
  `erf`…, 1 534 lignes), `gaol_interval_pow.cpp` (1 398),
  `gaol_interval_exp_log.cpp` (358), `gaol_interval_trig.cpp` (867),
  `gaol_interval_hyperbolic.cpp` (146), `gaol_interval_relational.cpp` (toutes
  les `_rel` et `div_rel()`, 1 772) et `gaol_interval_io.cpp` (865), avec
  l'en-tête interne, non installé, `gaol_interval_internal.h` (942) ; quatre
  fonctions perdent `static` et y sont déclarées (`pown_large_upward()`,
  `pown_checked()`, `pow_is_double()`, `nth_root_upward()`), les aides
  partagées y sont `static inline`, et `div_rel()` de NEON et du FPU n'en fait
  plus qu'une. Les outils et la CI suivent (`c26b23e` : `mutate.py`,
  `amalgamate.py`, l'étape Cygwin de `windows.yml`) ; `check_order.py` ne prend
  plus le bloc qui suit `__stack_chk_fail()` pour la suite de l'appel, un faux
  chemin que la source plus petite faisait voir (`2af739b`, un cas de
  `--selftest`) ; les noyaux que plusieurs sources prennent inline vont dans
  `gaol_interval_{sse,neon,fpu}_kernels.h`, non installés, et `operator-()` des
  intervalles SSE2 devient inline dans `gaol_interval_sse.h` (`138c93e`,
  `e705c00`, `9031dc8`, `83667a7`), ce qui rend à `pow(x, 2)` et
  `nth_root(x, -2)` la vitesse de la base sur le M2 (1,52 et 3,05 ns, contre
  1,59 et 3,58 avant le découpage) ; chaque fichier de `gaol/core/` a une
  description de deux lignes en tête (`59f67a3`) ; `CPACK_SOURCE_IGNORE_FILES`
  suit les `.gitignore` (`aa2c1b6`). Les appels entre fonctions de la
  bibliothèque ont été comparés à ceux de la base (`objdump -dr`, onze
  configurations) : seuls restent des appels `pown_large_upward()` et
  `midpoint()`, décidés. Vitesse (`performance-ab.sh`, i7-1185G7, M2 et Xeon de
  cloud1) : des lignes plus rapides, aucune plus lente hors de la dispersion ;
  le workflow Performance ne signale que des lignes plus rapides. Validations en
  local : CMake GCC 15.2 SSE2 et AVX-512 avec l'arrondi préservé (47 tests),
  FPU (44), Clang 18 et 21, `-Wall -Wextra -Werror` ; NEON par GCC 12.2 pour
  aarch64 sous qemu (`ieee1788`, `reverse`, `arithmetic`, 8 242 527
  vérifications) ; meson (31 réussis, 2 ignorés), autotools (31, 2, 16
  exemples) ; `check_order.py` sur les quatre configurations de son job. Deux
  relecteurs indépendants (le second : la règle de la définition unique,
  corrigée par `9031dc8`). Sa CI à la tête : 227 jobs, tous verts, après des
  relances des jobs qu'une panne des serveurs DNS des exécuteurs avait fait
  échouer à `apt-get` (7.28) ; celle du commit de fusion (`13582c3`) : 20 jobs
  verts et 185 annulés par les pushs suivants sur `configure-clean`.
  Décisions : 3.30.

- #310 (« update .gitignore », du mainteneur, depuis `core-split-domains`,
  ouverte et fusionnée le 11 novembre à 21 h 08 UTC, `d8c2699`, tête
  `22c6f03`, 1 commit, 2 fichiers) : `.cache/` et `compile_commands.json` dans
  `.gitignore`, et, dans `gaol/core/gaol_interval_sse_impl.h`, `#include
  <stdint.h>` (et son commentaire `TODO`) remplacé par `#include <stdint>`, un
  en-tête qui n'existe pas : aucune construction SSE2 ne compile plus (GCC 15 :
  `fatal error: stdint: Aucun fichier ou dossier de ce nom` ; la CI de #310 :
  les jobs de Performance sur la même ligne). Fusionnée avant que sa CI ne
  tourne ; corrigée par #311. Les deux motifs ajoutés à `.gitignore` ne sont
  pas dans `CPACK_SOURCE_IGNORE_FILES`, qui en suit la liste depuis #308 (un
  `.cache/` de clangd dans l'arbre entrerait dans l'archive de la cible `dist`
  de CMake, et non dans celles de `make dist` et de `meson dist`) : proposé au
  mainteneur, sans réponse (7.28).

- #311 (hors des points : `#include <cstdint>` dans `gaol_interval_sse_impl.h`
  ; `fix-cstdint-include`, ouverte le 11 novembre à 21 h 22 UTC, 1 commit, 1
  ligne) : fusionnée à 21 h 36 UTC par le mainteneur (`d326846`, tête
  `3a9d9c9`). `<cstdint>` est l'en-tête qui déclare `std::uint64_t`, que le
  fichier emploie (`sqr_lanes`), et celui que `gaol_interval_internal.h` inclut.
  Validations en local : `d8c2699` ne se construit pas (GCC 15, la ligne 21) ;
  avec la correction, GCC 15 et Clang 21 en SSE2, 47 tests sur 47 chacun, sans
  avertissement. Sa CI à la tête : 172 jobs verts, 13 jobs de Performance en
  échec parce que la base, `d8c2699`, ne compile pas
  (`base/gaol/core/gaol_interval_sse_impl.h:21:10: fatal error: stdint`), et 41
  annulés ; les cinq workflows de `push` de `d326846` sont annulés par le push
  suivant (`be73e24`).

- #309 (hors des points : `make dist` dans le build autotools, une même archive
  des sources pour les trois builds, et un workflow Release des paquets, sur
  demande du mainteneur ; `make-dist`, ouverte le 11 novembre à 14 h 43 UTC,
  empilée sur #308, 5 commits, 21 fichiers, 2 163 lignes ajoutées et 62
  retirées) : fusionnée à 22 h 16 UTC par le mainteneur (`dcce690`, tête
  `8e5142f`). `e71a39c` : `no-dist` retiré de `AM_INIT_AUTOMAKE`, une liste
  `EXTRA_DIST` dans chaque `Makefile.am` (3rd 315 fichiers, tests 61, manual
  46, gaol 8, examples 7, celui du haut 104 pour la racine, `doc/`, `cmake/`,
  `coverage/` et `.github/`), `gaol_configuration.h` dans
  `nodist_library_include_HEADERS`, `make uninstall` qui retire `gaol.pc`,
  `AM_DISTCHECK_CONFIGURE_FLAGS = --with-tests --with-examples`, `configure` et
  les `Makefile.in` régénérés (autoconf 2.72, automake 1.18.1). `61a54e8` :
  `.gitattributes` marque `export-ignore` les notes (`TODO*.md`, `STEP.md`,
  `process.md`, `todo-notes/`, `.claude/`), que `meson dist` (par `git
  archive`) laisse donc de côté ; le projet meson s'appelle `gaol` ; une cible
  `dist` dans CMake (CPack sur `CPackSourceConfig.cmake`). `e6ea704` : le job
  « Archives of the sources, Ubuntu 24.04 x86_64 » du workflow Autotools and
  meson lance `make dist` et `make distcheck`, la cible `dist` et `meson dist`,
  et vérifie que les trois archives s'appellent `gaol-<version>.tar.gz` et
  contiennent exactement les fichiers de `git archive HEAD` ; `doc/building.md`.
  `4ffece9` : `.github/workflows/release.yml`, à chaque tag d'un commit de
  `master` qui est la version de `VERSION.txt`, trois paquets CPack en Release,
  installés sur l'exécuteur puis testés par `tests/find_package` :
  `libgaol-dev_<version>_amd64.deb` (Ubuntu 26.04, GCC 15.2 du système),
  `gaol-<version>-macos-arm64.pkg` (macOS 26, AppleClang, `/usr/local`) et
  `gaol-<version>-windows-x64.exe` (Windows Server 2025, Visual C++ 2026 x64,
  `/MD`, NSIS), attachés à la Release GitHub du tag ; une pull request qui
  touche le workflow, `CMakeLists.txt` ou `cmake/` les construit sans Release.
  `8e5142f` : le `.pkg` de `4ffece9` était vide (14 936 octets, `installer`
  tombait sur `NSInvalidArgumentException … key: packages`) ; sous macOS, les
  fichiers vont dans le composant `Development`, que `CPACK_COMPONENTS_ALL`
  nomme (diagnostic et correction de la session MACarm4, 3.31) ;
  `doc/building.md` donne l'option `CPACK_PACKAGING_INSTALL_PREFIX` et la
  désinstallation. Validations en local, sur un clone propre : les trois
  archives ont les mêmes 726 fichiers que `git archive HEAD`, `make distcheck`
  réussit (31 tests, 2 ignorés, 16 exemples), `meson dist` construit et teste
  la sienne ; le chemin Ubuntu du workflow Release (47 tests, le `.deb`
  décompressé, les 6 tests de `tests/find_package`). Sur le Mac M2 (MACarm4) :
  le `.pkg` corrigé, 682 895 octets, son payload, les 6 tests de
  `tests/find_package` contre le payload décompressé, sans installation. Sa CI
  à la tête : 233 jobs, 231 verts et 2 sautés (les jobs du tag et de la
  Release, qui ne tournent que sur un tag) ; le job macOS du workflow Release
  installe le `.pkg` (679 314 octets) et y retrouve les 28 fichiers, le job
  Windows installe le `.exe` (1 063 294 octets) sous
  `C:\Program Files\gaol`, et les 6 tests de `tests/find_package` réussissent
  sur les trois plateformes. Après la fusion de #308, sa base devient
  `configure-clean` : la pull request est fermée puis rouverte pour que sa CI
  tourne sur la nouvelle base (une relance garde l'ancien commit de fusion),
  puis cette CI est annulée à la fusion. CI du commit de fusion (`dcce690`, les
  six workflows de `push`) : 206 jobs, tous verts (Manual 1, Windows 64, Linux
  49, Linux containers 23, Autotools and meson 49, macOS 20), après une relance
  du job `macOS 26 arm64 LLVM Clang Debug ASan+UBSan`, où `numbers` avait
  dépassé sa limite de 300 s (300,39 s ; 230,75 s à la relance, 238 et 252 s
  dans les deux runs précédents du même job : 7.28). Décisions : 3.31.
- #312 (hors des points : quatre demandes du mainteneur du 12 novembre ;
  `ci-branches-timeout`, ouverte le 12 novembre à 7 h 30 UTC, 4 commits, 11
  fichiers, 37 lignes ajoutées et 25 retirées) : fusionnée à 7 h 53 UTC
  (`269c12e`, tête `cea3737`) par la session, sur la demande explicite du
  mainteneur (« exceptionnellement tu peux fusionner la branche dans
  configure-clean »). `f43b7e9` : les six workflows qui tournaient sur un push
  vers `master`, `MATH-CORE` et `configure-clean` (`build-systems.yml`,
  `containers.yml`, `linux.yml`, `macos.yml`, `manual.yml`, `windows.yml`) ne
  nomment plus que `master` et `configure-clean`, comme
  `doc/continuous-integration.md`, la section « The continuous integration »
  du manuel et la recommandation 12 de `examples/examples.md` (3.32).
  `25b073a` : `numbers` a 600 s (`timeout: 600` de la matrice de `macos.yml`,
  passé par `GAOL_NUMBERS_TIMEOUT`) dans le job `macOS 26 arm64 LLVM Clang
  Debug ASan+UBSan`, où il a pris de 161,74 à 296,87 s dans 28 exécutions du 9
  au 11 novembre et dépassé 300 s une fois (`dcce690`). `a4166b9` :
  `CPACK_SOURCE_IGNORE_FILES` écarte `compile_commands.json` (`.cache/` l'était
  depuis `faecc3d`), que #310 a mis dans `.gitignore`. `cea3737` : `numbers` a
  900 s dans le job `macOS 15 x86_64 GCC Debug ASan+UBSan`, qui avait 600 s et
  où il a pris de 181,86 à 576,73 s dans 30 exécutions, plus de 400 s six fois
  (demandé par le mainteneur à la lecture des questions ouvertes de la pull
  request) ; `doc/continuous-integration.md`, `doc/tests.md` et le manuel
  donnent les deux limites et les mesures. Validations en local : sur un
  clone, avec un `compile_commands.json` lien à la racine, une copie dans
  `tests/` et des fichiers dans `.cache/` et `gaol/.cache/`, l'archive de la
  cible `dist` a exactement les 726 fichiers de `git archive HEAD`, et avec le
  `CMakeLists.txt` d'avant `a4166b9` les deux `compile_commands.json` en plus ;
  les workflows lus par PyYAML ; `check_branch` ; le manuel par
  `manual/build-pdf.sh` avant et après (0 erreur, 387 pages, les mêmes 7
  « Overfull »). Un relecteur indépendant a trouvé deux défauts, corrigés
  avant l'ouverture (« 30 runs » au lieu de 28 pour le job LLVM Clang, une
  relance listant deux fois le même job ; une ligne de 123 colonnes dans
  `doc/tests.md`). CI à la tête `a4166b9` : 179 jobs finis, tous verts, dont
  les 22 de Performance, Manual et le workflow Release (les trois paquets
  construits, installés et testés), les autres annulés au push de `cea3737` ;
  la CI de `cea3737` est annulée à la fusion, que celle du commit de fusion
  remplace (le même arbre, plus le commit de registres `f27c6c2`) : 206 jobs,
  tous verts (Manual 1, Windows 64, Linux 49, Linux containers 23, Autotools
  and meson 49, macOS 20), `numbers` en 236,82 s dans le job LLVM Clang et en
  359,01 s dans le job x86_64 GCC. Décisions : 3.32.
- #313 (hors des points : PJ.6 et un commentaire de PJ.7 ;
`manual-macos-14-texts`, ouverte le 12 novembre à 11 h 03 UTC, 3 commits, 6
fichiers, 18 lignes ajoutées et 15 retirées) : fusionnée par le mainteneur à 12
h 31 UTC (`7949b41`, tête `c339f23`). `86c4264` : le commentaire de
`CMakeLists.txt` qui précède `GAOL_HEADERS` ne nomme plus
`core_math_log_dint.h`, qui n'existe pas, et nomme
`core/gaol_interval_internal.h`, qui n'est pas installé (`noinst_HEADERS` de
`gaol/Makefile.am`). `abea181` : macOS 14 n'est plus dans la CI (#276) :
`doc/continuous-integration.md` dit macOS 15 et 26 sur arm64 et x86_64 et 27 sur
arm64, au lieu de « 14, 15 and 26 » ; `CMakeLists.txt`, `doc/three-builds.md`,
le chapitre 2 du manuel et `gaol/math/gaol_core_math_port.h` disent « macOS 14
(no longer in the CI) », et de son Rosetta qu'il « had no AVX » ; `configure.ac`
(et `configure`) et `meson.build`, qui renvoient seulement à `CMakeLists.txt`,
restent. `c339f23` : le PDF du manuel, 387 pages au lieu de 385 : le PDF commité
  datait de `72ec3d4`, et 26 fichiers de `manual/v5` avaient changé depuis.
  Validations en local : CMake, GCC 15.2, SSE2, avec les tests, les exemples et
  `WITH_DOC`, sans avertissement, 63 tests, 0 échec (2 ignorés) ; le manuel, 0
  erreur de TeX et les mêmes 7 « Overfull » ; `check_branch`. Pas de
  relecteur indépendant : seuls des commentaires et des textes changent. CI à
  la tête `c339f23` : 233 jobs, 231 verts et 2 sautés (les jobs du tag et de
  la Release, qui ne tournent que sur un tag). Décisions : 3.33.
- #314 (hors des points : PJ.7, demandé par le mainteneur le 12 novembre ;
  `synthese-279-312`, ouverte à 11 h 25 UTC, 6 commits, 5 fichiers, 228 lignes
  ajoutées et 51 retirées) : fusionnée par le mainteneur à 12 h 42 UTC
  (`2b5e4f9`, tête `01e4995`). `doc/differences.md` et le `ChangeLog` reprennent
  les textes de #279 (l'ordre des tests des relations, `quiet_less_equal` au
  lieu de `==` avec GCC 14, `GAOL_RELATION_BOUNDS_FIRST`), de #281 (le
  `ChangeLog` seul : `tests/test_ibex_codac.cpp`, 3 905 vérifications), de #85
  (l'adresse de `gaol_ieee1788::rootn` et de `pown` ne compile plus), de #306
  et de #308 (cinq en-têtes installés dans `include/gaol/core/`, une source par
  domaine, `*_impl.h`, `*_kernels.h`), de #309 (`make dist` et `make distcheck`
  de retour, une même archive pour les trois builds) et de #312 (l'archive de
  CMake sans `compile_commands.json`), la phrase de l'exception du chemin
  AVX-512 au « bit pour bit » qui nomme `d * x` (#293), `release.yml` au
  `ChangeLog` (*décidé le 12 novembre*), et corrigent en passant des
  phrases que ces pull requests rendaient fausses : `gaol_interval_sse.cpp`
  pour les masques de SSE2, `STEP.md` et `.claude/` dans la liste de l'archive,
  les fichiers des intervalles de floats, `interval::inverse_upward()` (devenu
  `upward_access::inverse()`), « 23 headers » du `ChangeLog` (22 fichiers
  installés, `gaol/gaol` compris, comptés par `cmake --install`). Trois
  passages du manuel qui disaient que `make dist` n'existe plus
  (`02_installation.tex` deux fois, `15_migration.tex`) sont corrigés, avec le
  PDF du manuel dans le dernier commit (387 pages, 0 erreur, les mêmes 7
  « Overfull » ; `check_branch` avec `CHECK_BRANCH_PDF=1`, qui ne signale que
  les deux registres, attendu pour une pull request de synthèse). Un relecteur
  indépendant (un sous-agent, sonnet, qui a lu les deux premiers commits : 185
  000 tokens et 11 minutes) n'a trouvé aucune affirmation fausse et trois
  imprécisions, corrigées : la constante « non nulle » de GCC 14, le surcoût
  d'un opérande vide (le premier opérande, le second avec Clang seulement),
  et la phrase « le `make dist` de GAOL 4 s'arrêtait sur `m4/libtool.m4` »,
  non vérifiable et retirée. CI à la tête `01e4995` : encore en cours à la
  fusion. CI du commit de fusion (`2b5e4f9`, six workflows de `push`) :
  206 jobs, tous verts (Manual 1, Windows 64, Linux 49, Autotools and meson 49,
  Linux containers 23, macOS 20), le dernier terminé à 13 h 56 UTC.
  Décisions : 3.33.
- #315 (la tâche PJ.1, le point 32 ; `todo-pj-coverage`, ouverte à 13 h 44 UTC,
  un commit, deux fichiers, 247 lignes ajoutées et 70 retirées) : fusionnée par
  le mainteneur à 15 h 20 UTC (`df680fe`, tête `847359b`). Le rapport de
  couverture (`coverage/README.md` et `coverage/coverage.html`) refait au commit
  `2b5e4f9`, sans aucune modification du code : GCC 15.2 et gcovr 7.2, `cmake -S
  . -B build -DCMAKE_BUILD_TYPE=Debug -DWITH_TESTS=ON -DGAOL_COVERAGE=ON
  -DGAOL_NUMBERS_TIMEOUT=3600` puis `CMAKE_BUILD_PARALLEL_LEVEL=4
  CTEST_PARALLEL_LEVEL=4 cmake --build build --target coverage` (5 minutes en
  tout) : 95,1 % des 6 423 lignes de `gaol/` (6 106 couvertes, 317 non exécutées
  ; le 4 novembre, 94,3 % de 5 466), 68,4 % des branches prises dans les deux
  sens (66,5 %), CORE-MATH 82,5 % de 8 172 lignes (82,4 %). Le compte de lignes
  monte parce que `compoundm1` (808 lignes de `gaol_compoundm1.h`, couvert à
  99,1 %) et `overlap` sont entrés et que `gaol/core/` est découpé par domaine
  (36 fichiers de `gaol/`, dont 21 à 100 %) ; les moins couverts :
  `gaol_expr_visitor.h` (9,1 %), `gaol_expr_eval.h` (87,3 %),
  `gaol_expression.cpp` (89,6 %), `gaol_interval_sse_impl.h` (91,7 %). `numbers`
  est dans le `ctest` de la cible (264,2 s, le délai de CTest étant de 300 s) :
  47 tests sur 47 (`intervalf` et `interval2f` « Skipped » par construction). Et
  sous ASan + UBSan, Debug avec les exemples, `ctest -j4` : 63 tests sur 63 en
  216 s (`numbers` : 203,6 s), aucun message de sanitizer. Pas de relecteur
  indépendant (un rapport produit par la cible). `check_branch` : OK. CI à la
  tête `847359b` : Linux, Linux containers, Windows et macOS verts ; le job
  `Meson, macOS 15 arm64` d'Autotools and meson annulé deux fois (87 minutes,
  puis 34 après le `rerun-failed-jobs`) sans qu'aucune étape ait tourné : un
  runner de macOS, non un échec de test (le même job a pris 3,7 minutes sur
  `2b5e4f9`). CI du commit de fusion `df680fe` (push) : 13 jobs de macOS verts
  et 7 annulés (sans doute par le push suivant, la fusion de #316, du même
  groupe de `concurrency`), les autres workflows verts. Décisions : 3.34.
- #316 (la tâche PJ.2, le point 33 ; `manual-pj-measures`, ouverte à 14 h 20
  UTC, 9 commits dont une fusion de `configure-clean` à `7745279`, 21 fichiers,
  1 340 lignes ajoutées et 1 322 retirées) : fusionnée par le mainteneur à 15 h
  30 UTC (`1afb90a`, tête `d19272e`). Les temps de `doc/compare/performance.md`
  remesurés au commit `2b5e4f9` (Clang 21.1.8, i7-1185G7, `CPU=2 ./run_bench.sh`
  7 minutes et `./run_lines.sh` 3, le dossier `work/clang21` copié dans le
  scratchpad, les deux GAOL du dépôt reconstruits par `FORCE_GAOL=1 ./setup.sh`,
  les autres bibliothèques étant les compilations du 13 octobre) ; la prose de
  `performance.md`, le tableau de `doc/compare/README.md` et le chapitre 12 du
  manuel réécrits d'après les tableaux (`cos` de 54,0 à 40,5 ns par l'import de
  CORE-MATH du 27 octobre : GAOL V5.0.0 est au niveau de filib++ sur `sin` et
  devant sur `cos`, et le plus rapide de toutes les formules ; Shekel 5 de 108 à
  84,5 ns) ; les lignes longues avec la colonne de la direction préservée sur
  x86 ; le tableau ARM 64 bits et les chiffres de NEON mesurés par la session
  distante du Mac M2 (`run_lines_arm64.sh`, puis `performance-ab.sh --runs 9`
  FPU contre NEON, avec et sans préservation : les chiffres du 6 novembre
  tiennent à 0,01 ns près) ; le tableau des options de x86 (FMA et SIMD,
  meilleur de neuf passes : `cos` sans FMA 49,4 ns au lieu de 90,3, l'avantage
  du FMA sur `cos` passe de 2,5 à 1,4 fois) ; la règle du chemin AVX-512 sur un
  Xeon d'une machine virtuelle (la session distante du nuage : famille 6 modèle
  173, GCC 13.3 et Clang 18.1.3, quatre séries de `performance-ab.sh --runs 9
  --lines`) et sur l'i7 avec Clang 18.1.8 : la règle tient, les médianes sont
  dans `doc/simd.md` et le chapitre 12 ; la date d'édition du manuel au 12
  novembre (`configure.ac`, `configure` régénéré par `autoconf` 2.72,
  `CMakeLists.txt`, `manual/meson.build`) ; le PDF du manuel refait (387 pages,
  0 erreur de TeX, les 7 « Overfull » de moins de 4,1 pt). Les chiffres du bloc
  « The rounding direction and the control registers » : armhf lus dans le job «
  Rounding direction preserved, armhf » de `2b5e4f9` (49 → 22,5 ns, 63 → 38, 721
  → 318 : ceux du texte), x86 par une boucle (GCC 15.2, SSE2 préservé : 1,50 et
  2,32 ns vers le haut, 8,43 et 8,56 vers le plus proche), `x.midpoint()` (17,5
  ns plutôt que 27,9) non reproduit (13,2 ns, 8,6 vers le haut). Un relecteur
  indépendant (un sous-agent, sonnet : 209 000 tokens et 11 minutes, malgré un
  plafond de 60 000 écrit dans son prompt) n'a trouvé aucun chiffre faux dans
  les textes réécrits, et une dizaine de textes périmés que les recherches
  avaient manqués, corrigés dans `2942f74` (`pow(x, 3)` « 5,4 plutôt que 17,4 »
  du chapitre 2, la racine carrée du chemin AVX-512 3,75 contre 6,30, la
  fourchette « 0,6 à 1,5 fois », deux phrases `pow(x, 3)` de `differences.md` et
  du chapitre 15, la version de Clang 18 de l'i7, deux médianes arrondies d'une
  unité) ; en vérifiant ses médianes, la conclusion sur les lignes longues du
  Xeon a été corrigée (il perd un peu moins que l'i7 sur les lignes, plus sur
  les opérations). `CHECK_BRANCH_PDF=1 check_branch` : OK. CI à la tête
  `d19272e` : Linux, Linux containers, Windows, Manual, Performance et Release
  verts (le job Performance mesure la base et la pull request : le code est le
  même) ; trois jobs de macOS (`Meson, macOS 15 arm64, rounding direction
  preserved`, `macOS 15 universal`, `macOS 15 arm64`) annulés par GitHub avant
  d'avoir tourné, la pull request étant fusionnée entre-temps. Décisions : 3.34.
- #317 (la suite de #316 : les réponses du mainteneur du 12 novembre ;
  `manual-pj-followups`, ouverte à 17 h 08 UTC, 5 commits, 8 fichiers, 73 lignes
  ajoutées et 12 retirées) : fusionnée par le mainteneur à 17 h 31 UTC
  (`9cd5113`, tête `a7ab0bf`, une fusion de `configure-clean` faite par lui). Le
  tableau du FPU contre les intervalles par défaut de Visual C++ et de clang-cl
  (`doc/using.md`, `doc/three-builds.md`, les chapitres 2 et 4 du manuel, le PDF
  à 389 pages), tiré du run 43264694580 de l'expérience de CI (la branche
  `experiment-pj-vs-fpu`, un fichier de workflow lancé par un push, supprimée le
  12 novembre) ; `x.midpoint()` « 17,5 ns plutôt que 27,9 » remplacé par 13,2 ns
  dans un programme qui calcule vers le plus proche (`ChangeLog`,
  `doc/differences.md`, chapitre 15 du manuel) ; la cause de l'écart des temps
  de `gaol_performance` cherchée (la machine, non le code : 3.34). Pas de
  relecteur indépendant (un tableau tiré des journaux d'un run, trois phrases et
  un chiffre). `CHECK_BRANCH_PDF=1 check_branch` : ne signale que le
  `ChangeLog`, un registre, comme pour #314. CI à la tête `a7ab0bf` : Manual
  seul avait tourné à la fusion, les autres workflows attendaient des runners de
  GitHub. Décisions : 3.34.
- #318 (PJ.7 : les restes de la synthèse de #283 à #288 ;
  `todo-pj7-synthese-leftovers`, base `0b5febe`, tête `57d7680`, 3 commits, 3
  fichiers, 142 lignes ajoutées et 48 retirées) : fusionnée par le mainteneur le
  12 novembre à 19 h 56 UTC (`f006421`). Le `ChangeLog` : quatre entrées, une
  par pull request limitée à la CI, à la fin de « Tests, examples and
  documentation » (`c70166b`) : #34 (le pragma de GCC 12 sur aarch64 dans
  `numbers.cpp`), #35 et #74 (`comma-locale.sh` dans chaque job), #48 (le `PATH`
  de MinGW dans `windows.yml`) et le reste de #74 (le push sur `master` et
  `configure-clean` seulement, les compilateurs de 22.04 sur 24.04, les badges).
  Le commentaire de `gaol/core/gaol_interval_core.h` qui disait 1,55 et 1,03 ns
  pour le Neoverse N2 dit 1,56 et 1,04, comme #279, sans remesure (`990b75c`).
  `todo-notes/synthese.md` (`57d7680`) : les dix notes « Présence : absents »
  récrites à l'état du 12 novembre ; les renvois « change 6 » et « change 7 » de
  `3rd/README.md` expliqués (depuis #111 le changement 6 est tout le correctif,
  le 7 est `pow` sur ARM 32 bits) ; quatre points faits sans que le texte le
  dise (le programme du DAZ de #68 par #100, `check_examples.py` à la place de
  `run_examples.py`, le `<cmath>` de `gaol/float/gaol_intervalf.h`, le
  commentaire de `sqrt` de l'UCRT) et les délais de `numbers` de #312, marqués
  faits. Pas de relecteur indépendant (du texte et un commentaire).
  `check_branch` ne signale que le `ChangeLog`, un registre, comme pour #314 ;
  CMake SSE2 avec GCC : 63 tests sur 63. CI à la tête `57d7680` : Linux
  containers, Performance, Windows, Linux, Autotools and meson verts ; macOS :
  19 jobs verts et un annulé, « macOS 26 arm64 AppleClang Debug ASan+UBSan »,
  sans runner, annulé après 80 minutes dans la file (aucune étape lancée, ce
  n'est pas un échec d'un test) ; la reprise demandée (tentative 2) s'est
  terminée annulée elle aussi. Décisions : 3.35.

- #319 (la récriture des renvois aux registres, et la même archive des sources
  sur `dev` et sur `configure-clean` ; `rewrite-todo-references`, vers `dev`,
  ouverte le 12 novembre à 21 h 39 UTC, 5 commits, 108 fichiers, 551 lignes
  ajoutées et 578 retirées) : fusionnée par le mainteneur le 13 novembre à
  10 h 17 UTC (`45efbd1`, tête `b20fcc2`). `eb76250` : 243 renvois « (GAOL v5,
  point Q of TODO.md) » retirés par un script (il reste « (GAOL v5) ») et 56
  récrits à la main, dans 79 fichiers. `91fe10a` : les points cités sans le nom
  du fichier, « (GAOL v5, point Q) », « review of point 4 », « TODO point
  P »..., 55 par le script et 26 à la main, dans 31 fichiers. Pour les 53
  fichiers C et C++ touchés, le texte sans commentaires est identique avant et
  après (`gcc -x c++ -fpreprocessed -dD -E -P`) ; le lexer et le parser
  régénérés ne diffèrent des fichiers récrits que par les numéros des `#line`.
  `ddb69c5` : `.gitattributes` se marque lui-même `export-ignore` (et un motif
  de CPack de plus), sort de l'`EXTRA_DIST`, et `TODO` et `BUGS` sont retirés
  des deux branches (automake met `TODO` de lui-même dans le `DIST_COMMON` du
  `Makefile.in` commun) ; les six `Makefile.in` régénérés par automake 1.18.1.
  `c3c0f1a` : `doc/building.md`, `doc/differences.md`, le `ChangeLog` et le
  chapitre 2 du manuel disent l'archive « les fichiers du dépôt moins les notes
  du travail que seule la branche `dev` contient » ; `doc/tools.md` perd sa
  section des outils des mainteneurs. `b20fcc2` : le PDF du manuel, 389 pages,
  dont le texte ne change que de cette phrase. Vérifié : les trois archives
  donnent les 723 fichiers de `git archive` sur les deux branches, les mêmes ;
  CMake avec GCC 15.2 en `-Werror`, 63 tests sur 63. Pas de relecteur
  indépendant. CI à la tête : les huit workflows verts. Décisions : 3.38.
- #321 (les notes de travail retirées de `configure-clean` ;
  `release-remove-notes`, ouverte le 12 novembre à 22 h 24 UTC, construite sur
  #319) : fusionnée par le mainteneur le 13 novembre à 10 h 52 UTC (`83e2f69`,
  tête `ab44349`). Un commit à elle, qui retire 23 fichiers et rien d'autre :
  `TODO.md`, `TODO_AFTER.md`, `TODO_DONE.md`, `process.md`, `STEP.md`,
  `todo-notes/` (16), `.claude/CLAUDE.md` et `.gitattributes`. Elle remplace
  #320 (2.4). Vérifié : les trois archives, 723 fichiers, ceux de `git archive`
  et ceux de #319 ; 63 tests sur 63. CI à la tête : les huit workflows verts.
- #322 (la CI sur un push vers `dev` ; `ci-push-dev`, vers `dev`, ouverte le 12
  novembre à 22 h 33 UTC, construite sur #319 pour éviter un conflit sur le
  PDF) : fusionnée par le mainteneur le 13 novembre à 10 h 53 UTC (`f7046b9`,
  tête `65fd263`). `dev` entre dans les `push: branches:` de
  `build-systems.yml`, `containers.yml`, `linux.yml`, `macos.yml`, `manual.yml`
  et `windows.yml` ; `doc/continuous-integration.md` et le chapitre 14 du manuel
  le disent ; le PDF est refait (389 pages). actionlint : rien sur les fichiers
  changés. Question ouverte : un `paths-ignore` des registres sur ces pushes
  (`TODO.md` PW.11). CI à la tête : les huit workflows verts ; celle du premier
  push sur `dev`, la fusion `f7046b9`, est annulée par le commit de ces
  registres (7.35).
- #323 (PU.1 : `acos_rel()`, `asin_rel()` et `atan_rel()` rendaient le vide avec
  des solutions dans I ; `todo-pu1-periodic-rel`, vers `dev`, ouverte le 13
  novembre à 12 h 41 UTC, 4 commits, 5 fichiers, 702 lignes ajoutées et 20
  retirées) : fusionnée par le mainteneur le 13 novembre à 16 h 43 UTC
  (`3a91209`, tête `ef0ed17`, une fusion de `dev` faite par lui).
  `periodic_rel()` (`gaol/core/gaol_interval_relational.cpp`) essaie un
  troisième morceau de chaque côté, kr − 2 à droite et kl + 2 à gauche, quand
  les deux premiers manquent I : le quotient de la borne supérieure par π,
  arrondi vers le haut, peut atteindre un entier que le quotient exact n'atteint
  pas (31.415926535897928, deux doubles sous 10π, donne 10) ; `acos_rel([1],
  [20, 31.415926535897928])` et `asin_rel([1], [0, 7.853981633974482])` étaient
  vides. À gauche, le troisième morceau n'est jamais nécessaire (le commentaire
  le démontre ; sur 117 millions d'appels tirés au hasard, il a rencontré I
  2 728 fois, toujours avec le côté droit vide, sans changer aucun résultat,
  contre 742 239 résultats changés à droite) et reste par sûreté (3.39).
  `tests/reverse_values.py` : 602 cas de `sinRev`, `cosRev` et `tanRev` près des
  extrema et des pôles, les enveloppes calculées par mpmath à 2000 bits ; sans
  la correction, 90 des 1 403 191 vérifications de `gaol_test_reverse` échouent.
  Un relecteur indépendant : rien de bloquant (le commentaire et `doc/tests.md`
  repris). CI verte à `08d48b0` (les six workflows) ; celle de la tête, la
  fusion de `dev`, annulée après la fusion (7.37).
- #324 (PU.2 : afficher la même expression `-x` dans deux threads ne plante
  plus ; `todo-pu2-uminus-display`, ouverte à 12 h 41 UTC, 3 commits, 3
  fichiers, 93 lignes ajoutées et 3 retirées) : fusionnée par le mainteneur à
  16 h 46 UTC (`200abf4`, tête `1353a65`, une fusion de `dev` faite par lui).
  `unary_minus_node::display()` (`gaol/parser/gaol_expression.cpp`) écrit son
  opérande par `e_uminus->display(os)` : `os << (*e_uminus)` en faisait une
  expression temporaire, par le constructeur implicite `expression(const
  expr_node&)`, qui changeait le compteur de références, non atomique, du nœud,
  et deux threads qui affichaient le même `-x` le détruisaient (erreur de
  segmentation à 3 essais sur 3, deux millions d'affichages par thread).
  `display_keeps_counts()` dans `tests/expressions.cpp` lit le compteur à chaque
  caractère écrit, pour chaque nœud à opérandes (66 vérifications, dont 2
  échouent sans la correction). Un relecteur indépendant : rien de bloquant ; la
  suite, le constructeur `explicit`, est #332. CI verte à `c13bcc0` ; celle de
  la tête annulée après la fusion (7.37).
- #325 (PU.4 : la LTO mesurée avec GCC 15.2, les textes corrigés ;
  `todo-pu4-lto-texts`, ouverte à 15 h 30 UTC, 4 commits, 6 fichiers, 65 lignes
  ajoutées et 48 retirées) : fusionnée par le mainteneur à 17 h 03 UTC
  (`6e09640`, tête `5a28435`, une fusion de `dev` faite par lui). Des textes
  seulement : la LTO n'est ni offerte ni écartée de la cible `gaol` ; avec GCC
  15.2 et `-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, les 63 tests passent, avec
  et sans `GAOL_PRESERVE_ROUNDING`, et le défaut mesuré le 20 septembre
  (`cb3b28f`) ne se reproduit pas ; un `-flto` des drapeaux de C atteint
  CORE-MATH dans les trois builds (automake met les `CFLAGS` d'une cible avant
  ceux de l'utilisateur : `-fno-lto -flto` produit 15 sections `.gnu.lto_`).
  `CMakeLists.txt`, `configure.ac`, `3rd/Makefile.am` (`configure` et
  `3rd/Makefile.in` régénérés, leurs diffs limités aux commentaires) et
  `doc/three-builds.md`. Un relecteur indépendant, pour les sept branches de
  PU.3 à PU.9 : le manuel dit encore que la LTO casse les bornes (`TODO.md`
  PZ.7) ; « twice as fast » et une phrase contradictoire corrigés. CI à
  `3f40784` : Linux, Linux containers et Windows verts, les autres annulés par
  la mise à jour de la branche ; celle de la tête annulée après la fusion
  (7.37).
- #326 (PU.6 : ARM64EC refusé ; `todo-pu6-arm64ec-refused`, ouverte à 15 h 30
  UTC, 2 commits, 6 fichiers, 50 lignes ajoutées et 2 retirées) : fusionnée par
  le mainteneur à 17 h 09 UTC (`014b0c2`, tête `f9ebe79`). `gaol/gaol_config.h`
  refuse `_M_ARM64EC` (« GAOL cannot be compiled for ARM64EC ... »), que les
  commentaires disaient refusé : les chemins de x64 y régleraient le sens par le
  MXCSR, dont rien ne dit qu'il atteigne le FPCR. Le test `refused_arm64ec`
  (CMake, GCC et Clang, `-D_M_ARM64EC=1`) et le même cas à la fin de
  `tests/refused_options.sh` échouent sans le `#error`. Relecteur : rien à
  corriger ; les mentions d'ARM64EC de `gaol/math/gaol_u128.h` et de
  `gaol/math/gaol_core_math_port.h` restent (3.39). CI verte (les six
  workflows).
- #327 (PU.7 : `mid()` des intervalles FPU avec la garde de Visual C++ ;
  `todo-pu7-fpu-mid-guard`, ouverte à 15 h 30 UTC, 1 commit, 1 fichier, 10
  lignes ajoutées) : fusionnée par le mainteneur à 21 h 09 UTC (`063e445`, tête
  `b153408`). Sous `_MSC_VER` sans `__clang__`, `mid_left =
  -gaol_core::rnd_keep(.5*opp_sum)` dans `gaol/core/gaol_interval_fpu_impl.h`,
  comme SSE2 et NEON, par sûreté : Visual C++ 2026 ne réécrivait pas cette forme
  (les jobs FPU de `windows.yml` passaient `subnormal_bounds()` sans la garde,
  run 43413945600), et aucun test ne peut échouer sans elle. Relecteur : rien à
  corriger. CI verte (les six workflows).
- #328 (PU.8 : les bornes relues après la vérification du sens ;
  `todo-pu8-reread-bounds`, ouverte à 15 h 30 UTC, 2 commits, 3 fichiers, 22
  lignes ajoutées et 7 retirées) : fusionnée par le mainteneur à 21 h 29 UTC
  (`78c376b`, tête `946b7db`). `mul_special()`, `divide_general()` et
  `checked_inverse()` des intervalles SSE2 passent leurs bornes par
  `reread_bounds()` après `GAOL_RND_ENTER_SSE()`, et `checked_inverse()` des
  intervalles FPU par `rnd_reread()`, comme les autres noyaux (#150 ; bogue
  34678 de GCC) ; les deux dernières trouvées par le relecteur. Aucun test ne
  peut échouer avec les compilateurs d'ici, qui ne déplacent pas ces lectures.
  Le workflow Performance ne voit aucun coût : sur `x * y`, `x / y`, `x / d` et
  `x.inverse()`, le rapport des temps de la base et de la pull request va de
  0,97 à 1,05 sur les jobs de Linux et de Windows. CI verte, sauf macOS, resté
  sans runner et annulé après la fusion (7.37).
- #329 (PU.9 : un `rounding_guard` dans l'écriture des nombres ;
  `todo-pu9-text-rounding-guard`, ouverte à 15 h 30 UTC, 1 commit, 1 fichier, 30
  lignes ajoutées et 18 retirées) : fusionnée par le mainteneur à 21 h 26 UTC
  (`bec5c6d`, tête `97d55dd`). `stream_text()`, `magnitude_text()` et le repli
  de `number_to_text()` (`gaol/core/gaol_interval_io.cpp`) remettent le sens par
  un `rounding_guard`, au lieu d'un `round_upward()` final ; le défaut ne se
  produisait pas, les appelants tenant un garde (3.39), et aucun test ne peut
  échouer sans la correction. Relecteur : rien à corriger ; `operator<<` des
  intervalles de floats reste (3.39). CI verte (les six workflows ; le job macOS
  26 arm64 de Performance, que GitHub a abandonné sans runner après six heures,
  « The job was not acquired by Runner of type hosted even after multiple
  attempts », est passé à sa reprise).
- #330 (PU.3 : `-fno-signed-zeros`, `-fno-trapping-math` et
  `-funsafe-math-optimizations` refusés avec GCC 12 et après ;
  `todo-pu3-refuse-gcc-unsafe-math`, ouverte à 15 h 48 UTC, 6 commits, 8
  fichiers, 172 lignes ajoutées et 35 retirées) : fusionnée par le mainteneur à
  21 h 54 UTC (`785aba9`, tête `cf8b603`). Trois `#error` dans
  `gaol/gaol_config.h`, sur `__NO_SIGNED_ZEROS__`, sur `__NO_TRAPPING_MATH__`,
  et sur `__ASSOCIATIVE_MATH__` ou `__RECIPROCAL_MATH__`, que GCC définit à
  partir de la version 12 (9.4 et 11.4 n'en définissent aucune, Clang 18 et 21
  non plus) ; mesuré avec GCC 15.2, `-fno-signed-zeros` faisait échouer 6 des 63
  tests (`width()` de [2, 3]·2^-1074 nulle sous flush-to-zero),
  `-fno-trapping-math` 52 vérifications de `rounding_direction` (`FE_INVALID`
  sur un opérande vide), `-freciprocal-math` aucune. Les tests CMake
  `refused_no_signed_zeros`, `refused_no_trapping_math`, `refused_unsafe_math`
  et `refused_reciprocal_math`, créés seulement si le compilateur montre
  l'option par sa macro (à cause du job `gcc-9`), et quatre cas de
  `tests/refused_options.sh`, sautés sans la macro, échouent sans les `#error`.
  `doc/three-builds.md`, `doc/tests.md`, `doc/tools.md` et
  `examples/examples.md`. Relecteur : `examples/examples.md`, les en-têtes des
  tests, la liste de Clang et « from GCC 12 on », corrigés ;
  `doc/differences.md` et le manuel restent (`TODO.md` PZ.5 et PZ.7). CI verte
  (les six workflows).
- #331 (PU.5 : `init()` arrête le programme quand le sens réglé vers le haut
  n'arrondit pas vers le haut ; `todo-pu5-check-upward`, ouverte à 15 h 56 UTC,
  6 commits, 3 fichiers, 76 lignes ajoutées et 4 retirées) : fusionnée par le
  mainteneur à 21 h 38 UTC (`d5fc0f5`, tête `39bf3ca`).
  `check_upward_rounding()` (`gaol/gaol_common.cpp`), après le réglage du sens
  dans `init()` : `1 + 2^-60`, d'opérandes `volatile` et passée par
  `rnd_keep()`, doit être au-dessus de 1, sinon le programme écrit « [gaol
  error]: the rounding direction cannot be set upward on this target ... » et
  s'arrête par `std::abort()` ; le drapeau inexact que la somme lève est remis
  (dans MXCSR sur x86, par `fegetexceptflag()` et `fesetexceptflag()` ailleurs).
  Montré sur Debian 12 armel sous qemu-arm, où `fesetround(FE_UPWARD)` rend 0
  sans rien changer : 765 344 des 6 234 574 vérifications de `arithmetic`
  échouaient, et GAOL s'y arrête maintenant (statut 134) ; sous valgrind 3.26,
  qui calcule SSE au plus près, aussi (`doc/using.md`). Sans `rnd_keep()`, GCC
  15 plaçait l'addition après `fesetexceptflag()` (le drapeau inexact levé au
  début de `main()`) ; avec `fesetexceptflag()` sur x86, les jobs MinGW-w64 x86
  de GCC 12.2, 13.2 sans FMA et 14.2 échouaient sur tous les tests (« Exception:
  Numerical »), d'où MXCSR lu et écrit directement (`39bf3ca`). Relecteur :
  l'arrêt documenté, le drapeau inexact remis, valgrind. CI verte, MinGW-w64 x86
  compris, sauf macOS, resté sans runner et annulé après la fusion (7.37).
- #332 (PU.10 : le constructeur `expression(const expr_node&)` `explicit` ;
  `todo-pu10-explicit-node-expression`, ouverte à 16 h 53 UTC sur la branche de
  #324, 3 commits, 6 fichiers, 84 lignes ajoutées et 65 retirées) : fusionnée
  par le mainteneur à 21 h 46 UTC (`c4ae2dd`, tête `a181fdd`). Un changement de
  l'interface (`gaol/parser/gaol_expression.h`, installé) : les 27 fonctions qui
  construisent les nœuds, `pow()` de `gaol_ieee1788`, les 27 `clone()` et le
  signe moins du parser écrivent `expression(*...)` ; `gaol_interval_parser.cpp`
  régénéré (bison 3.8.2, une ligne). Deux `static_assert` dans
  `tests/expressions.cpp` (le constructeur existe, et n'est pas une
  conversion) : sans `explicit`, le test ne se compile pas. Relecteur : rien de
  bloquant ; le second `static_assert` ajouté. CI verte (les six workflows).
- #333 (PU.11 : un job GCC de `linux.yml` avec la LTO et la direction
  préservée ; `todo-pu11-ci-lto`, ouverte à 16 h 54 UTC sur la branche de #325,
  6 commits, 8 fichiers, 90 lignes ajoutées et 49 retirées) : fusionnée par le
  mainteneur à 22 h 04 UTC (`3ea4f46`, tête `0e32b80`). Le job « Ubuntu 24.04
  x86_64 GCC, interprocedural optimization, rounding direction preserved »
  (`-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON -DGAOL_PRESERVE_ROUNDING=ON`, GCC
  13.3), avec une étape qui vérifie `-flto` dans les drapeaux de la cible `gaol`
  (`-flto=auto`) ; `CMakeLists.txt`, `doc/three-builds.md` et
  `doc/continuous-integration.md`. Essayé dans Docker `ubuntu:24.04`, puis dans
  la CI : les 47 tests, `rounding_direction` construit avec le GAOL installé
  (1 425 583 vérifications, 0 échec) et le test de `find_package()` (6 sur 6),
  sans avertissement. Relecteur : GCC 13.3 et non 15.2, la base de #325, l'étape
  de `-flto` ; le `pipefail` qui manque est PW.3. CI verte, sauf macOS, resté
  sans runner et annulé après la fusion (7.37).
- #334 (PU.12 : un job Debian 12 armel, flottant logiciel, où GAOL doit
  s'arrêter ; `todo-pu12-ci-armel`, ouverte à 16 h 54 UTC sur la branche de
  #331, 8 commits, 5 fichiers, 120 lignes ajoutées et 5 retirées) : fusionnée
  par le mainteneur à 22 h 09 UTC (`998e61c`, tête `b00a587`). Le job
  `armel-soft-float` de `containers.yml`, « Debian 12 Bookworm armel (floating
  point in software), GAOL stops » : GAOL compilé pour armel par
  `arm-linux-gnueabi-g++` (GCC 12.2) dans `debian:bookworm`,
  `gaol_test_arithmetic` lancé sous `qemu-arm`, le job échouant si le programme
  finit normalement ou s'arrête sans le message de #331 ;
  `doc/continuous-integration.md`. Essayé dans Docker : le message, « Aborted »,
  statut 134 ; avec le code d'avant #331, un statut 1 sans le message, que le
  job refuse. Relecteur : rien de bloquant ; la sortie de CMake affichée en cas
  d'échec, « floating point in software » (le 0 de `fesetround()` ne vaut que
  sous qemu). CI verte (les six workflows).

- #335 (PV : le lecteur de chaînes et les expressions, les six points PV.1 à
  PV.6 de la relecture du 13 novembre en une seule pull request sur la demande
  du mainteneur ; `todo-pv-reader-expressions`, vers `dev`, ouverte le 13
  novembre à 23 h 37 UTC, 12 commits, 24 fichiers, 955 lignes ajoutées et 251
  retirées) : fusionnée par le mainteneur le 14 novembre à 14 h 53 UTC
  (`773d6a1`, tête `0a83a7f`). PV.1 : `erf`, `erfc`, `cancel_minus`,
  `cancel_plus`, `hull(x, y)` (`x | y`) et `intersect(x, y)` (`x & y`) entrent
  dans la table de GAOL du lecteur, où `textToInterval("erf(1)")` levait
  `std::invalid_argument` ; puis, sur la demande du mainteneur, `cancelMinus`,
  `cancelPlus` (10.5.6), `intersection` et `convexHull` (10.5.7) entrent dans la
  table de la norme, que le lecteur de GAOL refuse comme `pown` et `rootn` ;
  parser régénéré (bison 3.8.2 et flex 2.6.4) ; 12 vérifications de
  `tests/expressions.cpp` et 8 de `tests/ieee1788.cpp` échouent avec l'ancien
  parser. PV.2 : `expr_node` n'a plus ni constructeur de copie ni affectation
  (`= delete`), un `static_assert` par type de nœud ; seul `interval_node`
  détruisait deux fois. PV.3 : `eval_stack::pop()` d'une pile vide rend `T()`,
  `expr_eval::result()` lève `error_occurred()` pour zéro valeur ou plus d'une,
  et `evaluate_expr()` et `evaluate_left_right()` le lisent après lui ; puis
  `gaol_value()` du parser lève une `std::logic_error` (dix lignes, vérifié par
  une panne injectée dans une copie, sans test dans le dépôt, aucune chaîne
  n'atteignant ce chemin). PV.4 : `move_to_side()` vérifie le côté après ses
  quatre déplacements et écrit sinon `outward_text()`, 0 vers zéro ou la plus
  petite puissance de dix qui n'est pas au-dessous de la grandeur à l'opposé
  (jusqu'à dix fois plus large, mais sûr) ; `tests/bad_snprintf.cpp` (Linux,
  `libgaol` statique, `-Wl,--wrap=snprintf` et `--wrap=__snprintf_chk` dans les
  trois builds) imite `msvcrt.dll`, qui arrondit à 17 chiffres puis écrit des
  zéros : avec le code de `dev`, 202 des 528 bornes écrites sont du mauvais
  côté, 0 des 1 585 vérifications avec la branche, et deux mutations du repli
  sont attrapées ; il saute (code 77) quand le lien ne touche pas les appels,
  avec une bibliothèque partagée ou Clang et `_FORTIFY_SOURCE`. PV.5 : le § de «
  Stroustrup, 3rd ed. §15.3.1 », devenu U+FFFD, est écrit « section ». PV.6 :
  `gaol_take_apart()` construit l'entier des chiffres après le test « au-delà
  des doubles » : 1 000 000 de chiffres 7 se lisent en 16 ms au lieu de 29,3 s,
  les champs étant les mêmes pour 300 000 nombres tirés au hasard et 3 000 019
  chaînes du relecteur ; le test est dans `tests/expressions.cpp`, non dans
  `numbers.cpp` (process.md §11). Le PDF du manuel est régénéré dans cette pull
  request, à la demande du mainteneur, comme pour #298 (391 pages au lieu de
  389, avec les noms des chapitres 9 et 10) ; `doc/using.md` et `doc/tests.md`
  sont mis à jour. Deux relecteurs indépendants, sans bloquant : le premier sur
  les six points (`tests/debugging.cpp` lisait `result()` deux fois, le
  commentaire d'`expr_eval` disait plus qu'il ne détecte), le second sur les
  noms de la norme et `bad_snprintf` (le modèle de `snprintf()` tronquait le 17e
  chiffre au lieu de l'arrondir, la branche vers zéro du repli n'était pas
  exercée ; `__attribute__((used))` pour `-flto -static`) ; `gaol_value()` n'a
  pas été relu par un sous-agent. CI verte à `afaa5bc`, à `8fa90ce` et à
  `0a83a7f` (sept workflows, 230 jobs), les deux derniers après un relancement :
  le job IPO, dont le test `arithmetic` échoue sur un runner AMD EPYC 7763 (bug
  34678 de GCC avec `-flto` sur le chemin SSE2, corrigé par #336), et `MSYS2
  CLANGARM64`, dont `setup-msys2` échoue à `paccache` ; `bad_snprintf` « Passed
  » dans 72 jobs de `afaa5bc` (CMake, autotools, meson ; x86_64, arm64, armhf,
  i386, ppc64le, s390x, riscv64, musl, manylinux).

- #336 (hors des points de `TODO.md` : réduire le nombre de jobs de la CI sans
  retirer de vérification ; `ci-grouped-jobs`, ouverte le 14 novembre à 1 h 07
  UTC, 12 commits, 60 fichiers) : fusionnée par le mainteneur à 18 h 28 UTC
  (`89cd896`, tête `27f2be2`). Chaque ancien job de `linux.yml`,
  `containers.yml`, `macos.yml`, `windows.yml` et `build-systems.yml` devient
  une action composite de `.github/actions/` (46 ; `buildsystems-<job>` pour
  `build-systems.yml`) ; un job de workflow est un groupe de configurations
  d'une même image de runner, chacune une étape qui appelle l'action avec la
  ligne de l'ancienne matrice et le nom de l'ancien job : 207 jobs en 58, puis
  59 avec le job `l10`. Chaque action commence par rendre à la configuration
  l'arbre tel que git l'a (`git clean -ffdx`, `git reset --hard`, `sudo chown`
  sous Linux) et un `$RUNNER_TEMP` sans ce que les actions y écrivent ; les
  délais sont ceux des anciens jobs sur les étapes (la somme sur le job, 360
  minutes au plus). Les deux jobs Cygwin sont recopiés. `Makefile.am` met les 46
  `action.yml` dans `EXTRA_DIST` (« Archives of the sources » : 770 fichiers au
  lieu de 724). `doc/continuous-integration.md` : la section « Jobs and
  configurations » ; `process.md` §10. Essais de CI avant d'écrire la migration
  (branches jetables `experiment-ci-section4`, `experiment-ci-groups`,
  `experiment-ci-ipo`) : `GITHUB_ENV` et `GITHUB_PATH` passent d'une étape à la
  suivante, `env:` d'un `uses:` non ; `setup-msys2` refuse une deuxième
  installation dans un job ; `choco install mingw --force` remplace
  l'installation précédente ; `setup-sde` extrait dans l'arbre, que `git clean`
  vide ; `ilammy/msvc-dev-cmd` fait grossir l'environnement (`xargs` de MSYS2 :
  « environment is too large ») et laisse le clang de Visual Studio x64 en tête
  du `PATH`, de sorte qu'une configuration x86 qui le suit prenait ce clang
  (19.1.5) au lieu de celui de LLVM (20.1.8), ce qu'une CI verte ne montrait pas
  : les configurations x86 passent avant les x64 et une étape de chacune des
  deux actions clang le vérifie. **La correction du code.** La configuration IPO
  (`-flto`, GCC 13.3) de `linux.yml`, ajoutée par PU.11, échouait `arithmetic`
  sur les runners AMD EPYC 7763, sans AVX-512 (`[x]+d` et `[x]-d` aux bornes
  `±DBL_MAX` : 5240 vérifications sur 7 365 456) ; les machines avec AVX-512
  prennent le chemin AVX-512, qui n'exécute pas le code fautif. Le bug GCC
  34678, que `gaol_fpu.h` décrit : avec `-flto` (GCC 12.4, 13.3, 14.2), le
  chemin SSE2 de `operator+=(double)` et `-=(double)` calcule la somme après le
  retour à la direction de l'appelant. Reproduit sur l'i7 en Docker (Ubuntu
  24.04, `-DGAOL_PREFER_AVX512=OFF`). Correction : `d = rnd_reread(d)` après
  `GAOL_RND_ENTER_SSE()` et `GAOL_RND_KEEP(xmmbounds)` avant
  `GAOL_RND_LEAVE_SSE()` dans ces deux opérateurs, puis dans `*=(double)`,
  `/=(double)`, `%=(double)`, `%=(const interval&)` et `divide_general()` (le
  quotient par un intervalle qui contient 0) (GCC 12.4 échouait `[1]%[3]` aux
  opérandes littéraux avec le seul premier jeu ; aucun test n'échouait pour
  `*=`, `/=` et `%=` avec un double ni pour `divide_general()` seuls). Avec
  elle, GCC 12.4, 13.3 et 14.2 avec `-flto` et le chemin SSE2 passent
  `arithmetic` et `rounding_direction` (et `other_functions` et
  `reverse_mappings` avec `divide_general()`), GCC 13.3 les 52 tests d'avant le
  rebase sur `dev` ; GCC 15 et Clang 20 aussi, avec le stockage non aligné
  (`GAOL_SSE2_UNALIGNED_STORAGE`), la direction préservée ou non, et Clang 20
  avec `-flto`. Le job `l10` de `linux.yml`, « Ubuntu 24.04 x86_64 GCC,
  interprocedural optimization, rounding direction preserved, AVX-512 arithmetic
  not taken » (la seule configuration que l'ancienne CI n'avait pas, 208 au lieu
  de 207), prend le chemin SSE2 quelle que soit la machine : sans la correction
  il échoue (5240), avec elle il passe (sur un Xeon 8573C, puis sur un AMD EPYC
  7763, la machine qui échouait, `taken: OFF`, 53 tests sur 53 avec ceux de
  #335). Vitesse (i7-1185G7, `taskset`, 12 séries alternées, la direction
  préservée, `-DGAOL_PREFER_AVX512=OFF`, un exécutable de mesure lié à
  `libgaol.a` d'avant et d'après, un témoin copie de l'avant) : GCC 15.2, de
  +0,0 % (`x + d`) à +2,8 % (`x % y`), dans le bruit des deux copies (jusqu'à
  2,6 %) ; Clang 20, +9,6 % pour `x + d` et +9,4 % pour `x - d` (8,13 à 8,91
  ns), de +0,5 % à +3,8 % pour les autres ; `x + y` et `x * y`, qu'elle ne
  touche pas, à 0,1 % et 0,7 %. Les builds par défaut (le chemin AVX-512, ou la
  direction non préservée) ne changent pas : `GAOL_RND_KEEP()` y est vide.
  Rebasée sur `dev` après la fusion de #335, à la demande du mainteneur
  (`--force-with-lease`) : `.github/` n'avait pas changé dans `dev` depuis
  `079687e`, de sorte qu'aucune CI n'était à ajouter ; les deux tests de #335,
  `expressions` et `bad_snprintf`, tournent dans les jobs existants. Le
  commentaire de `windows-clang-msvc`, faux des x64, dit le clang du LLVM du
  runner pour x86 et celui de Visual Studio pour x64 (les journaux du run
  43595282367). Relecteurs : quatre sous-agents sans contexte (les matrices ;
  les étapes et les fuites d'état ; la couverture ; puis Windows seule). Trouvé
  et corrigé : le clang x86 ci-dessus (relecture 3), les délais d'un groupe de
  60 minutes (relectures 1 à 3, les délais des anciens jobs sur les étapes), la
  garde sur `VSCMD_ARG_TGT_ARCH` qui ne détectait rien (relecture 4, remplacée
  par un test du chemin du `clang++`). Journaux comparés configuration par
  configuration aux cinq runs de l'ancienne CI sur `dev` à `e3acf0a` (avec les
  tests de #335) : 173 sur 207 identiques pour les étapes, les comptes de tests,
  les lignes du compilateur et le résultat, les autres expliquées
  (l'installation de MSYS2 faite une fois par job, les gardes ajoutées, «
  Archives of the sources », une version d'image, une ligne d'`apt`). CI verte,
  jeu final (Linux 43619058005, containers 43619057983, macOS 43619058038,
  Autotools and meson 43619057978, Windows 43619058016, Release 43619058008,
  Performance 43619058067 (tête `27f2be2`)), Windows à sa deuxième tentative
  dans un jeu précédent (une signature de `pacman` dans `setup-msys2`, avant
  tout code de GAOL).

- #337 (PW.1 : `automatic_configuration` passe sur une machine sans FMA ;
  `todo-pw1-auto-config-fma`, fusionnée le 14 novembre à 21 h 01 UTC, `631e4c5`,
  un commit). Le test comparait la compilation croisée faite avec
  `-DGAOL_MACHINE_RUNS_FMA=1` à la ligne de drapeaux de la configuration native,
  vide sur une machine qui n'exécute pas FMA (x86 d'avant Haswell et Piledriver,
  Atom, ARMv7 sans VFPv4). Les drapeaux attendus sont ceux du compilateur, lus
  dans le message qui les laisse de côté ; le test du compilateur C qui refuse
  le premier drapeau se fait aussi dans ce cas ; un bloc nouveau simule une
  telle machine sur n'importe laquelle par `-DGAOL_MACHINE_RUNS_FMA=0`. Dents :
  avec les sources de `dev` et cet argument le test échoue à la ligne 395 ; une
  mutation de `CMakeLists.txt` (la configuration prend les drapeaux malgré
  l'échec du programme de test) fait échouer le bloc nouveau à la ligne 426,
  chez le relecteur aussi ; GCC 15.2 et Clang 18, `ctest -R
  automatic_configuration` en 11,7 s.
- #338 (PW.2 : `make check` passe avec `--enable-shared --disable-static` ;
  `todo-pw2-shared-only-check`, fusionnée à 21 h 21 UTC, `c0f09d9`, un commit).
  `tests/Makefile.am` construisait `automatic_cleanup` et `bad_snprintf` avec
  une bibliothèque partagée, que CMake et meson écartent :
  `AM_CONDITIONAL([GAOL_STATIC_LIBRARY], [test "${enable_static}" = yes])` dans
  `configure.ac`, `configure` et `tests/Makefile.in` régénérés (autoconf 2.72,
  automake 1.18.1, identiques chez le relecteur). Avec les sources de `dev`,
  `FAIL: automatic_cleanup` et `SKIP: bad_snprintf` ; avec la correction 30
  réussis, 2 « skipped », 0 échec, et avec `--enable-static` les deux tests sont
  construits et passent.
- #339 (PW.3 : trois étapes de CI à tube qui ne pouvaient pas échouer ;
  `todo-pw3-pipefail`, fusionnée à 21 h 42 UTC, `aa6549a`, un commit). `set -o
  pipefail` dans `linux-cmake` (« Tests built with the installed GAOL »),
  `containers-control-register-performance` et `performance.yml` (« The
  table ») ; un harnais qui lance chaque étape comme le runner avec un programme
  de remplacement qui échoue donne le statut 0 avec `dev` et 1 avec la branche,
  pour les trois.
- #340 (PW.4 : la locale à virgule et les tests reconstruits, là où les en-têtes
  les annonçaient ; `todo-pw4-locale-installed`, fusionnée à 21 h 46 UTC,
  `8b02628`, trois commits). L'étape « The test numbers ran under a locale
  writing a decimal comma » est ajoutée à `macos-universal`, `macos-xcode`,
  `macos-universal-autotools`, `macos-universal-meson`, `windows-clang-msvc`,
  `buildsystems-meson-clang-msvc`, `buildsystems-autotools-clang-msvc` et aux
  trois builds de Cygwin ; `windows-msys2` et `windows-clang-msvc` installent
  GAOL et reconstruisent les tests avec `tests/find_package` ; les exceptions
  sont nommées dans les en-têtes de `windows.yml`, `build-systems.yml` et
  `macos.yml` et dans `doc/continuous-integration.md` (3.42). Relecture :
  l'en-tête de `macos.yml` (seul `macos-cmake` reconstruit les tests) et un
  chemin POSIX donné au CMake de MSYS2 (`cygpath -m`). CI : Cygwin écrit bien la
  virgule (les deux contrôles de `windows.yml` et ceux d'autotools et de meson
  de `build-systems.yml` passent), les jobs Windows de MSYS2 et de Clang pour
  Visual C++ passent ; les jobs macOS universal, Xcode et autotools x86_64,
  relancés une fois puis annulés à la demande du mainteneur, n'ont pas fini sur
  la pull request.
- #341 (PW.5 : les drapeaux de la bibliothèque ne vont plus aux tests, aux
  exemples ni au banc avec configure et meson ; `todo-pw5-flags-library-only`,
  fusionnée à 21 h 54 UTC, `25c69bb`, trois commits). `GAOL_ADD_LIBRARY_FLAG` et
  `GAOL_LIBRARY_CXXFLAGS` et `GAOL_LIBRARY_CFLAGS` (substitués dans
  `gaol/Makefile.am` et `3rd/Makefile.am`) pour `-funroll-loops
  -fomit-frame-pointer -fexpensive-optimizations`, la visibilité cachée et
  `-Wall -Wconversion` ; `gaol_library_cpp_args` et `gaol_library_c_args` pour
  meson ; `-O3` et `NDEBUG` restent pour tous. Lignes de compilation (GCC
  15.2) : la bibliothèque et CORE-MATH gardent les sept drapeaux, les tests, les
  exemples et `bench_gaol` n'ont plus que `-O3 -DNDEBUG` et les drapeaux
  d'intervalles, comme CMake ; l'audit des trois builds s'accorde ; `make check`
  34 tests et 16 exemples, `meson test` 32 réussis. Relecture : le commentaire
  de `meson.build` sur `-falign-functions=64`, corrigé ; le manuel
  (`02_installation.tex`) reprend encore les drapeaux pour tous les builds
  (`TODO.md`, PZ.8).
- #342 (PW.6 : l'audit des trois builds ; `todo-pw6-audit`, fusionnée à 22 h 00
  UTC, `0e6d64e`, un commit). Une sonde C en échec donnait des macros vides,
  égales pour les trois builds : `probe_build.py` ne remplit plus `macros` et
  `compare.py` regarde `error` ; `audit.sh` configure aussi cinq jeux d'options
  (`preserve`, `preserve-no-avx512`, `no-simd`, `no-fma`,
  `no-exceptions-verbose`, `GAOL_AUDIT_VARIANTS` en change la liste) et les
  trois actions `buildsystems-agree*` donnent à `compare.py --check` les
  `audit*.json` ; `.github/audit/test_compare.py` (sept cas, lancé par
  `buildsystems-agree`, dans `EXTRA_DIST`). Dents : avec le `compare.py` de
  `dev` le cas « sondes C de trois builds en échec, macros vides » rend 0 ; avec
  un compilateur de remplacement qui refuse `probe.c`, l'audit de `dev` donne 0
  et celui de la branche 1. Les six configurations s'accordent avec GCC 15.2 (41
  s en tout) et en conteneur i386 (GCC 14.2).
- #343 (PW.7 : les délais ; `todo-pw7-test-timeouts`, fusionnée à 22 h 03 UTC,
  `7dac456`, quatre commits). `make check` de configure donne 300 s à chaque
  test (`LOG_COMPILER`, `SH_LOG_COMPILER` pour `refused_options.sh`,
  `GAOL_TEST_TIMEOUT`, `timeout` ou `gtimeout` cherché par `configure`), les
  exemples de meson 300 s (30 avant) ; les actions autotools de macOS installent
  coreutils pour avoir `gtimeout` (3.42). Dents : un `arithmetic` bloqué échoue
  en 5 s avec `GAOL_TEST_TIMEOUT=5` et tourne encore à 20 s avec le
  `Makefile.am` de `dev` ; `meson introspect` donne 300 pour les exemples ;
  `make check` 34 tests et 16 exemples. Relecture : `refused_options.sh`
  contournait la limite, corrigé.
- #344 (PW.8 : `-mno-daz-ftz` avec Clang ; `todo-pw8-clang-no-daz-ftz`,
  fusionnée à 22 h 08 UTC, `7a6327b`, trois commits). `gaol::gaol` donne
  l'option à un programme compilé par Clang 20 ou plus (pas AppleClang, pas sur
  Windows), quel que soit le compilateur qui a construit GAOL. Un GAOL construit
  par GCC 15.2 et installé : `clang++-21` et `clang++-20` reçoivent l'option
  après la correction, non avant, `clang++-18` ne la reçoit pas, et
  `crtfastmath.o` est dans l'édition de liens d'un programme `-ffast-math` de
  `clang++-21` avant, plus après (`-###` et le symbole `set_fast_math`) ; le
  test `fast_math_link` ne montre pas la différence (les modes sont clairs au
  début de `main()` dans les deux cas, cause non cherchée). Clang 19 n'est pas
  sur la machine : exclu.
- #345 (PW.9 : des restes de petite portée ; `todo-pw9-small-leftovers`,
  fusionnée à 22 h 12 UTC, `aeecd5f`, deux commits). La boucle Rosetta de
  `macos-universal` exige 20 programmes, l'étape de CMake 3.14.7 vérifie le
  `cmake` qui tourne, `release.yml` lit `VERSION.txt` sans le BOM et sans `\v`
  ni `\f` comme les builds, `gaol/stamp-h.in` est retiré (aucun build ne le
  lit), les trois commentaires sur `meson dist` disent qu'il donne les fichiers
  de `git archive` avec un meson récent (le 0.53.2 d'Ubuntu 20.04, essayé en
  conteneur, en donne 720 contre 770 : il garde les notes de `dev` et omet les
  fichiers qui commencent par un point). Les trois archives (`dist` de CMake,
  `make dist`, `meson dist`) ont les fichiers de `git archive HEAD`. Harnais :
  la boucle Rosetta rend 0 avec 0 et 19 programmes pour `dev`, 1 pour la
  branche ; l'étape de CMake 3.14.7 échoue pour une autre version ou une autre
  disposition ; la lecture de `VERSION.txt` rend `5.0.0` pour une marque, des CR
  LF et des `\v\f`. Non fait : `CPACK_GENERATOR "TGZ;DEB"` sans `dpkg` (non
  reproduit, `TODO_AFTER.md` 3) et les étiquettes mobiles des actions (3.42).
- #346 (PW.10 : des commentaires morts ou faux des builds ;
  `todo-pw10-dead-comments`, fusionnée à 22 h 15 UTC, `7c5a09f`, trois commits).
  Les commentaires sur `--enable-optimize`, `enable-arm64`,
  `GAOL_CORE_MATH_LOG`, « Requires automake 1.4 » (avec `AUTOMAKE_OPTIONS =
  1.4`), `doc/coverage.md`, `-msse3` et les 600 s de `numbers` de macOS ; un
  `if(FALSE) endif()` ; la règle `TAGS` ; le bloc `#if
  GAOL_USING_SSE2_INSTRUCTIONS` de `gaol_interval_internal.h` placé avant
  `gaol_config.h`, jamais vrai (les sept sources de `gaol/core/` compilent avec
  `#error` à sa place) ; les générateurs d'`elementary`, d'`extended_precision`
  et de `compoundm1` écrivaient une ligne vide de trop (leur sortie est
  maintenant celle des tables commitées). CMake SSE2 53 tests sur 53 avec `-Wall
  -Wextra -Werror`.
- #347 (PW.11 : un push de registres sur `dev` lance la CI ;
  `todo-pw11-paths-ignore`, fusionnée à 22 h 16 UTC, `91df5a1`, deux commits).
  `paths-ignore` (`TODO*.md`, `process.md`, `STEP.md`, `todo-notes/**`,
  `.claude/**`) sur le push de `build-systems.yml`, `containers.yml`,
  `linux.yml`, `macos.yml` et `windows.yml` ; une branche d'essai
  (`experiment-pw11-paths`, supprimée) a montré, sur GitHub, aucun run pour un
  commit de `TODO.md` seul ou de `todo-notes/README.md` seul, un run pour un
  commit qui change aussi `README.md` ou le workflow.
- #348 (PW.12 et la décision de PW.9 sur les étiquettes ;
  `todo-pw12-lone-jobs-doc`, fusionnée à 22 h 17 UTC, `059e4a6`, un commit).
  Deux puces de `doc/continuous-integration.md` : les deux configurations de
  Meson seules dans leur job le restent, les actions gardent leurs étiquettes
  mobiles sauf `petarpetrovt/setup-sde`.
- #349 (le reste de PW.9, les versions Mach-O de la dylib ;
  `todo-pw9b-macho-doc`, fusionnée à 22 h 18 UTC, `ebf2efd`, un commit). MACarm5
  (Apple M2, macOS 27.0.1, Apple clang 21) a construit la bibliothèque partagée
  avec les trois builds : CMake et meson écrivent 5.0.0 / 5.0.0, configure 6.0.0
  / 6.0.0 (libtool ajoute 1 à `current` sous Darwin, `ltmain.sh` lignes 7404 à
  7415, `-version-number` donne les mêmes valeurs). Décidé : documenter l'écart
  dans `doc/three-builds.md` sans changer aucun build (3.42).

La CI des treize pull requests de la tâche PW. Trois relecteurs sans contexte
(A : #337, #338 et #343 ; B : #341, #344 et #346 ;
C : #339, #340, #342, #345, #347 et #348), 127 000, 138 000 et 183 000 jetons
environ, sans point bloquant et avec huit remarques mineures, toutes corrigées
avant l'ouverture ou notées dans les pull requests (le manuel de #341 ci-dessus,
les `timeout` de Windows et de macOS de #343, qui sont dans `TODO_AFTER.md`).
Aucun run de la CI ne s'est terminé en échec ; la file de GitHub (68 runs sur 70
en attente vingt minutes après l'ouverture) n'en a laissé finir qu'une partie,
et le mainteneur a demandé d'annuler les runs de #347 et de #348
(documentation), puis ceux de #337 à #344 fusionnées, puis tous ceux des pull
requests fusionnées sauf les runs du dernier merge de `dev`, `ebf2efd` : 10, 26
et 23 runs annulés en trois fois ; la CI de `ebf2efd` était en file ou en cours
au moment de ces registres. Pour les runs de #337, #338, #339 et #341, quatre ou
cinq workflows sur cinq à sept avaient fini au vert.

- #356 (PY.1, la règle du chemin AVX-512 de `doc/building.md` ;
  `todo-py1-avx512-measured`, vers `dev`, ouverte le 15 novembre à 8 h 33 UTC,
  un commit, un fichier) : fusionnée à 13 h 31 UTC (`d5fd990`, tête `6ef1655`).
  `doc/building.md` disait la règle mesurée sur l'i7-1185G7, dont les unités
  AVX-512 sont de demi-largeur, « and no other was measured », quand
  `doc/simd.md` publie depuis le 12 novembre le Xeon de machine virtuelle : 3,9
  et 4,2 fois plus vite avec `GAOL_PRESERVE_ROUNDING`, 37 et 45 % de temps en
  plus sans (les rapports 0,73 et 0,69, contre 0,83 sur l'i7). La phrase donne
  les deux processeurs, sans chiffre nouveau ; le manuel a la même phrase
  (PZ.1).
- #357 (PY.2, `doc/math-libraries.md` ; `todo-py2-math-libraries`, deux commits,
  deux fichiers) : fusionnée à 13 h 32 UTC (`4d88c1b`, tête `c95671d`). Quatre
  textes faux : « this is what GAOL does » (déplacer d'un double les valeurs de
  mathlib) est ce que faisait GAOL 4, non v5 (`doc/accuracy.md`) ; le `sin` de
  GAOL 4 était `cos(x - [π/2])`, non CRlibm ; les options de mathlib et de
  CRlibm ne sont pas « refusées » par les trois builds (essayé : configure et
  CMake avertissent et continuent, meson refuse l'option inconnue, ce que dit
  aussi `doc/building.md`) ; le `log` de GAOL V5.0.0 est 2,6 fois plus rapide
  que celui de GAOL 4.2.3 (20,0 ns contre 51,2), non 2,2.
- #358 (PY.3, les nombres de `doc/tests.md` ; `todo-py3-tests-md`, deux commits,
  deux fichiers) : fusionnée à 18 h 00 UTC (`d09eec3`, tête `ce9ce20`).
  Recomptés sur `dev` : 67 vérifications et quatorze groupes pour les opérandes
  vides de `rounding_direction` (48 + 14 + 5), 97 opérations avec un mode de
  vidage (`flush_operations[]`), 2 071 cas d'`atan2_rel`, dont 1 338 avec points
  (`tests/atan2_rel_values.py`, aussi dans `doc/accuracy.md`) et 44
  vérifications pour `static_initialization` (les 25 échecs sur 45 sont la
  mesure du jour de la correction, non remesurée). Le manuel garde les anciens
  nombres (PZ.2). Un job de sa CI, « macOS 15 universal (arm64 and x86_64),
  autotools and meson », étape meson, tranche x86_64 sous Rosetta, a échoué sur
  `arithmetic` (`pow(x, [2])` : x = [0x1.1b57d9687ef1p+162], direction
  « downward », modes de vidage 64, référence vide ; 1 contrôle sur 7 365 351)
  et est passé à la relance, sur une pull request qui ne change que deux
  documents : le deuxième exemplaire de l'échec de `TODO_AFTER.md` 4.8, d'où
  #373.
- #359 (PY.4, `doc/using.md` ; `todo-py4-using-md`, un commit, un fichier) :
  fusionnée à 17 h 59 UTC (`71b69d5`, tête `8331821`). `0x8000u >> s` ne compile
  pas (`overlapping_state` est une `enum class` : `static_cast<unsigned>(s)`) et
  `disjointMask` n'est que le nom de la note de la norme ; les bornes de
  `pow(interval(1 + 0x1p-30), 1LL << 33)` sont `0x1.749ea7bd26dc6p+11` et
  `0x1.749ea7bd26dc7p+11` (`interval::precision(17)` : `[2980.9579759367943,
  2980.9579759367949]`) ; l'exemple sous denormals-are-zero devient `<0x1p-1070,
  0x1p-1071>` (1e-310 n'est pas un double) ; « x86 » devient « x86-64 » pour le
  test par addition (le x86 32 bits lit les deux registres) ; une phrase dit le
  piège de `x > +oo`, `x >= +oo`, `x < -oo` et `x <= NaN`, vrais pour tout x
  (dix comparaisons essayées).
- #360 (PY.5, `doc/simd.md` et `doc/accuracy.md` ; `todo-py5-simd-accuracy`,
  deux commits, deux fichiers) : fusionnée à 18 h 01 UTC (`5265903`, tête
  `1d1a4ed`). `sqrt` en SSE2 : 7,35 ns, et 4,36 avec le chemin AVX-512 et le
  sens préservé (le tableau de `doc/compare/performance.md`), non 6,3 et 3,75 ;
  le chemin AVX-512 n'est identique à SSE2 bit à bit que sous la réserve du
  signe d'un zéro de `x * d` ; `operator<<` prend les chiffres de
  `interval::precision()`, et seulement les drapeaux du flux. Le manuel garde
  les 6,3 ns (PZ.9).
- #361 (PY.6, « CMake 3.14 or later » et `cmake --install` ;
  `todo-py6-install-cmake`, deux commits, quatre fichiers) : fusionnée à 18 h 03
  UTC (`291b8a1`, tête `cd1cb38`). `cmake --install` date de CMake 3.15, quand
  le projet accepte la 3.14 : `INSTALL`, `README.md` et `doc/building.md` disent
  la commande avec la 3.15 et `cmake --build build --config Release --target
  install` pour la 3.14, comme le job `cmake-3-14` de `linux.yml`. Dans
  `doc/three-builds.md`, la ligne de Cygwin du tableau des refus avait trois
  cellules dans un tableau à deux colonnes (GitHub n'affiche pas la troisième),
  et « the last four » devient « the last five ». Le manuel : PZ.9.
- #362 (PY.7, les textes de la CI et des outils ; `todo-py7-ci-tools-docs`, cinq
  commits, sept fichiers) : fusionnée à 18 h 04 UTC (`731e841`, tête `5ea4d8c`).
  Les conteneurs de Linux lisent `c++ -dumpmachine`, non `uname -m` ;
  `control-register-performance` compare, sur arm64, les intervalles NEON aux
  intervalles FPU ; `doc/tools.md` : six `*_values.py` et quatre scripts
  décrits, `check-gcc-windows-fma.sh` exige aussi des `vfmadd` ; `sde-tests.sh`
  et une action de Windows ne disent plus que les runners n'ont pas AVX-512 (ils
  l'ont ou non selon la machine) ; `tests/tools/pow/README.md` : 106 mutants (la
  liste entière lancée : 511 s avec quatre processus, 58 tués, 18 « expected to
  survive », 30 d'autres familles) ; `tests/tools/arith/README.md` : 29 bornes ;
  `doc/compare/code/README.md` : `results.csv` est du 12 novembre, à `2b5e4f9`,
  et `run_all.sh` lance aussi `run_lines.sh`.
- #363 (PY.8, `doc/compare/` ; `todo-py8-compare-docs`, cinq commits, six
  fichiers) : fusionnée à 18 h 08 UTC (`c0bcdba`, tête `0afe3dc`).
  `special_cases.md` : deux cas sans résultat d'IEEE 1788 (019 et 206), Boost
  « 20 to 34 % » (glibc 2.43), la liste des opérations absentes de PROFIL/BIAS
  recomptée sur les cellules `n/a` (65 cas, six de l'ancienne liste donnaient un
  résultat), « without 0 », et le cas 082, `0 * [1, +oo]`, qui vaut `[-0]` pour
  GAOL (programmes relancés : 580 cellules, deux différences, celles-là) ;
  `performance.md` : GAOL est le plus rapide sur la racine carrée (4,36 contre
  4,48 ns) et la v5 continue la 4.2.2 ; `itf1788.md` : la suite relancée au
  commit de `dev` (9 542 cas, 7 415 réussis, 22 échecs, tableaux identiques),
  seul le commit de la phrase change ; trois commentaires de
  `doc/compare/code/`. Les autres bibliothèques de `special_cases.md` ne sont
  pas relancées.
- #364 (PY.9, les exemples ; `todo-py9-examples`, quatre commits, trois
  fichiers) : fusionnée à 21 h 05 UTC (`ad0e8df`, tête `8a15b7a`).
  `examples/examples.md` : `gaol_ieee1788::mulRevToPair` existe (aussi dans le
  commentaire de l'exemple 05), `pow(x, 2L)` et `pow(x, size_t)` compilent
  (essai), autotools et meson construisent les 16 exemples, la revue d'origine
  présentait comme actuels des `using` globaux, 25 macros et « 0 converts to
  interval » (dit corrigé) ; `examples/tutorial.md` : la boucle de Newton
  coupait X deux fois quand un morceau vaut X (huit intervalles pour `x³ − x`
  sur [−3, 3], quatre avec la boucle corrigée). Un premier commit lisait les
  décimaux des exemples 03, 09 et 12 par `textToInterval` ; sur la demande du
  mainteneur, le dernier (`8a15b7a`) le défait : ces exemples gardent
  `interval(0.99, 1.01)` et les autres (3.43).
- #365 (PY.10, des commentaires du code faux ; `todo-py10-code-comments`, cinq
  commits, 15 fichiers, 60 lignes ajoutées et 50 retirées) : fusionnée à 21 h 12
  UTC (`be5caa2`, tête `57bd6af`). `log10` parmi les fonctions de CORE-MATH qui
  calculent sur l'entier de 128 bits (13, non 12) ; « moved three doubles
  outward » (un double) ; `quotient_up_sat()` et `quotient_dn_sat()` pour `a >
  0` (latent : les appelants écartent 0) ; le carré et la racine de NEON dans
  les `*_kernels.h` ; les trois représentations du vide ; les seuils d'`erfc`,
  26,5433 et 27,2133 (bissection de mpmath à 300 bits) ; « bit for bit » faux
  pour le signe d'un zéro de `x % y` (FPU) ; AVX-512F et SSE4.1 ;
  `0x1.9153d9443ed0bp+51` est la tangente du double sous `M_PI_2` ;
  `-fno-honor-infinities` de Clang seul, comme `-fno-honor-nans` seul, échappe à
  `__FINITE_MATH_ONLY__` (essayé avec Clang 21 :
  `interval::universe().is_entire()` faux, [-oo, 5] vide) ; le Doxygen de
  `gaol_common.h`, `gaol_eval_stack.h` et `gaol_parser.h` (huit avertissements
  de `clang++ -Wdocumentation`, zéro après).
- #366 (PY.11, le code mort et `GAOL_ERROR` ; `todo-py11-dead-code`, six
  commits, 22 fichiers, 247 lignes ajoutées et 370 retirées) : fusionnée à 21 h
  50 UTC (`c575752`, tête `a40879e`). Dans `gaol_interval_sse_impl.h`, trois
  blocs `#if 0` (les anciens algorithmes de `operator*=`), `finite_products` (le
  multiplicateur des produits sans borne infinie d'`operator*=` jusqu'à
  `cf60ef6`, le 17 octobre : plus aucun appel depuis), un `#if 1`, l'ancien
  `inverse()` et un namespace vide, 210 lignes ; le namespace `nearest` de
  `gaol_double_op.h` (32 fonctions jamais appelées) ; la branche sans `<fenv.h>`
  de `gaol_fpu.h`, qui ne pouvait pas compiler (elle incluait `<fenv.h>` là où
  il manque), devient `#error`, et `gaol_fpu_msvc.h` est supprimé (21 en-têtes
  installés au lieu de 22 dans les trois builds) ; `root_of_large_order()` est
  `static`. `GAOL_ERROR` est la macro de v5 et `gaol_ERROR` un alias (3.43), le
  lexer et le parser régénérés (flex 2.6.4, bison 3.8.2), avec un test de
  l'alias (`__LINE__`). Vérifié : CMake SSE2 69 tests sur 69, FPU 66 sur 66,
  Clang 18 65 sur 65, autotools 32 réussis et 2 non lancés, meson 0 échec,
  `headers.sh`.
- #367 (PY.12, des avertissements ; `todo-py12-warnings`, trois commits, 26
  fichiers, 213 lignes ajoutées et 186 retirées) : fusionnée à 21 h 57 UTC
  (`28d6653`, tête `625eb8b`). `-Wshadow` : sept déclarations renommées ;
  `override` sur les 150 fonctions virtuelles de `gaol_expression.h` (120) et de
  `gaol_expr_eval.h` (30), `virtual` gardé ; petits restes : le constructeur de
  `not_an_exception`, `using namespace gaol;` hors de `tests/unit_tests.h`,
  trois `using` de `gaol_init_cleanup.cpp`, les valeurs de `snprintf()` de
  `write_hexa_bound()`. `-Wuseless-cast` n'est pas retenu par le mainteneur
  (3.43, issue #371) : il est repris le 16 novembre (#375 et #376, 3.44).
  Matrice : 69, 66 et 65 tests, GCC 15 et Clang 21 sans avertissement
  `-Wshadow`, `-Wsuggest-override` ni `-Wformat=2`.
- #368 (la suite de PY.12, le format non littéral de `tests/numbers.cpp` ;
  `todo-py12b-numbers-format`, un commit, un fichier) : fusionnée à 21 h 58 UTC
  (`1efa1c4`, tête `744e502`). Deux `#pragma GCC diagnostic` autour de
  `format()` (`__attribute__((format(printf, 1, 0)))` n'ôte pas l'avertissement
  de GCC 15). Essai de GCC 12.2 pour aarch64 sous qemu
  (`todo-notes/gcc12-aarch64/cross-test`) avant et après : `numbers`, 411 816
  vérifications, 0 échec (88 et 97 s), le piège de `process.md` §11 n'est pas
  réveillé.
- #370 (la suite de PY.11, les `using` globaux de `gaol_interval_internal.h` ;
  `todo-py11b-internal-usings`, un commit, deux fichiers) : fusionnée à 21 h 48
  UTC (`89e98cb`, tête `db69b68`). Les cinq `using` (`ostream`, `istream`,
  `sqrt`, `cout`, `endl`) sont retirés, avec six qualifications `std::` dans
  `gaol_interval_io.cpp`, le seul fichier qui s'en servait ; CMake SSE2 69 tests
  sur 69, FPU 66 sur 66, avec `GAOL_PRESERVE_ROUNDING` 69 sur 69, Clang 18 65
  sur 65, et GCC 12.2 pour aarch64 sous qemu (les intervalles NEON).
- #375 (la suite de PY.12, les conversions inutiles de `gaol/` ;
  `todo-py12c-useless-casts-lib`, deux commits, quatre fichiers, 8 lignes) :
  fusionnée le 16 novembre à 7 h 19 UTC (`b345a37`, tête `4c24d75`).
  `static_cast<unsigned int>(_mm_getcsr())` devient `_mm_getcsr()` en six
  endroits (`gaol_fpu.h`, avec la macro `GAOL_RND_ENTER_SSE()`, que GCC ne
  signale qu'avec `GAOL_PRESERVE_ROUNDING`, `gaol_common.cpp` et deux fonctions
  du chemin de Visual C++ de `gaol_fpu_fenv.h`, que la session n'a pas pu
  compiler et que la CI de Windows compile), la conversion de
  `GAOL_RND_FLUSH_BITS` du `static_assert` de `gaol_fpu_fenv.h` et celle de `0u
  - n` de `gaol_expression.h` sont retirées ; `_MM_ROUND_MASK` et
  `_MM_ROUND_UP`, des `int`, gardent la leur. Une conversion n'est retirée que
  si GCC la signale sur chaque cible qui la compile (x86-64 avec GCC 15, avec et
  sans `GAOL_PRESERVE_ROUNDING`, i386 avec GCC 14.2, aarch64 avec GCC 12.2).
  Reste : trois avertissements de `lex.gaol_.c`, généré.
- #376 (la suite de PY.12, les conversions inutiles de `tests/` ;
  `todo-py12d-useless-casts-tests`, deux commits, trois fichiers, 30 lignes) :
  fusionnée à 7 h 21 UTC (`3a696db`, tête `cb168de`). Dix-sept conversions de
  `_mm_getcsr()` de `rounding_direction.cpp`, douze conversions `(native)` de
  `u128.cpp`, et `TEST_TRUE(a)` de `unit_tests.h`, qui passait `bool(a)` à
  `check()` (puis `!!(a)`, que clang-tidy signale avec
  `readability-simplify-boolean-expr`) et passe `(a)`. Gardées exprès : les huit
  `static_cast<std::size_t>(gen() % points.size())` de `core_math.cpp`, utiles
  sous i386, et les conversions que seul GCC pour i386 signale.
- #377 (la suite de PY.12, les boucles de `gaol_interval_pow.cpp` ;
  `todo-py12e-float-loops`, un commit, un fichier, 12 lignes ajoutées et 4
  retirées) : fusionnée à 7 h 23 UTC (`a42d016`, tête `417f5ba`). Les quatre
  `for` à variable `double` de `proved_root_dn_by()` et de `proved_root_up_by()`
  (lignes 776, 787, 817 et 825) deviennent `init ; while (condition) { corps ;
  mise à jour ; }` : la variable est l'état d'une recherche, non un compteur, et
  on ne peut pas la remplacer par des entiers sans changer le calcul (le
  compteur entier est déjà `steps`). Le code objet de `gaol_interval_pow.cpp`
  est identique octet pour octet avant et après en neuf configurations (GCC 15
  en `-O0`, `-O2` et `-O3`, sans SIMD, Clang 18, GCC 14.2 pour i386, GCC 12.2
  pour aarch64, Apple clang 21 pour arm64 et pour x86_64, ces deux derniers
  mesurés par la session MACarm5) ; clang-tidy `cert-flp30-c` : 4
  avertissements, puis aucun.
- #378 (la fin de PY.12, les boucles de `tests/` ;
  `todo-py12f-tests-float-loops`, un commit, six fichiers, 34 lignes ajoutées et
  12 retirées) : fusionnée le 16 novembre à 17 h 45 UTC (`41fa78a`, tête
  `1e13eb3`). Les douze boucles `for` de `tests/` que clang-tidy 21 signale
  (`cert-flp30-c`) : dix à variable de contrôle `double` (`gaol_tests.h`,
  `reverse.cpp`, `elementary.cpp`, `test_ibex_codac.cpp`, `arithmetic.cpp` et
  `core_math.cpp`), réécrites en `init ; while (condition) { corps ; mise à
  jour ; }` (huit parcourent les doubles par `next_double()`, deux avancent de
  `+= 1.0` et de `+= 0.5`, et un indice entier changerait le signe d'un zéro de
  tête), et deux de `reverse.cpp` (`++k, py = std::nextafter(py, inf)` et la
  même avec `px`), dont le `double` est mis à jour en fin de corps. Gardée :
  `for (int k = 0; k <= 17; ++k, p10 *= 10.0)` de `core_math.cpp`, que
  clang-tidy 21 ne signale pas (le compteur est un entier). clang-tidy : 12
  avertissements, puis aucun (aucun non plus dans `tests/tools/` et
  `examples/`) ; GCC 15 SSE2 54 tests sur 54, avec les exemples 70 sur 70, avec
  `GAOL_PRESERVE_ROUNDING` 54 sur 54, FPU 51 sur 51, Clang 18 50 sur 50, i386 54
  sur 54, aarch64 49 sur 49 ; la session MACarm5 : arm64 43 sur 45 et Rosetta 46
  sur 48 (deux sautés), sans avertissement.

La CI des quinze pull requests de PY (#369 comprise) : les cinq workflows
(Linux, Linux containers, Windows, macOS, Autotools and meson) ont fini au vert,
sauf l'échec sous Rosetta de #358 passé à la relance. Les relecteurs sans
contexte : trois pour #356 à #367 (PY.1 à PY.5 : 140 000 jetons, PY.6 à PY.9 :
181 000, PY.10 à PY.12 : 169 000), sans point bloquant, leurs remarques
corrigées avant l'ouverture ; un quatrième pour #368, #369, #370 et #373 (155
000), rien de bloquant, une phrase de #369 corrigée et deux remarques de #373
appliquées. #350 (une suite de PW.6), fusionnée le 15 novembre, n'est pas dans
ces registres ; #351 et #352 (PX.1 et PX.2) sont plus bas.

La CI de #375 à #377 est verte aussi, sans relance : six workflows pour #375 et
pour #377 (Linux, Linux containers, Windows, macOS, Autotools and meson et
Performance), cinq pour #376. Le cinquième relecteur sans contexte, un
sous-agent pour les trois branches (166 000 jetons), sans point bloquant : trois
conversions de `_mm_getcsr()` de plus (la macro `GAOL_RND_ENTER_SSE()` et deux
fonctions du chemin de Visual C++) et le `!!(a)` de `TEST_TRUE`, corrigés dans
les seconds commits de #375 et de #376 ; les boucles à `double` de `tests/`,
qu'il a relevées, sont laissées (3.44). Mesuré avec l'arbre des trois branches :
GCC 15 SSE2 70 tests sur 70, avec `GAOL_PRESERVE_ROUNDING` 54 sur 54, FPU 51 sur
51, Clang 18 50 sur 50, i386 54 sur 54, aarch64 avec qemu 49 sur 49 ; la session
MACarm5 (Apple M2, Apple clang 21) : arm64 43 sur 43, x86_64 sous Rosetta 46 sur
46, sans avertissement.

La CI de #378 : les cinq workflows verts, sans relance, macOS compris. Le
sixième relecteur sans contexte, un sous-agent (70 000 jetons), sans point
bloquant : il a lu les douze boucles une à une et relevé la treizième (`p10`),
laissée ; le sujet du commit dit donc « signalées par `cert-flp30-c` ».

- #351 (PX.1, `tests/u128.cpp` ; `todo-px1-u128-schoolbook`, vers `dev`, ouverte
  le 15 novembre à 8 h 20 UTC, deux commits, deux fichiers) : fusionnée à 13 h
  27 UTC (`dbc9fed`, tête `a357514`). Sans entier natif de 128 bits (i386,
  armhf, Visual C++), « mul64 is mul of the low halves » comparait
  `gaol_u128_mul64()` à `gaol_u128_mul()`, qui commence par lui, et le «
  schoolbook product » de l'en-tête n'existait pas. `schoolbook()` est le
  produit modulo 2^128 sur des chiffres de 16 bits, sans type de 128 bits ;
  `products()` lui compare `mul64`, `mul` et `imul64` dans les deux chemins, et
  les deux identités circulaires sont retirées. Mutations de la réalisation
  portable de `gaol_u128.h` : la retenue `mid >> 32` retirée (0 échec avec le
  test de `dev`, 141 726 avec la branche), les moitiés échangées (0 et 299 229),
  `mid >> 31` (0 et 230 388). Sur un vrai x86 32 bits (Docker, Debian 13 i386,
  GCC 14.2, sans `__SIZEOF_INT128__`) : 20 400 000 vérifications, 0 échec ; le
  test coûte 0,4 s de plus.
- #352 (PX.2 ; `todo-px2-vacuous-checks`, trois commits, cinq fichiers, ouverte
  à 8 h 21 UTC) : fusionnée à 13 h 29 UTC (`1f901d9`, tête `1c3a721`). Cinq
  vérifications qui ne pouvaient pas échouer : la boucle aléatoire de
  `cancel_minus` sautait tout résultat `entire` (pour les décalages 0 et +1, ses
  100 000 résultats le sont), le résultat est maintenant `entire` exactement
  quand X est strictement moins large que Y, en largeurs exactes (300 000
  vérifications au lieu de 66 708), avec une seconde boucle de largeurs égales
  (X = [p, p + k]·2^e, Y plus large de d = −1, 0 ou +1 : 100 000 cas) ;
  `X.set_contains(X)` de `interval_functions.cpp` teste le point milieu (un
  `.midpoint()` perdu) ; la borne droite de `log([-3, 4])` est comparée aux deux
  doubles qui encadrent ln 4 ; le texte écrit, relu, est dans [3,45 ; 3,46] et
  contient I (`TEST_CONT`) au lieu d'être « non disjoint » ; le contrôle du sens
  d'arrondi de Codac part de `FE_DOWNWARD`. Mutations (0 échec avec `dev`) :
  898, 22 441, 1, 1 et 1 échecs avec la branche.
- #354 (PX.4 ; `todo-px4-dead-code`, quatre commits, sept fichiers, ouverte à 8
  h 21 UTC) : fusionnée à 22 h 05 UTC (`99bbdcb`, tête `e3396c1`). Retirés :
  `expect_within()` d'`elementary.cpp`, jamais instanciée, les deux branches
  identiques de la condition sur `sin`, `cos` et `tan` (`limit` valait 1) et la
  branche `slack > 0.0` d'`expect_kept()` ; les tests vides `test_sin`,
  `test_asin_rel` et `test_sqrt_rel`, comptés comme réussis (« No test because
  it uses cos() » était faux). Corrigés : `!feven(-5.0)`, `!feven(-5.5)`,
  `minimum(-6,-5)` et `maximum(-6,-5)`, écrits deux fois à la place de ces cas
  (`float_functions.cpp`), le libellé de `compoundm1.cpp` (y = [-oo, -1]) et la
  référence de `tanpi` au pôle (le vide, non `[-oo, +oo]` ; 25 points de plus,
  dont les pôles). Les nombres de vérifications d'`elementary` (371 751) et
  d'`other_functions` (2 991 545) sont inchangés ; mutations : 0 ou 1 échec avec
  `dev`, de 1 à 13 avec la branche.
- #355 (PX.5 ; `todo-px5-reference-comments`, deux commits, quatre fichiers,
  commentaires seuls) : fusionnée à 22 h 06 UTC (`67c3be9`, tête `e5ae432`).
  Quatre références calculées par GAOL le disent dans leur commentaire et
  nomment les références indépendantes qui existent ailleurs : le plancher de
  x/[pi] de `modulo_k_pi_values()` (`at_doubles()` et
  `trigonometric_intervals()`), `nth_root(x, -q)` de `core_math.cpp`, comparé à
  l'inverse de la racine (`roots_of_tiny_numbers()`, pour x inférieur à
  2^-1020), l'enveloppe des coins de `random_boxes()` de `compoundm1.cpp`
  (`points()` et `boxes()`) et `angle_in()` de `reverse.cpp` (la table de
  `atan2_rel_values.h`). Aucune mutation : aucun comportement ne change.
- #372 (PX.6, que le mainteneur a demandée et que `TODO.md` ne nommait pas ;
  `todo-px6-ieee-basic-example`, sept commits, vingt-cinq fichiers, ouverte à 12
  h 02 UTC) : fusionnée à 22 h 15 UTC (`d9abe7d`, tête `765bc86`, après la
  fusion de `dev` pour deux conflits, `doc/using.md` et `examples/tutorial.md`,
  réglés en gardant les deux côtés). `operator==` et `operator!=` entre
  intervalles sont l'égalité d'ensembles (`set_eq` et `set_neq`, l'`equal`
  d'IEEE 1788-2015 : mêmes bornes, le vide égal au vide, `-0` égal à `+0`), dans
  `gaol_interval_core.h`, repris par des `using` dans `gaol_interval.h` et
  `gaol_ieee1788.h` : le contraire du « pas de `==` » de v5, où ils étaient les
  relations « certainement » de GAOL 4 ; pas de comparaison avec un `double`. Le
  test `tests/interval_ieee_basic.cpp` (194 lignes, 111 vérifications, chacune
  de la forme `CHECK( add(interval(1, 2), interval(3, 4)) == interval(4, 6) )`,
  les bornes inexactes écrites comme les deux doubles qui encadrent) est en tête
  des listes des trois builds (CMake, `Makefile.am` et `Makefile.in` par
  automake 1.18.1, `meson.build`). Corrigés dans la même pull request, à la
  demande du mainteneur : les textes qui disaient « pas de `==` »
  (`doc/using.md`, `doc/tests.md`, `examples/`, le manuel : `03_using`,
  `06_relations`, `14_tests_ci` et `15_migration`, avec deux exemples contrôlés
  par `check_examples.py`, 118 sur 118), `doc/differences.md` et le `ChangeLog`
  (une exception au §7, point 5, de `process.md` : `check_branch` n'échoue que
  sur ces deux fichiers), puis le PDF du manuel, régénéré (391 pages). Migration
  depuis GAOL 4 : un programme qui employait `==` ou `!=` compile et rend
  d'autres résultats (`[3, 4] == [3, 4]` était faux). Le relecteur (166 000
  jetons, les trois premiers commits) a montré que le test laissait passer
  `operator==` rendu `true`, `isEmpty` et `isEntire` rendus `true`, et la borne
  haute arrondie au plus proche : 21 vérifications de plus (8 sur `==` et `!=`,
  2 négatives, 11 sur les arrondis), les mutations rejouées. Eigen (les produits
  de matrices) et `std::complex<interval>` (`std::abs`, `std::sqrt`) compilent
  désormais ; le `std::sqrt` d'une boîte complexe n'est pas un encadrement (dit
  dans `examples/examples.md`).
- #353 (PX.3 ; `todo-px3-tolerances`, neuf commits, vingt-neuf fichiers, ouverte
  à 8 h 21 UTC) : fusionnée le 16 novembre à 7 h 16 UTC (`14f93d3`, tête
  `bb1b93f` ; les neuf commits un à un). `TEST_EQ` accepte une distance de
  Hausdorff de 1e-8 : `TEST_HULL(a, lo, hi)` (`tests/unit_tests.h`) veut un
  encadrement de [lo, hi] à un double près, et `tests/hull_values.py` (dans
  `EXTRA_DIST`, `doc/tools.md`) écrit les 77 instructions de `trigonometric.cpp`
  (45) et de `reverse_mappings.cpp` (32) d'après l'enveloppe exacte (mpmath, 2
  000 bits ; `--check` les vérifie) ; les 13 cas `f_rel(f(I), I)` sont des
  `TEST_SEQ` à I ; `constants.cpp`, `constructor.cpp` et les quotients exacts
  d'`arithmetic_operators.cpp` sont aux doubles exacts, et `TEST_INOUT_EQ`
  disparaît ; la borne droite de [1, 2] / (2^53 + 1), 15^17 et 15^18 (en
  arithmétique exacte, `is_tightest_enclosure`), `pownRev(c, INT_MIN)`, l'unité
  du format général de `numbers.cpp` (`unit_of()` : 10^(e + 1 − p) ; 9,9 écrit «
  9.0 » avec p = 2 passait) et une boucle d'exactitude d'`elementary.cpp`
  (`sqrt` des carrés, f(0) et f(1) : 23 vérifications). Mutations de la
  bibliothèque : 0 échec avec `dev` pour les neuf (`acos` décalé de 5e-9,
  `acos_rel` rétréci, `inverse(10)`, 2/5 arrondi au plus proche, …), de 1 à 9
  avec la branche. Le relecteur (180 000 jetons) a recalculé 75 valeurs de
  `TEST_HULL` (73 identiques, deux écarts de son script) et trouvé un point
  bloquant (`test_atanh` gardait deux `fabs(…) <= 1e-8`), corrigé. Sa CI a
  trouvé le défaut de GCC 12.2 sur aarch64 (3.45) : `-fno-section-anchors` pour
  GCC 12 sur aarch64 dans les trois builds, `0x1p-1074` à la place de
  `denorm_min()` dans les tests, les textes de `doc/using.md`, de
  `doc/three-builds.md` et de `03_using.tex`, et, à la demande du mainteneur,
  `xcodebuild -version | sed -n 1p` dans `release.yml`.

La CI des six pull requests de PX : les cinq workflows (Linux, Linux containers,
Windows, macOS, Autotools and meson) ont fini au vert, sauf, pour #353, le job
`Debian 12 Bookworm arm64`, qui a atteint les 300 s sur `numbers` (3.45), et le
job « macOS … .pkg » de `release.yml`, tombé au hasard une fois (`xcodebuild
-version | head -1` avec `pipefail` : tube cassé, code 134), passé à la relance
puis corrigé ; la CI du dernier commit de #353 (`bb1b93f`) : 85 jobs au vert, 2
sautés, huit workflows sur huit. Les relecteurs sans contexte : un pour #351,
#352, #354 et #355 (160 000 jetons), un pour #353 (180 000) et un pour les trois
premiers commits de #372 (166 000), sans point bloquant sauf pour #353
(corrigé), leurs remarques corrigées avant les fusions. Les runs de CI de #366
et de #372, déjà fusionnées, sont annulés à la demande du mainteneur (11 runs).

- - #379 (le reste de PX.3, que `TODO.md` laissait *à décider* et que le
  mainteneur a demandé : « traite la fin de PX » ; `todo-px3b-test-eq-rest`,
  trois commits, onze fichiers, aucun code de `gaol/`) : fusionnée le 16
  novembre à 20 h 39 UTC (`9e36147`, tête `a0353be`). `TEST_HULL` accepte un
  double de plus à chaque borne, même quand la borne de l'enveloppe est un
  double (le 1 de `cos([10, 14])`, le 1 de `cosh([-3, 5])`) :
  `TEST_HULL_EXACT_LO` et `TEST_HULL_EXACT_HI` (`tests/unit_tests.h`) veulent la
  borne exacte, et `TEST_SEQ` les deux. `tests/hull_values.py` dit, pour chaque
  borne, si elle est un double fini (`pair()`, `bounds()`,
  `with_exact_bounds()`) et, pour les fonctions relationnelles, lit les bornes
  avant arrondi dans `reverse_values.rounded()` (`last_hull`), dont les sorties
  ne changent pas (480 cas aléatoires et les cas écrits, comparés au fichier de
  `dev`). Sur les 77 énoncés de `trigonometric.cpp` et de
  `reverse_mappings.cpp`, 31 ont une borne qui est un double (le point en
  comptait 30) : 12 `TEST_SEQ`, 13 `TEST_HULL_EXACT_LO` et 6
  `TEST_HULL_EXACT_HI`. Les 57 `TEST_EQ` qui restaient : `non_arithmetic.cpp`
  (50, écrits par `hull_values.py` : 19 `TEST_SEQ`, 6 exacts à gauche, 6 à
  droite et 19 `TEST_HULL` ; `exp([-800])` est `[0, denorm_min]`),
  `assignment.cpp` (1, `TEST_SEQ`), `input_output.cpp` (2 : `[-1]` en `TEST_SEQ`
  ; `exp(0)+log(exp(1))+3*cos(pi)` en `TEST_CONT` de -1 et `TEST_SEQ` au calcul
  direct par les opérations de la bibliothèque) et `intervalf.cpp` (4, des
  quotients de doubles copiés d'`arithmetic_operators.cpp` : `TEST_SEQ` aux
  doubles autour du quotient exact, compilés et exécutés avec
  `GAOL_FLOAT_INTERVALS` : 101 vérifications, 0 échec) ; `TEST_EQ`, que plus
  aucun test n'appelle, est retiré de `unit_tests.h` (`TEST_EQ4`, des
  intervalles de flottants, reste : seules des lignes en commentaire de
  `interval2f.cpp` l'emploient). `doc/tests.md` et `doc/tools.md` disent les
  trois macros et les trois fichiers. Mutations de la bibliothèque, six à la
  fois (la borne inférieure 1 de `cosh` un double plus bas, la borne supérieure
  1 de `cos` un double plus haut, la borne supérieure d'`exp` deux doubles plus
  haut, la borne inférieure de `pown` (n ≠ 2), de `sqrt` et de `div_rel` (SSE2)
  un double plus bas) : échecs avec les tests de `dev` puis avec ceux de la
  branche, `trigonometric` 0 et 4, `non_arithmetic` 14 et 38, `reverse_mappings`
  100 et 103, `constants` 2 et 2 (ceux de `dev` sont des `TEST_SEQ` qui
  existaient). Le relecteur (208 000 jetons, les deux premiers commits) a
  recalculé les énoncés avec ses propres scripts : aucun point bloquant, cinq
  remarques mineures, quatre corrigées (la phrase de `doc/tests.md` sur `cos`,
  fausse pour un multiple impair de pi ; la tolérance de 2e-15
  d'`input_output.cpp`, remplacée par le `TEST_SEQ` ; `0x1p-1074` à la place de
  l'écriture de Python ; le commentaire de `TEST_EQ`) et la cinquième, « 30 »
  qui est 31, dite ici et dans `TODO.md`. Le troisième commit (`intervalf.cpp`,
  `TEST_EQ` retiré) n'a pas eu de relecteur. Vérifié : CMake SSE2 (54 tests sur
  54), FPU (51 sur 51), Clang 18 (50 sur 50), le chemin AVX-512 (54 sur 54),
  `-Wall -Wextra -Werror` avec GCC et Clang 18, autotools et meson (33 réussis,
  2 sautés chacun).

La CI de #379 : au commit `719dbc9`, 59 jobs au vert après la relance de deux
jobs, MinGW-w64 15.2 Debug x64 (`choco install mingw` a reçu un 504 de
chocolatey.org) et macOS 26 arm64 avec les sanitizers (« The job was not
acquired by Runner of type hosted »), et au commit `a0353be`, 59 au vert après
la relance de MinGW-w64 15.2 (le même 504) et des deux jobs de macOS 26
universels (le même défaut de runner) : aucun échec n'a eu un test pour cause.

- - #380 (la tâche PZ, PZ.1 à PZ.10 sauf le `ChangeLog` ;
  `manual-pz-review-fixes`, neuf commits, vingt-quatre fichiers, le PDF dans le
  dernier, un commentaire de `gaol_parser.h` et deux de `tests/expressions.cpp`
  pour tout code) : fusionnée le 16 novembre à 22 h 07 UTC par le mainteneur
  (`5c746d7`, tête `9e0d1df`), avant la fin de sa CI. PZ.1 : les chiffres du
  chemin AVX-512 (3,9 à 4,2 fois avec la direction préservée et 37 à 45 % de
  plus sans elle sur le Xeon, que le chapitre 12 mesure, contre 2,9 et 20 % sur
  l'i7 ; le chemin ne coûte pas moins sur des unités pleines) et ceux de FMA
  (`log` 1,6, `cos` 1,4, `sin` 1,4, `exp` 1,1, `pow(x, 3)` 3,1 : ceux du tableau
  du chapitre 2), dans les chapitres 2 et 4 et `doc/using.md`. PZ.2 : sept
  configurations `-Wall -Wextra -Werror` et quatre `GAOL_SSE2_UNALIGNED_STORAGE`
  dans le chapitre 14, `release.yml` et `manual.yml` parmi les exceptions des
  déclencheurs (`doc/continuous-integration.md` aussi), 67 vérifications
  d'opérandes vides, 97 opérations du sens d'arrondi, 2 071 cas d'`atan2_rel`
  dont 1 338 avec points (`atan2_rel_values.py` les compte),
  `static_initialization` à 44 vérifications aujourd'hui et 45 quand il a été
  écrit, et, trouvé en passant, 54 tests avec CMake (GCC 12 ou plus, intervalles
  SSE2 ; 51 avec les FPU, 52 avec la bibliothèque partagée, 50 avec Clang 18) et
  non 47. PZ.3 : les seuils du lecteur écrits comme le lexer les a (10^311 ou
  plus et au-dessous de 10^-331 en décimal, environ 2^1026 et 2^-1081 dans les
  autres bases, sûrement dès 2^1029 et sous 2^-1084 en base 16), et le temps
  linéaire d'un nombre au-delà des doubles dans six passages (chapitres 3, 9 et
  15, `doc/differences.md`). PZ.4 : les bornes de `pow(1 + 2^-30, 2^33)` en
  hexadécimal, les seuils d'`erfc` (26,5433 et 27,2133), `hull` du vide non
  vide, `set_contains(+oo)` contre `isMember`, les deux constructeurs SIMD,
  `operator<<` et `interval::precision()`, `div_rel` et la borne *finie* de K,
  mpmath de 200 à 7 000 bits, la LTO de 1,2 à 1,5 fois, `fabs` et `copysign`, la
  racine carrée de PROFIL/BIAS (4,5 ns, battue par GAOL v5 préservé à 4,4), GCC
  qui a tourné sur le Xeon et les runners arm64, « le double au-dessous » du
  résumé et de l'introduction, la phrase cassée et le coût de la direction
  préservée (0,6 à 2,0 fois) de la conclusion ; le financement du post-doctorat
  de Frédéric Goualard n'est pas changé (décidé le 7 novembre : 3.23). PZ.7 à
  PZ.10 : la LTO acceptée par GAOL avec GCC 15.2 et, avec le chemin SSE2, 12.4,
  13.3 et 14.2 (#325, #333, #336), les options que GCC 12 et après refuse (#330,
  avec les macros de GCC et les quatre tests `refused_*`),
  `-fno-honor-infinities` seul, l'arrêt de `init()` (#331), les nœuds non
  copiables, `expression(const expr_node&)` explicit et `result()` (#332, #335),
  `GAOL_ERROR` (#366), les trois en-têtes que `headers.sh` exclut
  (`gaol_fpu_msvc.h` est retiré), CMake 3.15 pour `cmake --install`, les
  drapeaux de la bibliothèque seule (#341), `-mno-daz-ftz` de Clang 20 et plus
  (#344), les 300 s de `make check` (#343), les versions Mach-O (#349) et la
  racine carrée de SSE2 (7,35 et 4,36 ns). PZ.5 : `doc/differences.md` reprend
  ces corrections de PU à PY en puces (#323, #324, #326 à #335, #341, #343,
  #344, #349, #353, #365 à #367), `interval::midrad` y est `centered_form`,
  `cos([2^60])` n'y est plus d'un double trop large, `check/…` y est dit de GAOL
  4, et « 27 ns plutôt que 37 » y est « plutôt que 38 à 44 avec les intervalles
  FPU » (le tableau du chapitre 2 : 26,5 à 27,7 contre 38,2 à 43,6). PZ.6 : le
  PDF, 393 pages, 0 erreur, sept « Overfull » de moins de 4 points ; les 118
  exemples du manuel donnent leur sortie (`check_examples.py`). Le relecteur
  sans contexte (392 000 jetons, plus que l'estimation de 150 000 à 250 000) a
  vérifié chaque fait ajouté et trouvé deux faits faux, corrigés avant le PDF
  (`expr_eval::result()` ne lève rien : il met l'erreur que `error_occurred()`
  dit, dans trois textes ; `-std=c++11` n'est que celui de la bibliothèque, les
  tests et les exemples étant en C++17) et huit voisins périmés (le chapitre 1,
  le chapitre 14, `doc/accuracy.md`, « Clang 20 et 21 », « above 10^311 », les «
  25 sur 45 » de `differences.md`, « the double below » du chapitre 15, les 54
  tests sans compilateur) ; l'exemple `<1e-310, 1e-309>` du chapitre 4, qui
  n'illustre pas denormals-are-zero (1e-310 n'est pas un double), devient
  `<0x1p-1070, 0x1p-1071>`, refusé avec et sans le mode.

La CI de #380 : à la fusion, la tête `9e0d1df` avait fini au vert pour Manual
(le manuel construit par les trois builds), Linux et Linux containers, et
attendait des runners pour macOS, Windows, Autotools and meson et Performance ;
aucun échec.

- - #381 (le `ChangeLog` de PZ.5, la pull request de synthèse ;
  `synthese-pu-py`, un commit, un fichier) : fusionnée le 16 novembre à 22 h 09
  UTC par le mainteneur (`9a2a88b`, tête `7c37376`), avant la fin de sa CI.
  `check_branch` la refuse (« ledger files... changed ») comme toute branche du
  `ChangeLog`, ce que le texte de la pull request dit. `interval::midrad` y est
  `centered_form` ; l'entrée du manuel de GAOL 4 dit que `make -C manual pdf`,
  la cible `pdf` et `manual.yml` ne construisent que celui de GAOL v5 ;
  `manual/v5/gaol.tex` (quatre entrées) est `manual/v5/chapters` ; les chemins
  d'avant #308 sont ceux d'aujourd'hui (19
  `gaol_interval_{sse,fpu,neon,avx512}.cpp` en `*_impl.h`, et les fonctions de
  `gaol_interval_core.cpp` dans la source de leur domaine) ; les chiffres des
  autres registres s'accordent (35,0 et 23,3 ns pour sept produits FPU ; 27 ns
  plutôt que 38 à 44 ; `max` et `min` de 2,8 à 3,7 fois plus rapides sur x86-64
  d'après 8,5 à 2,3 ns avec GCC et 5,6 à 2,0 avec Clang) ; seize entrées
  nouvelles pour les corrections de PU à PY. Le relecteur de #380 a relu cette
  branche : une entrée disait que `result()` lève `error_occurred()`, corrigée
  avant l'ouverture.

La CI de #381 : à la fusion, la tête `7c37376` avait Linux et Linux containers
en cours, les trois autres workflows en attente ; la CI du commit de fusion
`9a2a88b` (celui de #380, `5c746d7`, a été annulé par la fusion de #381)
tournait au moment des registres.

- - #382 (la tâche PH : les textes de GAOL que les vérifications des
  signalements rendent faux ; `todo-ph-gaol-texts`, quatre commits) : fusionnée
  le 17 novembre à 8 h 31 UTC par le mainteneur (`269c895`, tête `527be4c`), la
  CI de la tête au vert (les six workflows) ; la CI du commit de fusion a été
  annulée par la fusion de #383 (Linux au vert, les quatre autres annulés).
  Trois commentaires de code (`gaol_core_math_port.h` : `fesetexceptflag()` de
  mingw-w64 jusqu'à la 12 ; `gaol_interval_internal.h` : le plantage de
  `nextafter()` de IBEX venait du mot de contrôle x87 de GAOL 4.2.3 ;
  `gaol_interval_core.cpp` : `nextafter()` sous denormals-are-zero, faux dès k =
  1), `3rd/README.md` (la série de huit de #125 sur `018fa97c`, les points 9 et
  10 avec leurs correctifs, les contrôles de `pow` qui passent, glibc a le
  `return` d'`erfc.c`), `doc/compare/itf1788.md` et `tang2021.md`. Code objet :
  50 objets sur 54 identiques avec GCC 15.2 et Clang 18, les 4 autres ne
  diffèrent que par `__FILE__` et deux `__LINE__`. Le relecteur (151 000 jetons)
  a trouvé six points, tous corrigés (3.49).

- - #383 (PJ : la couverture du 17 novembre, le manuel et son PDF, les temps de
  l'x86 ; `manual-pj-coverage`, trois commits) : fusionnée le 17 novembre à 8 h
  48 UTC par le mainteneur (`67f7073`, tête `4fe6e90`), la CI de la tête au
  vert (les six workflows, Manual compris) ; celle du commit de fusion tournait
  au moment des registres. 95,5 % des 6503 lignes de `gaol/` (95,1 % des 6423 le
  12 novembre), 69,2 % des branches, 20 fichiers sur 36 à 100 %, 70 tests sur 70
  (`numbers` 251 s) ; le tableau 14.8 du chapitre 14 et sa phrase, le PDF de 393
  pages. La comparaison A/B de l'x86 (Clang 21, avant `2b5e4f9`, après `dev`) :
  les
  36 lignes de `gaol_performance` et les 10 longues lignes dans la dispersion
  (0,96 à 1,06), les tableaux de l'x86 tiennent (3.49).

- - #384 (`.claude/CLAUDE.md` retiré de `master`, les consignes passant hors du
  dépôt ; `remove-claude-instructions`, un commit, `18ae3fe`, un fichier, 20
  lignes retirées) : vers `master`, fusionnée le 17 novembre à 9 h 42 UTC par
  le mainteneur (`d35b45c`) ; le commit de registres qui suit retire le même
  fichier de `dev`, sans quoi la fusion de `dev` l'aurait remis dans `master`
  (3.50). Sa CI : Linux, Linux containers et Autotools and meson au
  vert, Windows rouge sur Visual Studio 2022 arm64, que le runner
  `windows-11-arm` n'avait plus (3.50). Ajoutée le 3 décembre (VH, 3.77).

- - #385 (hors des points : la classe `expr_visitor` et son en-tête
  `gaol/parser/gaol_expr_visitor.h` supprimés ; `remove-expr-visitor`, trois
  commits) : fusionnée le 17 novembre à 10 h 00 UTC par le mainteneur
  (`a6189a0`, tête `781d858`), avant la fin de sa CI : Linux, Linux containers,
  Windows, Manual et Release au vert sur la tête, Autotools and meson, macOS et
  Performance en cours. Demande du mainteneur (l'option C de 3.51), après la
  question sur les 9 lignes sur 99 de ce fichier que la couverture exécute :
  `expr_eval`, le seul visiteur de GAOL, redéfinissait les 30 `visit()`, et les
  30 corps par défaut de la base (`error = true;`) ne s'exécutaient jamais.
  `expr_node::accept()` et les 30 `accept()` des nœuds prennent un `expr_eval&`
  (déclaré en avant) et sont dans `gaol_expression.cpp` ; `expr_eval` ne
  dérive plus de rien (`error`, `error_occurred()`, `reset()`, plus de
  destructeur virtuel) ; les 30 `using gaol_core::<nœud>` sont dans
  `gaol_expression.h` ; le fichier sort des trois listes d'en-têtes installés
  (`gaol/parser/` en a quatre). `tests/misc.cpp` vérifie les 30 noms de nœuds
  (12 de plus, avec des dents). Validé deux fois (avant et après la relecture) :
  CMake avec GCC et Clang 18 en `-Werror`, intervalles FPU, ASan et UBSan,
  `headers.sh`, autotools, meson et les tests du GAOL installé, tout au vert.
  Le relecteur (144 000 jetons) n'a trouvé aucun défaut de code et six textes
  périmés, corrigés.

- - #386 (hors des points : les expressions sortent de `gaol` et de
  `gaol_ieee1788` ; `internal-expressions`, quatre commits, 31 fichiers, 297
  lignes ajoutées et 604 retirées) : fusionnée le 17 novembre à 12 h 12 UTC par
  le mainteneur (`e30d8bd`, tête `87f862e`), la CI de la tête au vert : Manual,
  Performance, Release, Linux containers, Linux, Windows et macOS à la première
  tentative, Autotools and meson à la deuxième (dans le job « Debian 13 armhf
  and arm64 rounding direction », les trois étapes armhf ont fait `exec format
  error`, le conteneur ne démarrant pas ; relancer ce seul job a suffi, 16 jobs
  sur 16). Demande du mainteneur après #385 : « enlève les `*_node` des
  namespace `gaol` et `gaol_ieee1788`, garde uniquement `textToInterval` ». À la
  question de la session sur la portée, il a choisi la plus large : « Tout cela,
  et ne plus installer les en-têtes ». `gaol_expression.h` ne déclare plus rien
  dans `gaol` ni dans `gaol_ieee1788` (les 30 `using` des nœuds, `expression`,
  `expr_node`, `evaluate_expr`, `evaluate_left_right`, les opérateurs et les
  fonctions sur les expressions, `pow(e, n)` et `pown(e, n)`, 189 lignes) et
  `gaol_expr_eval.h` perd son `using gaol_core::expr_eval` : tout reste dans
  `gaol_core`. `gaol_expression.h`, `gaol_expr_eval.h` et `gaol_eval_stack.h` ne
  sont plus installés par les trois constructions (`GAOL_PARSER_HEADERS`,
  `noinst_HEADERS` de `gaol/Makefile.am` avec son `Makefile.in` régénéré,
  `EXTRA_DIST` de `gaol/meson.build` : ils restent dans les archives),
  `gaol_parser.h` l'est. `headers.sh` et les actions `buildsystems-meson-msvc`
  et `linux-fetch-content` vérifient la liste installée. `tests/misc.cpp`
  vérifie que `gaol` ne nomme plus aucune expression (les 30 nœuds,
  `expression`, `expr_node`, `expr_eval`, `evaluate_expr`,
  `evaluate_left_right`, `eval_stack`, `the_null_expr`, `prec_t`,
  `gaol_pown_exp`, `gaol_pow_exp`), `tests/expressions.cpp` travaille dans
  `gaol_core` et vérifie que `gaol::sin(e)` et `gaol_ieee1788::sin(e)` ne
  compilent pas, `tests.sh` ne construit plus `expressions` (ses en-têtes ne
  sont plus installés). Validé deux fois (avant et après la relecture) : CMake
  avec GCC 15.2 et Clang 18 en `-Wall -Wextra -Werror` (70 et 66 tests),
  intervalles FPU (67), ASan et UBSan (70), `headers.sh`, autotools (16 sur 16),
  meson (33 réussis, 2 ignorés), les tests du GAOL installé, le manuel (zéro
  erreur, 7 lignes « Overfull » avant et après) et `check_examples.py` (118 sur
  118), tout au vert ; onze noms remis dans `gaol` font échouer
  `tests/misc.cpp`. Le relecteur (173 000 jetons, plafond de 60 000 demandé) a
  trouvé un défaut de test (`misc.cpp`, sans l'inclusion de `gaol_expr_eval.h`,
  ne déclarait plus aucune expression : ses contrôles « absent » étaient vides)
  et six textes périmés, corrigés ; `gaol_expression.h` inclut `gaol_ieee1788.h`
  avant ses surcharges pour que l'ordre des inclusions ne compte pas.

- #387 (PJ.8 ; `todo-pj8-configure-clean-traces`, quinze commits, 38 fichiers,
  137 lignes ajoutées et 2 960 retirées) : fusionnée le 17 novembre à 20 h 25
  UTC par le mainteneur (`8a308a7`, tête `dbc5bdb`), la CI de la tête au vert :
  Manual, Release, Linux, Linux containers, Performance, Autotools and meson,
  Windows et macOS, à la première tentative de cette tête (les deux têtes
  précédentes, `79ca6b9` et `f7b54d5`, ont été en partie annulées par les
  pushes qui ont suivi : l'annulation du job « macOS 26 arm64 » a fait échouer
  le résumé du run Performance de `f7b54d5`, sans qu'aucune étape échoue). Le
  point PJ.8 de
  `TODO.md`, étendu par les réponses du mainteneur (3.53) :
  - `configure-clean`, supprimée le 17 novembre, n'est plus nommée : les
    déclencheurs `push` de six workflows passent à `branches: [master, dev]`,
    les commentaires de `.gitattributes` et de `CMakeLists.txt`,
    `doc/continuous-integration.md` et le chapitre 14 du manuel aussi (les
    badges de `README.md` visent `master`, ce que le texte disait faux) ;
  - `todo-notes/` est supprimé (16 fichiers) : `check_branch` et `gcore` vont
    dans `.github/scripts/` (`EXTRA_DIST` de `Makefile.am` et son `Makefile.in`,
    régénéré par automake 1.18.1 : deux lignes, et une section de
    `doc/tools.md`), la recette `gcc12-aarch64/` est dans trois commentaires de
    l'issue #374, le reste (`synthese.md`, `points_w4.py`, `pk/`,
    `HOUSE_RULES.md`) dans l'historique de `dev` au commit `5d07c3a` ;
    `todo-notes/` et `.claude/` sortent des `paths-ignore` des cinq workflows,
    de `.gitattributes` et de la regex de CPack (`.claude` reste dans la liste
    générique des dossiers d'outils de CPack) ;
  - `check_branch` a pour base `origin/dev` et lit les registres dans le
    `.gitattributes` de la base (les fichiers `export-ignore`) au lieu de
    nommer `TODO.md` ; `/.github/corelocks/` est dans `.gitignore` ;
  - les textes qui disaient les notes « seulement dans `dev` » disent « dans
    `dev`, et dans `master` une fois une version fusionnée » :
    `doc/building.md`, le chapitre 2 du manuel, `doc/differences.md` (ligne
    2569) et les commentaires des workflows ; `process.md`, `TODO.md`,
    `TODO_AFTER.md` et `STEP.md` n'envoient plus à `todo-notes/` (demande du
    mainteneur, malgré la règle du §7.5) ; `TODO_DONE.md` n'est pas touché (42
    lignes qui nomment `todo-notes/`, de l'histoire) ;
  - le PDF du manuel est régénéré deux fois (les chapitres 14 et 2) : 389 pages,
    7 lignes « Overfull » comme avant ; le PDF du dépôt en avait 393 parce
    qu'il datait d'avant #385 et #386, qui avaient raccourci le texte du manuel.
  Validé : les trois archives (`cmake --build <build> --target dist`, `make
  dist`, `meson dist --formats gztar`) donnent exactement les 772 fichiers de
  `git archive HEAD` avant et après les derniers commits, `shellcheck` ne dit
  rien des deux scripts, `check_branch` essayé sur un commit de code (OK), un
  commit de registres (`TODO.md`, `TODO_DONE.md` et `process.md` signalés) et la
  branche. Deux relecteurs (sonnet, 69 000 et 87 000 jetons, avec 15 et 18
  appels d'outils au plus demandés) n'ont trouvé aucun point bloquant : leurs
  remarques (la formulation de `TODO_AFTER.md` 1.6, `<fichier>` devenu
  `<chemin>`) sont corrigées ; les trois derniers commits (`.gitignore`,
  `doc/differences.md`, `check_branch` qui lit `.gitattributes`) n'ont pas eu de
  relecteur.

- #388 (PJ.3 ; `manual-pj3-coverage`, deux commits, 3 fichiers dont le PDF,
  10 lignes ajoutées et 8 retirées) : fusionnée le 17 novembre à 21 h 21 UTC
  par le mainteneur (`fc8b9ac`, tête `ef37e8e`), avant la fin de sa CI : au
  moment des registres, Manual, Linux, Linux containers et Windows au vert,
  Autotools and meson en cours et macOS en attente d'un runner (Performance ne
  tourne pas : rien du code, ni de `CMakeLists.txt`, ni des outils de mesure ne
  change). Demande du mainteneur : « Traite PJ.3 ». Le tableau 14.8 du chapitre
  14 du manuel et son texte prennent le rapport de `coverage/` du 17 novembre (4
  exécutions réunies : SSE2, AVX-512 et FPU sur l'i7, NEON sur l'Apple M2) :
  GAOL 7 822 lignes, 7 630 couvertes, 192 non exécutées, 97,5 % (6 503, 6 213,
  290 et 95,5 % avant), CORE-MATH 8 172, 6 741, 1 431 et 82,5 %, 70,1 % des
  branches de GAOL prises dans les deux sens (69,2 % avant), les trois fichiers
  les moins couverts `gaol_expr_eval.h` (88,2 %), `gaol_interval_avx512_impl.h`
  (93,2 %) et `gaol_expression.cpp` (94,5 %), 25 fichiers sur 42 à 100 % (20 sur
  36) ; « the largest file » est retiré de la phrase sur `gaol_compoundm1.h` (le
  plus gros fichier est `gaol_expression.cpp`, 860 lignes comptées) ;
  `doc/differences.md` (ligne 89) dit 97,5 % au lieu de 95 % ; le PDF est
  régénéré (389 pages, 0 erreur, les 7 « Overfull » de `dev`, seul le paragraphe
  de la couverture change dans le texte du PDF). Un script compare chaque
  chiffre du manuel à `coverage/README.md` ; pas de relecteur indépendant (un
  tableau et trois phrases). `check_branch` en règle.

- #390 (PJ.3 ; `dev` dans `master`, tête `c38417e`, 2 338 commits, 980 fichiers,
  282 287 lignes ajoutées et 142 839 retirées) : ouverte par la session le 17
  novembre sur la demande du mainteneur (« ouvre la PR dev -> master » : le
  texte et le titre étaient prêts, 3.54, et les registres disaient que le
  mainteneur l'ouvrait lui-même, 3.36), fusionnée par lui à 22 h 20 UTC
  (`313ef2d`, l'arbre de `master` est celui de `dev`, `77b9f27`), avant la fin
  de sa CI : au moment des registres, Manual, Release et Linux verts, Windows,
  Linux containers et Autotools and meson en cours, macOS en attente d'un
  runner ; Performance a 19 jobs rouges, tous à l'étape « Build both, and
  measure them in turn » avec « No rule to make target 'gaol_performance' » : le
  workflow construit la base de la pull request, ici `master`, GAOL 4.3.2, qui
  n'a pas cette cible, et comparer GAOL 4.3.2 à GAOL v5 n'aurait pas de sens ;
  la règle qui protège `master` (« master verif ») n'exige qu'une pull request
  (ni contrôle d'état, ni suppression, ni push qui ne soit pas une avance
  rapide). La CI du commit de fusion sur `master`, six workflows (Performance ne
  tourne pas sur un push), tournait au moment des registres. Le texte de la
  pull request (3 412 caractères) dit ce que `master` reçoit, ce qui est
  vérifié, l'explication de Performance et les questions ouvertes.
- #391 (PJ.3 ; les registres de la version, de `dev` dans `master`) : ouverte
  par la session le 17 novembre sur la demande du mainteneur (« fait la modif
  des registres sur master également avant de poser l'étiquette »), avec trois
  fichiers de notes (`TODO.md`, `TODO_DONE.md`, `process.md`) et aucun fichier
  du code, des tests, de la documentation ni du manuel ; le 18 novembre, sur sa
  demande (« met à jours les registre comme si PJ est fini directement dans la
  PR #391 »), un commit de plus (7.58) y dit la tâche PJ faite. Fusionnée par le
  mainteneur le 19 novembre à 16 h 11 UTC (`a3428f2`, 54 commits, 74 fichiers :
  avec #392, #395, #393 et #396 elle porte leur code, leurs tests et leurs
  textes, le PDF du manuel de 395 pages et la couverture refaite, 7.61 et
  7.62) ; la CI de sa tête (`56201f1`) est verte, les sept workflows, et celle
  de `master` à `a3428f2` aussi, six workflows et 61 contrôles. L'étiquette
  n'est pas posée sur ce commit : #398 (3.60).

- #392 (hors des points : GAOL appelle son propre `round()` et l'instruction FMA
  là où le `fma()` et le `round()` de la bibliothèque sont ceux de mingw-w64 ;
  `mingw-round`, douze commits, 27 fichiers, 858 lignes ajoutées et 199
  retirées) : fusionnée le 18 novembre à 11 h 56 UTC par le mainteneur
  (`cb2474b`, tête `af4bb06`), la CI de la tête au vert : les sept workflows
  (Linux, Linux containers, Windows, macOS, Autotools and meson, Performance,
  Release) à la première tentative, sauf un job de macOS (« macOS 15 arm64 »)
  qui n'a pas eu de runner (« The job was not acquired by Runner of type hosted
  even after multiple attempts ») et a passé à la relance ; à la tête d'avant
  (`039acc9`), cinq jobs (quatre de MinGW-w64 de Windows et celui de Visual C++
  de Release) avaient échoué à l'installation de Chocolatey (503 et 504 de
  `community.chocolatey.org`) et ont passé à la relance (`rerun-failed-jobs`).
  Demande du mainteneur, après l'explication du défaut de mingw-w64 11 (3.58) :
  « fait une PR avec la proposition de contournement de round() », puis « ce
  contournement ne doit être fait que pour les versions de mingw-w64 qui posent
  problème », « ajoute des tests avec `__builtin_round` » dans
  `tests/core_math.cpp` et « fait en sorte que le correctif ne soit activé que
  sur les versions de mingw-w64 qui posent problème (...) toutes les versions
  d'avant 12 (il me semble, vérifie) ». Le contournement :
  `gaol/math/gaol_round.h` (nouveau, non installé), `gaol_round(x)`, le plus
  proche entier, les demi-valeurs en s'éloignant de zéro, lu dans les bits ;
  `GAOL_MINGW_OWN_MATH`, défini une fois dans `gaol/gaol_mingw_own_math.h`
  (nouveau, **installé**, en C : `gaol_config.h` l'inclut, et
  `gaol_core_math_port.h` pour les sources C de CORE-MATH), vaut 1 pour
  mingw-w64 avant la version 12 et, de la 12 à la suite, sans `_UCRT` ; là
  seulement, `round_ties_to_away()` n'est plus en ligne (`extern GAOL_PUBLIC`,
  définie dans `gaol_interval_core.cpp` avec `gaol_round()`, comme
  `round_ties_to_even()`) et `__builtin_round(x)` devient `gaol_round(x)` pour
  les sources de CORE-MATH ; `gaol_config.h` n'y refuse plus que le build sans
  `-mfma` (x86-64 ; x86 32 bits avant la version 11, ou 12 et plus liée à
  `msvcrt.dll` ; ARM inchangé, refusé, non testé) et le `fma()` est
  l'instruction, avec le `-mfma` que `GAOL_FMA` donne à GCC et à Clang pour
  Windows. Les tests : `gaol_round()` sur 41 valeurs dans les quatre sens, un
  NaN et 674 675 comparaisons bit à bit avec une référence sans `round()`
  (`reference_round_away()` de `tests/gaol_tests.h`, que `elementary` utilise
  aussi), les lignes du port pour `__builtin_round()` reprises dans
  `core_math.cpp` avec le test de `pow.c` (71 996 vérifications) ; les dents :
  `>=` changé en `>`, le code de `math/round.c` de mingw-w64 à la place de
  `bound_round()` et de `__builtin_round()` (les tests échouent à
  ±0x1.fffffffffffffp-2), et la construction forcée à 1 sur Linux (70 tests). La
  CI : `w5` (MinGW-w64 11.2 x64 et x86, 12.2 x64 et x86), `w6` (13.2 x64, x86,
  et x86 sans FMA) et `w3` (MSYS2 MINGW64 avec GCC et Clang) construisent et
  testent ces toolchains, que `windows.yml` ne faisait que refuser, et vérifient
  le refus sans FMA (13.2 x64, 11.2 x86, MINGW64 GCC, MINGW32).
  `doc/differences.md` et le `ChangeLog`, corrigés dans la branche sur la
  décision du mainteneur (3.58). Validé : CMake avec GCC 15.2 et Clang 18 en
  `-Wall -Wextra -Werror` (70, 67 et 66 tests), `headers.sh`, autotools (33
  tests, 16 exemples, `make distclean`), meson (33), les listes d'en-têtes
  installés des trois builds identiques. Le relecteur (190 000 jetons, 25
  appels) n'a trouvé aucun défaut de correction dans `gaol_round.h` et huit
  points de texte, de test ou de CI, dont sept corrigés : `gaol_round.h` inclus
  seulement où il sert (C4505 de Visual C++), `roundeven_finite()` de quinze
  sources qui appelle aussi `__builtin_round()`, deux commentaires faux sur les
  refus de la CI, le texte du refus d'ARM, un « sous-normal » qui n'en était
  pas, les délais de `w3` à 340 minutes, les registres devenus faux et la copie
  du prédicat (3.58) ; le huitième, la comparaison par `==` de `elementary`, qui
  ne voit pas le signe d'un zéro au niveau des intervalles, n'est pas retenu.

- #393 (hors des points : `gaol_fma()`, le `fma()` calculé avec des entiers
  pour les mingw-w64 avant 12 et Cygwin sans FMA ; `mingw-soft-fma`, 27 commits,
  59 fichiers, 6 242 lignes ajoutées et 497 retirées) : fusionnée le 19 novembre
  à 9 h 58 UTC par le mainteneur (`53db490`, tête `cede00b`), la CI de la tête au
  vert : les sept workflows (Linux 10 jobs, Linux containers 8, Windows 18,
  macOS 8, Autotools and meson 16, Performance 22, Release 3 dont 2 sautés),
  `mergeable_state` clean ; celle de `e1884192` de même, et celle de `7e7abb1`,
  de `c3f47a6` et de `90904b9` avant elle (le job « macOS 26, Xcode universal and
  arm64 » de `90904b9` a été annulé sans runner à la première tentative, et a
  passé à la relance). Ouverte le 18 novembre sur une demande explicite du
  mainteneur dans la session « mingw FMA » (« fait une PR avec la proposition de
  contournement avec un FMA logiciel, part de mingw-round »), basée sur
  `mingw-round` puis reportée sur `dev` à la fusion de #392. Ce qu'elle fait :
  `gaol/math/gaol_fma.h` (nouveau, non installé, en C), `gaol_fma_directed()`
  (`a*b + c` arrondi une fois dans le sens donné, avec des entiers, produit exact
  sur 106 bits, deux moitiés de 64 bits et non `gaol_u128`) et `gaol_fma()` (le
  sens courant) ; `GAOL_SOFT_FMA` (`gaol_config.h`) vaut 1 là où le `fma()` de la
  bibliothèque est faux (`GAOL_MINGW_OWN_MATH` ou Cygwin) et où la construction
  n'a pas l'instruction (x86), ou avec `-DGAOL_FMA_SOFTWARE=ON`
  (`GAOL_FMA_FORCE_SOFTWARE=1`) ; les `#error` de #392 qui refusaient ces
  toolchains sans `-mfma` sont retirés ; `check-no-fma-call.sh` ; le CI construit
  et teste MinGW-w64 11.2 à 13.2, MSYS2 MINGW64 et MINGW32 et Cygwin sans FMA, et
  deux configurations de Linux avec `gaol_fma()` forcé. mingw-w64 pour ARM 64 bits
  avant la version 12 est accepté (llvm-mingw 20230320, le job `w17` de
  `windows.yml`, `check-arm64-fma.sh`, le `fma()` de la bibliothèque appelé comme
  une fonction contre les 1 384 triplets exacts) ; restent refusés l'ARM 32 bits et
  l'ARM 64 bits de mingw-w64 12 ou plus lié à `msvcrt.dll`, dont le refus est
  testé avec les macros d'une telle toolchain définies à la main sur x86
  (`refused_mingw_arm32`, `refused_mingw_arm64_msvcrt`, `tests/refused_mingw_arm.cpp`),
  ce qui vérifie sa logique et non une vraie toolchain pour ARM (texte corrigé
  dans `e1884192`). Le défaut de GCC 14.2, 15.3 et 16.2 pour i386 (`_BitInt(128)`
  mal compilé avec `-ftree-coalesce-vars`, issue #394) : `gaol_u128.h` prend les
  deux moitiés pour x86 32 bits avec GCC, `tests/u128_select.c` (en C) le
  vérifie, deux configurations i386 de `containers.yml` (Debian 13, GCC 14.2 ;
  forky, GCC 15). Le 19 novembre, sur la demande du mainteneur (3.59) :
  `gaol_fma_upward()`, que GAOL appelle (la macro `__builtin_fma` de CORE-MATH et
  `fma_once()`), suppose le sens vers le haut et ne lit pas MXCSR (assertion en
  debug), avec trois chemins rapides sur x86-64 avec `unsigned __int128` (l'erreur
  d'un produit, `c` loin au-dessus du produit, `c` de la taille du produit ou en
  dessous jusqu'à 73 binades) ; `gaol_fma(a, b, c)` exporté dans `gaol` et
  `gaol_ieee1788` (l'instruction si le code l'a, sinon `fma_exact()` de la
  bibliothèque) ; l'exemple 13 l'utilise ; une vingtaine d'endroits de
  `tests/core_math.cpp` et un de `tests/extended_precision.cpp` qui appelaient
  CORE-MATH dans un autre sens ne tournent plus, ou comparent la borne inférieure
  à la valeur arrondie vers le haut, là où `GAOL_SOFT_FMA` vaut 1. Les tests :
  1 384 triplets exacts dans les quatre sens, 900 000 triplets de six sortes
  contre le chemin général et l'instruction, 40 000 triplets pour `gaol_fma()`
  exporté ; les dents : onze mutations du premier jet, puis, sur le test du dépôt,
  cinq des sept mutants des deux premiers chemins tués (les deux autres sont
  équivalents) et les sept du troisième ; hors du dépôt, 360 millions de
  comparaisons avec l'instruction. Le coût (i7-1185G7, GCC 15, `-O3`, ns par
  opération d'intervalle) : `tan` 484 -> 253 ns (instruction 29, GAOL 4 77),
  `log` 278 -> 169 (29 ; 66), `pow(x, 3)` 76 -> 37 (11 ; 10,5) ; le tableau de
  toutes les opérations, avec GAOL 4, est dans `doc/differences.md`. Relue par un
  sous-agent sans contexte (`ff3bfa5`, 340 millions de triplets comparés à
  l'instruction) : deux défauts bloquants corrigés (`gaol_fma.h` inclus sans
  condition dans `gaol_interval_internal.h`, C4505 de Visual C++ ; les tests
  construits contre un GAOL installé qui incluaient un en-tête non installé),
  des tests sans dents, des textes. Autres corrections de la CI : C4459 de Visual
  Studio (un `inf` local), l'archive de `make dist` (deux fichiers de
  `.github`), `<limits.h>` avant les macros simulées (macOS x86_64).
  `doc/differences.md` et le `ChangeLog` corrigés dans la branche, sur la
  décision du mainteneur (3.58 et 3.59).
- #395 (hors des points : `performance.yml` pour les seules pull requests vers
  `dev` ; `performance-dev-only`, 1 commit, 2 fichiers,
  `.github/workflows/performance.yml` et `doc/continuous-integration.md`, 16
  lignes ajoutées et 7 retirées) : fusionnée le 18 novembre à 14 h 48 UTC par le
  mainteneur (`c365e68`, tête `3e42dc7`) ; ouverte à 14 h 08 UTC, sur sa
  décision (« restreint performance.yml au PR vers dev »). Performance a
  `branches: [dev]` sous `pull_request` : il ne mesure plus la pull request de
  `dev` vers `master`, dont les changements sont mesurés un par un par les pull
  requests vers `dev` (sur #391, dont la tête est `dev`, il lançait 22 jobs à
  chaque push sur `dev`). La CI de sa tête au vert, sauf un job de macOS annulé
  (« macOS 26 universal, CMake and meson, and Rosetta »). Elle est dans `dev`
  avant #393, donc dans `master` par #391 (3.57).
- #396 (hors des points : les sources du manuel pour #392 et #393 ;
  `manual-fma-393`, 1 commit, 4 fichiers : `02_installation.tex`,
  `04_rounding.tex`, `14_tests_ci.tex` et `15_migration.tex`) : fusionnée le 19
  novembre à 11 h 25 UTC par le mainteneur (`a30f7dd`, tête `3b5cd4d`) ; ouverte
  à 10 h 52 UTC, sur sa réponse « corriger les sources .tex maintenant » à la
  question de la session. Le manuel disait encore l'état d'avant #392 : les
  mingw-w64 dont le `fma()` est faux et Cygwin sans FMA refusés, le refus pour ARM
  « non testé ». Elle les aligne sur `doc/three-builds.md`,
  `continuous-integration.md`, `tests.md` et `differences.md` : les refus réduits
  aux mingw-w64 pour ARM 32 bits et pour ARM 64 bits lié à `msvcrt.dll` (testés
  par des macros simulées sur x86, non par une vraie toolchain), `gaol_round()`,
  `gaol_fma()` et ses chemins rapides, `gaol::gaol_fma`, le tableau du coût contre
  GAOL 4 (chapitre 15), la ligne `GAOL_FMA_SOFTWARE`, les jobs de la CI, les
  scripts `check-no-fma-call.sh` et `check-arm64-fma.sh`. Le manuel compile
  (pdflatex, bibtex, makeindex) sans erreur ni référence indéfinie ; le PDF n'y
  est pas, il est refait après la fusion (7.61).

- #397 (hors des points : les paquets de la Release ; `release-fma-packages`,
  vers `master`, sans passer par `dev`, sur la demande du mainteneur, 3.60) :
  `.github/workflows/release.yml`, `ChangeLog`, `doc/building.md` et les
  registres ; ni le code, ni les tests, ni le manuel (il n'a pas de texte sur
  les paquets de la Release : ni sources ni PDF changés). Le `.deb` et le `.exe`
  sont construits sans `-DGAOL_FMA=OFF` : `-mfma` et `/arch:AVX2`, que la ligne
  « Fused multiply-add flags » du journal de configure doit montrer, sans quoi
  une étape échoue (la bibliothèque du `.deb` est la même, octet pour octet, que
  celle de #391 construite avec `-DGAOL_FMA=OFF` : le GCC du runner vise
  x86-64-v3, 3.60) ; le `.pkg` prend `-DCMAKE_OSX_DEPLOYMENT_TARGET=15.0`, et
  une étape lit les `minos` des objets de `libgaol.a` (`otool -l`), qui doivent
  tous valoir 15.0. Fusionnée par le mainteneur le 19 novembre à 20 h 22 UTC
  (`f4b691d`, tête `54dc207`), la CI de sa tête au vert ; l'étiquette n'est pas
  posée sur ce commit : #398 (3.60).

- #398 (hors des points : les textes du `.deb` de la Release ;
  `release-fma-texts`, vers `master`, sur la réponse « Corriger d'abord (#398) »
  du mainteneur, 3.60) : un commit de correction, cherry-pick de `5952951`,
  `.github/workflows/release.yml` (l'en-tête seulement), `doc/building.md`,
  `ChangeLog` et `TODO_AFTER.md` 5.21, et les registres ; ni le code, ni le
  workflow, ni le manuel. Le `.deb` demande AVX2, BMI et FMA (Intel Haswell et
  AMD Excavator, 2013-2015, et plus), non AMD Piledriver : le `libgaol.a` de
  #397 est celui de #391 octet pour octet, le GCC du runner visant x86-64-v3
  (3.60). Fusionnée le 19 novembre à 22 h 10 UTC par la session, sur le mot du
  mainteneur (`e733f87`), la CI de sa tête au vert (six workflows, 65 contrôles)
  et celle de `master` aussi ; l'étiquette n'est pas posée sur ce commit : le
  mainteneur demande d'abord une relecture complète, que #399 corrige (3.61).

- #399 (hors des points : les corrections de la relecture complète des 19 et 20
  novembre ; `release-review-fixes`, vers `master`, sur la demande du
  mainteneur, 3.61) : les licences installées par les trois builds dans
  `share/doc/gaol` et vérifiées dans les paquets (R103) ; CMake et meson
  refusent GAOL quand un flag de l'utilisateur fait échouer les tests de
  `-frounding-math`, `-ffp-contract=off` et `-fno-fast-math` (R41 : GAOL était
  construit sans eux, sans rien dire, et 15 de ses 56 tests échouaient), avec un
  test de `tests/automatic_configuration.cmake` et une étape de la CI ; meson
  donne ces flags aux bibliothèques et aux tests après ceux de l'utilisateur
  (R42) ; la parité de meson et d'autotools (R43 à R47) ; l'avertissement de
  `-DGAOL_FMA=OFF` avec un compilateur qui vise x86-64-v3 (R33) ; le copyright
  de Raphaël Chenouard dans les six fichiers de meson, son nom dans `AUTHORS` et
  le manuel ; les renvois à IBEX et à sa licence retirés de `CMakeLists.txt` ;
  les 88 constats de texte, commentaires du code compris, et les suites que les
  agents ont trouvées ; le manuel et son PDF ; les registres, avec les tâches VA
  à VI de `TODO.md` pour les 22 constats qui restent. Fusionnée par le
  mainteneur, la CI de sa tête au vert, et l'étiquette `v5.0.0` est posée sur
  son commit de fusion.

- #401 (issue #400 : `gaol::pow` monotone pour l'inclusion, `pow_rel` et
  `pow_exponent_rel` ses réciproques ; `ccr-d1f3c85b-cy4e5l`, vers `dev`, sur la
  demande du mainteneur « Traite l'issue #400 », 3.62) : `gaol::pow(I, J)` est
  l'enveloppe, sur la boîte, de h(x, y) = `pown(x, n)` pour un exposant entier
  n et de la `pow` d'IEEE 1788 sinon ; elle ne l'était pas (`pown` pour un
  exposant réduit à un point `[n]`, la `pow` d'IEEE 1788 sur `I ∩ [0, +∞]`
  pour tout autre : `pow([-2, -1], [0.5, 3])` était vide et vaut [-8, 4],
  `pow([0], [0, 1])` valait [0] et vaut [0, 1]). `pow_rel` et
  `pow_exponent_rel` sont les réciproques de cette fonction, construites sur
  les corps `*_upward` avec un seul contrôle du mode d'arrondi, et ce qu'elles
  étaient, les réciproques de la `pow` d'IEEE 1788, s'appelle
  `pow_standard_rel` et `pow_standard_exponent_rel` (dans `gaol_core`), que
  `powRev1` et `powRev2` appellent. Les fichiers : `gaol_interval_pow.cpp`
  (`pow_hybrid_upward`), `gaol_interval_relational.cpp`,
  `gaol_interval_internal.h` (`integer_above`, `integer_below`),
  `gaol_interval_core.h`, `gaol_ieee1788.h`, `README.md`, `doc/using.md`,
  `doc/tests.md`, `doc/accuracy.md` et cinq chapitres du manuel (sans son PDF,
  `pdflatex` n'étant pas installé). Les tests : `tests/reverse.cpp` (un
  programme existant, les trois builds ne changent pas) contre une énumération
  des entiers de [-60, 60], 62 378 points, la monotonie de `gaol::pow` sur
  119 160 boîtes, les 10 cas de l'issue, les exposants au-delà de 2^53 ;
  dix mutations de la correction, toutes tuées. La relecture indépendante a
  trouvé une solution perdue à la frontière 2^53 (de l'entier impair 2^53 - 1,
  `lo += 2` donne 2^53 + 1, qui n'est pas un double ; le déplacement n'est
  tenté que pour un entier de module inférieur à 2^53 - 1), des textes périmés
  et des tests faibles, corrigés. Fusionnée le 23 novembre à 11 h 22 UTC
  (`37cd7c6`, tête `a55eee7`), la CI de sa tête au vert (sept workflows) ;
  l'issue #400 reste ouverte (la pull request ne la ferme pas : 3.62).

- #402 (la version 5.0.1 ; `ccr-d1f3c85b-cy4e5l`, de `dev` vers `master`, sur la
  demande du mainteneur « Fait une PR de dev vers master en changeant la version
  vers 5.0.1, fusionne et ensuite met le tag 5.0.1 », 3.62) : `VERSION.txt` et
  les douze chaînes de `configure` qui portent la version (modifié à la main :
  la machine avait autoconf 2.71, le fichier est de la 2.72), les trois
  occurrences de 5.0.0 qui restent dans `configure` étant les exemples de
  `configure.ac`. Les trois builds lisent 5.0.1. La pull request ne porte ni le
  manuel ni son PDF, ni les registres : ils sont dans celle qui suit (3.62).
  Fusionnée par la session, sur le mot du mainteneur, le 23 novembre à 12 h 49
  UTC (`dc16487`, tête `bc17f23`), après une relance de la configuration
  « Coverage » de `linux.yml` (le délai de 300 s de `numbers` dépassé sur le
  runner, 66 à 251 s dans les exécutions précédentes pour un test que la pull
  request ne touche pas) ; la CI de `master` aussi, après la relance de trois
  jobs macOS arm64 que GitHub n'avait pas servis (« not acquired by Runner of
  type hosted »).

- #403 (les registres de 5.0.1 ; `ccr-d1f3c85b-cy4e5l`, de `master` vers `dev`,
  3.62) : `ChangeLog`, `doc/differences.md`, `TODO.md` (la tâche VJ), ce fichier
  et `process.md` (7.66). Fusionnée par le mainteneur le 24 novembre à 7 h 46
  UTC (`ba4028f`) : `dev` a `master`, `VERSION.txt` à 5.0.1 compris.

- #404 (hors des points : GCC 9.3 et 10.2 pour aarch64 ; `neon-gcc10-aarch64`,
  vers `dev`, 3.63) : avec GCC 10.2.1 (Debian 11) et 9.3.0 pour aarch64,
  `gaol_interval_core.cpp`, `gaol_interval_pow.cpp` et
  `gaol_interval_relational.cpp` s'arrêtaient sur une erreur interne du
  compilateur (« in output_constant_pool_2 », de `-O1` à `-O3`, les deux
  premières à `-Os` aussi), v5.0.0 comprise : `vcombine_f64()` d'une constante
  autre que +0 et d'une variable (`interval(0.0, r)` pose `<-0, r>`) met dans la
  table des constantes la paire de la constante et de l'entier 0 (bogues 99037
  et 100441 de GCC, corrigés dans GCC 8.5, 9.4 et 10.3). Vu dans le job
  « Debian Bullseye arm64 » de la CI de Codac (codac-team/codac#475), qui
  télécharge `master`. `neon_detail::stored()` passe dans
  `gaol_interval_neon.h` et pose les deux voies par `vsetq_lane_f64(right,
  vdupq_n_f64(minus_left), 1)` ; les deux constructeurs NEON l'appellent. La
  configuration *Debian 11 Bullseye arm64 (GCC 10.2)* de `containers.yml` (job
  *Containers arm64*, 6 configurations) prend ses paquets sur
  archive.debian.org par l'entrée `archive` de
  `.github/actions/containers-container` ; `doc/continuous-integration.md` et
  deux chapitres du manuel (sans son PDF). Le code : identique avec Clang 18 et
  21 sur des fonctions seules ; avec Apple clang 21, 15 objets sur 16 de la
  bibliothèque identiques octet pour octet (dans
  `gaol_interval_relational.cpp.o`, `negative_roots_upward()` n'est plus en
  ligne dans `nth_root_rel()`) et
  `gaol_performance` identique ; avec GCC 12.2, 31 fonctions sur 585 changent,
  29 raccourcissent (407 instructions de moins). Les temps arm64
  (`performance.yml`, base / PR) : 0,97 à 1,02 avec GCC 13.3, 0,99 à 1,01 avec
  Clang 18 (Ubuntu 24.04 arm64), 0,97 à 1,01 sur un Apple M2 (la session
  MACarm5), dans le bruit des runners ailleurs. Fusionnée par le mainteneur le
  24 novembre à 7 h 48 UTC (`eeb1f1c`, tête `5ae1fbf`), la CI de sa tête au
  vert (sept workflows, 83 contrôles ; la nouvelle configuration : GCC 10.2.1,
  les intervalles NEON, 48 tests sur 48).

- #405 (la version 5.0.2 ; `release-5.0.2`, de `dev` vers `master`, sur la
  demande du mainteneur « Fait une PR de dev dans master avec un passage a la
  version 5.0.2 », 3.64) : `VERSION.txt` à 5.0.2 et `configure` régénéré par
  `autoconf` 2.72 (seules les 12 chaînes de la version changent ; les trois
  builds lisent 5.0.2), l'entrée de 5.0.2 du `ChangeLog`, #404 dans
  `doc/differences.md` et le chapitre 15 du manuel, le PDF du manuel refait par
  la cible `pdf` de CMake (397 pages, aucune erreur ni référence indéfinie, les
  mêmes 7 « Overfull » ; il porte aussi les textes de #401, que le PDF de 5.0.1
  n'avait pas) et ces registres. La fusion d'essai avec `master` est sans
  conflit, son arbre celui de la branche (`7469599`). Fusionnée par le
  mainteneur le 24 novembre à 9 h 21 UTC (`c4438d9`, tête `de355d6`), la CI de
  sa tête au vert (six workflows, 61 contrôles), puis celle de `master` ;
  l'étiquette `v5.0.2` est posée sur son commit de fusion (1 et 7.69).

- #406 (`master` dans `dev` après 5.0.2 ; `master-into-dev-5.0.2`, de `master`
  vers `dev`, comme #403 après 5.0.1) : les commits de #405 et son commit de
  fusion, et les registres de la publication (7.69). `dev` n'avait aucun commit
  que `master` n'a pas. Fusionnée par le mainteneur le 24 novembre à 10 h 20 UTC
  (`bc25407`, tête `2f35241`), la CI de sa tête au vert (six workflows, 61
  contrôles) ; `dev` a `VERSION.txt` à 5.0.2. La branche est supprimée sur
  GitHub à la fusion et en local.

- #412 (VA.1, R12 ; `todo-va1-pow-rel-overflow`, vers `dev`, 3.65) : le pas de
  Newton de `root_of_power_near()` (`gaol/core/gaol_interval_relational.cpp`),
  qui approche c^(1/y) avant la recherche des bornes de `pow_rel()` et de
  `gaol_ieee1788::powRev1()`, calculait `r - r*t` vers le haut avant de tester
  le débordement : pour c < 1, y < 0 et une racine juste au-dessus de `DBL_MAX`,
  il levait `FE_OVERFLOW` pour un résultat fini ou vide (`pow_rel([2^-1022,
  0.5], [-0.998046875], [1, 10])`, dont la racine est 2^1024), et un programme
  qui a démasqué l'exception mourait sur `SIGFPE`. Le pas n'est fait que si
  `-(r*t) <= DBL_MAX - r`, exact par le lemme de Sterbenz là où le pas peut
  déborder (r >= `DBL_MAX`/2), `r*t` lu par `read_in_branch()` ; les bornes ne
  changent pas. Trois cas de plus dans `trap_cases()` de
  `tests/rounding_direction.cpp` (27 deviennent 30, les bornes calculées avec
  mpmath à 2000 bits), qui échouent sur 6 contrôles sans la correction ;
  `doc/tests.md` et `doc/using.md`. Le relecteur : 0 drapeau sur 3 943 143
  appels liés à `libgaol.a`, contre 250 120 avec `dev`, et le même hachage de
  toutes les bornes. Fusionnée par le mainteneur le 27 novembre à 6 h 45 UTC
  (`f89e6e1`, tête `7cd1c60`), la CI de sa tête au vert (six workflows, 82
  contrôles).

- #413 (VA.2, R17 ; `todo-va2-exact-zero-sign`, vers `dev`, 3.65) :
  `exact_string()`, `gaol_ieee1788::intervalToExact()` et le format `hexa`
  écrivaient une borne nulle -0 « -0x0p+0 », ce que IEEE 1788-2015 13.4.1
  interdit (un zéro y a le bit de signe 0), et le même intervalle avait deux
  textes selon le build (`sqr([-1, 2])` : `[-0x0p+0, 0x1p+2]` avec les
  intervalles SSE2 et NEON, `[0x0p+0, 0x1p+2]` avec les FPU).
  `write_hexa_bound()` (`gaol/core/gaol_interval_io.cpp`) n'écrit le signe que
  d'un double non nul, le zéro reconnu par ses bits, que denormals-are-zero ne
  change pas ; une borne -0 est relue +0, le même ensemble (3.65). Les tests :
  le texte attendu de `interval(-0.0, 1.0)` dans `tests/numbers.cpp` ; cinq cas
  dans `exact_text()` de `tests/ieee1788.cpp` (le texte, sa relecture aux bornes
  +0, réécrite à l'identique) et, sous `GAOL_TESTS_SET_FLUSH`, trois intervalles
  à borne sous-normale écrits sous chaque mode qui ramène les sous-normaux à
  zéro. Sans la correction, `numbers` échoue sur 1 contrôle, `ieee1788` sur 3 et
  l'exemple 15 aussi ; un zéro reconnu par `x != 0.0` échoue sous
  denormals-are-zero. Les exemples 13 et 15, `examples/examples.md`,
  `doc/accuracy.md`, `doc/tests.md`, `doc/using.md`, les commentaires Doxygen et
  le manuel (sans le PDF, que refera la pull request de synthèse) disent qu'une
  borne nulle est relue +0. La première CI a échoué dans les quatre
  configurations Visual Studio 2026 en `/W4 /WX` (C4456 : une variable du
  nouveau test en cachait une autre), corrigé par le dernier commit
  (`1c71030`) ; un job Linux est relancé une fois (`apt-get` refusé par
  `packages.microsoft.com`, 403, avant toute compilation). Fusionnée par le
  mainteneur le 27 novembre à 7 h 08 UTC (`f684b1a`, tête `1c71030`), la CI de
  sa tête au vert (sept workflows, 83 contrôles). Laissé : le format `bounds`
  avec `std::hexfloat` et le décimal écrivent encore -0 (`TODO.md` VF.6, à
  décider).

- #414 (VG ; `manual-vg-ibex-credits`, vers `dev`, 3.66) : les crédits du CMake
  d'IBEX que #399 avait laissés hors de `CMakeLists.txt`. Ses quatre premiers
  commits les retirent de `doc/differences.md`, de
  `cmake/gaol_configuration.h.in`, du chapitre 15 et de la liste « GAOL v5 takes
  up » du manuel, en font une phrase des contributeurs (« The first CMake build
  of GAOL v5 (September 2026) was written after the one of GAOL in IBEX, which
  Cyril Bouvier wrote and Gilles Chabert updated. ») et refont le PDF (397
  pages) ; le cinquième, du mainteneur (`89988a01`, « relecture et
  corrections », le 28 novembre à 20 h 31 UTC), remet les textes d'avant dans
  les quatre fichiers, sans retirer la phrase ajoutée ni refaire le PDF : il ne
  reste de #414 que cette phrase et le PDF, qui ne suit plus ses sources.
  Fusionnée par le mainteneur à 20 h 31 UTC (`4864869`, tête `89988a01`), la CI
  du commit d'avant (`e830472`) au vert (huit workflows, 86 contrôles), celle de
  sa tête en cours.

- #415 (hors des points ; `manual-build-pdf-index`, vers `dev`, 3.66) :
  `manual/build-pdf.sh` fait un passage de plus de `pdflatex` (jusqu'à cinq)
  tant que les numéros de page de l'index bougent, ce que LaTeX ne signale pas :
  il compare la somme (`cksum`) du `.idx` lu par `makeindex` à celle du `.idx`
  du dernier passage, et un index qui bouge encore après le cinquième est une
  erreur. Dans un répertoire de build neuf, l'index était en retard d'un
  passage : « CORE-MATH, accuracy, 211 » pour une entrée de la page 212, ce
  qu'avait le PDF de `dev`. Les dents : le script d'avant, 3 passages et 211 ;
  le contrôle final seul, un échec (code 1) ; le script corrigé, 4 passages et
  212, le texte du PDF égal à celui de `dev` à cette ligne près. Le relecteur a
  refait ces essais et rejoué la logique dans `dash`, `bash --posix` et
  `busybox sh` sur six scénarios. Fusionnée par le mainteneur le 28 novembre à
  20 h 32 UTC (`76ccb63`, tête `dc96e13`), la CI de sa tête au vert (six
  workflows, 61 contrôles) : le job Manual, dans un répertoire neuf et le TeX
  Live d'Ubuntu 24.04, a fait quatre passages. Laissé : deux défauts d'avant
  (`TODO.md` VF.7 et VF.8, à décider).

- #408 (VB.1, R32 ; `todo-vb1-no-daz-ftz-x86`, vers `dev`, 3.67) : `gaol::gaol`
  donnait `-mno-daz-ftz` à tout programme construit par GCC 13 ou plus, quelle
  que soit l'architecture, alors que GCC n'a l'option que pour x86 et que Clang
  20 et 21 la prennent pour toute cible : un GAOL construit par Clang 21 pour
  arm64 arrêtait l'édition de liens d'un programme construit avec lui par GCC
  (`unrecognized command-line option`, essayé avec Clang 21.1.8 et GCC 16.2 en
  compilation croisée dans une image Docker). La branche de GCC 13 de
  l'expression exportée vaut 0 hors de x86 (`GAOL_TARGET_IS_X86`, un essai de
  compilation de `CMakeLists.txt`). Le test : une étape de `linux-cmake`
  (`other-cxx` et `other-cxx-daz-ftz`) construit un programme de
  `tests/find_package` par un autre compilateur que celui de GAOL et exige
  l'option dans son édition de liens là où elle est attendue ; sur *Ubuntu 26.04
  arm64 Clang*, g++ 15.2 lie ce programme sans l'option et il passe (998 280
  contrôles), sur *Ubuntu 26.04 x86_64 Clang*, g++ 15.2 la reçoit (1 425 585).
  Le commentaire de `gaolConfig.cmake.in`, `doc/three-builds.md`, `doc/using.md`
  et les chapitres 2 et 3 du manuel (sans le PDF). Fusionnée par le mainteneur
  le 28 novembre à 20 h 21 UTC (`ff35393`, tête `bf8f9eb`), la CI de sa tête au
  vert (huit workflows, 88 contrôles dont 2 sautés).

- #409 (VB.2, R34 ; `todo-vb2-build-type-case`, vers `dev`, 3.67) :
  `CMakeLists.txt` compare le type de build en majuscules, comme CMake choisit
  les drapeaux : `-DCMAKE_BUILD_TYPE=debug` compilait avec `-g` et sans
  `NDEBUG`, mais sans `GAOL_DEBUGGING` et avec la cible `perf`, et `release`
  avec `GAOL_COVERAGE` n'avertissait pas. Le test : un cas de
  `tests/automatic_configuration.cmake`, qui échoue avec le `CMakeLists.txt` de
  `dev` ; l'avertissement de `GAOL_COVERAGE`, qui demande `gcovr`, est vérifié à
  la main seulement. `doc/building.md` et `doc/tests.md`. Fusionnée par le
  mainteneur le 28 novembre à 20 h 23 UTC (`4a2c8fb`, tête `addcb47`), la CI de
  sa tête au vert (sept workflows, 87 contrôles dont 2 sautés).

- #410 (VB.3, R108 ; `todo-vb3-cpack-gitignore`, vers `dev`, 3.67) :
  `CPACK_SOURCE_IGNORE_FILES` écarte ce que les cinq `.gitignore` du dépôt
  ignorent : les verrous de `gcore` (`.github/corelocks/`) et les `*.loTAGS` de
  R108, et trois motifs de plus que le test a trouvés (`*/*/build`, `*/*.libs/`
  et `manual_gaolv5.*` sauf `manual_gaolv5.tex`) ; l'expression de `*.libs/`
  part des sources, dont le chemin pouvait la satisfaire. Le test : le job
  *Archives of the sources* (`buildsystems-dist`) écrit dans l'arbre un fichier
  pour chacun des 47 motifs, que git doit ignorer, avant l'archive de CMake,
  faite en dernier ; avec le `CMakeLists.txt` de `dev` six fichiers y entrent,
  et les trois archives ont les 781 fichiers de `git archive` avec la
  correction. Les répertoires créés pour ces fichiers entrent vides dans
  l'archive du job, que la comparaison, des fichiers seuls, ne voit pas.
  `doc/building.md`. Fusionnée par le mainteneur le 28 novembre à 20 h 25 UTC
  (`c9e8c19`, tête `e18db9a`), la CI de sa tête au vert (sept workflows, 87
  contrôles dont 2 sautés).

- #411 (VB.4, R6 ; `todo-vb4-headers-global-scope`, vers `dev`, 3.67) :
  `<immintrin.h>` était inclus dans `gaol_core` par `gaol_interval_core.cpp`, où
  il déclarait `__m512d` sans FMA (le chemin AVX-512 avec `-DGAOL_FMA=OFF`, que
  rien ne construisait), et `<cstdint>` par `gaol_interval_sse_impl.h`, sans
  effet : le premier est inclus au niveau global, le second retiré, et un
  `static_assert` sur `::__m512d` échoue si l'include y revient (GCC 15.2 et
  Clang 21 : « did you mean `gaol_core::__m512d` »). Les deux `<xmmintrin.h>` de
  `gaol/gaol_fpu_fenv.h`, sans effet aussi, sont passés au niveau global, sans
  test possible (3.67). Une configuration de `linux.yml`, *Ubuntu 24.04 x86_64
  GCC, AVX-512 arithmetic without FMA, -Wall -Wextra -Werror*, construit ce
  chemin sans le lancer, et une étape de `linux-warnings` vérifie que le chemin
  est pris et que FMA n'y est pas : elle a arrêté la configuration sur
  ubuntu-26.04 (run 45902428661), dont le GCC 15.2 donne FMA par défaut
  (x86-64-v3), alors que le GCC 15.2 de la machine et le 13.3 d'ubuntu-24.04 ne
  le donnent pas. Le groupe *other intervals and AVX-512* passe de 300 à 360
  minutes, le plafond de GitHub. Sur l'i7, qui a AVX-512, la suite passe dans
  cette configuration (75 tests). `doc/continuous-integration.md`. Fusionnée par
  le mainteneur le 28 novembre à 20 h 26 UTC (`a47a146`, tête `36b5a1d`), la CI
  de sa tête au vert (six workflows, 82 contrôles).

- #416 (VC.1, R66 ; `todo-vc1-nth-root-limit`, vers `dev`, 3.68) : les racines
  n-ièmes des doubles tirés au hasard par `tests/arithmetic.cpp` étaient
  acceptées à 16 doubles des bornes les plus fines (exposants de -30 à 30) puis
  à 512 (tous les doubles), un reste de la fusion de #21 : le paramètre
  `nth_root_limit` cachait la constante, 2. Il est retiré : la limite est 2
  partout, comme le dit `doc/accuracy.md` ; la distance mesurée avec les sources
  de `dev` est d'au plus 1 (n de 4 à 7) et de 0 (n = 2 et 3). Mutant : la borne
  haute de `root_up()` montée de 3 doubles pour un x sur 8 et n ≥ 4 ; `dev` : 0
  échec sur 7 765 384 contrôles, la branche : 4 908. `doc/tests.md`. Fusionnée
  par le mainteneur le 28 novembre à 20 h 33 UTC (`e8c09eb`, tête `2d5579d`), la
  CI de sa tête au vert (cinq workflows, 60 contrôles).

- #417 (VC.2, R67 ; `todo-vc2-trig-exact-bounds`, vers `dev`, 3.68) :
  `tests/elementary.cpp` acceptait 1 + 2^-52 à la place de 1 pour sin et cos aux
  extrema, alors que `doc/tests.md` dit -1 et 1 exacts. Une borne exacte de
  l'enveloppe doit être celle du résultat dans `trigonometric_intervals()` (les
  1 947 intervalles voisins des extrema et des pôles) ; dans
  `at_known_intervals()`, une borne entière de la table aussi (13 contrôles) ;
  dans `at_intervals()`, la borne basse 1 de cosh sur les intervalles qui
  contiennent 0 (2 contrôles, `[-1, 0]` et `[0, 2^-1074]`). Trois mutants, `dev`
  puis la branche : les extrema de sin à 1 double au-delà de ±1, sans bornage, 0
  puis 264 échecs ; la borne basse de cosh sous 1 sur les intervalles non
  réduits à un point qui contiennent 0, 0 puis 3 ; la borne haute 2^-1074 de
  `log([l, 1])`, 1 puis 3. `doc/tests.md`. Fusionnée par le mainteneur le 28
  novembre à 20 h 36 UTC (`6ffcdb4`, tête `57abf62`), la CI de sa tête au vert
  (cinq workflows, 60 contrôles).

- #418 (VC.3, R20 ; `todo-vc3-soft-fma-comments`, vers `dev`, 3.68) : des
  commentaires seulement. `gaol/gaol_config.h`,
  `gaol/math/gaol_core_math_port.h`, `tests/core_math.cpp` et `doc/tests.md` ne
  disent plus qu'un test compare la condition de `GAOL_SOFT_FMA` à celle de
  l'en-tête de portage : `tests/core_math.cpp` la compare à sa propre copie, à
  changer avec l'en-tête. R20 disait aussi qu'une dérive de la clause
  `GAOL_FMA_FORCE_SOFTWARE` passe inaperçue : c'est faux dans un job,
  `check-no-fma-call.sh` tournant aussi dans `fma-software` (`linux.yml`).
  Essayé avec Clang 18, `-DGAOL_FMA=OFF -DGAOL_FMA_SOFTWARE=ON` (la ligne «
  clang, without FMA ») : sans la clause, 38 objets de CORE-MATH appellent
  `fma()` et le script échoue ; avec elle, il passe. Fusionnée par le mainteneur
  le 28 novembre à 20 h 37 UTC (`dbb0f85`, tête `f8ed1a1`), la CI de sa tête au
  vert (six workflows, 82 contrôles).

- #419 (VC.4, R68 ; `todo-vc4-compoundm1-subnormals`, vers `dev`, 3.68) :
  `Random::operator()` de `tests/gaol_tests.h` débordait dans le bit de signe
  sous l'exposant -1023, et `rnd(-1074, 1023)` de `compoundm1` ne tirait presque
  jamais de sous-normal. `Random` arrête le programme hors de -1023 à 1023, et
  `Random::subnormal()` tire des sous-normaux de 1 à 52 bits. La garde a trouvé
  le même défaut dans `tests/reverse.cpp` (les boîtes d'`atan2_rel`), le
  relecteur dans `random_double()` de `tests/core_math.cpp` (le cas « subnormal
  range » des 200 000 triplets de `gaol_fma()` tirait des doubles vers -1e300) ;
  `random_double()` tire aussi le signe avant la mantisse, en deux instructions.
  Mutants : `norm64()` décalée d'un bit de trop pour les sous-normaux de 13 à 40
  bits, `dev` 0 échec sur 248 951 contrôles, la branche 102 ;
  `gaol_fma_directed()` hors de la direction vers le haut, `c` un binade trop
  haut quand il est sous-normal de 33 à 35 bits, `dev` 0 échec sur 6 260 701
  contrôles, la branche 5 742 (des triplets essayés seulement là où
  l'instruction FMA est sûre). `doc/tests.md`. Fusionnée par le mainteneur le 28
  novembre à 20 h 38 UTC (`ed93f5b`, tête `e572fe2`), la CI de sa tête au vert
  (cinq workflows, 60 contrôles).

- #420 (VC.5, R69 ; `todo-vc5-test-peq`, vers `dev`, 3.68) : `TEST_PEQ` (« non
  disjoint ») est retiré, avec `TEST_PEQ4`. Les quatre puissances paires
  négatives d'intervalles qui contiennent 0 de `tests/non_arithmetic.cpp`
  (`pow([-3, 2], -4)`...), que `[0, +oo]` passait, sont des `TEST_HULL` que
  `tests/hull_values.py` calcule ; de `tests/misc.cpp`, `universe()` est
  contrôlé exactement, et `pi()`, `two_pi()` et `half_pi()` à un double au plus
  (`TEST_HULL` ; la description de la pull request et ce texte disaient « des
  contrôles exacts », corrigés le 28 novembre). Mutants : la borne basse 0 de
  `gaol_pown()` pour ces puissances, `non_arithmetic` de `dev` 0 échec, de la
  branche 4 (`arithmetic` de `dev` le voyait, 7 450 échecs) ; la borne basse
  3,14159 de `interval::pi()`, `misc` de `dev` 0, de la branche 1.
  `doc/tests.md`. Laissé : `TEST_EQ4` (*décidé le 28 novembre*, 3.69). Fusionnée
  par le mainteneur le 28 novembre à 20 h 39 UTC (`b0e4238`, tête `42b824a`), la
  CI de sa tête au vert (cinq workflows, 60 contrôles).

- #421 (VC.6, R71 ; `todo-vc6-empty-expression-printed`, vers `dev`, 3.68) : «
  built expression: the empty one is printed » de `tests/expressions.cpp`
  appelait `check(..., true)` ; le texte doit être `:null:`. Mutant :
  `null_node::display()` n'écrit rien, 1 échec avec `dev` (un autre contrôle), 2
  avec la branche. Fusionnée par le mainteneur le 28 novembre à 20 h 40 UTC
  (`348cda4`, tête `e2edcdf`), la CI de sa tête à 59 contrôles au vert sur 60
  (cinq workflows) : le job *MinGW-w64 14.2 and 15.2 Debug x64* échoue,
  Chocolatey n'ayant pas pu télécharger MinGW 14.2.0 x86 (« exited 404 »),
  configuration qui n'a donc ni construit ni testé ; les deux autres du job
  passent.

- #422 (la synthèse de VA, de VB et de VC, 3.69 ; `synthese-va-vb-vc`, vers
  `dev`, cinq commits) : une entrée du `ChangeLog` « After GAOL 5.0.2 », datée
  du 28 novembre, dont l'intitulé est à remplacer à la version ;
  `doc/differences.md` (la borne nulle de `exact_string()`, le pas de Newton de
  `pow_rel()`, `-mno-daz-ftz`, le type de build en minuscules, l'archive de
  CMake, les tests des racines n-ièmes et de sin et cos ; les tests et la CI
  des autres pull requests sont au seul `ChangeLog`, comme #314) ; la phrase de
  #414 retirée de `contributors.tex`, celle de `03_using.tex` sur `gaol.pc` et
  `-mno-daz-ftz`, que #408 avait laissée fausse pour GCC hors de x86 ; le PDF
  refait (399 pages, les mêmes 7 « Overfull » que `dev` reconstruit). Un
  relecteur indépendant (un sous-agent) y a trouvé des phrases fausses ou trop
  larges, puis deux de plus dans leurs corrections, corrigées, le dernier
  commit n'étant pas relu. `check_branch` ne signale que les deux registres,
  attendu pour une synthèse. Laissé : `TODO.md` VF.9 (l'archive). Fusionnée par
  le mainteneur le 28 novembre à 22 h 12 UTC (`06216ba`, tête `93c7704`), sa CI
  juste commencée (61 contrôles en attente).

- #423 (VD.1, R52 ; `todo-vd1-linux-sde`, vers `dev`, 3.70) : un job de plus
  dans `linux.yml`, « Ubuntu 24.04 x86_64, AVX-512 arithmetic under SDE », de
  quatre configurations (GCC avec `GAOL_PREFER_AVX512`, GCC avec
  `GAOL_PRESERVE_ROUNDING`, sans et avec `-flto`, Clang avec
  `GAOL_PRESERVE_ROUNDING`), par une nouvelle action,
  `.github/actions/linux-sde` ; `sde-tests.sh` trouve aussi les programmes de
  Linux. R52 disait que le chemin ne tourne « presque jamais » : mesuré sur 14
  runs du 26 au 28 novembre, 30 jobs sur 42 étaient sur une machine AVX-512, et
  la configuration « AVX-512 arithmetic » a pris le chemin SSE2 dans 5 runs.
  L'autre correction de R52, échouer au lieu d'avertir, est écartée. Les dents,
  sur un AMD EPYC 7763 sous SDE (run 46195629360, branche jetable) : l'`asm` de
  `out()` retiré, Clang 18, deux programmes échouent ; `gaol_er` au plus proche,
  GCC 13.3, 13. Dans la CI de la pull request, 32 programmes par configuration,
  sans échec et sans le réglage `sysctl` des essais, 6 min.
  `doc/continuous-integration.md`, `doc/tools.md`, le manuel. Fusionnée par le
  mainteneur le 29 novembre à 13 h 06 UTC (`bf396e3`, tête `5b60f47`), la CI de
  sa tête au vert (six workflows, 62 contrôles).

- #424 (VD.2, R54 ; `todo-vd2-coverage-gcovr`, vers `dev`, 3.70) : gcovr 8 écrit
  une entrée d'une ligne par fonction qui la contient, et
  `coverage/coverage_summary.py` comptait chaque entrée (sur les mêmes
  compteurs, 7 752 lignes et 95,3 % avec gcovr 8.8, 6 731 et 97,1 % avec 7.2).
  Il met ensemble les entrées d'une ligne, et la CI prend gcovr 7.2, celui des
  rapports publiés ; `--fail-under 80` remplace la copie du calcul dans
  l'action. `.github/scripts/test-coverage-summary.py` (neuf tests : sept
  échouent avec le script de `dev`). Dans la CI de la pull request : 97,1 % de
  6 730 lignes. `doc/tools.md`, le manuel. Fusionnée par le mainteneur le 29
  novembre à 13 h 08 UTC (`4a4d964`, tête `9f6119e`), la CI de sa tête au vert
  (six workflows, 61 contrôles).

- #425 (VD.5, R56 ; `todo-vd5-msys2-cache-key`, vers `dev`, 3.70) : la clé du
  cache de la base, dans `performance.yml`, prend l'empreinte des versions des
  paquets : ceux de MinGW-w64 avec MSYS2 (R56), et, sur la réponse du
  mainteneur, tous ceux de Linux (`dpkg-query -W`), `apt-get` passant avant le
  calcul de la clé ; macOS et Visual Studio ont « image ». Pour Linux, le défaut
  était possible et n'est pas observé (`apt-get` n'a mis à jour aucun paquet
  dans les journaux du 26 au 29 novembre). Vu dans la CI : une même version de
  l'image `ubuntu-24.04` (20261122.23.1) a deux jeux de paquets, 1 221 sur Azure
  et 1 225 sur AWS (le noyau, les agents du nuage, `liblldb-16` et `liblldb-17`,
  Boost), avec les mêmes GCC, Clang, glibc, libstdc++, binutils et CMake ; une
  base d'un nuage n'est pas relue dans l'autre. Non vu : une base relue avec la
  nouvelle clé (les 20 jobs du second push ont construit la leur). La CI du
  premier push est relancée une fois (`numbers` sous couverture, plus de 300 s :
  #434). Laissé : `TODO.md` VF.10. `doc/continuous-integration.md`, le manuel.
  Fusionnée par le mainteneur le 29 novembre à 13 h 11 UTC (`bce1e66`, tête
  `12b58b2`), la CI de sa tête au vert (sept workflows, 83 contrôles).

- #426 (VD.6, R57 ; `todo-vd6-manual-paths`, vers `dev`, 3.70) : `manual.yml`
  tourne aussi quand changent `CMakeLists.txt`, `meson.build`,
  `meson_options.txt`, `configure.ac`, `configure` ou `VERSION.txt`, qui portent
  les règles de la cible `pdf` ; le `Makefile.am` de la racine, que proposait
  R57, n'en porte pas. Vérifié sur la branche jetable `experiment-vd` avec
  l'ancien et le nouveau filtre. `doc/continuous-integration.md`, le manuel.
  Fusionnée par le mainteneur le 29 novembre à 13 h 13 UTC (`373bf01`, tête
  `6ec83ec`), la CI de sa tête au vert (six workflows, 61 contrôles).

- #427 (VD.7, R58 ; `todo-vd7-dist-version-file`, vers `dev`, 3.70) : le job des
  archives lit `VERSION.txt` sans la marque d'ordre des octets ni les blancs,
  comme les trois builds et `release.yml`. Avec un `VERSION.txt` marqué et en CR
  LF, l'étape de `dev` cherche une archive au nom impossible (statut 1), celle
  de la branche trouve les trois (781 fichiers). Fusionnée par le mainteneur le
  29 novembre à 13 h 15 UTC (`8790305`, tête `f4cc498`), la CI de sa tête au
  vert (cinq workflows, 60 contrôles).

- #428 (VD.8, R59 ; `todo-vd8-release-md-core-math`, vers `dev`, 3.70) : le
  contrôle `/MD` de `release.yml` lit `gaol_core_math.vcxproj` avec
  `gaol.vcxproj`, et demande `MultiThreadedDLL` dans les quatre configurations
  de chacun (il refuse aussi `/MTd`, `/MDd`, un élément ou un projet absents).
  Avec Visual Studio 2026 (run 46195629360) et `gaol_core_math` en `/MT`,
  l'ancien passe, le nouveau échoue. Les trois paquets sont construits sur la
  pull request. Fusionnée par le mainteneur le 29 novembre à 13 h 48 UTC
  (`c88f35d`, tête `89e2c26`), la CI de sa tête au vert (six workflows, 63
  contrôles, et 2 sautés).

- #429 (VD.3, R55 ; `todo-vd3-macos-llvm-libcxx`, vers `dev`, 3.70) : l'inverse
  de ce que R55 propose. Le `LDFLAGS` de `macos-sanitizers`, qui n'atteignait
  pas l'édition de liens, est retiré, et la configuration LLVM garde la libc++
  de macOS, qu'une étape vérifie (`otool -L`). Le premier commit liait celle de
  Homebrew : `numbers` échoue sous ASan (`stack-buffer-underflow` dans
  `unw_init_local`), un faux positif qu'un programme de 30 lignes sans GAOL
  donne aussi. Le runtime d'ASan suit `__cxa_throw` et `_Unwind_RaiseException`
  de macOS, non ceux de Homebrew (déduit de `nm -m` et des variantes, les
  sources de compiler-rt n'étant pas lues). Les quatre variantes, run
  46221981817 (branche jetable `experiment-vd3`), 46 tests : la libc++ de macOS
  passe, celle de Homebrew échoue dans `numbers`, et passe avec
  `ASAN_OPTIONS=detect_stack_use_after_return=1` ou avec UBSan seul. La libc++
  de LLVM n'est exécutée par aucune configuration de macOS, comme avant.
  `doc/continuous-integration.md`. Fusionnée par le mainteneur le 29 novembre à
  13 h 51 UTC (`dbe409e`, tête `ab453c6`), la CI de sa tête au vert (cinq
  workflows, 60 contrôles).

- #430 (VD.4, R53 ; `todo-vd4-cygwin-audit`, vers `dev`, 3.70) : le job meson de
  Cygwin cherche les deux options de `GAOL_FMA` (`-mfma` et
  `-mprefer-vector-width=128`) et fait lire ses objets par
  `check-gcc-windows-fma.sh`, qui connaît maintenant les noms d'objets de
  meson ; une configuration « The builds agree, Cygwin GCC x64 » lance l'audit
  (7 min 18 s) ; `compare.py` compare `-mprefer-vector-width=128` des sources C
  aussi. Avec `meson.build` sans la seconde option (run 46195629360), l'ancienne
  recherche passe, la nouvelle, l'audit et le script (5 986 lignes avec un
  `%ymm` ou un `%zmm`) échouent. `doc/continuous-integration.md`,
  `doc/three-builds.md`, le manuel. Fusionnée par le mainteneur le 29 novembre à
  13 h 53 UTC (`8c1b21e`, tête `1d2d4df`), la CI de sa tête au vert (six
  workflows, 62 contrôles).

- #434 (hors des points ; `todo-vd-coverage-timeout`, vers `dev`, 3.70) : 600 s
  au lieu de 300 pour `numbers` dans la configuration « Coverage » de
  `linux.yml` (`-DGAOL_NUMBERS_TIMEOUT=600`), qui dépasse parfois 300 s sans que
  le code ait changé (#425, et le 23 novembre). Dans les 25 runs terminés, créés
  du 27 au 29 novembre : 66 à 86 s (10 runs), 145 s (1), 244 à 257 s (13), plus
  de 300 s (1). Dans la CI de la pull request, 77 s : le délai plus long n'y a
  pas servi. Laissé : `TODO.md` VF.11. `doc/continuous-integration.md`,
  `doc/tests.md`, le manuel. Fusionnée par le mainteneur le 29 novembre à 13 h
  53 UTC (`a290939`, tête `7d66903`), la CI de sa tête au vert (six workflows,
  61 contrôles).

- #437 (la synthèse de VD, 3.70 ; `synthese-vd`, vers `dev`, trois commits) :
  neuf puces dans l'entrée « After GAOL 5.0.2 » du `ChangeLog`, datée du 29
  novembre, écrites d'après les diffs fusionnés de #423 à #430 et de #434, et
  son titre ; le PDF refait (401 pages, 399 avant, les mêmes 7 « Overfull »),
  qui prend aussi les textes du manuel de #435 et de #436 (VE), sans leurs
  lignes de `ChangeLog`. Rien dans `doc/differences.md`. Un relecteur
  indépendant (un sous-agent) n'a trouvé aucun point bloquant ; ses quatre
  remarques sur le `ChangeLog` sont prises dans le dernier commit, non relu.
  `check_branch` ne signale que le `ChangeLog` et le PDF, attendu pour une
  synthèse. Laissé : `TODO.md` VF.12. Fusionnée par le mainteneur le 29 novembre
  à 15 h 28 UTC (`b820c6e`, tête `ff2d307`), la CI de sa tête, non finie au
  moment des registres, au vert depuis (six workflows, 63 contrôles, les
  sanitizers de macOS compris).

- #431 (VE.1, R94 ; `todo-ve1-example13-direction`, vers `dev`, 3.71) : avec le
  chemin AVX-512, l'exemple 13 imprimait des phrases fausses sur la direction («
  the other operations leave it upward » dans un build préservé), choisies
  d'après une division, qui n'y fixe aucune direction, et sans les vérifier. La
  sonde est maintenant `exp()`, chaque phrase du début est l'affirmation d'une
  vérification, et la direction est lue aussi dans les doubles du programme
  (`direction_now()` : trois quotients) : avec glibc sur x86-64,
  `std::fegetround()` lit l'unité x87, et un GAOL préservé avec FMA n'écrit que
  MXCSR. Les dents : un GAOL préservé qui ne rend pas MXCSR passe avec l'exemple
  de `dev`, échoue avec celui de la branche (7 et 8 lignes `FAILED`) ; de même
  un GAOL qui rend le plus près (2 lignes), et deux mutants de l'exemple.
  `doc/using.md` (« The AVX-512 path ») disait la même chose fausse. Dans la CI
  de la pull request, `dev` rattrapé avec #435, l'étape « The examples » passe
  dans ses onze configurations. Fusionnée par le mainteneur le 29 novembre à 15
  h 31 UTC (`d2483fd`, tête `962c3b6`), la CI de sa tête au vert (cinq
  workflows, 61 contrôles).

- #432 (VE.2, R95 ; `todo-ve2-example03-factors`, vers `dev`, 3.71) : l'exemple
  03 imprimait « 4 times too wide » d'après un quotient de deux `width()`, sans
  le vérifier, et l'exemple 12 de même (trouvé par le relecteur). Des deux choix
  de R95, vérifier ou retirer la phrase, le premier : le facteur imprimé est la
  valeur attendue, que le rapport des largeurs, en intervalles, prouve à 1e-6
  près (1e-3 pour Horner, et dans l'exemple 12) ; la boîte tournée est bornée
  des deux côtés. `examples/examples.md` et le manuel (chapitre 14) disent
  lesquels sont prouvés. Les dents : sept mutants des exemples, six passent avec
  `dev`, aucun ici. Fusionnée par le mainteneur le 29 novembre à 15 h 32 UTC
  (`011d757`, tête `e218939`), la CI de sa tête au vert (62 contrôles, dont le
  dernier, les sanitizers de macOS 26 arm64, fini après la fusion).

- #433 (VE.3, R102 ; `todo-ve3-example16-integers`, vers `dev`, 3.71) : `w` de
  l'exemple 16 est écrit avec les entiers du manuel et `x2(-2, 2)`, `y2(-2, 2)`,
  comme `03_using.tex`, et passe donc par les surcharges entières de GAOL ; la
  variante aux doubles datait de `2b5208be`. Les dents : trois mutants des
  surcharges entières du GAOL installé (`n * x`, `n - x`, `interval(n)`), 0
  échec avec `dev`, 1 ici. `examples/examples.md`. Fusionnée par le mainteneur
  le 29 novembre à 15 h 33 UTC (`eb74b32`, tête `44289ab`), la CI de sa tête au
  vert (cinq workflows, 61 contrôles).

- #435 (suite de VE ; `todo-ve-ci-runs-examples`, vers `dev`, 3.71) :
  `linux-warnings`, `macos-warnings` et `windows-warnings` ont une étape « The
  examples » (`ctest -L example --no-tests=error --timeout 300`), après la
  compilation ; la CI ne les exécutait que dans quatre configurations de
  `build-systems.yml`, toutes sous Ubuntu 24.04 x86_64. Onze configurations de
  plus : Ubuntu 26.04 x86_64 (4) et arm64 (2), macOS 26 arm64, Visual C++ 2026
  x64 Release, x64 avec le chemin AVX-512 demandé, x64 Debug et x86 Release (16
  sur 16 partout, le premier passage sous Windows, macOS et arm64 natif) ; celle
  qui construit le chemin AVX-512 sur la parole de
  `-DGAOL_MACHINE_RUNS_AVX512=1` les compile seulement.
  `doc/continuous-integration.md`, le manuel. Fusionnée par le mainteneur le 29
  novembre à 13 h 03 UTC (`1bf7089`, tête `b2a7ad9`), la CI de sa tête au vert
  (six workflows, 61 contrôles).

- #436 (suite de VE, questions ouvertes de #431 ;
  `todo-ve-empty-powers-direction`, vers `dev`, 3.71) : « check it first and
  leave it upward » des puissances entières de l'ensemble vide, faux avec
  `GAOL_PRESERVE_ROUNDING` (la direction et les modes du programme reviennent),
  est corrigé d'après une mesure dans dix builds, dans `doc/using.md` et les
  chapitres 3 et 15 du manuel ; la phrase sur `empty + y` et `sqrt(empty)` aussi
  (`empty + y` ne la laisse jamais vers le haut avec le chemin AVX-512) ; et les
  en-têtes de configuration, `doc/building.md`, `doc/three-builds.md` et le
  manuel disent la portée du noyau des puissances du chemin AVX-512.
  `tests/rounding_direction.cpp` vérifie 11 formes, direction et modes de vidage
  : trois mutants de `pown_checked()` passent avec le test de `dev`, et donnent
  180 ou 220 échecs ici. Non repris, déjà documentés seulement (#165) : les
  modes `NI` de POWER et `FS` de MIPS, et ceux des intervalles FPU de Visual C++
  arm64, que GAOL ne remet pas à zéro. Fusionnée par le mainteneur le 29
  novembre à 13 h 50 UTC (`1bdc2b0`, tête `ed20ac6`), la CI de sa tête au vert
  (huit workflows, 86 contrôles, et 2 sautés).

- #438 (suite de #431 et de #435 ; `todo-ve-ci-examples-preserve`, vers `dev`,
  3.71) : quatre configurations avec `GAOL_PRESERVE_ROUNDING` exécutent les
  exemples dans la CI, où aucune ne le faisait : autotools et meson sous Ubuntu
  24.04 x86_64 (`build-systems.yml`), macOS 15 arm64 et Visual Studio 2026 x64
  Release, avec une étape « The examples » dans `macos-cmake` et
  `windows-visual-studio`, sautée sans `WITH_EXAMPLES`.
  `doc/continuous-integration.md`, le manuel (chapitre 14) et l'en-tête de
  `build-systems.yml` le disent, et quelles configurations vérifient les
  en-têtes installés. Les dents : un mutant où les opérations ne rendent pas la
  direction passe par défaut, et préservé avec l'exemple 13 d'avant #431 ;
  l'exemple 13 de #431 échoue préservé, avec le chemin AVX-512 et sans. Vu dans
  la CI, `dev` rattrapé avec #431 à #433 : 16 sur 16 dans les quatre, le chemin
  AVX-512 pris sous Ubuntu (2) et Visual C++. Fusionnée par le mainteneur le 29
  novembre à 18 h 25 UTC (`360ec47`, tête `533b3ae`), la CI de sa tête au vert
  (six workflows, 63 contrôles).

- #439 (suite de #436 ; `todo-ve-avx512-powers-range`, vers `dev`, 3.71) : «
  within the range of their kernel » est dit des puissances entières du chemin
  AVX-512 partout où la formule courte restait (`CMakeLists.txt`, `meson.build`,
  `meson_options.txt`, `configure.ac`, `configure` régénéré par autoconf 2.72,
  `gaol_interval_core.cpp`, les trois en-têtes de configuration,
  `doc/building.md`, `setup.sh`), et deux phrases de
  `doc/compare/performance.md`, dont une écrite par `bench.py`, sont corrigées :
  elles étaient fausses hors de cette portée. Laissés courts : les phrases sur
  le build sans FMA, où aucune puissance ne prend le noyau, et celle de
  `CMakeLists.txt` sur les fonctions qui portent l'attribut. Sans changement de
  code. Fusionnée par le mainteneur le 29 novembre à 18 h 25 UTC (`287dd9a`,
  tête `1475ad0`), la CI de sa tête au vert (huit workflows, 88 contrôles, et 2
  sautés), sans #431 à #433, fusionnées après elle.

- #442 (la synthèse de VE, 3.71 ; `synthese-ve`, vers `dev`, trois commits) :
  huit puces dans l'entrée « After GAOL 5.0.2 » du `ChangeLog`, écrites d'après
  les diffs fusionnés de #431 à #433, de #435, #436, #438 et #439, et son
  introduction ; deux passages de `doc/differences.md` (la portée du noyau des
  puissances du chemin AVX-512, et les puissances de l'ensemble vide) ; le PDF
  refait (401 pages, comme avant, les mêmes 7 « Overfull »). Un relecteur
  indépendant (un sous-agent) n'a trouvé aucun point bloquant ; ses remarques
  sur le `ChangeLog`, et deux textes qui gardaient les fautes que #431 et #432
  corrigent ailleurs (`04_rounding.tex`, « in the default build » ; ce chapitre
  et `doc/using.md`, l'exemple 13 qui vérifierait chaque ligne du tableau), sont
  pris dans le commit `3563d07`, et le PDF refait, non relus. `check_branch` ne
  signale que le `ChangeLog` et `doc/differences.md`, attendu pour une
  synthèse. Laissé : VF.14 (#446). Fusionnée par le mainteneur le 29 novembre
  à 19 h 44 UTC (`82c3434`, tête `f4162c4`), la CI de sa tête finie ensuite : 61
  contrôles sur 63 réussis, les deux autres (« MinGW-w64 15.2 Release and x86 »
  et « MinGW-w64 14.2 and 15.2 Debug x64 ») arrêtés à `choco install` par une
  panne de `community.chocolatey.org` (503 et 504), non relancés. `dev` à
  `82c3434`, du même arbre, a passé le premier ; avec #442, il ne manque sur cet
  arbre que MinGW-w64 15.2.0 x64 Debug (la relance de `dev` est annulée par la
  fusion de #440).

- #440 (VF.10 ; `todo-vf10-performance-cache-key`, vers `dev`, 3.72) : la clé du
  cache de la base, dans `performance.yml`, prend 16 chiffres de l'empreinte
  (`hashFiles()`) de `performance.yml` et de `performance-ab.sh`, qui
  contiennent toutes les options ; elle avait le nom du job. Écarté : la ligne
  de la matrice seule, qui laisse de côté l'environnement du job et le script.
  L'étape s'arrête si l'un des deux fichiers manque. Sur un runner (branche
  jetable `experiment-vf10`, run 46297586372, Ubuntu 24.04 arm64), avec des
  options changées sous le même nom, la clé de `dev` relit la base sans l'option
  et la nouvelle la reconstruit ; quand rien ne change, la base est relue, ce
  que #425 n'avait pas vu. Dans la CI, l'empreinte est dans la clé des 20 jobs
  qui ont un cache, et un second passage de « Visual Studio 2026 arm64 » a relu
  la base du premier. `doc/continuous-integration.md`, le manuel. Fusionnée par
  le mainteneur le 29 novembre à 21 h 46 UTC (`e70c467`, tête `1e32948`), la CI
  de sa tête au vert (sept workflows, 85 contrôles).

- #441 (VF.12 ; `todo-vf12-audit-machines`, vers `dev`, 3.72) : « on each kind
  of machine » devient la liste des machines que l'audit des trois builds
  contrôle (Ubuntu x86_64 et arm64 avec GCC et Clang, Debian i386 et armhf,
  macOS arm64 et x86_64, MSYS2 UCRT64 et MINGW32, Cygwin : 11 configurations)
  dans `doc/three-builds.md` et l'en-tête de `build-systems.yml`, ou un renvoi à
  elle (`doc/building.md`, `.github/audit/README.md`, le manuel), et « on 64-bit
  ARM too » là où la phrase parle de l'ARM 64 bits. Deux listes du chapitre 2 du
  manuel n'avaient pas Cygwin, que #430 a ajouté ; le relecteur a trouvé la
  seconde. Fusionnée par le mainteneur le 29 novembre à 21 h 52 UTC (`a3ff027`,
  tête `d203a63`), la CI de sa tête au vert (six workflows, 63 contrôles).

- #443 (VF.11 ; `todo-vf11-numbers-products`, vers `dev`, 3.72) : pourquoi
  `numbers` est plus lent sous couverture sur certains runners. 81 % de son
  temps est dans le produit des grands entiers des tests (`Natural`,
  `tests/gaol_tests.h`), à `-O0`, compté par des instructions verrouillées
  (`-fprofile-update=atomic`), dont le coût dépend du processeur (2,0 à 2,4 ns
  sur les EPYC 7763 et 9V74, 4,4 à 6,1 ns sur l'EPYC 9V45 et les Xeon), et
  quatre tests tournent à la fois sur deux cœurs (1,8 à 2,3 fois le temps d'un
  seul sur les Xeon, 1,1 à 1,2 sur les EPYC) : l'écart est celui des
  processeurs, non d'AWS et d'Azure. Le produit lit ses chiffres par pointeurs
  (`resize()` au lieu d'`assign()`), et `decimal()` (`tests/numbers.cpp`) fait
  les puissances de 5 par 13. Sur 12 runners (branche jetable `experiment-vf11`,
  run 46298491780), `numbers` passe de 66 à 321 s à 16 à 86 s dans un `ctest` de
  quatre tests à la fois ; dans la CI, de 115 à 275 s à 29 à 91 s avec les
  sanitizers (un run des huit configurations, comparé à #440). Les mêmes
  contrôles (177 930 en Debug, 433 432 en Release avec GCC 12.2 pour aarch64),
  les mêmes lignes couvertes (13 278 sur 14 903), 400 000 produits tirés au
  hasard sans différence, et des mutants tous vus. Aucun délai ne change.
  Laissé (3.72) : les délais relevés de `numbers`, et les autres tests, encore
  lents sous couverture sur les Xeon (`arithmetic` 177 à 212 s, sans délai avec
  CMake).
  `doc/continuous-integration.md`, le manuel. Fusionnée par le mainteneur le 29
  novembre à 22 h 12 UTC (`4265451`, tête `bc4ed7e`), la CI de sa tête au vert
  (six workflows, 63 contrôles, un job MinGW-w64 relancé : Chocolatey répondait
  504).

- #444 (VF.13 ; `todo-vf13-examples-count`, vers `dev`, 3.73) : les étapes « The
  examples » de `buildsystems-autotools` et de `buildsystems-meson` échouent si
  aucun exemple n'a tourné, comme `ctest` avec `--no-tests=error` : elles
  cherchent la ligne « # PASS: » de `examples/test-suite.log`, ou « Ok: » de la
  sortie de `meson test`. Les commandes mêmes des étapes, sans exemples,
  sortaient 0 et sortent 1 (autotools sans `--with-examples`, meson sans
  exemples ni tests, meson avec les tests seuls). Vu dans la CI : 16 exemples
  comptés dans les quatre configurations. Laissé : `TODO.md` VF.16. Fusionnée
  par le mainteneur le 30 novembre à 8 h 32 UTC (`6aae4bc`, tête `fcd9844`), la
  CI de sa tête au vert (cinq workflows, 62 contrôles).

- #445 (hors des points ; `todo-ci-chocolatey-retry`, vers `dev`, 3.73) :
  l'étape « MinGW-w64, from Chocolatey » de `windows-mingw` fait jusqu'à quatre
  essais de `choco install`, espacés de 30, 60 et 120 s ; elle en faisait un, et
  la panne de `community.chocolatey.org` du 29 novembre (503 et 504) a fait
  échouer deux jobs de #442 et trois de `dev`. Une panne de plus d'une heure,
  comme celle-là, les ferait encore échouer. Vérifiée avec un faux `choco` (0,
  1, 3 et 4 échecs). Dans la CI, les 16 configurations ont installé leur
  compilateur au premier essai : une relance après un vrai échec reste à voir.
  `doc/continuous-integration.md`. Laissé : `TODO.md` VF.17. Fusionnée par le
  mainteneur le 30 novembre à 8 h 45 UTC (`f803ffe`, tête `9ebdbb0`), la CI de
  sa tête au vert (cinq workflows, 62 contrôles).

- #446 (VF.14 ; `todo-vf14-avx512-inverse-bound`, vers `dev`, 3.73) : sur le
  chemin AVX-512, `pow(x, n)` et `pown(x, n)` de `n <= -2` ne lèvent plus «
  inexact » (865 217 appels sur 963 620 d'une sonde avant, 0 après, GCC 15.2 et
  Clang 21) : la borne K de l'erreur est calculée par l'arrondi de l'instruction
  (`pown_er_bound_inverse()`, `gaol_interval_avx512_impl.h`), comme le reste du
  noyau, au lieu de doubles scalaires dans la direction du programme ;
  `pown_bound_inverse_first()` est son premier terme, commun aux deux codes. Les
  bornes (6 394 000 puissances, mêmes condensats) et le temps ne changent pas.
  `tests/rounding_direction.cpp` vérifie qu'aucun des cinq drapeaux d'IEEE 754
  n'est levé sur ce chemin (43 578 et 1 884 contrôles), et
  `tests/arithmetic.cpp` fixe deux puissances de [1 + 2^-52] dont les bornes
  dépendent de K, qu'aucun test ne fixait (le relecteur : quatre mutants
  survivaient) ; quatre mutants de plus dans `mutate.py` (114). Le relecteur a
  comparé K, pour tous les m de 2 à 2^31, à l'ancien code vers le haut : bit à
  bit le même. Les textes de `doc/differences.md` et du manuel deviennent vrais,
  l'ensemble vide à part (`TODO.md` VF.18). `doc/tests.md`,
  `tests/tools/pow/README.md`. Laissé : `TODO.md` VF.18. Vu dans la CI, le
  chemin pris : Intel SDE sous Windows (cinq configurations, Visual C++ 2022 et
  2026, clang-cl) et sous Linux (quatre), tous sur des processeurs qui ont
  AVX-512 (3.73), et sans SDE un EPYC 9V74 (Visual C++ 2026 et clang-cl) et un
  Xeon 6975P-C (GCC). Fusionnée par le mainteneur le 30 novembre à 8 h 46 UTC
  (`12a82ac`, tête `c622a27`), la CI de sa tête au vert (six workflows, 84
  contrôles, le job MSYS2 CLANGARM64 relancé : `pacman` disait la signature des
  dépôts MSYS2 « unknown trust », avant toute compilation).
- #447 (hors des points ; `pow-integer-dispatch-simplify`, vers `dev`, 2 commits)
  : `gaol_pown_ll()` seule pour les puissances entières de tout type,
  `gaol_pown(int)` et `gaol_uipow(unsigned)` fusionnées dedans, le fast path
  `n == 2` → `sqr()` préservé, le chemin AVX-512 ER préservé via
  `pown_checked()` pour les `n` dans les ints ; les wrappers inline de
  `gaol::pow` et `gaol_ieee1788::pown` convertissent en `long long` ;
  `integer_power()` appelle directement `gaol_pown_ll()`. Banc A/B
  (`performance-ab.sh --lines`, 9 runs, meilleur de 9) : aucune régression
  (`pow(x, 2)` −0.2 %, `pow(x, 3)` +0.9 %, `sqr(x)` −5.3 %, lignes longues
  ±0 à +4.5 %). Changement de comportement : `pow(empty, n)` pour `n` au-delà
  de `INT_MAX` retourne avant le check de direction, comme pour un `long long`.
  Fusionnée par le mainteneur le 30 novembre (`75f38b16`, tête `b2076a20`).

- #450 (hors des points ; `ccr-4b804c08-dwd7tn`, vers `dev`, 6 commits, 3.74) :
  le CORE-MATH vendu passe de `0b2ae6d1` (27 octobre) à `4531625f`, la tête de
  `master` de l'amont au 30 novembre (97 commits plus loin), par la copie
  complète de l'amont et la fusion à trois voies des changements `/* GAOL */` :
  21 fichiers en portent, 13 ont aussi été changés par l'amont, 7 se fusionnent
  sans conflit (`pow.c`, `tan.c`, `log1p.c`, `cosh.c`, `sinh.c`, `tanh.c`,
  `sinpi.c`) et 6 sont résolus à la main : `cbrt.c`, `rsqrt.c` et `asinpi.c` (la
  branche `__CYGWIN__` de l'amont tombe dans le bloc que le patch 6 de GAOL a
  remplacé : les lignes de GAOL restent), `atan2/tint.h`, `sin.c` et `cos.c`,
  dont la nouvelle `reduce_large()` est portée sur `gaol_u128_*()` avec les
  lignes de celle de `sin.c`, et la comparaison corrigée par l'amont (`c1u <=
  s1u`) écrite `!gaol_u128_gt(c1u, s1u)`. Ce que l'amont corrige et que GAOL
  reprend : `exact_pow()` de `pow` convertissait `E·y` en `int64_t` au-delà de
  2^63 (le `pow` vendu rendait 1 pour 2^265 à la puissance
  `0x1.5b5e5d4dad97fp+1015`, dans les quatre sens, et `gaol::pow([2^265],
  [0x1.5b5e5d4dad97fp+1015])` valait `[0x1.fffffffffffffp-1, 1]`, un encadrement
  faux ; c'est maintenant `[DBL_MAX, +oo]`) ; `qint_toi()` et `qint_tod()` (un
  décalage négatif, un décalage de 64, une puissance juste au-dessus de 2^-1075
  arrondie à 0 au plus près) ; `set_dd()` de `tan.c` ; `cos.c` (`c1u <= s1u` et
  un chemin rapide à part pour |x| ≥ 2^31, `cr_cos_large()`). Sur les 137
  entrées que l'amont a ajoutées à `pow.wc` pour ces défauts, le `pow` de `dev`
  se trompait sur 136 (295 résultats faux sur 548), celui de l'import sur aucune
  (mpmath, 3 000 bits). Test : `pow_beyond_the_doubles()` de
  `tests/core_math.cpp` (vingt puissances dans les quatre sens, trois
  encadrements ; 28 vérifications échouent avec les `pow.c` et `pow.h` de `dev`)
  et `tests/tools/pow/beyond_values.py`, qui recalcule la table (20 lignes, 0
  écart). Comparaison avec l'arbre de `dev` : 19 fonctions, les mêmes bits dans
  les quatre sens sur 32 millions d'arguments ou de couples chacune, avec le
  type natif et avec les moitiés forcées. Le relecteur (un sous-agent) a refait
  l'import, la fusion et la table : aucun défaut dans l'import, trois corrigés
  ensuite : `check_internal`, un motif de plus du `.gitignore` de CORE-MATH,
  dans `CPACK_SOURCE_IGNORE_FILES` (l'archive de CMake avait un fichier de plus
  que `git archive` : l'étape de `buildsystems-dist` aurait échoué) ; 13 des 17
  arguments de `cos_accurate_path()` au-delà de 2^31 qui ne prenaient plus le
  chemin précis depuis `cr_cos_large()` (0,8 % des arguments le prennent
  maintenant), remplacés par 13 de mêmes caractéristiques, la mutation donnant
  ses verdicts d'avant (15 erreurs sur 17) ; le mutant M04 de
  `tests/tools/cos/mutate.py`. `3rd/Makefile.am` et `Makefile.in` (les deux
  fichiers nouveaux de l'amont), `tests/Makefile.am` et `Makefile.in`,
  `doc/tests.md`, `doc/tools.md`, `3rd/README.md`. Laissé : les patches 1 et 6
  de la série #125 ne s'appliquent plus à la nouvelle tête (`TODO_AFTER.md` 2.6)
  ; le `is_exact()` de `pow` (patch 9) n'est pas corrigé par l'amont, et
  `pow_rounded_up()` garde son cas des |y| ≥ 2^1013. Fusionnée par le mainteneur
  le 1er décembre à 11 h 42 UTC (`7dc5789f`, tête `9f5cd79`), la CI de sa tête
  au vert (huit workflows, 90 contrôles : 88 réussis et 2 sautés, l'étiquette et
  la Release, sans relance).

- #448 (VK.1 ; `todo-vk1-rounded-code-in-library`, vers `dev`, 3.75) : les
  en-têtes installés deviennent justes sans les options de GAOL, que #449
  retire ensuite des trois builds. Compilés sans elles, ceux de `dev` avaient
  d'autres défauts que les trois fonctions de l'estimation, tous reproduits :
  `round_ties_to_away([-1.5])` valait `[-1]` (Clang avec SSE4.1) ;
  `gaol_fma()` de trois constantes était évalué au plus près ; un opérande vide
  levait « invalid » (Clang 18 et 21 : jusqu'à 204 contrôles de
  `rounding_direction` sur x86-64, 270 sur arm64) ; sous DAZ, une borne
  subnormale était vue nulle (Clang 20 et 21), et une constante subnormale du
  programme lue à la place d'une borne (GCC 11 à 16 avec ou sans les options,
  donc `dev` et 5.0.2 aussi) ; `interval(0ULL)` valait `[-0, -0]` vers le bas.
  Avec GCC 11 et 15, `gaol_fma(v, v, 0)` calculé vers le bas puis vers le haut
  donnait deux fois le premier, même avec `-frounding-math` (bogue GCC 34678 ;
  `dev` et 5.0.2 aussi). Ce qui change : `width()`, `mid_rad()`, `rad()`,
  `floor()`, `ceil()`, `integer()`, `trunc()`, `round_ties_to_away()` et
  `is_an_int()` sont compilées dans la bibliothèque, et `bound_floor()` et ses
  voisines passent dans `gaol/math/gaol_double_op.h`, non installé ;
  `gaol_fma()` est l'instruction dans une asm volatile (`vfmadd231sd`,
  `fmadd`) où la bibliothèque l'a (nouvelle macro `GAOL_USING_FMA_INSTRUCTIONS`
  de la configuration, que CMake et meson décident par un contrôle compilé avec
  les options de la bibliothèque), et un appel de `fma_exact()` ailleurs ; les
  comparaisons des bornes (`opaque_less()`, `opaque_less_equal()`,
  `opaque_equal()`, `valid_bounds()`, les relations, `is_empty()`) sont une asm
  `ucomisd` avec GCC pour x86 (un drapeau, ou l'octet que `setae`, `sete` et
  `setnp` écrivent : GCC traduit `=@ccae` et `=@ccnp` en `fcmovnc` et `fcmovp`,
  que l'assembleur refuse), les intrinsèques de `ucomisd` avec Clang et Visual
  C++ pour x86, une asm `fcmp` sur arm64, ou les bits ; `sqrt()` prend la part
  de `I` dans [0, +oo] par deux comparaisons. `gaol_core::gaol_pown()` et
  `gaol_uipow()`, que #447 retirait, rétablies le 1er décembre, sont retirées
  de nouveau le 2 : un programme de 5.0.x qui calcule une puissance entière ne
  se charge plus avec la nouvelle `libgaol.so.5` (3.75). Tests :
  `tests/tools/asm-order/check_inline.py` remplace `inline.cpp` (14 fonctions
  qui arrondissent sur les anciens en-têtes pour x86-64, aucune maintenant hors
  de l'asm de `gaol_fma()`) ; `rounding_direction` sous FTZ, DAZ et FZ (440
  échecs avec les comparaisons d'avant et GCC 15, 78 avec Clang 18 sans les
  options, 121 avec Visual C++ pour arm64 dans la CI), les choix faits sur
  `is_empty()`, les entiers 0 et les choix de `float`, `double` et `long double`
  sur les relations ; `functions_of_constants()`, dans
  `tests/other_functions.cpp` ; `.github/scripts/tests.sh` construit quatre
  tests sans aucune option.
  Performances (`performance-ab.sh`, i7-1185G7, GCC 15 / Clang 21) :
  `interval(a, b)` −32 % avec Clang, `sqrt(x)` −11 % / −18 %, `floor(x)` −18 %
  / −9 %, `x <= y` +24 % / +38 % (le `setae` d'`is_empty()`, *décidé le 1er
  décembre*), `x | y` +17 % / −14 % ; Apple M2 : `floor(x)` −31 %,
  `interval(a, b)` +6 % ; `gaol_fma()` au coût de l'instruction (0,32 ns),
  sauf Horner avec GCC (0,26 au lieu de 0,14 ns). Relue en sept passages par
  cinq relecteurs indépendants, dont un neuf sur toute la branche à la demande
  du mainteneur (un point bloquant, corrigé : le constructeur NEON avec GCC 14
  sous FZ) et un qui a comparé 74 millions d'exécutions (0 faux). Laissé :
  `is_entire()` (#451), `rounding_direction` à `-O0` sur i386 (#452), le
  téléchargement de ninja (`TODO.md` VF.17), `/arch:AVX2` de clang-cl pour
  arm64 (VF.19), les symboles en double sous Windows (3.75). Fusionnée par le
  mainteneur le 2 décembre à 21 h 17 UTC (`6e886a0b`, tête `e2291b25`), la CI
  de sa tête au vert (82 contrôles : 80 réussis et 2 sautés).

- #449 (VK.2 à VK.10 ; `todo-vk-no-consumer-options`, vers `dev`, 3.75) :
  `gaol::gaol`, les deux `gaol.pc` et `gaol_dep` ne donnent plus au code
  utilisateur que l'en-tête et la bibliothèque (`-I` et `-lgaol`) ; les options
  de GAOL (`-frounding-math -ffp-contract=off -fno-fast-math`, `/fp:strict`,
  `-mfma`, `/arch:AVX2`, `-msse2 -msse3`, `-fno-section-anchors`) restent à
  GAOL et à CORE-MATH, PRIVATE ; `-mno-daz-ftz` n'est plus donnée à l'édition
  de liens (`rounding_direction` lié avec `-Ofast` sans elle : 1 425 858
  contrôles avec GCC 15, 1 469 434 avec Clang 21, aucun échec) ;
  `GAOL_U128_FORCE_EMULATION` devient PRIVATE et `GAOL_FMA_FORCE_SOFTWARE` est
  écrit par CMake dans `gaol_configuration.h`. Sur x86 32 bits seulement,
  `-msse2 -mfpmath=sse`, `-faligned-new=8` (MinGW-w64) et `-msse2` (clang-cl)
  restent donnés, l'ABI ne changeant pas (*décidé le 30 novembre*). `/fp:strict`
  n'est plus exigé que des sources de GAOL ; un projet en `-ffast-math` est
  maintenant refusé par `gaol/gaol_config.h`, sauf suivi de `-fno-fast-math`, et
  les options qu'aucune macro ne montre (`-fno-honor-nans` seule avec Clang...)
  arrivent aux fonctions en ligne : documenté, la suite est la tâche VM. Les
  trois builds compilent les tests et les exemples sans les options, sauf
  `compoundm1`, `core_math`, `extended_precision`, `misc` et l'exemple 13 ;
  `tests/find_package`, `tests/fetch_content`, `.github/scripts/tests.sh` et
  `tests/meson_subproject/check_flags.py` refusent toute option donnée de plus,
  et échouent quand on en remet une ; `tests/fp_strict` est récrit ; en CI,
  `.github/scripts/library-flags.sh` lit les options de la bibliothèque dans le
  build. `doc/using.md` (première section récrite), `doc/three-builds.md`,
  `building.md`, `tests.md`, `continuous-integration.md`, `accuracy.md`,
  `tools.md`, le `README.md`, `examples/*.md` et le manuel. Relue deux fois :
  trois points bloquants, corrigés (les options qu'aucune macro ne montre, neuf
  phrases fausses, `core_math` et `compoundm1` sans les deux moitiés de
  `gaol_u128`), puis rien de bloquant sur l'ensemble fusionné avec #447 (32
  programmes sans aucune option contre une bibliothèque de GCC 15, sans échec).
  Laissé : `-fno-fast-math` et les options qu'aucune macro ne montre
  (`TODO.md` VM), les avertissements d'automake sur les `CXXFLAGS` des tests
  (une branche, 3.75), les mesures de `doc/compare` (`TODO.md` VF.20), un échec
  intermittent de `reverse` sous Rosetta (`TODO_AFTER.md` 4.8). Fusionnée par le
  mainteneur le 2 décembre à 21 h 42 UTC (`d5670fdd`, tête `0798617f`), la CI
  de sa tête au vert (68 contrôles : 66 réussis et 2 sautés ; un job universel
  de macOS 26 a passé au troisième essai, `reverse` ayant échoué sous Rosetta :
  `TODO_AFTER.md` 4.8).

- #452 (hors des points ; `rounding-direction-i386-o0`, vers `dev`, 3.75) :
  `rounding_direction`, compilé sans mise en ligne (`-O0`, `-fno-inline`) pour
  x86 32 bits, échouait sur 9 des 12 lectures de subnormaux faites avec
  l'exception « underflow » activée (« died on SIGFPE »), avec ou sans les
  options, sur `dev` aussi. Ce n'est pas un défaut de GAOL : sur i386, une
  fonction rend son `double` dans `st(0)`, et l'appelant qui le range en
  mémoire (`fstpl`) signale tout subnormal quand l'exception est activée, exact
  ou non. Quand `__i386__` et `__NO_INLINE__` sont définis, ces lectures ne
  sont plus faites avec l'exception activée, et le test le dit ; elles restent
  contrôlées sans elle. `doc/using.md`, `doc/tests.md` et le manuel
  (`04_rounding.tex`, `14_tests_ci.tex`) disent la limite. Vérifié dans un
  conteneur i386 (GCC 14) : `dev` 9 échecs en Debug, la branche aucun ; toute
  la suite en Debug et en Release (59). Rien pour `doc/differences.md` : le
  code de GAOL ne change pas. Fusionnée par le mainteneur le 2 décembre à 21 h
  46 UTC (`03b8667`, tête `d566ecd`, la fusion de `dev` avec #449 faite par la
  session trois minutes avant ; la CI de sa tête précédente, `3a41f2f`, était
  au vert : 63 contrôles).

- #451 (hors des points ; `is-entire-quiet`, vers `dev`, 3.75) :
  `x.is_entire()` levait « invalid » pour un `x` vide dans une boucle compilée
  par GCC 12 à 15 avec les intervalles FPU : GCC compile `x != -oo` en « non
  ordonné, ou `x >= -DBL_MAX` », qu'il vectorise en `cmpnltpd`, qui signale.
  Avec GCC, `is_entire()` compare maintenant les bits des bornes à ceux de −∞
  et de +∞ (`gaol_detail::bound_bits()`) ; les autres compilateurs gardent `==`.
  `rounding_direction` : quatre boucles de plus (`!x.is_entire()`, des choix
  faits sur elle), et l'univers parmi les opérandes ; avec l'ancien
  `is_entire()`, GCC 15 FPU `-O3`, 4 échecs (le drapeau, et SIGFPE quand
  l'exception est activée), GCC 11 aucun. Coût avec GCC 15 FPU : +8 % à +21 %
  dans une boucle qui compte (0,35 à 0,50 ns par élément), accepté pour ne
  lever aucune exception à tort. `doc/using.md`, `doc/tests.md`, le manuel
  (`04_rounding.tex`). `dev` y est fusionnée après #448 (`b48b0116`, le
  conflit de texte de `doc/tests.md` résolu en gardant les deux phrases), puis
  après #449 par le mainteneur (`e442c56`). Fusionnée par le mainteneur le 2
  décembre à 21 h 47 UTC (`dae160ae`, tête `e442c56`) ; la CI de `b48b0116`
  avait commencé, celle de `e442c56` et celle de `dae160ae` tournaient à la
  fusion (3.75).

- #458 (hors des points ; `is-entire-bits-clang`, vers `dev`, 3.75) : la CI de
  `dev` était rouge depuis la fusion de #451 (`dae160ae`) : avec Clang 14 (le
  job « Ubuntu 24.04 x86_64, Clang (5 configurations) »), `rounding_direction`
  levait « invalid » dans la boucle `(x[i].is_entire() ? 1.5 : c) > 2.0`, et
  mourait sur SIGFPE quand l'exception était activée. #449 compile les tests
  sans `-frounding-math`, comme un programme, et #451 gardait `==` hors de
  GCC : Clang 14 fait du test des deux bornes des intervalles SSE2 des
  comparaisons signalantes avec +∞ (`cmplesd`), sans branche. La CI de chacune
  était verte, celle de #451 faite avant la fusion de #449. `is_entire()` teste
  maintenant les bits des bornes (`gaol_detail::bound_bits()`) avec tous les
  compilateurs. `rounding_direction` : une boucle de plus, la négation (70
  boucles) ; avec l'ancien `is_entire()`, Clang 14, 4 échecs (dans un
  conteneur Ubuntu 24.04, comme la CI), la branche aucun. Une sonde, non
  gardée, d'un choix de doubles fait sur chacune des 59 relations du test :
  seules celles de `is_entire()` échouent avec Clang 14, aucune avec Clang 17
  et 21 ni avec GCC 15. Coût avec Clang 21 : de −0,20 à +0,16 ns par élément
  selon la boucle ; avec GCC, le code ne change pas. `doc/using.md`,
  `doc/tests.md` (et « 70 loops », faux depuis #451), le manuel
  (`04_rounding.tex`, `14_tests_ci.tex`), et l'exemple de
  `-fno-honor-infinities` seule (`doc/three-builds.md`, `02_installation.tex`,
  `gaol/gaol_config.h`), qui ne vaut plus qu'avec les intervalles FPU de Clang
  21. Relue par un relecteur indépendant : rien de bloquant. Fusionnée par le
  mainteneur le 3 décembre à 16 h 36 UTC (`8f991fb6`, tête `261b05d2`), la CI
  de sa tête au vert (85 contrôles, Clang 14 compris).

- #453 (hors des points ; `automake-cxxflags-warnings`, vers `dev`, 3.75) :
  `autoreconf -Wall` avertissait deux fois que `CXXFLAGS` est une variable de
  l'utilisateur : `tests/Makefile.am` et `examples/Makefile.am` le redéfinissent
  (`@GAOL_USER_CXXFLAGS@`) pour compiler les tests et les exemples comme un
  projet, depuis #449. `AUTOMAKE_OPTIONS = -Wno-gnu` dans ces deux fichiers,
  avec un commentaire (pourquoi `CXXFLAGS`, et pourquoi les options de la
  bibliothèque ne peuvent pas passer dans `AM_CXXFLAGS`), et les deux
  `Makefile.in` régénérés. Limite : toute la catégorie « gnu » d'automake se
  tait dans ces deux fichiers ; les avertissements de la catégorie
  « override » (`tags`, `TAGS`, `pdf`) restent, comme avant. Vérifié :
  automake 1.18.1, 2 avertissements « user variable » sur `dev`, aucun sur la
  branche, les `Makefile.in` identiques à ceux qu'`autoreconf` produit. Relue
  par un relecteur indépendant (sur la base de #449) : aucun défaut.
  Fusionnée par le mainteneur le 3 décembre à 16 h 42 UTC (`697b63a3`, tête
  `923f5dde`) ; la CI de sa tête n'échouait qu'avec Clang 14 (61 contrôles
  réussis, 1 échoué), la cause que #458, fusionnée six minutes avant, répare.

- #454 (hors des points ; `doc-objects-of-5.0`, vers `dev`, 3.75) : un
  programme compilé avec les en-têtes de 5.0.0 à 5.0.2 ne se lie plus, ou ne
  se charge plus, avec la bibliothèque de `dev`, sans que `doc/building.md` ni
  le chapitre 2 du manuel le disent : les puissances entières de 5.0.x
  appellent `gaol_core::gaol_pown()` ou `gaol_uipow()`, retirées de la
  bibliothèque par #447, ce que #448 garde (le soname reste `libgaol.so.5`) ;
  et sous Windows, avec la
  bibliothèque statique, neuf fonctions en ligne en 5.0.x et passées dans la
  bibliothèque par #448 (`width()`, `mid_rad()`, `floor()`...) laissent dans
  l'objet une copie COMDAT que l'éditeur de liens de PE/COFF ne concilie pas
  avec la définition de la bibliothèque. Un paragraphe dans `doc/building.md`,
  après celui du soname, et le même dans `02_installation.tex`. Vérifié dans
  un conteneur Debian avec les bibliothèques statiques de 5.0.2 et de `dev` :
  MinGW-w64 refuse le lien (GNU ld « multiple definition of ...mid_rad... »,
  LLD « duplicate symbol ») et ELF le fait ; les puissances entières n'y sont
  pas définies, sur MinGW comme sur ELF. Relue deux fois par des relecteurs
  indépendants, le texte récrit le 2 décembre après le retrait de
  `gaol_pown()` et de `gaol_uipow()` : rien de bloquant. Fusionnée par le
  mainteneur le 3 décembre à 16 h 43 UTC (`e25e55b0`, tête `cf9f1488`) ; la CI
  de sa tête n'échouait qu'avec Clang 14 (62 contrôles réussis, 1 échoué), la
  cause que #458 répare.

### 2.4 Fermées sans fusion

- **#29** (2 octobre) : « The three builds made alike », de `configure-clean`
  vers `MATH-CORE`. Chemin décidé le 3 octobre (point 34) : une fois
  `configure-clean` fini, la fusionner dans `MATH-CORE`, puis `MATH-CORE` dans
  `master`, puis étiqueter `v5.0.0` (voir `TODO.md`, tâche PJ).
- **#38** (29 septembre) : « [WIP] Fix failing GitHub Actions job Visual Studio
  2026 x86 Release ».
- **#52** (30 septembre) : ouverte par erreur de la branche de la session vers
  `master` ; son document, `doc/math-libraries.md`, est entré par `d6c8ac1`.
- **#116** (13 octobre) : pull request jetable, qui n'a servi qu'à lancer la CI
  (les tests de `numbers` sous les modes qui mettent les sous-normaux à zéro sur
  ARM).
- **#153** (20 octobre) : `width()` et `bisect()` avec `GAOL_PRESERVE_ROUNDING`
  sur arm64 ; elle avait la même correction que #150, qui l'a fusionnée ; sa
  branche `todo-fpcr-gcc-hoisting` est supprimée.
- **#168** (23 octobre) : le noyau mixte du produit FPU, une expérience pour le
  banc A/B, fermée par le mainteneur après lecture des tableaux (voir
  `TODO_AFTER.md`).
- **#195** (25 octobre) : « [EXPÉRIENCE] Quotient NEON : deux divisions
  scalaires (ne pas fusionner) », une pull request jetable demandée par le
  mainteneur pour chercher pourquoi `x / y` de clang-cl est plus lent en NEON
  qu'avec le FPU (#192) : deux divisions scalaires à la place de la division
  vectorielle sont plus lentes sur le Neoverse N2 (de 5,36 à 6,17 ns avec
  clang-cl, de 5,40 à 6,30 avec Visual C++) et sur l'Apple M2 (de 2,38 à 2,76
  ns), si bien que la perte n'est pas dans la division ; fermée sans fusion, sa
  branche `experiment-neon-scalar-div` est supprimée (voir 2.3, #225, et
  `doc/simd.md`).
- **#211** (27 octobre) : « Contrôle de l'A/B de #209 », une pull request
  jetable demandée par le mainteneur : la base contre la base plus une fonction
  que rien n'appelle, pour savoir si les inversions de `x / y`, `sqr(x)` et `x -
  y` de #209 viennent du code ; elle ne les reproduit pas (`x - y` 65,17 puis
  65,30 ns) ; fermée sans fusion, sa branche `todo-ai-ab-control-tmp` est
  supprimée.
- **#214** (27 octobre) : « Mesure de #206 (a) avec Visual C++ x86 », une pull
  request jetable : une base qui a les deux lignes de #206 (`nth_root(x, 3)` et
  `asinpi(x)`) contre cette base plus #206, dans le banc A/B de la CI ; fermée
  sans fusion, sa branche `todo-ai-ab-206-head-tmp` est supprimée.
- **#221** (28 octobre, fermée le 29) : « [EXPÉRIENCE] » du noyau court du
  quotient NEON, un brouillon jetable : la même idée que #225, pour lire le banc
  A/B du Neoverse N2 avant d'en faire une vraie pull request ; remplacée par
  #225 et fermée sans fusion (*décidé le 29 octobre*), sa branche
  `experiment-pg8-neon-div` est gardée.
- **#226** (29 octobre) : une pull request jetable, le code de #222 empilé sur
  une base qui a déjà la ligne `nth_root(x, -2)`, pour lire dans le banc A/B du
  Neoverse N2 le gain que #222 ne pouvait pas donner (la ligne n'existe pas dans
  sa base) : 1,57 fois avec GCC 13.3, 1,09 avec Clang 18 ; fermée sans fusion,
  ses branches `experiment-pg2-row` et `experiment-pg2-n2` sont gardées.
- **#233** (29 octobre) : « Essai jetable : x * y de NEON, le test de NaN hors
  ligne », la première version de #235, un appel hors ligne à la place des
  instructions `asm` vides : 1,29 fois plus rapide avec Clang 18, mais 15 % plus
  lent avec GCC et 8 à 23 % avec Visual C++ (un appel force un cadre de pile) ;
  remplacée par #235 et fermée sans fusion (*décidé le 29 octobre*), sa branche
  `experiment-pg-neon-mul` est supprimée.
- **#240, #241, #252 et #253** (30 octobre) : les variantes jetables du noyau
  NEON de `max` et `min` de #239, F3 (mots entiers, résultat par un registre
  vectoriel : M2 0,81, +33 à +38 % sur un opérande vide), F6 (voies
  vectorielles, validation entière du résultat : 0,94 et neutre sur le M2 ; N2
  avec Clang 0,96, une perte, dit le commentaire de fermeture de #241), F4b (+6
  à +11 %)
  et F4b2 seule (#253, celle que #239 a reçue par un commit) ; fermées sans
  fusion, leurs branches `experiment-pg-neon-maxmin-f3`, `-f6`, `-f4b` et
  `-f4b2` sont gardées.
- **#243 et #244** (30 octobre) : les variantes jetables de `x / y` et `x %= y`
  de NEON qui mettent les tests de NaN et de zéro sur les bits (`inv-divtests`,
  puis avec l'échange des voies par tables) : plus lentes sur le M2 (+3 à +5 %,
  la ligne de 13 opérations +10 %), le diviseur borne le N2 (llvm-mca) ; fermées
  sans fusion, leurs branches `experiment-pg-neon-divtests` et `-divtests-tbl`
  sont gardées (`TODO_AFTER.md`, 3.7).
- **#251** (30 octobre) : la variante jetable de #250 qui teste `d` sur ses bits
  (N2 `x / d` ×1,14 avec Clang et ×1,05 avec GCC, M2 0,736 contre 0,846), qui
  change deux drapeaux ; **refusée** par le mainteneur (`TODO_AFTER.md`, 3.8) ;
  sa branche `experiment-pg-neon-double-ops-bits` est gardée.
- **#254 à #261** (30 octobre) : les huit pull requests jetables de l'étude du
  placement de Visual C++ arm64 (les cartes du lien sur deux bases,
  `experiment-pg-vcarm-map` et `experiment-pg-vcarm-seg`, et les quatre pull
  requests de la tâche PG empilées sur chacune) ; fermées avec #262, leurs
  branches (`experiment-pg-vcarm-map`, `experiment-pg-vcarm-seg` et les
  `experiment-pg-vcseg-*`) sont gardées (les commentaires de fermeture disaient
  « jusqu'à la fusion de #262 »).
- **#246, #247, #277 et #278** (31 octobre) : les essais de l'étude de `x <=
  y` : #246 (`todo-pg-xle-exfirst`, `*this` vide, puis les bornes, puis `I`, qui
  échouait au job riscv64) et #247 (`experiment-pg-xle-ltfirst`, la comparaison
  des bornes avant les deux tests d'ensemble vide), tous deux deux fois plus
  lents que la base avec Clang sur AArch64 (N2 Clang 1,56 à 3,10 et 3,43 ns),
  puis F1 (#277) et F2 (#278), deux candidates de la nouvelle étude, dont la CI
  a trouvé le défaut de GCC 14 (12 `FE_INVALID`) ; remplacées par #279 (F2
  corrigée) et fermées sans fusion, leurs branches sont gardées.
- **#286** (4 novembre) : le « Revert » de #285 (`revert-285-std-exceptions`),
  ouvert à 8 h 35 UTC et fermé 11 secondes plus tard, sans fusion ; sa branche a
  été supprimée le même jour (3.15).
- **#320** (12 novembre) : la première forme du retrait des notes
  (`release-without-notes`, 5 commits, construite sur #319), qui changeait aussi
  les builds, la documentation et le PDF pour `configure-clean` seule. Le
  mainteneur demande que tout sauf le retrait des fichiers aille dans #319 ;
  elle est fermée le 12 novembre à 22 h 25 UTC, remplacée par #319 et #321, et
  sa branche est supprimée à sa demande (3.38).
- **#369** (15 novembre) : « Suite de PY.9 : les valeurs de référence des
  exemples 01, 02 et 04 par `textToInterval` » (`todo-py9b-reference-decimals`,
  un commit, trois fichiers), fermée par le mainteneur à 21 h 09 UTC avec le mot
  « non on ne veut pas de TextToInterval dans les exemples » : ces exemples
  gardent `interval(décimal long)` pour leurs références (3.43).
- **#373** (15 novembre) : « Échec sous Rosetta : un contrôle de `pow(x, [2])`
  qui échoue dit d'où vient sa référence vide (TODO_AFTER 4.8) »
  (`todo-rosetta-diagnostic-pow2`, deux commits, un fichier, 96 lignes ajoutées
  et 1 retirée : le diagnostic de `tests/arithmetic.cpp` que `TODO_AFTER.md` 4.8
  prévoyait, 3.43). Son contenu est dans `dev` : GitHub a fait le commit de
  fusion `cc81735` le 15 novembre à 22 h 50 UTC (parents `d9abe7d` et `89bd20d`,
  le même diff que celui de la pull request : même identifiant de patch), mais
  n'a pas marqué la pull request fusionnée : elle est restée ouverte, avec
  l'état de conflit, sans événement de fusion ni workflow du push. Le mainteneur
  dit le 16 novembre qu'elle ne marche pas ; la session vérifie que `dev`
  contient ses deux commits, qu'il compile (GCC 15, `-Wall -Wextra -Wshadow`) et
  que `arithmetic` y passe, et le mainteneur la ferme le 16 novembre à 7 h 15
  UTC. Pas de nouvelle branche ni de nouvelle pull request ; la branche
  `todo-rosetta-diagnostic-pow2` reste sur GitHub.

### 2.5 Les pull requests du 23 octobre au soir et les décisions qu'elles exécutent

Tableau repris de `TODO_mistral.md` (QK.7), complété le 24 octobre. Chacune a eu
sa relecture indépendante (sauf #168, une expérience, et #173, dont la première
exécution tient lieu de relecture) ; la CI de #165, #166 et #167 à #171 était
verte le 23 octobre à minuit.

| PR | Contenu | Décisions qu'elle exécute |
|----|---------|---------------------------|
| #165 (fusionnée) | commentaires de la CI et de `doc/compare/code/`, `setup.sh` sans `-U`, `process.md` §10, `NI` et `FS` documentés | #161 textes, #161 `setup.sh`, #160 `process.md`, #154 `NI`/`FS` |
| #166 (fusionnée) | dix jobs de plus pour le banc A/B, cache des programmes de la base, `run_perf.sh` dans le filtre, `LINE_LIST` vide | #160 filtre, jobs et cache |
| #167 (fusionnée) | Cygwin avec les drapeaux de GCC pour Windows, six directions partout, `-mavx512f`, `-march` et `-faligned-new=8` documentés | #163 |
| #168 (fermée) | noyau mixte du produit FPU | #157 piste |
| #169 (fusionnée) | le vide dans `pow`, le carré FPU | #162 |
| #170 (fusionnée) | jobs FPU x86-64 et arm64 GCC avec le sens préservé, commentaire d'`operator*=` | #157 `GAOL_RND_KEEP()` |
| #171 (fusionnée) | test des bits du signe de `x * d` | #161 |
| #172 (fusionnée) | GCC pour Windows en 32 bits : `-mfma -mprefer-vector-width=128`, un job sans FMA | #163, x86 32 bits |
| #173 (fusionnée) | Cygwin x86-64 pris en charge : `_mm_malloc`, `previous_float()`/`next_float()` aux bords des doubles, `fma_once()` et le test d'exécution de `GAOL_FMA` en `__builtin_fma`, refusé sans FMA, pas de `package_source` (CPack), un job de CI (44 tests, trois sautés) ; décidé de le porter le 24 octobre | #163, Cygwin |
| #174 (fusionnée) | les restes de Cygwin : `is_bisectable()` par `next_float()`, `std::fma` sans optimisation dit dans les docs, le manuel et l'exemple 13 | #173 |
| #176 (fusionnée) | le job Cygwin n'essaie plus les générateurs de CPack | #173, 24 octobre |

## 3. Les décisions, par date

### 3.1 Le 30 septembre

- [x] 1 : `gaol::pow([0], y)` s'écrit `<0, 0>` : c'est bon (ce sera `[0]` avec
  la décision du 13).
- [x] 5 : les tests de compilation n'existent que pour CMake : c'est bon.
- [x] 6 : le refus de MinGW-w64 avant 12 reste, avec sa vraie raison, et s'étend
  aux mingw-w64 liés à msvcrt sur x86-64 (#51). Sur x86 32 bits, les toolchains
  acceptées (mingw-w64 11) ont un `fma()` x87 qui n'est pas correctement
  arrondi, mais passent tous les tests : l'écart est accepté, les tests actuels
  sont gardés tels quels.
- [x] 10 : pas de normalisation des zéros (`-0`) des opérations d'intervalles.
- [x] 11 : l'effet de DAZ hors du lecteur devient le point 45.
- [x] 13 : `operator<<` et `intervalToText` écrivent `[a]` au lieu de `<a, a>`
  (#57).
- [x] 15 : la lecture par mot devient le point 46.
- [x] 18 : l'analyse des chiffres reste quadratique : on ne fait rien.
- [x] 24 : les opérandes vides ne lèvent plus FE_INVALID (#50, fusionnée).
- [x] 31 : les correctifs pour CORE-MATH et la glibc sont écrits dans
  `3rd/README.md` (#56).
- [x] 39, 42, 43 : cas restants corrigés directement dans `configure-clean`.
- [x] 47 : correctif d'un mot (`_WIN32`, marqué `/* GAOL */`) dans `cbrt.c`,
  `rsqrt.c` et `asinpi.c`, et un job clang-cl dans `windows.yml`.
- [x] Commits : au nom de Jordan08, une ou deux lignes, jamais de
  `Co-Authored-By` (écrit dans `.claude/CLAUDE.md`).
- [x] Les pull requests des corrections vont vers `configure-clean`.
- [x] Les questions ouvertes de chaque pull request sont reportées dans le
  `TODO.md` de `todo-status` dès qu'elles sont écrites (ce `TODO.md` est
  `todo-notes/TODO-todo-status.md` du commit 16a2f60).

### 3.2 Le 3 octobre : les questions ouvertes tranchées

Toutes les questions ouvertes du `TODO.md`, de la branche `todo-status` (son
`TODO.md` est `todo-notes/TODO-todo-status.md` du commit 16a2f60) et des
descriptions des pull requests fusionnées (#31 à #63) ont reçu une décision ou
ont été reportées. Chaque point du `TODO.md` de `configure-clean` porte sa
décision (« Décidé le 3 octobre »), et une question reportée renvoie à son issue
(commits de3c467, b293860, e5d1c0b et 1a21755 ; les corrections laissées par les
relectures des pull requests y sont les points 51 à 67, et ce qui restait de
`TODO_mistral.md` les points 68 à 71).

#### Reportées, une issue chacune

- #64 : syntaxe d'`operator>>` pour relire `os << x << ' ' << y` (point 46).
- #65 : qui envoie les correctifs à CORE-MATH, et comment (point 31). Le patch 7
  (`exact_pow()`, #63) part avec eux.
- #66 : joindre ou non l'échec de `pow --rndd` et la borne de `asinpi_acc()`
  (point 31).
- #67 : décorations ou indicateur de sortie de domaine (point 26).
- #68 : denormals-are-zero hors du lecteur, et la question de #58 sur l'écriture
  (point 45).
- #69 : signaler à mingw-w64 son `fma()` et son `round()` pour msvcrt (point 6).
- #70 : spécialiser ou non `std::less` (point 22).

#### Décidées

**Sans point**
- Les choix « à confirmer » de #29 sont acceptés.
- Licence : GAOL v5 reste sous LGPL, CORE-MATH (`3rd/math-core`) sous MIT. À
  dire clairement dans `README.md`, à côté de `COPYING.LIB` et dans le manuel.
- 34 : une fois `configure-clean` fini, fusionner `configure-clean` dans
  `MATH-CORE`, puis `MATH-CORE` dans `master`, puis étiqueter `v5.0.0`. Les
  recettes gardent `master` jusqu'à l'étiquette.

**pow, puissances, racines**
- 1 : le bloc au-delà des int reste dans `pow_standard()`.
- 2 : d'abord les corps sans vérification (`nth_root`, `modulo_k_pi()`), puis
  l'analyse des coins étendue aux bornes infinies pour `pow`.
- 3 (#63) : la racine carrée de SSE2 sur tout x86 32 bits ; pas de recherche de
  cas durs.
- 8 : `ipow_exact_dn(0)` exact ; l'ancien code SSE2 reste sous `#if 0` ; la
  garantie 5 n log2(n) 2^-104 reste (depuis, #122 a retiré ce code, et le
  point B a réécrit les puissances).
- 9 : `doc/accuracy.md` dit le cas des largeurs entre `pi_dn` et π théorique ;
  pas de drapeau `narrower_than_pi` ; les tests de `cos_or_sin()` sont dits
  mesurés.
- 50 (nouveau) : sortie anticipée de `hausdorff()` à borne infinie.

**FTZ, DAZ, exceptions flottantes**
- 4 : `gaol.pc` garde `-mno-daz-ftz` ; `-funsafe-math-optimizations` avec GCC
  9.4 est seulement documenté ; le moins unaire reste sans sonde.
- 5 : témoin positif pour `refused_options` ; essayer une vérification à
  l'exécution dans `gaol_init_cleanup.h`.
- 11 : la marque `\newinvfive` du manuel reste ; les tests DAZ tournent aussi
  sur AArch64 et ARM32.
- 24 : `is_empty()` avec `std::isunordered()` sur ARM 32 bits et POWER9 ;
  corriger `0 × oo` et le `pow` à exposant extrême ; première comparaison de
  `interval(l, r)` silencieuse ; `x &= y` avec un seul `std::isunordered()` ;
  relations sans FE_INVALID même vectorisées ; les intervalles de flottants
  gardent leurs comparaisons signalantes, sauf `intervalf::is_empty()` ; les
  trois vérifications de choix de #60 restent.

**Plateformes**
- 6 : pas de MXCSR sur x86 32 bits ; suppression de `GAOL_RND_MINGW_FENV_ONLY` ;
  mingw-w64 ARM64 refusé avant 12 ou sans `_UCRT` ; refus du x86 32 bits avant
  11 gardé ; `#warning` de `cbrt.c`, `rsqrt.c` et `asinpi.c` tu localement.
- 31 : correctif 6 sous sa forme large, après examen de `powl.c` ; `sinpi.c` et
  `log1p.c` embarqués changés dès maintenant.
- 47 : refus de clang-cl sans `/fp:strict` ; correctif 6 en entier pour Cygwin ;
  clang-cl de VS 2026 x64, x86 et arm64 ajoutés à la CI.
- GCC 12.2 sur aarch64 (#34) : contournement laissé tel quel.

**Flux, texte, exceptions**
- 12 : faire taire l'avertissement de Clang 18 sur `gaol_nerrs`.
- 14 : pointeur nul traité comme une absence d'explication ; `what()` sans
  explication, ou avec une explication vide, renvoie le nom de la classe dérivée
  ; la forme courte d'`operator<<` reste, sans réserve sur GAOL 4.
- 15 : `exceptions(eofbit)` accepté tel quel ; `\v` et `\f` laissés.
- 16 : corriger les formats `width` et `agreeing` ; `intervalToText` suit
  `interval::precision()` ; un point s'écrit `[a]`, en `hexa` aussi, et un point
  nul `[0]` ; sous une locale à virgule, garde sur `numpunct::decimal_point()`
  et texte avec un point ; pas de format de plus.
- 18 : la forme incertaine reste quadratique.

**Builds, tests, CI**
- 29 : contrôle `comma-locale.sh check` après les tests là où la locale existe ;
  `TIMEOUT` de 400 s pour `numbers` sous macOS Debug ASan+UBSan, en gardant 30
  tirages en Debug (le commentaire de `d78af72`, qui les attribue à la lenteur
  des flux, est à corriger) ; jobs Ubuntu 22.04 vers `ubuntu-24.04`.
- 41 : corriger le sous-projet meson.
- 42 : adoucir le texte sur l'alias `python.exe` ; ajouter au manuel le cas
  résiduel de `USERPROFILE` ; la documentation plutôt qu'un changement de
  l'ordre `python3`, `python` est confirmée.
- 43 : pas d'étape `pwsh` ; l'étape autoconf de `build-systems.yml` est limitée
  à `matrix.cfg.configure == ''` ; les `?` du message de `configure.ac` et le
  `.strip()` de meson restent.
- 44 : compilateurs passés par `cmake -E env` ; `package_source` dépend d'une
  reconfiguration ; le contrôle reste un test CTest.
- 7 : `atanh([1])` et `atanh([-1])` ajoutés à `special_cases.md` avec le point
  33 (fait par #139).
- 28 : traits GAOL pour YalAA et backend intervalle pour VNODE-LP, plutôt que de
  promouvoir les en-têtes des exemples.
- 40 : `run_examples.py` va dans `manual/`.

**Ménage**
- CI : `push` seulement sur `master`, `MATH-CORE` et `configure-clean`.
- Branches : les fusionnées, les jetables et `fix-path-core-math` sont
  supprimées, après vérification de chacune ; restent celles des points 12, 17
  et 36, en cours.
- Lignes de crédit : retirées des descriptions de #50, #51, #53 à #57, #59, d'un
  commentaire de #59 et de cette issue ; il en reste dans #58 et #60 à #63.
- Pull request de synthèse : suivre les propositions des relectures pour les
  puces de `doc/differences.md` et les marques `\newinvfive` (`atanh`,
  `hausdorff`).
- Les scripts de `todo-notes/orchestration/` restent dans `todo-status`. Le 4
  octobre, ils ont été ramenés avec les rapports dans `todo-notes/` de
  `configure-clean`, et la branche `todo-status` supprimée.
- Cette issue reste ouverte comme suivi d'ensemble.

#### Tri de `TODO_mistral.md`

Le fichier est supprimé (1a21755). Ses tâches étaient déjà faites (`x op= x`,
refus de `-ffinite-math-only`, FTZ/DAZ, `atanh`, `pow` sous-normal,
`VERSION.txt`, validation par la CI), déjà dans le `TODO.md` (points 22, 25, 34,
35, 36, 38 et la PR de synthèse), écartées (`gaol::Box`, contraire au point 28 ;
une branche de version ; la signature `mid_rad` proposée), ou nouvelles :
- 34 : après v5.0.0, le développement continue dans `configure-clean`, et
  `master` ne reçoit que les versions ; pas de GitHub Release, l'étiquette
  suffit (remplacé le 12 novembre : la Release de `release.yml`, 3.36).
- 35 : le tutoriel va dans `examples/tutorial.md`.
- 38 : les pièges vont aussi, en bref, dans `doc/using.md`.
- 68 (nouveau) : un job GCC et un job Clang en `-Wall -Wextra -Werror`.
- 69 (nouveau) : badges de la CI dans `README.md`, sans couverture.
- 70 (nouveau) : site de documentation sur GitHub Pages (`doc/*.md` et le manuel
  en PDF).
- 71 (nouveau) : annoncer v5.0.0 à Frédéric Goualard seulement.
- Pas de vérification des liens de la documentation.

### 3.3 Le 4 octobre

- [x] Dans `configure-clean` : `nb_fp_numbers()` rend un `unsigned long long`,
  sans compatibilité pour `ULONGLONGINT` ni pour les anciens noms des macros ;
  jobs AppleClang (`-Wall -Wextra -Werror`) et Visual C++ x64 (`/W4 /WX`) ;
  `gaol_parameters.h` supprimé ; `gaol_interval2f.h` et
  `manual/v5/relation-cos.tex` en LF
- [x] Les constantes `double` de `gaol_port.h` (`pi`, `half_pi`, `two_pi`,
  `ln2_dn`...) retirées de l'interface : fait par #77 ; il ne reste que `pi_dn`,
  `pi_up`, `half_pi_dn` et `half_pi_up`, dans l'espace de noms `detail`, et le
  manuel renvoie à `interval::pi()`...
- [x] Un job Visual C++ x86 en `/W4 /WX`, `size_t` y ayant 32 bits : fait dans
  `configure-clean` (8ccc515), avec la correction de l'avertissement C4310 qu'il
  a trouvé (7567f87)
- [x] Plus de `-lm` explicite dans les builds autotools et meson ni dans
  `gaol.pc` : fait par #78. GAOL appelle toujours la bibliothèque mathématique
  du système (`<fenv.h>`, `sqrt()`, `floor()`, `round()`, `fma()` sans FMA
  matériel...), même avec CORE-MATH, mais g++ et clang++ la lient eux-mêmes,
  comme le build CMake le supposait déjà

#### Les questions restées ouvertes dans les rapports (commentaire de #49)

Les rapports de `todo-notes/` (29 septembre au 2 octobre) ont été relus. Toutes
leurs questions avaient reçu une réponse le 3 octobre, sauf celles-ci, posées le
4 octobre. Les décisions sont dans `TODO.md` (commit 065191e).

- **Signaler à GCC** la comparaison silencieuse rendue signalante par
  l'if-conversion, sur ARM 32 bits et POWER9 (#60) : reporté, issue #80 (point
  D.24).
- **Les masques `~0ul` et `1ul<<52`** de `binary80/atan2/atan2l.c` et de
  `binary128/expm1/expm1q.c` : à examiner avant d'envoyer le correctif 1 à
  CORE-MATH, et à ajouter au correctif s'ils ont le même défaut (point A.31).
- **Les deux limites du refus de mingw-w64** (un programme qui définit `_UCRT`
  lui-même en se liant à `msvcrt.dll`, un instantané git qui se dit 12 mais date
  d'avant le déplacement de `fma.c` et `round.c`) : acceptées ; la seconde est à
  écrire dans `gaol/gaol_config.h`, à côté de la première (point A.6).
- **`chi([-oo, +oo])`** reste 1, comme dans GAOL 4 et le manuel (point U.40).
- **L'indice « UTF-16 »** que les quatre lecteurs de `VERSION.txt` donnent aussi
  à un fichier UTF-32 : gardé tel quel.
- **Les scripts de vérification du point 1** (`diffpow.cpp`, `gen_table.py`,
  `checkrows.py`, `run_mutations.py`, `mutate2.py`), qui n'existaient plus que
  dans un répertoire temporaire : à ranger, nettoyés, dans `tests/tools/`.
- **Des corrections relevées par les relectures et perdues du TODO.md le 2
  octobre**, ajoutées :
  - G.5 : deux phrases ambiguës sur `-fno-fast-math` (`doc/three-builds.md`,
    `doc/using.md` et le manuel), et le `make test` de CMake, qui lance aussi
    les tests de compilation (`doc/building.md`) ;
  - B.8 : la phrase de `doc/accuracy.md` et du manuel sur les bornes prises aux
    produits arrondis ;
  - S.14 : `explanation()` appelée deux fois par `operator<<` d'une exception ;
  - U.40 : le commentaire du format hexa dans `gaol/gaol_interval.cpp`, faux
    depuis #71.

Corrigé aussi dans `TODO.md` : E.12 (le `#pragma` sur `gaol_nerrs` est déjà là
depuis #76 : le garder à la régénération du parser) et Y (marquer aussi
**Fixed** les n° 2, 7, 16 et 22 de la revue d'`examples/examples.md`).

Les rapports sont retirés de l'arbre et restent au commit 16a2f60. Ce qui en
sert encore est dans `todo-notes/synthese.md` (dcd3b11) : les textes proposés
pour `ChangeLog` et `doc/differences.md`, et les notes utiles aux points
restants.

### 3.4 Du 5 au 24 octobre : ce qui a été décidé pendant chaque point

Chaque titre dit la date, le point (lettre et numéro) et la pull request qui a
fait le travail.

#### Décidé le 5 octobre (fin des anciens 24 et 62 du point D), fait par #83

- [x] Sous Visual C++ x64 et x86, les comparaisons silencieuses de GAOL sont des
  `ucomisd` en ligne (`detail::quiet_less()`... de `gaol_port.h`), plus des
  appels à `_dpcomp()` : `x * y` en x64 passe de 31,5 à 11,0 fois le double (VS
  2026), mieux qu'avant le point (16,3)
- [x] `div_rel` des intervalles SSE2 ne calcule plus la moitié de division qu'il
  jette (+oo/+oo, ou un réel divisé par une borne nulle), aux mêmes bornes bit à
  bit
- [x] Sur ARM 32 bits et POWER9, le constructeur des intervalles FPU teste
  `std::isunordered()` d'abord, comme `is_empty()`
- [x] `GAOL_TESTS_CHOICES` retiré : des jobs armhf et POWER9 compilés pour la
  taille, et un job POWER9 (Ubuntu 24.04, GCC 13.3, sous qemu), vérifient les
  choix sur `is_empty()`
- [x] Le bug de GCC 12.1 à 12.3 et 13.1 à 13.2 (avec `-frounding-math` sur x86,
  `denorm_min()` dans un tableau statique de structures) dit dans `doc/using.md`
  et le manuel
- [x] Le `<` de `cr_pow` sur un NaN commenté dans #65 (maintenant #125), et la
  vectorisation des comparaisons silencieuses par GCC dans #80 (maintenant #126)
- [x] Les coûts hors Visual C++ acceptés ; la correction de `mid()` gardée avec
  celle de `midpoint()`

#### Décidé le 5 octobre (fin du point H), fait par #86

- [x] La formule de Dekker de TwoProd à quatre termes dans l'exemple 13 : celle
  à trois termes est fausse même au plus proche pour des opérandes de magnitudes
  très différentes ; TwoProd mesuré sur des paires de [1, 2), celles d'exposants
  très différents n'y perdant pas leur exactitude ; le nom
  `gaol_core::rounding_guard` ; la partie manuel du point H reportée au point I
- [x] Le « about 7 ns » d'`examples/examples.md` (l. 509) pour un bloc au plus
  proche, contredit par la mesure (11 à 13 ns) : à corriger au point I

#### Décidé le 5 octobre (fin de l'ancien 21 du point D, et les en-têtes)

- [x] Les fonctions internes de GAOL dans `gaol_detail`, qu'un `using namespace
  gaol` n'amène pas : un `namespace detail` du programme était ambigu avec
  `gaol_core::detail` de #77 (fait par #84)
- [x] Une borne `long double` à côté d'un entier reste arrondie, ce que la
  documentation dit ; `x + n` pour un n au-delà de 2^53 reste un encadrement,
  sans être le plus étroit
- [x] `nth_root(x, q)`, `rootn(x, q)`, `pownRev(c, x, p)` et le `pow(e, n)`,
  `pown(e, n)`, `nth_root(e, n)` des expressions pour tout entier, comme `pow` :
  fait par #85, dans une pull request à part
- [x] Le nettoyage des en-têtes, fait par #87 : `GAOL_PUBLIC`, vide sous Visual
  C++ ; `gaol` nomme un par un les noms de GAOL 4 (dont `NaN_val`, mais pas les
  internes que son manuel ne documentait pas : `f_negate()`, `uintdouble`,
  `prec_t`...), les nouvelles fonctions sur les intervalles et leurs nœuds,
  `restore_rounding()`, `exact_string()` et `rnd_keep()` ; `gaol_allocator.h`
  supprimé (ni Codac ni IBEX ne s'en servent) ; `static_cast<>` pour les casts à
  la C, que `headers.sh` vérifie

#### Décidé le 6 octobre (fin du point R)

- [x] La phrase de `doc/using.md` (l. 445) et du manuel selon laquelle chaque
  opération laisse le sens d'arrondi vers le haut, à compléter au point I :
  celles qui rendent avant leur vérification (un opérande vide, `hausdorff()`
  quand une borne n'est infinie que d'un côté) le laissent tel qu'elles l'ont
  trouvé : fait par #140
- [x] La double vérification du sens d'arrondi de `asinh_rel()` et
  `atanh_rel()`, qui appellent `asinh()` et `atanh()` après la leur, ajoutée au
  point B.2 : fait par #117, avec `acosh_rel()` et `nth_root_rel()`
- [x] `atanh([1])` et `atanh([-1])` dans `doc/compare/special_cases.md` (reste
  de l'ancien 7), prévus au moment du point 33 : faits par #139, sans attendre

#### Décidé le 6 octobre (point Q, #68), fait par #100

- [x] Les fonctions qui comparent des bornes sans calculer les comparent par
  leurs bits là où elles se comparent égales, sans écrire dans MXCSR, plutôt que
  par la sonde (3 à 4,5 ns de plus par appel) ; de même les arrondis à un
  entier, `is_an_int`, `is_canonical`, `feven`, `nb_fp_numbers`, `inf` et `sup`
- [x] L'écriture, `midpoint()`, `split()` et `chi()` effacent les modes le temps
  de l'opération (la question de #58)
- [x] Le chemin AVX-512 corrigé dans Q, avec un job Clang et
  `GAOL_PRESERVE_ROUNDING` sur x86_64 dans `linux.yml`
- [x] Là où GAOL ne peut pas effacer les modes (Visual C++ pour ARM64), une
  borne sous-normale écrite vers l'extérieur (2^-1022 ou 0), testée sous
  `_controlfp_s()`
- [x] `gaol_performance` imprime le temps de la sonde avec 2^-1060 et avec 2^-60
  : aussi long sur les 68 jobs de la CI qui tournent sur un processeur
- [x] Le test de `<a, b>` du parser, par les bits : fait au point E par #105
- [x] Vérifier avec `ctest -V -R numbers` que le test de FZ tourne dans les jobs
  Visual C++ arm64, au point F (11) : fait par #114, vérifié une fois par #116

#### Décidé pendant le point P (11 et 12 octobre), fait par #99

- [x] Le littéral `_iv` encadre le nombre écrit (opérateur littéral brut) ;
  Visual C++ refuse les entiers au-delà de 2^64 - 1, ce qui est documenté
- [x] `bisect` lève `invalid_action_error` pour un ratio hors de ]0, 1[
- [x] Des deux versions de l'ancien 25i, `atan2_rel_y` et `atan2_rel_x` sont
  gardés
- [x] `gaol_ldexp()` (`gaol/gaol_ldexp.h`) donné à CORE-MATH avec tous les
  compilateurs, à la place du `ldexp()` de la bibliothèque C
- [x] C4098 désactivé pour `erfc.c` (`/wd4098`), qui reste celui de CORE-MATH
- [x] La relecture de `gaol/core_math_port.h` : sous Windows 32 bits, chaque
  `FE_*` traduit en son bit de MXCSR ; commentaires mis à jour
- [x] `headers.sh` en locale C ; « Jordan NININ » au lieu de « Joran » dans les
  61 fichiers de 68ec12c
- [x] `.continue/rules`, copie de `process.md` ajoutée par 68ec12c, retiré de
  `configure-clean` par #103
- [x] Les questions restées ouvertes dans la description de #99 (l'exception de
  `bisect`, `010_iv`, la politique de Boost, la colonne GAOL v5 de
  `doc/compare/performance.md`, la précision de `pow` de `doc/accuracy.md`, le
  tableau des outils de `process.md`) : quatre réglées le 18 octobre (voir 3.4),
  les deux autres faites par #164 (117, la phrase de `pow`) et #155 (118,
  `process.md`)

#### Décidé à la fin du point E (12 octobre), fait par #105 et #108

- [x] `YYMAXDEPTH` reste à 10 000 : environ 10 000 parenthèses, 5 000 appels ou
  3 300 niveaux de `1+(1+(...))` sont lus, au-delà `input_format_error`
- [x] `eval_stack` et `expr_eval` ne sont plus copiables (la pile de
  l'évaluation grandit dans le tas)
- [x] Un lexème de plus de 2^29 caractères lève `std::bad_alloc` (le tampon de
  flex a une taille `int`)
- [x] Pas de test du temps de lecture d'un long lexème, une limite de temps
  étant fragile ; la mesure est dans #105
- [x] Les vérifications d'échecs d'allocation passées là où la bibliothèque C++
  alloue dans les déplacements `noexcept` de ses conteneurs (Visual C++ Debug),
  ce que le test vérifie à l'exécution
- [x] Le parser régénéré avec bison 3.8.2, celui d'Ubuntu 26.04 : fait par #108
- [x] `headers.sh` sous une locale française : déjà corrigé par #99 (#106,
  fermée)
- [x] `parse_interval(nullptr)` plantait (#107) : fait par #147 (point 114) ;
  l'issue #107 est restée ouverte
- [x] `process.md` (arbre GAOL_V9, outils d'Ubuntu 26.04, état) : fait par #109
  ; le job de CI pour meson 0.53.2 : fait par #110 ; `--no-track` à la section
  7.3 restait ouvert : fait par #155

#### Décidé à la fin du point A (12 octobre), fait par #111, #112 et #113

- [x] `configure` régénéré par `autoconf` seul quand seul `configure.ac` change
  (le libtool de Debian d'Ubuntu 26.04 entrait sinon dans `configure`), et
  `check_branch` qui prend l'arbre courant : fait par #112
- [x] Un job de la CI qui donne à CORE-MATH les `FE_*` de Cygwin, pour que le
  correctif 6 ait des dents : fait par #111
- [x] `atan2l.c` dans le correctif 1, son échec dans les arrondis dirigés étant
  à signaler aux auteurs avec l'envoi : fait par #111 ; #65 mise à jour
- [x] Chaque ligne changée de CORE-MATH marquée `/* GAOL */` : fait par #113

#### Audit du 13 octobre, et décidé pendant le point Z (13 et 14 octobre), fait par #119 et #120

- [x] L'audit de ce qu'annoncent `TODO.md` et les descriptions des pull requests
  pour les points faits (A, C à H, J à V) : le code de chacun est dans
  `configure-clean` (`f469c4e`), avec ses tests ; trois textes faux corrigés par
  #119
- [x] Les options de `gaol_configuration.h` toujours définies, à 0 ou 1, par un
  même bloc `#ifndef` dans les trois gabarits, plutôt que `#cmakedefine01`, qui
  entrait en conflit avec le `-DGAOL_DEBUGGING=1` de CMake en Debug : fait par
  #120
- [x] Un `#ifdef GAOL_PRESERVE_ROUNDING` d'un programme devient toujours vrai :
  l'exemple 13 lit l'option par `#if`, et `doc/differences.md` le dira (texte
  dans #120)
- [x] La portée : les en-têtes installés et `-Wundef` dans `headers.sh`, vérifié
  dans les logs de la CI (GCC et Clang sous Linux, AppleClang arm64) ; ni les
  tests ni les `.cpp` de la bibliothèque
- [x] `bisect(ratio)` par les `quiet_*` de `gaol_detail` : fait par #120
- [x] `GAOL_SIZEOF_INT` et `GAOL_SIZEOF_LONG_LONG_INT` laissés à `<limits.h>`,
  sans valeur par défaut (question ouverte de #120) : point AM (125), clos le 22
  octobre (Q3), l'en-tête installé `gaol/gaol_config.h` a déjà les valeurs par
  défaut

#### Décidé le 18 octobre (points I et AF, et deux points nouveaux)

- [x] Point I, ancien 38, fait par #140 : `interval::format()` et
  `interval::precision()` restent non atomiques, l'appelant les synchronise
  (avant de lancer les threads, ou sous un verrou de son programme) ; à
  documenter avec les pièges de « Common errors » et de `doc/using.md`, sans
  changement de code
- [x] Point AF, ancien 103, fait par #140 : +0 et −0 sont la même valeur, et le
  signe d'une borne nulle de `x * d` entre les chemins AVX-512 et SSE2 est une
  exception acceptable au « bit for bit » ; à dire dans la documentation et les
  commentaires, sans changer le calcul
- [x] Le site GitHub Pages (ancien 70) sorti du point I, à la demande du
  mainteneur : point AK, après les textes de I
- [x] Une question du mainteneur sur le sens d'arrondi (ancien 113), notée comme
  étude : point AJ ; rien n'y est écrit ni mesuré
- [x] Pas de job de CI pour les blocs de code des fichiers Markdown
  (`README.md`, `examples/tutorial.md`) : réponse du mainteneur sur #140, que
  les registres ne notaient pas (noté le 8 novembre)

#### Décidé pendant le point AB.77 (19 octobre), fait par #144

- [x] `RHO2` de `exp_1()` abaissé, la seconde des deux solutions du TODO, plutôt
  qu'un test de M à chaque appel : une constante, rien de plus sur le chemin
  rapide, la preuve d'erreur du lemme 7 de CORE-MATH valable sur un
  sous-intervalle ; sa valeur est fixée au double près par `tests/core_math.cpp`
  (128 doubles consécutifs à la frontière, deux variantes d'un et de deux
  doubles trop hautes détectées)
- [x] Les cas dans une table `powers_near_overflow[]` de
  `tests/rounding_direction.cpp` à côté de `extreme_powers[]`, et non dedans :
  décidé le 19 octobre
- [x] Le correctif 8 de `3rd/README.md` écrit contre le master de CORE-MATH du
  19 octobre (`6fc21797`), auquel il s'applique tel quel ; il n'est pas envoyé
  (#125)
- [x] Le commentaire gâché de `gaol/gaol_roundeven.h` (ligne 73, «
  doublegaol_cr_ ») : décidé le 19 octobre, corrigé le 23 octobre par le commit
  direct 79746c2 sur `configure-clean` (hors du groupe C de #142, fait par #164)

#### Décidé pendant le point AE.90 (19 octobre), fait par #145

- [x] Les deux vérifications (Clang pour ARM 32 bits, `-frounding-math` non
  honoré) portent sur le compilateur C++ puis sur le compilateur C, dans les
  trois builds, avec le même message à un mot près (« the C compiler » ou « the
  C++ compiler »)
- [x] `configure` garde les `CFLAGS` et `CXXFLAGS` de l'utilisateur pour les
  tests de `-frounding-math`, comme CMake et meson (décidé le 19 octobre) : un
  `--target=` ou un `-m32` y change ce que le compilateur honore
- [x] Le test a des dents dans la CI, non dans `tests/` : les jobs `clang-arm32`
  (Debian 13 armhf, Clang 19.1.7) et `clang-14-arm64` (Ubuntu 24.04, Clang
  14.0.6) vérifient neuf refus chacun
- [x] Pas de `#error` dans `gaol/core_math_port.h` (aujourd'hui
  `gaol/math/gaol_core_math_port.h`) : les trois builds suffisent (décidé le 19
  octobre, noté le 8 novembre)

#### Décidé pendant les points AI.106 et AI.107 (19 octobre), fait par #146

- [x] Les intervalles NEON se choisissent par `GAOL_ARM64`, `--enable-arm64` et
  `enable-arm64`, indépendamment de `GAOL_SIMD`, qui reste pour x86 (décision du
  mainteneur ; remplacée le 26 octobre par #200 : `GAOL_SIMD` les choisit)
- [x] NEON est pris par défaut sur AArch64 avec GCC, Clang et AppleClang sous
  Linux et macOS ; pas avec Visual C++, clang-cl, MinGW-w64, ARM 32 bits (le
  NEON d'ARMv7 n'a pas de vecteur de doubles) ni dans un build universel de
  macOS, où les intervalles FPU servent comme avant
- [x] Le signe d'un zéro en borne peut différer de celui des intervalles FPU et
  SSE2 avec NEON (le maximum d'arm64 classe +0 au-dessus de −0), comme avec
  AVX-512 : documenté, sans changer le calcul

#### Décidé pendant le point AI.106 (20 octobre), fait par #148

- [x] Le commit `fbb962c` (« remove old code », d'une autre session, sur la
  branche de #148) est gardé tel quel ; le chemin AVX-512 reste offert à `cl`
  comme à clang-cl ; les masques `m128d_02mask` et `m128d_20mask` sont supprimés
  ; `__vectorcall` est fait dans #148
- [x] Les exécuteurs de Windows n'ayant pas AVX-512, le chemin AVX-512 de Visual
  C++ et de clang-cl est exécuté par des jobs sous Intel SDE, dans #148
  (l'action `petarpetrovt/setup-sde`, épinglée sur un commit, dont la licence
  d'Intel est acceptée par le projet)
- [x] `GAOL_PRESERVE_ROUNDING` prend par défaut le chemin AVX-512 avec `cl`
  quand la machine qui compile l'a, comme sous Linux (`-DGAOL_PREFER_AVX512=OFF`
  pour un paquet pour tous les processeurs)
- [x] `/volatile:iso` est une erreur de compilation du chemin AVX-512 de `cl` :
  l'ordre des opérations y repose sur `/volatile:ms`, son défaut pour x86 et x64
- [x] Le point 109 (les macros qui n'écrivent que MXCSR, avec `_M_X64` et
  `__AVX2__` pour `cl`) : dans une pull request qui suit #148

#### Décidé pendant les points AD.83 et AD.84 (20 octobre), fait par #149

- [x] Deux nombres qui ne sont pas des doubles et tombent entre les mêmes deux
  doubles sont départagés exactement dans #149 (le lexeur donne au parser le
  rang du texte de chaque nombre, le contexte de la lecture le garde,
  `compare_numbers()` compare), plutôt que laissés à l'intervalle des doubles
  autour
- [x] `<a, b>` refuse une borne qui n'est pas un double (`<0.1,
  0x1.9999999999999p-4>` était lu), dans #149
- [x] Lire `1e400`, ou tout nombre au-delà du plus grand double, lève
  `FE_OVERFLOW` (le `strtod()` du lexeur) : ajouté au point 79, non corrigé dans
  #149
- [x] Le second argument entier de `nth_root`, `pown` et `rootn` lu dans un
  texte : les surcharges `long long`, saturé à ±(2^63 − 2) à partir de 2^63 (les
  puissances sont les mêmes, les racines d'ordre au-delà contiennent 1) ; `[l,
  u]` avec l > u est vide dans les deux espaces de noms, `gaol::textToInterval`
  compris, comme décidé le 14 octobre

#### Décidé pendant le point AI.106 pour ARM 32 bits (20 octobre), fait par #150

- [x] La lecture et l'écriture directes du registre de contrôle d'ARM 32 bits
  restent une macro interne documentée, `GAOL_RND_FPSCR_DIRECT`, et non une
  option des trois builds (décision du mainteneur) ; elle vaut 1 avec GCC et une
  unité de doubles, jamais avec Clang (refusé sur ARM 32 bits),
  `-mfloat-abi=soft` ni une unité à simple précision
- [x] La vérification par défaut de chaque opération reste la sonde par une
  addition sur ARM 32 bits, `vmrs` y coûtant plus que les deux additions (`x +
  y` 6,1 ns contre 4,1) ; sur arm64, c'est la lecture par `mrs`, comme dans #146
- [x] Les tests de FPCR sont tous portés à FPSCR, et la CI mesure deux builds
  alternés (job `control-register-performance`) : décidé par le mainteneur
- [x] Le défaut de `width()` et de `bisect(ratio)` est corrigé dans #150 ; #153,
  qui avait la même correction, est fermée sans fusion le 20 octobre, sa branche
  supprimée

#### Décidé pendant les points AB.78 et AB.80 (20 octobre), fait par #151

- [x] La correction du 78 va au-delà de la formule du TODO (« e = 0 quand la
  somme est infinie ») : le Fast2Sum de Dekker, l'opérande de plus grand module
  en premier, corrige aussi la somme finie à mi-chemin de deux doubles que la
  relecture a trouvée (`cancel_minus([0, DBL_MAX], [0, 3·2^970])` levait
  `FE_INVALID`, `cancel_minus([DBL_MAX − 2^971, DBL_MAX], [2^970, 3·2^970])`
  rendait `[-oo, +oo]`) ; gardée par la fusion
- [x] Le test du 78 est une table de 9 cas, `cancels_next_to_the_largest[]`,
  dans `tests/rounding_direction.cpp`, avec le drapeau, l'exception activée dans
  un processus fils et les bornes les plus serrées ; les bornes attendues sont
  dérivées à la main et ont été recalculées en entiers exacts par la relecture
- [x] Le 80 : `1/[0, 1]` est retiré de `doc/using.md` et du manuel, où il ne
  reste que `log([0, 1])` et `[1e308]*10` ; la phrase d'introduction (« An
  infinite bound comes from a division by zero or from an overflow ») n'est pas
  une règle : voir 3.4, « Décidé pendant la tâche PB »

#### Décidé pendant le point AL.118 (20 octobre), fait par #155

- [x] Le paragraphe du 12 octobre du §6.1 est retiré, comme décidé le 18 octobre
  ; il restait vrai pour l'arbre `GAOL_V9/GAOL` (Ubuntu 24.04, sans autoconf,
  automake, libtool, meson ni ninja) : voir la section 6 (#155)
- [x] L'en-tête « État au 13 octobre » de `process.md` devient un renvoi au §12,
  plutôt qu'une date et un commit qui se périmeraient à chaque fusion
- [x] Les §2 et §9 de `process.md`, hors de la liste du point 118, sont gardés
  par la fusion

#### Décidé pendant le point AC.81 (20 octobre), fait par #158

- [x] Le TODO offrait de prouver avec une puissance mise à l'échelle ou de
  corriger les textes : la correction du code est gardée par la fusion, la
  promesse de `doc/accuracy.md` étant tenue pour tout x. Les bornes de
  `pown_point()` ne sont pas reprises : `n` y est un `int` et sa borne d'erreur
  K suppose m ≤ 2^31, alors que `nth_root` prend un `unsigned int`
- [x] Le seuil est 2^-1020, quatre fois le plus petit normal, et non 1e-300 :
  au-dessus, les puissances voisines de la racine restent normales et le
  résultat est le même (vérifié par la relecture sur 21,2 millions de candidats
  par plage) ; les x de [2^-1022, 2^-1020[ passent encore par le chemin mis à
  l'échelle
- [x] Les recherches `proved_root_dn()` et `proved_root_up()` sont des gabarits
  sur le type de preuves, choisi une fois d'après x : avec le test de x dans les
  boucles, la racine d'un x ordinaire coûtait 3 ns de plus sur 80 dans un build
  et 28 dans un autre du même code (AppleClang 21, arm64)
- [x] Une borne d'une racine peut être à 2 doubles de la plus serrée (4 pour
  `rootn(x, q)` avec q < 0), pour tout x et avant #158 : l'erreur relative d'un
  produit arrondi dans un sens dirigé va jusqu'à 2^-52. Le commentaire de
  `newton_root()` et la colonne « Tightness » de `doc/accuracy.md` le disent ;
  la même phrase reste dans `doc/differences.md` et le manuel
- [x] Le test donne ses x directement, le `pow()` de macOS n'étant pas exact en
  arrondi dirigé pour certains résultats sous-normaux, et vérifie l'égalité des
  racines exactes (six cas ; la mutation `<` à la place de `<=` échoue)

#### Décidé pendant le point AI.106 (22 octobre), fait par #157

- [x] Garder tous les noyaux de #157 tels quels, `x - y`, le quotient, `%`, le
  carré et le produit, sans changement de code, malgré les pertes mesurées sur
  la CI (une ligne de produits de signes prévisibles, le quotient avec Visual
  C++ arm64, le carré avec Clang, le sens préservé sur Visual C++ x86) : la
  réponse Q1 du 22 octobre (mesurer d'abord sur armhf, POWER, s390x et RISC-V)
  est suivie de mesures en alternance sur la CI (armhf natif, Visual C++ et
  clang-cl, Ubuntu et macOS en FPU) ; POWER, s390x et RISC-V restent non mesurés
- [x] Huit produits pour `x * y`, non quatre : un seul sens d'arrondi étant
  disponible, quatre produits à choix se compilent en branches sur les signes
  (deux avec GCC pour ARM 32 bits, trois avec Visual C++), ce que les huit
  produits n'ont pas
- [x] Le signe d'une borne nulle d'un produit n'est pas spécifié avec les
  intervalles FPU (normaliser le zéro après le noyau, `lb_ += 0.0`, est écarté :
  la ligne de sept `*` passe de +50 % à +63 %, et tous les zéros deviendraient
  +0, une troisième convention) ; dit dans `doc/using.md`, `doc/accuracy.md`,
  `doc/tests.md` et le commentaire de `larger_of()` ; le signe du quotient et
  celui du carré d'un intervalle qui contient 0 strictement sont fixés
- [x] Pas de `GAOL_RND_KEEP()` sur la sortie de `*=`, `/=` et `%=` (protection
  de fait par l'adresse de `*this` donnée aux fonctions des cas rares ; la
  remettre coûterait 2,6 et 5 ns avec `GAOL_PRESERVE_ROUNDING`) ;
  `inverse_upward()`, `mid()` et `div_rel()` gardent leur code
- [x] Les questions ouvertes de #157 (un noyau mixte, `gaol_performance` qui
  apprend ses opérandes, `fmax()`, `GAOL_RND_KEEP()`, `xsmaxcdp` sur un POWER9
  réel, la seconde relecture non faite) : à trier par le mainteneur, reprises en
  section 6 (#157) ; réponses du 23 octobre : « Décidé le 22 et le 23 octobre »
  plus bas et 3.6

#### Décidé pendant les points AI.111 et AI.115 (22 octobre), fait par #160

- [x] Mesurer par la CI deux builds alternés dans le même job (réponse Q6 du 22
  octobre), plutôt que n'afficher que le meilleur de plusieurs passages
- [x] La base est le premier parent du commit de fusion de la pull request, donc
  la tête de `configure-clean` au moment de la fusion calculée par GitHub (non
  `base.sha`, ni la tête de la branche) : la différence est celle de la pull
  request seule
- [x] Aucun temps ne fait échouer un job ; l'outil n'échoue que si les tableaux
  ne se comparent pas ; pas d'étape de plus dans les 81 jobs qui ont déjà une
  étape « Performance » (ils construiraient deux fois), et
  `tests/performance.cpp` n'est pas touché
- [x] Les questions ouvertes de #160 (le sens du rapport, le seuil de la liste,
  le filtre de chemins, les jobs absents, `gaol_bench` avec Visual C++, `perf`
  sur macOS, `LINE_LIST` vide, `process.md` §10) : à trier par le mainteneur,
  reprises en section 6 (#160) ; réponses du 23 octobre : « Décidé le 22 et le
  23 octobre » plus bas et 3.6

#### Décidé pendant le point AI.112 (22 octobre), fait par #161

- [x] Le défaut de CMake et les descriptions d'options du 112 sont faits
  maintenant ; le test des bits du signe de zéro de `x * d` ne l'est pas (il
  demande un x86 avec AVX-512 pour comparer les deux chemins)
- [x] Les descriptions disent « avec FMA » pour les puissances entières : elles
  n'empruntent le chemin AVX-512 que pour n hors de {-1, 0, 1} et avec
  `GAOL_POWN_PACKED`, donc `__FMA__` (vérifié par le prétraitement de
  `gaol_interval_core.cpp`)
- [x] Une valeur donnée pour `GAOL_PREFER_AVX512` reste jusqu'à
  `-UGAOL_PREFER_AVX512`, et le défaut se dérive à chaque `cmake` ; deux limites
  (le texte d'aide de CMake sert à reconnaître une demande, la variable
  ordinaire d'un projet englobant) sont écrites dans le commentaire de
  `CMakeLists.txt`
- [x] Les questions ouvertes de #161 (une option `AUTO`/`ON`/`OFF`, les
  commentaires de la CI qui disent encore « + - * / et sqrt »,
  `-UGAOL_PREFER_AVX512` de `doc/compare/code/setup.sh`, la relecture des
  corrections) : à trier par le mainteneur, reprises en section 6 (#161) ;
  réponses du 23 octobre : « Décidé le 22 et le 23 octobre » plus bas et 3.6

#### Décidé pendant la suite du point AN (22 et 23 octobre), fait par #162

- [x] `pow(x, 2)` par `sqr` avant la version (réponse Q10b du 22 octobre à la
  question de #154) ; seul n = 2 change : n = −2 par `inverse(sqr(x))` est
  écarté
- [x] Le signe d'un zéro de `pow(x, 2)` est celui de `sqr(x)` de chaque build,
  et ses indicateurs ceux de `sqr` (dit dans `doc/using.md` et
  `doc/accuracy.md`) ; le test exige le même résultat que `sqr(x)` bit à bit
  sans exiger un signe (leçon de #157)
- [x] Le test `e == 2` dans les fonctions en ligne des en-têtes est écarté (1,35
  ns au lieu de 1,66 avec NEON, mais un second endroit à tenir) : la décision
  reste dans `gaol_pown`
- [x] Les questions ouvertes de #162 (le test dans les en-têtes, les puissances
  3 à 5 avec la FPU à +0,3 ns, le sens d'arrondi après `pow(vide, 2)`) : à trier
  par le mainteneur, reprises en section 6 (#162) ; réponses du 23 octobre : «
  Décidé le 22 et le 23 octobre » plus bas et 3.6

#### Décidé pendant le point AI.110 (23 octobre), fait par #163

- [x] `-mfma -mprefer-vector-width=128` pour GCC pour Windows x86-64, plutôt que
  `-mfma` seul ou `-mstackrealign` (non essayé) : la propriété « aucune
  instruction de 256 bits » se vérifie par un compte à chaque build
- [x] Les défauts de `GAOL_PRESERVE_ROUNDING` avec mingw-w64 13 et plus sont
  corrigés dans la bibliothèque (GAOL lit et écrit les registres lui-même), et
  non évités en retirant le chemin MXCSR seul pour GCC pour Windows, ce qui
  aurait laissé le premier défaut ; x86 32 bits et Cygwin restent comme avant
- [x] Les questions ouvertes de #163 (le bogue 54412 de GCC,
  `GAOL_PRESERVE_ROUNDING` avec autotools et meson sous MSYS2, `-mavx512f` et
  `-march` donnés par l'utilisateur, Cygwin, x86 32 bits, `-mstackrealign`, les
  corrections non relues) : à trier par le mainteneur, reprises en section 6
  (#163) ; réponses du 23 octobre : « Décidé le 22 et le 23 octobre » plus bas
  et 3.6

#### Décidé le 22 et le 23 octobre (réponses aux questions des pull requests), fait par #165 à #174

- [x] Les seize questions du 22 octobre (Q1 à Q16 de `TODO.md`) et vingt-et-une
  du 23 octobre (les dix dernières pull requests, #152 à #164) sont répondues et
  reportées dans `TODO.md` (« Réponses du mainteneur ») ; les rangs passent à
  32, six tâches nouvelles (128 à 133, point AP)
- [x] `operator>>` : un intervalle par ligne, documenté, pas de changement (Q4, 46)
  ; décorations : rien, reporté indéfiniment (Q5, 26) ; l'étude des noyaux au
  plus proche (113) est reportée après la version (Q7)
- [x] Tâches nouvelles décidées le 22 octobre : `textToInterval(nullptr)` lève
  `input_format_error` (128), `sqrt_bounds()` sous `FPCR.AH` par un masque
  (129), `process.md` une phrase et un en-tête daté (130), les noyaux SSE2
  exportés dans `gaol_detail` (131), `GAOL_POWN_PACKED` sur arm64 (132) ; les
  suites de #156 (Q8 : lecture en ligne dans CORE-MATH, test de
  `read_control()`, outil de mutation, chemin de repli retiré) dans le 108
- [x] `GAOL_RND_KEEP()` n'est pas remis sur `*=`, `/=` et `%=` des intervalles
  FPU : un test tient la protection (#170, jobs FPU x86-64 GCC et Clang avec le
  sens préservé, arm64 GCC) ; le noyau mixte du produit est essayé (#168, fermée
  sans fusion le 23 octobre : le banc A/B de la CI montre 1,4 à 2,1 fois aux
  signes réguliers et 5 à 19 % de perte aux signes aléatoires) ; `fmax()`, la
  seconde relecture de `process.md` §7 et le changement des opérandes de
  `gaol_performance` écartés
- [x] `pow(x, 2)` : la décision reste dans `gaol_pown` ; le vide laisse le sens
  du programme dans toutes les formes de `pow` (#169) ; +0,8 ns pour `pow(x, 3)`
  sur x86 laissé et dit ; le carré des intervalles FPU, 1 ns trop lent depuis
  #162, retrouve sa vitesse (#169)
- [x] `performance.yml` : le rapport reste base sur pull request, `run_perf.sh`
  ajouté au filtre de chemins, `make perf` sur macOS et `gaol_bench` partout
  gardés ; dix jobs de plus, le cache des programmes de la base et `LINE_LIST`
  vide (#166) ; `performance.yml` dans `process.md` §10 (#165)
- [x] `GAOL_PREFER_AVX512` reste `ON`/`OFF` (plus une option depuis #200, le
  26 octobre) ; les commentaires « + - * / et sqrt
  » mis à jour et `-UGAOL_PREFER_AVX512` retiré de `setup.sh`, avec les sept
  dossiers de build d'avant #161 supprimés (#165) ; le test des bits du signe de
  zéro de `x * d`, sauté sans AVX-512 (#171)
- [x] Le ralentissement des racines d'un x sous-normal (#158) accepté ; `NI` de
  POWER et `FS` de MIPS : documentés seulement (#165)
- [x] GCC pour Windows : Cygwin reçoit les mêmes drapeaux que MinGW-w64 (#167,
  non vérifiable, sans job) ; `-mavx512f`, `-march` et `-faligned-new=8` pour un
  fichier C documentés (#167) ; le contrôle des drapeaux d'exception depuis
  chaque direction étendu à toutes les plateformes (#167) ; x86 32 bits :
  `-mstackrealign` essayé par la CI, sans effet, et `-mfma
  -mprefer-vector-width=128` par défaut aussi à 32 bits (133, #172) ; un job
  Cygwin x86-64 (#173, fusionnée)
- [x] Les branches d'expérience `exp-110-gcc-windows-fma`,
  `exp-110b-stack-alignment`, `exp-157-ab` et `exp-win32-fma-stack` supprimées
  sur GitHub (23 octobre) ; les issues #64 (`operator>>`) fermée avec la
  décision, #67 laissée ouverte
- [x] Les pull requests #165 à #167, #169 à #174 et #176 sont fusionnées par le
  mainteneur (les 23 et 24 octobre), #168 est fermée sans fusion ; le
  signalement #175 (défauts de la bibliothèque C de Cygwin) attend l'accord du
  mainteneur, rien n'est envoyé

#### Décidé pendant la tâche PA (22 à 24 octobre), fait par #180 à #182

- [x] Un pointeur nul donné à `textToInterval()` ou à `exactToInterval()` (128)
  lève `input_format_error`, aussi pour `gaol_ieee1788::textToInterval()` : ce
  n'est pas un texte mal formé (le vide), c'est un appel faux que la norme ne
  traite pas. Écartés : un type auxiliaire pour le paramètre (change la
  signature exportée et casse `&gaol::textToInterval`) et un seul jeu `(const
  char*)` (un `nullptr` à côté d'un `std::string` construirait encore un
  `std::string` de lui) ; l'adresse de `gaol_ieee1788::textToInterval` sans cast
  devient ambiguë, ce que `ChangeLog` dira (#180)
- [x] `tests/numbers.cpp` garde son contournement du défaut de GCC 12.2 sur
  aarch64 (les appels de `textToInterval()` construisent leur `std::string`)
  plutôt qu'une option de compilation du seul fichier (`-O1`), qui demanderait
  trois endroits (CMake, autotools, meson) ; il est aussi fragile que celui
  d'avant, un autre changement du fichier ou de ses en-têtes pouvant rendre le
  défaut à un autre tableau (décidé le 24 octobre, #180)
- [x] Le fichier et la ligne de l'exception d'un pointeur nul sont ceux de la
  fonction auxiliaire de `gaol/gaol_interval.cpp`, non ceux de l'appelant : le
  message dit tout ce qu'il faut, cosmétique, non changé (#180)
- [x] Un `file` nul s'écrit « (unknown file) » (question de #147), rangé à la
  construction : `file()` n'est jamais nul, et `operator<<` n'a rien à changer.
  `which_file_` est `protected` : une classe d'un utilisateur qui lui affecte un
  pointeur nul garde le défaut, et `operator<<` n'en est pas défendu. Un message
  nul de `gaol_warning()` et de `gaol_error()` est un texte vide (même défaut,
  étendu le 24 octobre à la demande du mainteneur). Les deux aides sont dans
  `gaol_detail` (`gaol/gaol_common.h`), non dans un espace de noms anonyme de
  chaque source (#181)
- [x] `<a, b>` refuse, par `input_format_error`, toute borne dont la valeur
  n'est pas un point (les deux bornes de sa valeur n'ont pas les mêmes bits, −0
  et +0 étant un) : `0.5`, `(0.25+0.25)`, `2*0.25` et `[0.5]` restent lus
  (décidé le 24 octobre, question de #149, #182)
- [x] Le plafond de l'exposant du lexeur (85) passe en `long long`, sans test :
  celui de 512 Mio (1,5 Gio sur les jobs Windows x64) est retiré, la preuve est
  dans la description de #182, et rien ne garde la correction contre un retour
  du `long` de 32 bits (décidé le 24 octobre, #182)
- [x] La lecture de `1e400` et des nombres au-delà du plus grand double ne lève
  plus `FE_OVERFLOW` (79, #149 l'avait relevé) ; celle d'un nombre au-dessous du
  plus petit double normal ne lève plus `FE_UNDERFLOW` non plus (décidé le 24
  octobre, dans #182). Le temps de lecture d'un sous-normal, 3 à 10 fois plus
  long, est accepté : un meilleur point de départ est une question à `TODO.md`
  (PG.6 de la tâche PG, laissé tel quel le 28 octobre : 3.10)

#### Décidé pendant la tâche PB (24 octobre), fait par #183 et #184

- [x] Un `[+oo]` ou un `[-oo]` construit à partir d'un registre (`interval(const
  __m128d&)` des intervalles SSE2 et son équivalent NEON) n'est pas un réel :
  une garde dans le constructeur public, qui rend l'ensemble vide pour `l = +oo`
  ou `u = -oo`, dans une pull request à part, faite par #189 le 25 octobre ; les
  usages internes du constructeur (une vingtaine dans `gaol_interval_sse.cpp`,
  dans les opérations) ne doivent pas payer la comparaison. Les gardes de
  `pow_rel` et de `pow_exponent_rel` de #183 restent, comme filet des chemins
  internes (décidé le 24 octobre, #183)
- [x] Le masquage des exceptions de `pow_up_without_overflow_exception()`, le
  seul de la bibliothèque (les puissances dont le log2 est à 10^-9 de 1024, c
  voisin de `DBL_MAX` dans `pow_rel` et `pow_exponent_rel`), est reporté : issue
  #185 ; #184 le garde en attendant la réponse (décidé le 24 octobre, #184),
  puis gardé le 25 octobre (tâche PD, plus bas)
- [x] Le signe d'un zéro de `div_rel` avec les intervalles SSE2 (`[0, x]` au
  lieu de `[-0, x]` quand `div_rel_upward()` calcule, un tirage sur 300) est
  laissé tel quel et documenté dans `doc/accuracy.md`, commit 9da8118 (décidé le
  24 octobre, #184)
- [x] Les défauts de CORE-MATH que la CI et la sonde ont montrés (`rh * rh` de
  `cr_pow()`, `x + x` de `cr_atan()`) sont contournés dans GAOL
  (`pow_rounded_up()`, `atan_lo()` et `atan_hi()`), les sources reprises restent
  intactes, et les deux correctifs sont à proposer en amont avec ceux de
  `3rd/README.md` (`TODO.md`, PH.1) ; rien n'est écrit dans `3rd/README.md` ni
  envoyé (décidé le 24 octobre, #184)
- [x] La phrase d'introduction de la section sur les exceptions flottantes de
  `doc/using.md` et du manuel, « An infinite bound comes from a division by zero
  or from an overflow », est supprimée, avec les deux exemples `log([0, 1])` et
  `[1e308]*10` gardés (décidé le 24 octobre, fait par #184) ; la phrase du
  manuel et de `doc/using.md` qui disait que `atanh_rel([-1, 2], x)` d'un `x`
  vide lève la division par zéro est retirée, `atanh_rel()` ne la levant plus
- [x] Restés sans réponse à la fusion, les deux points que la description de
  #184 demandait de confirmer : `atanh([0, 1])` et `pow` gardent leur drapeau
  pour une borne infinie, que `atanh_rel()` et les réciproques de `pow` ne
  lèvent plus ; `pow_rel` et `pow_exponent_rel` coûtent 5 à 10 % de plus (le
  test de la puissance d'essai avant chaque appel de CORE-MATH). Le code est tel
  que fusionné

#### Décidé pendant la tâche PC (25 octobre), fait par #186 à #190

- [x] Les noyaux NEON `add_bounds()`, `sub_bounds()`, `mul_bounds()`,
  `div_bounds()` et `sqr_bounds()` passent dans `gaol_detail` avec ceux de SSE2,
  bien que la décision Q15a ne nomme que SSE2 : « très bien » (25 octobre, #186)
- [x] `sqrt_bounds()` de NEON n'a pas de test qui échoue avec les compilateurs
  d'aujourd'hui : le défaut est théorique. Le bloc de test de `FPCR.AH` a des
  dents avec QEMU 10.0, qui retient le bit ; il saute les vérifications sur
  l'Apple M2 et sous QEMU 7.2 et 8.2 (25 octobre, #187)
- [x] Le portage du noyau de `pown` vers NEON est gardé malgré un gain faible
  (1,03 à 1,07 sur un M2, 1,23 avec GCC et 0,90 avec Clang sur le Neoverse de la
  CI, au lieu de 1,5), à condition que les noyaux soient répartis dans
  `gaol_interval_neon.cpp`, `gaol_interval_sse.cpp`, `gaol_interval_fpu.cpp` (et
  `gaol_interval_avx512.cpp`) au lieu de `#if` dans `gaol_interval_core.cpp` (25
  octobre, #188). La cause du gain faible n'est pas cherchée (`TODO.md`, PG.7,
  trouvée ensuite par #219 : 3.10)
- [x] Les conflits de texte entre #186, #188 et #189 (les mêmes lignes) se
  règlent en fusionnant `configure-clean` dans la seconde pull request à
  fusionner (25 octobre)
- [x] `bisect(ratio)` d'un intervalle non borné, ou à `ratio == 0.5` pour un
  point ou un intervalle symétrique par rapport à 0, ne vérifie pas la direction
  et laisse les modes de l'appelant tels quels sans `GAOL_PRESERVE_ROUNDING`,
  comme `midpoint()` : laissé tel quel (25 octobre, remarqué par #190)
- [x] Pour tester `FPCR.AH`, une image Docker locale (Debian 13, `qemu-user`
  10.0) ; supprimée ensuite, comme celle d'Ubuntu 24.04 (qemu 8.2) qui ne
  retient pas le bit, à la demande du mainteneur (25 octobre)

#### Décidé pendant la tâche PG (25 octobre), fait par #191 à #194

- [x] Les intervalles de chaque build : NEON sur tout processeur ARM 64 bits
  avec tous les compilateurs, SSE2 sur tout processeur x86 avec tous les
  compilateurs, le FPU seulement où l'on n'a pas le choix (« le FPU ne doit être
  utilisé que si on n'a pas le choix », 25 octobre, #192 à #194)
- [x] Visual C++ et clang-cl sur x86 32 bits utilisent SSE2 (#193) ; clang-cl,
  MinGW-w64, MSYS2 et le build universel de macOS sur arm64 utilisent NEON
  (#192, #194) (25 octobre)
- [x] La phrase de PG.6 (ici la division du chemin AVX-512, #191, non la
  lecture d'un sous-normal du premier point plus haut, #182, qui a le même
  numéro) et de `doc/simd.md` selon laquelle l'arrondi embarqué
  scalaire « n'a pas été essayé pour `/` » était inexacte : `div_bounds()`
  faisait déjà deux divisions scalaires depuis cf60ef6 ; les trois endroits qui
  divisaient encore en 512 bits sont convertis et la phrase est corrigée (25
  octobre, #191)
- [x] `x / y` de clang-cl plus lent en NEON qu'avec le FPU (4,38 contre 5,36 ns)
  : garder NEON et chercher la cause (25 octobre, #192). Fait par #195 (fermée
  sans fusion) : deux divisions scalaires sont plus lentes, la division n'est
  pas en cause ; la cause n'est pas trouvée (`TODO.md`, PG.8, faite ensuite par
  #221 et #225 : 3.10)
- [x] C4324 avec `/W4` sur arm64 (les structures qui contiennent un intervalle
  NEON, alignées sur 16 octets) : documenter seulement, sans job ni pragma (25
  octobre, #192, `doc/using.md`)
- [x] `GAOL_VECTORCALL` sur x86 32 bits : à faire dans #193 ; gardé, bien que le
  banc A/B ne montre aucune différence au-delà de 5 % (25 octobre, #193)
- [x] Les mesures de `doc/using.md` et de `doc/three-builds.md` pour Visual C++
  et clang-cl, qui sont celles du FPU : à refaire à la fin, au commit de la
  version (25 octobre, #192 et #193, `TODO.md` PJ.2)
- [x] Le réglage de développeur `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` de CMake (la
  forme à deux `double` des intervalles SSE2 de Visual C++, que deux jobs Linux
  éprouvent) reste sans option documentée, comme `GAOL_FLOAT_INTERVALS` (25
  octobre, #193)
- [x] La tranche x86_64 d'un build universel de macOS n'a pas le fusionné
  multiplie-addition (`-mfma` échoue pour la tranche arm64 ; CORE-MATH appelle
  le `fma()` de la bibliothèque de macOS et les puissances entières n'ont pas le
  noyau empaqueté) : le documenter seulement (`doc/building.md`, ligne
  `GAOL_FMA`), sans le mesurer ni donner de drapeaux propres à cette tranche (25
  octobre, #194)
- [x] Les conflits de texte entre #192, #193 et #194 (les mêmes lignes de
  documentation et de workflows) se règlent en fusionnant `configure-clean` dans
  la pull request suivante après chaque fusion ; les registres ne sont mis à
  jour qu'après la fusion de #194, quand le mainteneur le dit (25 octobre)

#### Décidé pendant la tâche PD (25 octobre), fait par #196 et #197

- [x] Le masquage des exceptions de `pow_up_without_overflow_exception()` (issue
  #185) est gardé, sans changement de code : le mainteneur a choisi de le
  garder plutôt que de le retirer (le drapeau resterait levé pour ces 2^12
  valeurs de c, la phrase de `doc/using.md` et du manuel serait à changer) ou de
  ne le garder que sur x86-64 avec glibc et UCRT ; #185 est fermée
- [x] `process.md` : l'en-tête porte une date et un commit, avec le renvoi au
  §12 gardé ; le §6.1 une phrase pour Ubuntu 24.04 ; rien pour `GAOL_V9/GAOL` au
  §3.3 (22 octobre, Q9a à Q9c, fait par #196) ; le §4.11 dit « Clang 21 (depuis
  le 13 octobre) » et la colonne avec la direction préservée (corrigé dans #196
  sur la demande du mainteneur)
- [x] Les libellés « SSE2 » du build par défaut sont alignés dans les rapports
  de `doc/compare/` dans #196 (réponse du mainteneur : dans cette pull request),
  sauf ceux qui décrivent une mesure faite sur x86 (`tang2021.md` lignes 180 et
  254, `special_cases.md` ligne 34), où « SSE2 » est exact
- [x] `doc/differences.md` (ligne 790) cite encore `interval(sl, sr)` : pour la
  pull request de synthèse (tâche PI) ; celle d'`examples/examples.md` (ligne
  1110) est le texte de la revue d'origine
- [x] Les tests de `std::pow` : il n'en reste qu'un dans `tests/`
  (`arithmetic.cpp`, racines n-ièmes), à résultats normaux et gardé par
  `compare()` : rien à changer
- [x] Les mutants qui ne tenaient qu'à 1 et 5 vérifications : tests renforcés
  dans #197 (réponse du mainteneur : dans cette pull request, plutôt qu'à part)
  ; les dix `neon-*` lancés sur l'Apple M2 par la session MACarm2 (sur un Apple
  M2 plutôt qu'un job de CI ou une compilation croisée)
- [x] Quatre mutants des divisions de #191 ajoutés dans #197 (réponse du
  mainteneur)
- [x] Le défaut possible de `x / y` des intervalles NEON avec `FPCR.AH` (52 des
  441 paires du bloc de #187, sur un runner arm64 de la CI, vert à la relance) :
  une issue (#198), sans tâche dans `TODO.md` (25 octobre) ; après la relance
  du job, le mainteneur a gardé « reporter » plutôt que de chercher la cause
  tout de suite
- [x] L'échec de CI de macOS 14 x86_64 (Rosetta), non reproduit (ancien PD.8) :
  passe dans `TODO_AFTER.md` (4.8), à reprendre s'il revient
- [x] Les registres se mettent à jour après les fusions du mainteneur, et le
  commit des registres est fait au-dessus de son commit local « update
  README.md. », que le même push emporte (25 octobre)

#### Décidé pendant le déplacement dans gaol/core/ (25 octobre), fait par #199

- [x] Le dossier est `gaol/core/` ; les en-têtes des quatre sortes d'intervalles
  et de leur noyau y sont installés dans `include/gaol/core/`, sur le modèle de
  `gaol/parser/` (25 octobre, #199)
- [x] Aucun en-tête de renvoi aux anciens chemins
  `include/gaol/gaol_interval_{core,fpu,neon,sse}.h` : comme pour le parser,
  tant pis pour la rétrocompatibilité ; l'installation dans `include/gaol/core/`
  est à écrire dans `ChangeLog` et `doc/differences.md` (tâche PI) (25 octobre,
  #199)
- [x] Le second commit de #199 (`TODO_DONE.md`, `TODO_AFTER.md`,
  `doc/differences.md`, `todo-notes/`) reste dans la pull request, bien que
  `process.md` §7.5 veuille les registres hors des branches et que
  `check_branch` refuse `doc/differences.md` : le mainteneur avait demandé «
  tous les fichiers » (25 octobre, #199)
- [x] `gaol_interval_fpu.cpp` ajouté à l'`EXTRA_DIST` de `gaol/meson.build` dans
  #199, plutôt qu'une pull request à part ou une issue (25 octobre)
- [x] Les 47 lignes de commentaires, de documentation et de tests que les
  chemins plus longs font passer au-dessus de 80 colonnes sont laissées, pour un
  diff mécanique ; celles des registres sont refaites (25 octobre, #199)
- [x] Pas de relecture indépendante pour #199, une substitution de chemins
  vérifiée par les trois builds et la CI (demande du mainteneur, 25 octobre)

#### Décidé pendant la tâche des options (26 octobre), fait par #200

- [x] Les réglages que la CI et les développeurs donnent (FPU sur x86, sans FMA,
  sans AVX-512, émulation de l'entier 128 bits, `GAOL_SSE2_UNALIGNED_STORAGE`,
  `GAOL_DEBUG` sur un sous-projet) restent acceptés mais cachés : lus avec
  `DEFINED` par CMake, sans texte d'aide dans configure, marqués `[developers]`
  par meson, qui ne peut pas les masquer ; section « The settings of the
  developers » de `doc/building.md` (26 octobre)
- [x] En compilation croisée, où aucune sonde ne s'exécute, la configuration
  prend les chemins sûrs : ni FMA ni AVX-512, avec un message, sauf
  `-DGAOL_MACHINE_RUNS_FMA=1` et `-DGAOL_MACHINE_RUNS_AVX512=1` (CMake),
  `gaol_cv_machine_runs_*=yes` (configure) ou `-Dmachine-runs-*=true` (meson)
  (26 octobre ; avant : les instructions FMA étaient prises sur la parole du
  compilateur)
- [x] Le chemin AVX-512 se décide par une mesure sur place, quatre builds de la
  même source, `performance-ab.sh --runs 9 --lines`, seuil d'un gain médian de 5
  % : il suit `GAOL_PRESERVE_ROUNDING` (médiane de sept opérations 2,80 avec,
  0,83 sans ; dix lignes 3,39 et 0,68) ; une seule machine, à demi-largeur
  AVX-512, dans `doc/simd.md` (26 octobre)
- [x] La bibliothèque statique est le défaut des trois builds, et le code est
  indépendant de la position ; `--enable-shared` et `-Ddefault_library=shared`
  demandent la partagée (26 octobre)
- [x] Le build universel de macOS pour autotools et meson aussi (choix du
  mainteneur, contre la recommandation d'en rester à CMake) : `-arch` plusieurs
  fois dans les drapeaux, la dépendance de dépôt d'automake coupée ; les trois
  jobs universels sont verts (26 octobre)
- [x] `GAOL_VERBOSE_MODE` et la désactivation des exceptions sont des réglages
  des développeurs dans les trois builds, celle des exceptions ajoutée à CMake
  (26 octobre)
- [x] Une seule pull request, un commit par étape, l'audit des trois builds
  n'étant vert qu'à la fin (26 octobre)
- [x] Le test d'exécution de FMA de Visual C++ et de clang-cl exécute
  l'instruction (`_mm_fmadd_sd`), dans cette pull request (réponse du mainteneur
  le 26 octobre)
- [x] Le type `Debug` fixe `GAOL_DEBUG`, donc `-O0 -g` pour GAOL et CORE-MATH,
  un `-O1` de `CMAKE_CXX_FLAGS_DEBUG` écarté pour la bibliothèque : gardé tel
  quel (26 octobre)
- [x] Le point 92 (PE.2, les drapeaux C de CORE-MATH) sur une branche à part,
  `todo-ae-c-flags`, partie de celle de #200, et sa pull request #201 ouverte
  après la fusion de #200 (26 octobre)
- [x] Remplace deux décisions : le 23 octobre, `GAOL_PREFER_AVX512` reste
  `ON`/`OFF` (pas d'option `AUTO`), qui n'est plus une option ; les 19 et 20
  octobre, les intervalles NEON indépendants de `GAOL_SIMD` (#146), que
  `GAOL_SIMD` choisit maintenant
- [x] La suite de la tâche PE (le reste du 95 et les points 3 à 6) à la demande
  du mainteneur, après la fusion de #200 ; le reste du 95 (lier la sonde de la
  cible AVX-512 avec autotools et meson, vérifier le C des drapeaux de FMA avec
  CMake) dans une pull request à part, partie de `configure-clean` une fois #201
  fusionnée (26 octobre)
- [x] La règle du chemin AVX-512, mesurée sur un seul processeur, est gardée
  avec sa limite dite dans `doc/simd.md` ; la mesure sur une machine à AVX-512
  pleine largeur va dans PJ, avec les mesures de la version (26 octobre)
- [x] Les passages de `doc/differences.md` et de `ChangeLog` qui citent les
  anciennes options, et le texte des drapeaux C de CORE-MATH, sont corrigés dans
  la pull request #201 et non dans la pull request de synthèse (26 octobre)
- [x] Les dossiers de build des sessions précédentes dans `/tmp/claude-1000` (11
  Go, sur un quota presque atteint) supprimés à la demande du mainteneur (26
  octobre)

#### Décidé pendant la tâche PE (26 et 27 octobre), fait par #201 et les pull requests qui suivent

- [x] Les quatre cas qui restaient du point 3 (#152, #173, #174, #193, #194)
  sont tous traités, aucun laissé de côté : autotools et meson sous Cygwin,
  Clang pour la cible de Visual C++ avec le pilote de GCC (sans clang-cl), le
  build universel de macOS sur chaque version, et le générateur d'Xcode
- [x] Le point 3 en une seule pull request ; `tests.sh` donne partout les Cflags
  du `gaol.pc` installé ; pour autotools avec Clang vers MSVC, deux essais de CI
  au plus (le premier a réussi, une fois le `unistd.h` réglé) ; si un job échoue
  à cause de GAOL, la correction va dans la même pull request (elle a trouvé le
  C++14 de la STL de Visual C++, le `unistd.h` du lexeur et l'architecture
  d'Xcode)
- [x] Le générateur d'Xcode sans `CMAKE_OSX_ARCHITECTURES` : CMake lui donne
  l'architecture de la machine, comme les autres générateurs, configure et meson
  ; la liste `arm64;x86_64` donne le build universel
- [x] `shellcheck` installé par le mainteneur ; `actionlint` dans l'image Docker
  officielle `rhysd/actionlint` ; toutes les remarques de `shellcheck` des
  scripts (101, `.github/scripts` et `doc/compare/code`) sont traitées dans
  #202, avec des `# shellcheck disable=` là où une liste de drapeaux doit être
  découpée
- [x] Le commentaire de `CMakeLists.txt` sur le bogue 54412 de GCC se corrige
  avec le reste du 95, dans une pull request à part ; la relecture des
  corrections A à F de #161 n'est pas refaite (#200 a supprimé le test et
  l'option ; le point A est vérifié dans le code) ; les 350 références « point X
  of TODO.md » des sources restent
- [x] Les registres sont mis à jour à la fusion de chaque pull request, non
  avant
- [x] Vérifié le 26 octobre (point 5) : le correctif du bogue 54412 de GCC est
  le commit `8aaa5f6e6207` (« function: honour over-alignment in
  assign_stack_local [PR54412] », validé le 25 septembre 2026 sur la branche de
  développement, GCC 17, non publié) ; « fixed for GCC 17 only » est donc exact,
  sans rétroportage vu pour GCC 16 ; les paquets `mingw` de Chocolatey ont les
  bibliothèques mingw-w64 v10 (12.2.0), v11 (13.2.0), v12 (14.2.0) et v13
  (15.2.0), dont les sources de `fesetround()` et `fegetround()` sont celles
  lues
- [x] MSYS2 MINGW32 lie le `fma()` de msvcrt : `gaol_config.h` le refuse sans
  `-mfma` (`__FMA__` non défini), comme msvcrt sur x86-64, pour mingw-w64 12 ou
  plus seulement, la version 11 restant acceptée sans FMA pour garder le job
  « MinGW-w64 13.2.0 x86 Release, no FMA » (réponse du 27 octobre ; l'écart de
  la 11 est une question ouverte de #205, voir `TODO_AFTER.md`) ; avec `-mfma`,
  le défaut, MSYS2 MINGW32 est construit et testé
- [x] Pas de job autotools avec Clang vers MSVC en x86 : CMake et meson couvrent
  l'x86, autotools l'x64 (27 octobre)
- [x] Après #205, s'arrêter et attendre : aucune autre tâche (PF, PG...) sans la
  demande du mainteneur (27 octobre)

#### Le 18 octobre : les questions restées ouvertes dans la description de #99 (commentaire de #49)

Les six questions que la case « Les questions restées ouvertes dans la
description de #99 » de cette issue gardait ouvertes ont reçu une réponse. Elles
viennent de la section « Questions ouvertes » de la description de
[#99](https://github.com/Jordan08/GAOL/pull/99). Les liens pointent vers
`configure-clean` au commit
[496a3f2](https://github.com/Jordan08/GAOL/commit/496a3f2).

##### Sans objet

- **`010_iv`** : le littéral `_iv` n'existe plus. `operator""_iv` a été retiré
  le 16 octobre ([faf71a9](https://github.com/Jordan08/GAOL/commit/faf71a9) :
  `textToInterval` dans la documentation et l'exemple 02), puis
  `gaol/gaol_literals.h`
  ([4e42879](https://github.com/Jordan08/GAOL/commit/4e42879) et
  [302a035](https://github.com/Jordan08/GAOL/commit/302a035)). La question de
  `010_iv` valant 8 ne se pose plus. Le point 86 de
  [`TODO.md`](https://github.com/Jordan08/GAOL/blob/496a3f2/TODO.md#L692) (`_iv`
  hexadécimal, octal ou binaire au-delà de 2^64) parle du même littéral : il est
  lui aussi sans objet.
- **La colonne GAOL v5 de `doc/compare/performance.md`** : le fichier a été
  relancé en entier le 13 octobre, sous Ubuntu 26.04.1 puis avec Clang 21
  ([#118](https://github.com/Jordan08/GAOL/pull/118),
  [#121](https://github.com/Jordan08/GAOL/pull/121)), puis le 17 octobre avec
  les longues lignes et la colonne « rounding direction preserved »
  ([#124](https://github.com/Jordan08/GAOL/pull/124)). Le compilateur du
  [tableau des
  bibliothèques](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/compare/performance.md#L26)
  et les chiffres du texte (`log` 20,9 ns contre 46,8, `exp` 18,3 contre
  35,1...) sont ceux des tableaux de résultats. Les temps de Boost, marqués «
  indicatifs » à cause d'une machine chargée, sont de la même mesure que ceux
  des autres bibliothèques.

##### Décidées

- [x] **L'exception de `bisect`** : un ratio hors de ]0, 1[, ou NaN, lève
  `invalid_action_error`, comme `nth_root` avec un second argument non entier.
  Rien ne change : le comportement est dans
  [`interval::bisect`](https://github.com/Jordan08/GAOL/blob/496a3f2/gaol/core/gaol_interval_core.cpp#L5671),
  [`doc/using.md`](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/using.md#L495),
  le
  [manuel](https://github.com/Jordan08/GAOL/blob/496a3f2/manual/v5/gaol.tex#L4051)
  et le
  [test](https://github.com/Jordan08/GAOL/blob/496a3f2/tests/other_functions.cpp#L289).
  Écartés : l'exception seulement hors de [0, 1], le retour silencieux de (∅, x)
  ou (x, ∅) de la première version, et le ratio ramené dans ]0, 1[.
- [x] **La politique de Boost** : `rounded_transc_opp` reste celle des colonnes
  de `performance.md` et de `special_cases.md`
  ([`boost_policies.h`](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/compare/code/boost_policies.h#L31)).
  C'est la politique de l'exemple de Boost (`findroot_demo.cpp`) et la plus
  rapide ;
  [`enclosure.md`](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/compare/enclosure.md#the-policies-of-boostinterval)
  mesure déjà les deux (34 % de résultats qui manquent f(x) avec
  `rounded_transc_opp`, 20 % avec `rounded_transc_std`). Pas de colonne
  `rounded_transc_std` dans `performance.md`.
- [x] **La précision de `pow` de `doc/accuracy.md`** : supprimer la phrase « 4
  doubles on the special cases » de la [ligne de
  `pow`](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/accuracy.md#L96).
  Elle venait de l'ancien `exp(y log x)` ;
  [#118](https://github.com/Jordan08/GAOL/pull/118) calcule les coins avec le
  `pow` de CORE-MATH, et la ligne cite déjà les 117 boîtes de `ieee1788`, les 1
  347 cas de `pow`
  d'[ITF1788](https://github.com/Jordan08/GAOL/blob/496a3f2/doc/compare/itf1788.md)
  (les plus serrées) et les 84 070 boîtes aux coins. *Fait par #164 (117).*
- [x] **Le tableau des outils de `process.md`** : le [tableau du
  §6.1](https://github.com/Jordan08/GAOL/blob/496a3f2/process.md#L248) est
  refait par [#109](https://github.com/Jordan08/GAOL/pull/109) et correspond à
  la machine d'aujourd'hui (Ubuntu 26.04.1 : GCC 15.2, Clang 18, 20 et 21, CMake
  4.2.3, autoconf 2.72, automake 1.18.1, libtool 2.5.4, bison 3.8.2, flex 2.6.4,
  meson 1.10.1, ninja 1.13.2, python 3.14.4 avec mpmath 1.3.0, TeX Live 2025,
  gcovr 7.2). Retirer le [paragraphe du 12
  octobre](https://github.com/Jordan08/GAOL/blob/496a3f2/process.md#L261) qui
  décrit une machine Ubuntu 24.04 (GCC 13.3, CMake 3.28, sans autotools ni
  meson) ; garder « Vérifie donc les versions au début du travail ». *Fait par
  #155 (118).*

### 3.5 Le 22 octobre : réponses du mainteneur aux seize questions

Réponses aux seize questions restées sans réponse dans les descriptions des 20
dernières pull requests fusionnées (#122 à #158), dans les sections « Remarqué
par …, à trier » ci-dessus et dans les points 46 (F), 26 (W), 111, 113 (AJ),
115, 121 et 125 (AM). Les nouveaux numéros 128 à 133 sont ceux du point AP.

- **Q1 (QI, PR #157, noyaux FPU)** : mesurer d'abord. Ne pas fusionner le
  produit tel quel ; lancer les mesures du produit sur armhf (conteneur Debian,
  vrai ARM 32 bits VFPv4), POWER, s390x et RISC-V avant de décider. La pull
  request reste en brouillon. *Suite* : les mesures en alternance sur la CI
  (armhf natif, Visual C++ et clang-cl, Ubuntu et macOS en FPU) ont été faites,
  le mainteneur a gardé tous les noyaux et #157 est fusionnée ; POWER, s390x et
  RISC-V restent non mesurés (voir `TODO_AFTER.md`).
- **Q2 (QB, 121)** : ajouter `.continue/` au `.gitignore`. *Fait par #164.*
- **Q3 (QC, 125 AM)** : clos. `GAOL_SIZEOF_INT` et `GAOL_SIZEOF_LONG_LONG_INT`
  ont déjà des valeurs par défaut dans `gaol/gaol_config.h` (4 ou 8 selon
  `UINT_MAX`, 8 selon `ULLONG_MAX`) ; les trois gabarits de configuration ne les
  définissent pas, et l'en-tête installé suffit. Retirer le point 125. *Retiré
  le 23 octobre.*
- **Q4 (QH, 46 F, #64)** : garder un intervalle par ligne (comportement actuel,
  documenté). Pas de changement d'`operator>>`. *Le 46 est sans suite ; l'issue
  #64 est fermée le 23 octobre.*
- **Q5 (QH, 26 W, #67)** : rien pour l'instant. GAOL reste un intervalle nu ;
  les pièges sont documentés (faits par #140). Reporter indéfiniment. *Le 26 est
  reporté indéfiniment (voir `TODO_AFTER.md`).*
- **Q6 (QD, 111 et 115 AI)** : mesurer par la CI deux builds alternés dans le
  même job (par exemple `configure-clean` et la branche), comme `doc/compare`
  alterne ses programmes. *Fait par #160.*
- **Q7 (QE, 113 AJ)** : non, après v5.0.0. L'étude des noyaux au plus proche est
  reportée après la version ; le comportement actuel (changement du sens
  d'arrondi) est documenté. *Le 113 est dans `TODO_AFTER.md`.*
- **Q8 (QJ, #156, x86 32 bits)** : tout oui. (a) Lire MXCSR en ligne dans
  CORE-MATH sur x86 32 bits (`gaol/core_math_port.h` comme sur x86-64). (b)
  Ajouter un test de `x86_registers::read_control()`. (c) Garder le job « Visual
  Studio 2026 x86 Release » avec la direction préservée. (d) Ajouter l'outil de
  mutation et l'émulateur au dépôt (`tests/tools/`). (e) Retirer le chemin de
  repli `fegetround()` (code mort aujourd'hui). *Le 108 est dans la tâche PF de
  `TODO.md`.*
- **Q9 (QJ, #155, process.md)** *((a) et (c) sont le 130)* : (a) Oui, une phrase
  plus courte à la place du paragraphe retiré du §6.1. (b) Non, garder « 4 cœurs
  au plus » au §3.3 sans ligne pour `GAOL_V9/GAOL`. (c) Mettre une date et un
  commit dans l'en-tête de `process.md`, au lieu du renvoi au §12.
- **Q10 (QJ, #154)** : les deux oui. *(a) est le 129.* (a) Durcir
  `sqrt_bounds()` par un masque sur le bit de signe (FPCR.AH / FEAT_AFP), en une
  pull request à part, validé sur une copie. (b) Faire `pow(x, 2)` par `sqr`
  (environ 6 fois plus rapide sur cette opération). *(b) fait par #162, 3,3 fois
  plus rapide avec NEON et 2,5 avec la FPU : l'« environ 6 fois » était le
  rapport de l'ancien `gaol_pown` à `sqr`.*
- **Q11 (QJ, #151)** : garder la correction élargie. Le Fast2Sum corrige aussi
  la somme finie à mi-chemin de deux doubles, de même cause ; c'est mieux que la
  formule stricte du TODO.
- **Q12 (QJ, #149)** : garder pour tous (actuel). Le contexte garde le texte de
  chaque nombre qui n'est pas un double ; le coût est connu et documenté, et la
  comparaison exacte est un plus.
- **Q13 (QJ, #147)** *(c'est le 128)* : lever une erreur de GAOL comme une
  mauvaise lecture du parser. `textToInterval(nullptr)`,
  `gaol_ieee1788::textToInterval(nullptr)` et `exactToInterval(nullptr)` doivent
  lever `input_format_error` (ou une `gaol_error`) pour un pointeur nul, sans
  passer par la construction indéfinie d'un `std::string`.
- **Q14 (QJ, #146, arm64)** *((a) est le 132)* : (a) Oui, porter le noyau
  empaqueté de `pown` (`GAOL_POWN_PACKED`) sur arm64, 150 lignes d'intrinsiques,
  gain ~1,5x. (b) Non, pas de test comparant les bits du signe d'un zéro. (c)
  Non, pas de jobs Clang 15 à 17 ni GCC 9 à 10 sur arm64, pas de test
  `mrs`/`msr` sur Neoverse.
- **Q15 (QJ, #124, noyaux SSE2)** *((a) est le 131)* : (a) Mettre les noyaux
  exportés (`add_bounds()`, `sub_bounds()`, `mul_bounds()`, `div_bounds()`,
  `sqr_bounds()`) dans `gaol_detail`. (b) Garder le plus rapide (le signe des
  zéros diffère, c'est documenté). (c) Non, ne pas modifier `3rd/math-core` pour
  passer le sens d'arrondi en paramètre.
- **Q16 (QI, branches)** : garder les deux. `todo-ai-msvc-avx512` (sans pull
  request, semblant remplacée par #148) et `todo-fpcr-gcc-hoisting` (branche de
  #153, fermée sans fusion, correction dans #150) restent sur GitHub. *Le 23
  octobre, la seconde n'est plus sur GitHub (supprimée le 20 octobre, d'après le
  « Ménage » ci-dessus) : rien à restaurer. Le 24 octobre, le mainteneur a fait
  supprimer aussi `todo-ai-msvc-avx512` (un ancêtre de `configure-clean`).*

### 3.6 Le 23 octobre : réponses du mainteneur aux questions des dix dernières pull requests

Réponses aux questions restées sans réponse dans les descriptions des dix
dernières pull requests (#152 à #164), posées le 23 octobre en quatre séries ;
le travail qu'elles décident est fait le même soir et ouvert en pull requests
(#165 à #173). Les puces nomment la pull request et le point.

- **#157, `GAOL_RND_KEEP()` sur `*=`, `/=` et `%=`** : ne pas le remettre ;
  tenir la protection par un test, avec GCC et la préservation du sens, ou LTO.
  *Fait par #170* : le test existait (`tight_cases` de
  `rounding_direction.cpp`), des mutants le montrent (53/96, 58, 57
  vérifications de la boucle en échec pour `*=`, `/=`, `%=`), et les jobs
  manquaient (FPU x86-64 GCC et Clang avec la préservation, arm64 GCC). Pas de
  `-flto` : GAOL n'offre pas d'option qui puisse casser un encadrement.
- **#157, le noyau mixte** : l'essayer ici et par le banc A/B ; *fermer sans
  fusion* si les tableaux ne montrent rien. *Fait par #168 (brouillon)* : les
  tableaux montrent des gains (1,4 à 2,1 fois aux signes réguliers) et des
  pertes (5 à 19 % aux signes aléatoires) ; le mainteneur a ensuite confirmé la
  fermeture sans fusion, les tableaux lus (voir `TODO_AFTER.md`).
- **#157, les bancs et la relecture** : `gaol_performance` inchangé, pas de
  `fmax()`, pas de seconde relecture de `process.md` §7.
- **#162** : garder la décision dans `gaol_pown` (pas de `e == 2` dans les
  en-têtes) ; harmoniser le vide vers « le sens du programme ». *Fait par #169*.
  Les puissances 3 à 5 avec la FPU : +0,8 ns sur x86, laissé et dit.
- **#160** : le rapport reste base sur pull request ; le filtre de chemins gagne
  `run_perf.sh` seulement ; `make perf` pour macOS et `gaol_bench` partout
  gardés ; `LINE_LIST` vide, les jobs absents et le cache du binaire de la base.
  *Faits par #166* ; `process.md` §10 par #165.
- **#161** : `GAOL_PREFER_AVX512` reste `ON`/`OFF` (pas de `AUTO`) ; les
  commentaires « + - * / et sqrt » mis à jour (par #165, #164 étant déjà
  fusionnée) ; le test des bits du signe de `x * d`, sauté sans AVX-512 (*fait
  par #171*) ; `-UGAOL_PREFER_AVX512` retiré de `setup.sh` et les dossiers
  nettoyés (*#165*, sept dossiers supprimés).
- **#158** : le ralentissement pour un x sous-normal est accepté.
- **#163** : Cygwin reçoit les mêmes drapeaux que GCC pour Windows (non
  vérifiable, sans job) ; `-mavx512f` et `-march` documentés ; le contrôle des
  drapeaux depuis chaque direction étendu à toutes les plateformes. *Faits par
  #167.* Les trois branches d'expérience supprimées (*fait*). `-mstackrealign`
  pour le x86 32 bits : essayé par la CI, sans effet ; le x86 32 bits reçoit
  `-mfma -mprefer-vector-width=128` par défaut (*#172*, le 133) ; un job Cygwin
  x86-64 (*#173*, brouillon).
- **Issues** : #64 (`operator>>`) fermée le 23 octobre avec la décision de Q4 ;
  #67 (décorations) laissée ouverte, reportée indéfiniment (Q5).
- **#152** : l'avertissement de `-faligned-new=8` pour un fichier C est dit dans
  `doc/using.md` (*#167*).
- **#154** : `NI` de POWER et `FS` de MIPS laissés par le chemin générique de
  `round_upward()` : documenter seulement (*#165*).
- **Cygwin et l'empilement des PR (24 octobre, après les constats de #173)** :
  porter Cygwin maintenant (le correctif de `gaol_port.h`, la cause de `sinh`,
  CPack), le correctif du test d'exécution de `GAOL_FMA` reste dans #173,
  empiler les PR ouvertes (les fusions du mainteneur l'ont rendu presque sans
  objet : #171 et #172 ont reçu `configure-clean`) ; pas de tâche nouvelle pour
  le moment, finir celles commencées. *Fait par #173.*
- **Constat** : #164 avait été fusionnée avant que ses textes de CI soient
  repris ; ils sont dans #165.

### 3.7 Le 24 octobre

- **Cygwin** : voir la dernière puce de 3.6 (porter Cygwin maintenant, finir les
  tâches commencées, pas de tâche nouvelle). Les pull requests #173 et #174 sont
  fusionnées le matin, puis #176 : l'étape d'essai de CPack est retirée du job
  Cygwin (décidé le 24 octobre).
- **Branches** : `todo-ai-msvc-avx512` supprimée sur GitHub (un ancêtre de
  `configure-clean`, sans pull request ; le mainteneur avait répondu de la
  garder le 22 octobre, Q16), `exp-cygwin-diag` et `exp-cygwin-diag2` supprimées
  le jour même ; il ne reste que `configure-clean`, `MATH-CORE` et `master`.
- **Le signalement #175** (la bibliothèque C de Cygwin : `fma()` faux dans les
  quatre sens, `nextafter()` qui calcule le débordement dans le sens d'arrondi
  du programme, CPack qui ne met pas le lien `README` dans l'archive) est un
  brouillon : rien n'est envoyé.
- **Sept questions de `TODO.md`, tranchées par le mainteneur** (24 octobre) :
  PA.4 `<a, b>` avec une borne calculée qui n'est pas un double : la refuser
  aussi ; PA.5 une `gaol_exception` avec un `file` nul : écrire « (unknown file)
  » ; PB.3 la phrase d'introduction des exceptions flottantes de `doc/using.md`
  et du manuel : la supprimer, quand le 79 est fait ; PC.4 `bisect(ratio)` et
  `is_bisectable()` sous FZ : revérifier, puis corriger ; PF.3
  `GAOL_RND_NEAREST_ENTER()` et `GAOL_RND_ENTER_SSE()` : n'écrire que si ça
  change, aux deux familles, mesuré par le banc A/B ; PG.4 le seuil de la liste
  de `compare-performance.py` : 1,5 ; PJ.4 le second paragraphe de l'annonce à
  Frédéric Goualard : le garder tel quel. La première tâche à traiter est PA.
- **Quatre décisions sur les pull requests #180 à #182** (24 octobre, après leur
  ouverture) : `tests/numbers.cpp` garde son contournement du défaut de GCC 12.2
  sur aarch64 (les appels de `textToInterval()` construisent leur `std::string`,
  #180) ; le test de l'exposant de 512 Mio est retiré, la correction `long long`
  reste (#182) ; `FE_UNDERFLOW` de la lecture d'un nombre sous le plus petit
  double normal est corrigé dans #182, et un message nul de `gaol_warning()` et
  de `gaol_error()` dans #181 ; on attend les fusions du mainteneur pour mettre
  à jour les registres.
- **Quatre décisions sur les pull requests #183 et #184** (24 octobre, après
  leur ouverture) : le masquage des exceptions de
  `pow_up_without_overflow_exception()` est reporté, issue #185, et #184 le
  garde en attendant ; le signe d'un zéro de `div_rel` avec les intervalles SSE2
  est laissé tel quel et documenté (`doc/accuracy.md`) ; un `[+oo]` ou un
  `[-oo]` construit à partir d'un registre aura une garde dans le constructeur
  public, dans une pull request à part (`TODO.md`, PC.5) ; les défauts de
  CORE-MATH (`rh * rh` de `cr_pow()`, `x + x` de `cr_atan()`) sont contournés
  dans GAOL et à proposer en amont (PH.1). #183 et #184 sont fusionnées le jour
  même, et les registres mis à jour.
- **Les registres** : ménage des TODO. #49 et #142 sont fermées,
  `TODO_mistral.md` est supprimé, `TODO.md` est vidé puis réécrit avec le reste
  à faire en tâches PA à PJ ; les trois nouveaux registres sont #177 (ce
  fichier, `TODO_DONE.md`), #178 (`TODO_AFTER.md`) et #179 (`TODO.md`).
- **Les issues restées ouvertes** : #107 (corrigé par #147) et #159 (rapport
  d'état périmé) fermées ; #67 reste ouverte (reportée indéfiniment), les issues
  « À communiquer… » ne sont pas touchées.
- **`process.md`** : le titre garde « un point du TODO.md » ; les §2 (sources de
  vérité), §9 (après la fusion : les trois registres et leurs issues, avec le
  script qui joint les lignes pour les issues) et §12 (état au 24 octobre) sont
  réécrits pour #177 à #179, ainsi que les renvois des §3, §7 et §6.

### 3.8 Le 27 octobre : l'import de CORE-MATH `0b2ae6d1` et ce qui le suit

- **L'import se fait directement sur `configure-clean`** (demande explicite du
  mainteneur : « mets à jour notre version, commit sur `configure-clean`
  directement »), en deux commits, `cb731c0` (les sources) et `2927cfe`
  (`3rd/README.md` et le commentaire de `gaol/core_math_port.h`), sans pull
  request. Le CORE-MATH vendu passe de l'amont `6b84457` au master du 27
  octobre, `0b2ae6d114d2f34051235d97f72c041b8e0ff66c`. Voir 7.6.
- **Trois suites, décidées le même jour** : (1) le test de `cos` sur son chemin
  précis, comme celui de `sin`, en pull request (#212) ; (2) retirer les
  contournements de `cr_pow` que l'amont rend inutiles (PH.1), en pull request
  selon `process.md` (#213) ; (3) mettre à jour les registres, ce qui est fait
  ici ; les mesures de `doc/compare/performance.md`, qui cite encore l'amont
  `6b84457`, se refont dans la tâche PJ (point 33).
- **Constat** : l'import rend sans objet les correctifs 3 (`rsqrt.c`) et 4
  (`sin.c`) de `3rd/README.md` (l'amont les a faits, `0d8b885a` et `19e85418`),
  et le correctif 1 (les masques de `long`) est à refaire sur le master du jour
  (`cos.c` est réécrit, les lignes de `cosh.c` ont bougé) ; le `rh * rh` de
  `cr_pow()` est corrigé par l'amont (`c01f08c5`, qui teste l'exposant de `rh`
  au lieu de comparer son carré avec `<`). Un défaut de plus de `cr_pow()`,
  trouvé en retirant les contournements (#213) : `is_exact()` calcule `y * e`
  (e est l'exposant de x quand x est une puissance de 2), qui déborde à partir
  de |y e| = 2^1024 et lève `FE_OVERFLOW` pour une puissance minuscule ; #213
  garde donc la puissance minuscule de |y| ≥ 2^1013, et le défaut est à
  proposer à l'amont (`TODO.md`, PH.1).
- **Réponses du mainteneur le 28 octobre**, aux questions qui closaient la
  session : (1) #213 garde le raccourci de |y| ≥ 2^1013 (PH.1 demandait de tout
  retirer, `is_exact()` l'en empêche) ; (2) le défaut d'`is_exact()` : préparer
  le rapport pour l'amont et le lui montrer, ce qui est fait (réplique et
  correctif d'une ligne vérifiés sur 50 896 000 appels, rien d'envoyé, rien
  d'écrit dans `3rd/README.md` ni dans #125) ; (3) pas d'arguments de `cos.wc`
  pour #212, les 45 suffisent (question fermée) ; (4) attendre la CI sans
  démarrer d'autre tâche. La CI est entièrement verte : #212 (221 jobs), #213
  (222 jobs) et `configure-clean` au commit `1f92634`. Le mainteneur a fusionné
  #212 et #213 le même jour (voir 7.7).

### 3.9 Le 28 octobre : la tâche PF

Les décisions du mainteneur pendant les pull requests #206 à #210 et #215, le
jour de leur fusion.

- **#206** : l'émulateur Unicorn (`emu/`) de #156 n'est pas refait (un conteneur
  Docker i386 et la CI exécutent le vrai code) ; pas d'outil de mutants pour les
  fonctions matérielles (`x86_registers`, `gaol_read_x86_control()`) : le test
  sur le processeur est étendu à la place, à quatre jeux des autres bits ; deux
  lignes de plus dans `tests/performance.cpp`, `nth_root(x, 3)` et `asinpi(x)`,
  les deux fonctions de CORE-MATH qui lisent la direction à chaque appel.
- **#207** : le `--selftest` tourne dans la CI (job `asm-order-selftest`), pas
  le contrôle des compilations (reporté dans `TODO_AFTER.md`, puis fait par #228
  le 29 octobre : 3.10, 3.19) ; le calcul de K
  de `pown_bound_inverse()` est laissé tel quel ; pas de relecture de plus des
  corrections faites après la relecture ; l'essai sur du `-m32` est fait une
  fois, à part, en commentaire (l'outil n'y vérifie rien).
- **#208** : une phrase dans `doc/using.md` sur `-mstackrealign` (GCC pour x86
  32 bits, quand l'appelant n'aligne la pile que sur 4 octets), `ctest -V` et
  `grep` de la ligne imprimée dans les jobs de Windows 32 bits qui exécutent le
  test, et le test exécuté aussi avec Clang.
- **#209** : fusionner avec la réserve des inversions de `x / y`, `sqr(x)` et
  `x - y` (sans `dumpbin /disasm` des noyaux dans la CI) ; le test imprime la
  valeur de `GAOL_RND_MXCSR_ONLY` et la CI la lit ; une macro commune,
  `GAOL_FMA_AS_INSTRUCTION` ; seul le job de `cl` du banc A/B reste.
- **#210** : les 17 mutants de `sse_enter_upward()` et `sse_leave()` dans le
  dépôt (ils sont dans #215, #206 ayant été fusionnée avant) ; la mesure de
  l'i7-1185G7 gardée, sans mesure sur les EPYC ; pas de relecture de plus des
  commits faits après la relecture.
- **L'ordre des fusions** : le mainteneur fusionne la première des pull requests
  qui se touchent, et la session fusionne `configure-clean` dans l'autre (#209
  avec #210, puis avec #208 et #215 : des conflits de texte seulement, dans
  `gaol/gaol_fpu.h`, `doc/tests.md` et `tests/misc.cpp`) ; les deux branches
  jetables de #211 et de #214 sont supprimées.
- **Les essais du jour** : l'échec de CI sous Rosetta de #208 (le contrôle de
  `pown` de `ieee1788`) cherché sur le Mac M2 de la session MACarm3, par 16 000
  passages sans échec (`TODO_AFTER.md`, 4.8) ; le nouveau relevé de #198 sur
  Windows arm64 posté en commentaire de l'issue, la décision de la reporter
  gardée (`TODO_AFTER.md`, 4.5).
- **Les branches** : supprimées en local, celles des pull requests fusionnées
  de la tâche PF et `todo-ai-fpu-kernels` (fusionnée depuis longtemps), puis
  `todo-ai-write-if-changed` (ses 17 mutants sont ceux de #215) et
  `todo-ai-msvc-win-v1` (du 20 octobre : ses cinq commits demandaient C++17 à
  Visual C++ et à clang-cl pour les intervalles SSE2 de Windows 32 bits, ce que
  28acce4 a remplacé par `GAOL_SSE2_UNALIGNED_STORAGE` ; GCC et Clang étaient
  déjà dans b071b41). `perf-doc-rerun`, que le mainteneur trouvait inutile,
  est gardée : il veut le tableau ARM des lignes longues à la fin de
  `doc/compare/performance.md`, que son `run_lines_arm64.sh` mesure sur un Mac
  M2 ; la pull request est #216, la branche est supprimée à la fusion, et la
  branche des registres `todo-ai-after-rosetta` après elle (les commits des
  registres vont directement sur `configure-clean`).
- **#216** : la mesure demandée à la session MACarm4 (MACarm3 n'existait plus),
  qui l'a refusée tant que le Mac était sur batterie, en mode économie
  d'énergie, puis avec Chrome en marche (charge de 4,4), et l'a lancée à 1,52 de
  charge, avec la règle donnée de la lancer sous 1,5, ou entre 1,5 et 2,2 sans
  processus au-dessus de 10 % d'un cœur ; fusionnée huit minutes après le début
  de la CI, sans attendre sa fin (une pull request de documentation).

### 3.10 Les 28 et 29 octobre : la tâche PG

Les décisions du mainteneur pendant la tâche PG, en deux séries de questions (le
28 octobre à l'ouverture de la tâche, le 29 pendant les pull requests) ; les
réponses du 28 sont dans les points ci-dessous, avec les pull requests qui les
exécutent (2.3).

- **Le 28 octobre, à l'ouverture** : PG.6 (la lecture d'un nombre sous-normal,
  #182) : laisser tel quel ; PG.7 (la cause du gain faible du noyau de `pown` de
  NEON) : la chercher avec la session MACarm4, et la borne K : NEON appelle
  `pown_bound()` (#219) ; PG.8 (le quotient NEON) : compter les instructions
  puis essayer un noyau, comme une pull request jetable (#221) avant la vraie
  (#225), et la comparaison bit à bit sur le M2 d'abord ; PG.9 : (a) ajouter la
  ligne `x / d` et (c) rapprocher les deux noyaux (`div_bounds()` appelle
  `er_div2()`), (b) inchangé (#220) ; PG.10 : l'étendre (#218) ; PG.5 (112) :
  rien ; PG.2 (116) : chercher encore ici (#222, #224) ; PG.3 (106) : les
  parties (b), (c) et (d) vont dans `TODO_AFTER.md` (2.2 et 4.10) ; l'outil
  d'assembleur avec GCC : trier les constats maintenant (#223).
- **PG.1, le 105 (AH)** : mesuré avec la session cloud1, un Xeon : l'option
  `-Wa,-mbranches-within-32B-boundaries` **n'est pas adoptée**. Sur le Cascade
  Lake, GCC change `x <= y` d'un facteur 3 avec l'option mais pas avec
  `-falign-functions=64`, et les gains de Clang sur `line of 15 +` viennent de
  n'importe quel déplacement du code (une loterie du placement, que #230 a
  montrée de nouveau : `line of 15 +` de 13,5 à 23,3 ns pour un chemin rapide
  identique octet pour octet). À rouvrir selon `TODO_AFTER.md`, 3.6 ; le
  `-falign-functions=64` des fonctions de la bibliothèque est la pull request
  #232 (fusionnée le 29 octobre).
- **Le 29 octobre, la série d'après** : #221 est fermée, sa branche gardée ;
  l'écart de sens d'arrondi de #222 (un `sqrt(I)` vide dans le build AVX-512
  sans préservation) est accepté comme celui de `sqrt()` ; #225 est adoptée
  malgré l'absence de gain avec GCC et sur le M2 ; la mesure de #219 avec la
  préservation est acceptée avec sa charge écrite (1,55 à 2,88, non sous 1,5) ;
  les deux sujets de commit de #223 (101 et 108 caractères) sont laissés ; la
  question de `KNOWN` (#223) a pour réponse un test (#231, après la couverture
  et les mutants, qui montrent que les tests de direction atteignent déjà ces
  fonctions, et que la restitution des masques d'exceptions de
  `pow_up_without_overflow_exception()` n'était vue par aucun des 45 tests) ;
  pour #224, un garde dans l'outil d'assembleur (#227, qui signale un `fldt`
  d'une constante plus petite que 2^-1022 suivi de `fstpl` : 38 à 44 constats
  sur les sources sans #224) et la mesure sur un Xeon (158 à 161 ns pour 2^-1074
  contre 0,8 à 1,1 ; GCC 13.3 fait le même `fldt` et `fstpl` ; la machine de
  cloud1 avait changé, un Xeon de la famille 6 modèle 207 et non le Cascade Lake
  d'avant) ; un job de CI qui lance le contrôle de l'assembleur avec tous les
  constats (#228), en un seul job de quatre étapes (GCC et Clang 18, avec et
  sans la préservation) ; une grille plus large pour `diffarith` (#229 : ±0,5,
  ±2 et ±4) ; une relecture indépendante de #220 et de #224.
- **Les écarts de vitesse de GCC avec Clang** (*décidé le 29 octobre* : étudier
  les trois) : `x + y`, `x - y` et la ligne de 15 additions : la cause est la
  protection de pile par défaut de GCC d'Ubuntu (un cadre et un canari sur le
  chemin rapide d'`add_bounds()`), supprimée en mettant hors ligne les écritures
  de registres (#230, relue ; GCC `x + y` de 1,74 à 1,35 ns, `line of 15 +` de
  22,7 à 16,0) ; l'effet de placement que cela donne à Clang est levé par
  l'alignement des fonctions de la bibliothèque sur 64 octets (#232) ; `x | y`
  et `x &= y` des intervalles SSE2 : les bornes remplacées passaient par des
  registres généraux avec GCC (#234, relue : `x | y` 1,62 fois plus rapide dans
  la table) ; `x * y` NEON : le test de NaN que Clang calculait avant le
  branchement, mis derrière les instructions `asm` vides de `reread_bounds()`
  (#235, relue ; son essai jetable #233, un appel hors ligne, gagnait 1,29 avec
  Clang 18 et perdait 15 % avec GCC et 8 à 23 % avec Visual C++ : le critère du
  mainteneur est *aucune perte nulle part*) ; `max(x, y)` et `min(x, y)` : deux
  appels de `maximum()` puis le constructeur, remplacés par un noyau SSE2 et un
  noyau NEON qui prennent les deux bornes d'un coup (#236, relue : 3 à 4 fois
  plus rapides sur x86).
- **Le soir du 29 octobre, les réponses du mainteneur** : #233 est fermée et sa
  branche supprimée (remplacée par #235) ; le recul de Clang 21 sur `x &= y` de
  #234 (rapport 0,92, et `x | y` quand les deux bornes sont remplacées, +21 %)
  est accepté tel quel ; #232 aligne **toutes** les fonctions de la bibliothèque
  (+0,9 à 2,3 % de code), et **pour la bibliothèque seule** dans les trois
  builds (avec configure et meson le drapeau valait pour tout le projet : second
  commit, `61cd73f`) ; la prochaine étude est `max(x, y)`, avec un **noyau SSE2
  dédié**, mesuré sur les trois machines (l'i7, le Xeon de cloud1, le M2 de
  MACarm4), dans **une seule pull request pour `max` et `min`**, avec **un noyau
  NEON dans la même pull request** ; les autres noyaux NEON (`sqr_bounds()`,
  `operator%=`, `inverse()`) viennent après, avec le même critère ; les
  registres sont mis à jour après la fusion de #232, #234 et #235, ce qui est
  fait ici. Les mesures de #232 refaites le soir sur la base à jour (3329935,
  #230 fusionnée) : i7-1185G7, Xeon de cloud1 (famille 6 modèle 207, GCC 13.3 et
  Clang 18.1.3, 9 passes) et M2 de MACarm4 (21 passes) : voir 2.3, #232.
- **La nuit du 29 au 30 octobre, les réponses du mainteneur** : la mesure du
  noyau NEON sur le M2 se fait **sur batterie** (la première passe de MACarm4,
  lancée sur batterie avec le mode économie d'énergie et une veille de 3
  minutes, était invalide ; la seconde a été faite sous `caffeinate`, capot
  ouvert, avec l'état d'alimentation relevé avant et après) ; la pull request de
  `max` et `min` est **ouverte tout de suite** (#236), la mesure du Xeon et du
  M2 s'y ajoutant ensuite ; l'exception d'invalidité d'un NaN signalant avec
  Clang est **acceptée** et écrite dans la pull request ; les branches
  fusionnées : le mainteneur a supprimé celle de #235 sur GitHub, et les dix
  branches locales de #220 à #235 sont supprimées sur son accord (la suppression
  en lot que j'avais tentée avait été refusée par le contrôle des actions de la
  session). Le témoin de placement demandé à cloud1 (`todo-pg-max-control`,
  l'ancien `max` avec les noyaux gardés mais non appelés) a montré que les
  écarts de 5 à 25 % vus avec 9 passes sur des lignes qui n'appellent ni `max`
  ni `min` étaient du placement et du bruit de série : les mêmes binaires
  donnent des médianes qui varient jusqu'à 1,4 fois d'une série à l'autre, et
  les rapports ne sont pas transitifs.
- **Les tests sur un processeur ARM** (à la demande du mainteneur le 29 octobre,
  la session MACarm4, un Apple M2, Apple clang 21) : un seul passage de 21
  alternances de cinq programmes (la base `03adefb`, #233 variante 2, la base
  plus #225, la base plus #232 et une copie octet pour octet de la base, témoin
  de bruit), construits sans la préservation, le Mac sur secteur, la charge à
  1,47 au départ après 7 min 23 s d'attente (1,75 et 1,48 ensuite, son propre
  banc compris) et une sauvegarde système (`backupd` 41,5 %) en marche au début
  ; la résolution du banc est de 0,01 ns, et le témoin donne jusqu'à 1,8 %
  d'écart systématique sur les lignes de 15 additions. Résultats : **#233, `x *
  y`** : exactitude sans écart (41 tests sur 41 sans et avec la préservation,
  les 5 831 649 lignes de `diffarith` identiques), et gain de 15 à 17 % : `x *
  y` de 2,16 à 1,83 ns, `x * y` de signes aléatoires de 2,20 à 1,87, `line of 7
  *` de 15,34 à 12,81, `line of 13 + - * /` 0,933 ; **#225 fusionnée, `x / y`**
  : gain de 12 à 13 % (2,40 puis 2,09 ns, signes aléatoires 2,40 puis 2,12,
  `line of 7 /` 0,973) et `nth_root(x, -2)` 0,942 ; **#232, l'alignement** :
  neutre (rapports de 0,986 à 1,006), le drapeau est accepté par Apple clang
  (709 symboles de code de GAOL sur 820 alignés sur 64 octets, contre 46) ;
  aucune perte au niveau de cette résolution sur les autres lignes (le plus
  grand rapport de médianes : 1,006). Non mesuré : la vitesse avec la
  préservation, GCC, le N2, Visual C++ arm64.
  Le soir, la même session a refait #232 sur la base à jour (3329935, avec #225
  et #230), 21 alternances de deux programmes construits sans la préservation,
  le Mac sur secteur (`lowpowermode` 0), la charge de 1,25 à 1,65 sur les 17
  premières passes puis jusqu'à 2,37 avec le navigateur actif : neutre (médianes
  de 0,99 à 1,00) sur 29 des 33 lignes et sur les 10 lignes longues ; `sqr(x)`
  et `sqr(x)` de signes aléatoires de 1,49 à 1,27 ns (21 passes sur 21),
  `log(x)` 2,8 % plus rapide, et `max(x, y)` 3 % plus lent (5,46 puis 5,64 ns,
  plus lent dans 19 passes sur 21 ; avec l'ancienne base la ligne avait bougé de
  5 % dans l'autre sens, cause non examinée) ; 707 symboles de code de GAOL sur
  818 alignés sur 64 octets, contre 41 ; `libgaol.a` +26 760 octets (+2,3 %).

### 3.11 Les 30 et 31 octobre : la fin de la tâche PG et la tâche PI

Les décisions du mainteneur pendant la fin de la tâche PG et la tâche PI, aux
questions posées en cours de route, avec les pull requests qui les exécutent
(2.3).

- **Les noyaux NEON** (30 octobre) : pour `max` et `min`, la variante **F4b2**
  (l'opérande vide testé avant les clés d'ordre, juste après le premier test),
  parce que F4 perdait 33 à 65 % sur un opérande vide et F4b 6 à 11 % (*aucune
  perte nulle part*), en second commit de #239 sans réécrire la branche ; la
  variante « bits » de `interval(d)` et de `x op= d` (#251) est **refusée** : on
  garde #250, dont les drapeaux sont ceux de la base ; il supprime lui-même sur
  GitHub les branches `todo-pg-max-base` et `todo-pg-max-control` (elles
  n'étaient que locales : 8.1).
- **Le bruit de placement de Visual C++ arm64** (30 octobre) : « étudier un
  correctif » : #262 (les huit pull requests de l'étude, #254 à #261, sont
  fermées avec elle).
- **`x <= y`** (30 octobre) : « chercher un ordre sans branche pour toutes les
  plates-formes » ; #246 et #247 restent ouvertes jusqu'à la fin de l'étude.
  Pour riscv64, **aucun objectif de vitesse** (le mainteneur : la prochaine
  étape sera un noyau spécial pour ce type de processeur, comme pour SSE et
  NEON), seulement des bornes exactes, pas de `FE_INVALID` et les tests. Le 31
  octobre : **F2**, après que la session a dit que F1 et F2 gardent la
  disposition des sauts de la base et laissent le prix d'un opérande vide ;
  puis, les mesures du M2 et du Xeon lues avec les pertes (2.3, #279), «
  **fusionne telle quelle** » : #279 est fusionnée par la session sans étude de
  plus, et #246, #247, #277 et #278 fermées.
- **Le tableau de Clang 21** (tâche PG, point 1, 30 octobre) : seulement dans
  PJ, avec la mesure de la version.
- **La tâche PI** (30 octobre) : une pull request par thème, **empilées**, la
  tâche PG d'abord, puis PI ; les valeurs par défaut du plan sauf : Visual C++
  et SSE2 dits à l'état présent seulement, les défauts nés et corrigés pendant
  v5 gardés partout, tous les chiffres gardés (PJ en remesure certains), le
  texte complet ; les pull requests sont **ouvertes, mais leurs workflows
  annulés à la main** pour chacune, et ceux des pull requests fusionnées aussi ;
  une treizième pull request (#275) corrige les phrases fausses trouvées hors
  des deux documents.
- **La CI de macOS** (30 octobre) : macOS 14 n'est plus pris en charge par
  GitHub, les deux jobs passent sur `macos-27` (#276) ; le 31 octobre, aucun
  exécuteur ne sert l'étiquette (`TODO.md`, PJ, 6).
- **Le 31 octobre, le ménage** (« met à jour les registres et nettoie ») : les
  registres une fois pour #237 à #279, les branches locales fusionnées ou
  gardées sur GitHub, les worktrees, le conteneur Docker et ses images de
  l'étude, le dossier de travail de la session (8.1).

### 3.12 Le 2 novembre : les restes de la tâche PI

Les décisions du mainteneur aux questions de la tâche PI et de #280, avec la
pull request qui les exécute (2.3).

- **Les « À décider » de `doc/differences.md` et du `ChangeLog`** (#280) :
  faits, l'introduction de `differences.md` (la tête de la première puce, et le
  sens de « GAOL 4 ») et trois lignes du `ChangeLog` (le littéral IEEE
  1788-2015, `-DGAOL_EXCEPTIONS_ENABLED=OFF` cité dans les deux documents, la
  mantisse hexadécimale de `hexa`) ; **pas faits**, par choix : une puce de
  `differences.md` pour le paragraphe du `ChangeLog` sur `width()` et `bisect()`
  avec `GAOL_PRESERVE_ROUNDING`, et la note facultative sur un x sous 2^-1020
  (1,3 à 2,2 fois plus long).
- **« 2 à 12 fois plus long »** (la lecture d'un sous-normal) : le chiffre est
  supprimé des deux documents ; il comparait à l'état d'avant #182, non à GAOL
  4, qu'aucune machine n'a construit pour le mesurer.
- **L'archive des sources** : `TODO_AFTER.md` et `TODO_DONE.md` hors de
  l'archive de CPack, comme `TODO.md`.
- **Le manuel** : les sorties des deux programmes complets (`z` et les formats)
  passent en lignes `@outputs`, que `check_examples.py` lit ; les deux blocs
  `onscreen` qui restent (la sortie hexadécimale de `0.1` et le message `#error`
  de `-ffast-math`) restent, vérifiés à la main le 2 novembre.
- **`HOUSE_RULES.md`**, la ligne « Tools installed » (machine de fin septembre,
  seul bison à jour) : la remplacer par un renvoi à `process.md` §6.1 ; fait par
  #282 (3 novembre).
- **La CI de macOS 27** : le mainteneur a mis le job arm64 sur l'étiquette
  `xcode-27` (`57650a4`, le 1er novembre) et retiré celui de x86_64 sous
  Rosetta (« not available now ») ; le job passe le 2 novembre.

### 3.13 Du 2 au 5 novembre : les cas des tests d'IBEX et de Codac

Les décisions du mainteneur sur #281 (hors des points), avec la pull request qui
les exécute (2.3).

- **La forme** (*décidé le 2 novembre*, en refusant `tests/codac_ibex.cpp`, qui
  copiait les corps de test d'IBEX et de Codac derrière une couche imitant leurs
  classes) : aucune structure d'IBEX ni de Codac, des cas écrits avec
  `gaol::interval` et `gaol_tests.h` pour vérifier que GAOL fait les bons
  calculs par intervalles, dans le fichier `tests/test_ibex_codac.cpp`, inscrit
  dans `make test`, `make check`, `meson test` et la CI.
- **La comparaison** : « encadrement exact », le résultat de GAOL doit contenir
  le résultat mathématique exact, calculé hors de GAOL et des projets, dans les
  doubles dits.
- **Les cas** : ceux que GAOL calcule, plus les `bwd_*` d'IBEX et ses distances
  ; ni `diff()`, ni `delta()`, ni `set_empty()`, ni les vecteurs. De nouveaux
  commits dans #281, non une nouvelle pull request.
- **La licence** : garder l'en-tête seul, qui donne les copyrights et les
  licences (LGPL v3 d'IBEX et de Codac, LGPL v2 de GAOL) sans conclure.
  *Décidé le 5 novembre* : le mainteneur écrit aux auteurs d'IBEX et de Codac
  (Gilles Chabert, Simon Rohou) pour leur accord, et l'en-tête seul reste en
  attendant ; la suite dépend de leur réponse (`TODO.md`, PJ point 3).
- **Les angles morts** : les ajouter dans #281 (les tests existants en voient
  quatre sur cinq ; un `midpoint([-1, 1])` à −0 n'est vu par aucun). *Décidé le
  5 novembre* pour ce dernier : rien à faire, le signe du zéro n'a pas
  d'importance ici ; le point 4 de la section 5 de `TODO_AFTER.md` est supprimé.
- **La sortie** : silencieuse, sauf une ligne par test en échec et le total.
- **`HOUSE_RULES.md`**, « Tools installed » : un renvoi à `process.md` §6.1
  (#282) ; les deux blocs `onscreen` du manuel qui restent : laissés.
- **GCC 12.2 sur aarch64** (un tableau local de structures, le motif de
  `process.md` §11) : attendre la CI ; le job Debian 12 arm64 de Linux
  containers passe.
- **`tests/Makefile.in`** : laissé au mainteneur, automake 1.18.1 manquant ;
  fait le 3 novembre, une fois automake 1.16.5 installé, par la différence de
  ses sorties (2.3, 7.12).
- **Les doubles en décimal** (*décidé le 3 novembre*, « remplace tout les hexa
  par des doubles comme dans ibex », avec la liste des tests qui cessent de
  passer) : aucun ne cesse de passer avec GCC 13.3 et Clang 18 ; les messages
  d'échec gardent l'hexadécimal de `gaol_tests::hex`.
- **`numbers` à 400 s** (*décidé le 3 novembre*) dans les quatre jobs des
  sanitizers de `linux.yml`, qui avaient 300 s (*décidé le 14 octobre*) : le job
  Clang x86_64 les a dépassés une fois.

### 3.14 Le 3 novembre : `gaol/math/` et les opérateurs de `gaol_ieee1788`

Les décisions du mainteneur sur #283 et #284 (hors des points), avec la pull
request qui les exécute (2.3).

- **Les en-têtes** : « déplace dans le dossier gaol/math/ les fichiers suivant »
  (`gaol_double_op.h`, `gaol_u128.h`, `gaol_ldexp.h`, `gaol_roundeven.h`,
  `gaol_core_math.h`), puis « déplace gaol/core_math_port.h en
  gaol/math/gaol_core_math_port.h » : #283.
- **Les dossiers de CORE-MATH** : « supprime également les dossiers suivant
  s'ils sont inutile » (`binary16`, `binary32`, `binary80`, `binary128`,
  `binaryb16`, `generic`) : inutiles aux trois builds, supprimés (#283). Les
  outils amont qui les utilisent (`check.sh`, `ci.sh`, `perf.sh`, `perf-all.sh`
  de `3rd/math-core` et les 42 `Makefile` de `binary64`) ne marchent plus ici :
  *décidé le 3 novembre*, les garder, `3rd/README.md` disant de cloner l'amont
  pour les lancer. Les correctifs de PH qui visent `binary80` ou `binary128`
  s'écrivent contre l'amont.
- **`gaol_roundeven.h`** : installé parce que `gaol_interval_core.h`, installé
  lui aussi, l'incluait pour la fonction en ligne `round_ties_to_even(I)`
  (réponse à « pourquoi est-il installé ? ») ; *décidé le 3 novembre* : « ne
  plus installer gaol_roundeven.h », le corps de la fonction dans
  `gaol_interval_core.cpp`, l'en-tête installé n'incluant plus
  `gaol_roundeven.h` : #283. Le coût de l'appel n'est mesuré par aucun banc.
- **`coverage/`** (*décidé le 3 novembre*) : corriger à la main les chemins de
  `coverage/README.md` ; `coverage/coverage.html`, généré, attend le relevé de
  la version (`TODO.md`, PJ point 1) : #283 ; il est refait le 4 novembre
  (`2313e07`, 3.15).
- **`gaol_ieee1788`** : les opérateurs `+`, `-`, `*`, `/`, `%`, `&` et `|` de
  `gaol_core`, qui n'y étaient pas (`operator<<` y était) : #284. *Décidé le 3
  novembre* : rien de plus, ni `<`, `<=`, `>`, `>=` ni `operator>>`, que la
  recherche dépendante des arguments trouve sur un intervalle.
- **Les restes** : les textes « Pour `doc/differences.md` et `ChangeLog` » des
  deux pull requests, et le commentaire de `CMakeLists.txt` qui cite
  `core_math_log_dint.h`, qui n'existe pas, sont dans `TODO.md` (PJ, point 7).

### 3.15 Le 4 novembre : la tâche PL, les exceptions de la bibliothèque standard

Les décisions du mainteneur sur #285 et ses suites (hors des points), avec la
pull request qui les exécute (2.3).

- **Le plan** (*donné le 3 novembre*, « remplace gaol_exception comme suit ») :
  `input_format_error` devient `std::invalid_argument`, `invalid_action_error`
  devient `std::domain_error`, `unavailable_feature_error` (qu'aucune opération
  ne lançait) et `gaol_exception` disparaissent, la macro `gaol_ERROR` lance la
  classe standard avec le fichier et la ligne dans le texte, et le `catch` de
  `gaol_ieee1788.cpp`, les tests, les exemples, la documentation et les trois
  builds suivent : #285. Le conseil du plan de garder les anciens noms en alias
  n'est pas appliqué (*décidé le 3 novembre*) : un programme qui attrapait
  `gaol_core::input_format_error` ne compile plus.
- **`pownRev()` pour p ≤ 0** (*décidé le 3 novembre*) : par
  `gaol_ERROR(std::domain_error, ...)`, comme les autres arguments refusés ;
  sans exceptions activées, il écrit l'erreur et abandonne. **Le texte**
  (*décidé le 3 novembre*) : `fichier:ligne: explication`, le fichier sans ses
  répertoires (un chemin absolu de CMake ne doit pas être dans les messages) ;
  `file()`, `line()`, `explanation()` et `operator<<` disparaissent avec les
  classes. Pour `pownRev()`, la décision est remplacée le jour même : #287 le
  fournit pour p ≤ 0 (3.16).
- **La relecture de #285** (*décidé le 4 novembre*) : pas de nouvelle relecture
  des commits qui appliquent les réponses du 3 novembre (la CI de 225 jobs
  verte) ; **`doc/compare`** et **`coverage/`** refaits dans la pull request ;
  la tâche est consignée comme un point PL, fait.
- **ITF1788** (*décidé le 4 novembre*) :
  `textToInterval("[1.0000000000000002,1.0000000000000001]")` et sa forme
  hexadécimale rendent `[empty]` : « c'est ce qui est normal » ; ce qu'ITF1788
  attend d'autre est un défaut d'ITF1788, que le rapport indique (la classe
  « itf-literal » de `itf1788.py`). La norme, 12.12.7 : l ≤ u s'évalue sur les
  valeurs exactes, et une implémentation qui décide rend l'ensemble vide.
- **`gaol_ERROR`** (*décidé le 4 novembre*) : un `static_assert` que le premier
  argument dérive de `std::exception`, avec exceptions comme sans.
- **`examples/examples.md`** (*décidé le 4 novembre*) : retirer les passages sur
  les anciennes classes (section 5 et annexe B) ; le numéro 15 devient
  « withdrawn » et garde sa place, des tests, des commentaires et `TODO_DONE.md`
  citant les numéros 16, 20 et 22 de cette revue.
- **`doc/differences.md` et `ChangeLog`** (*décidé le 4 novembre*) : le texte de
  la synthèse se prépare après la fusion, avec les registres : dans `TODO.md`,
  PJ point 7. Après les registres (*décidé le 4 novembre*, « Attendre #287 ») :
  une seule pull request de synthèse pour #283 à #287, après la fusion de #287 ;
  rien n'est écrit dans ces deux fichiers d'ici là.
- **La fusion** (*décidé le 4 novembre*, « fusionne la branche dans
  configure-clean et push (pas besoin de PR pour cette fois) ») : fusion sans
  avance rapide `221c8d4`, poussée sans forcer.
- **Les restes** : `todo-notes/synthese.md`, qui parle encore des anciennes
  classes, est dans `TODO.md` (PJ, point 7), pour la synthèse ; le cas des
  bornes qui sont des résultats d'opérations (12.12.7) est un point PM de
  `TODO.md` (*décidé le 4 novembre*, « Nouveau point PM » : documenter, comparer
  exactement ou reporter, à décider).
- **Les branches distantes** (*décidé le 4 novembre*, « Je supprime les
  deux ») : `std-exceptions` (`c746b8d`, ancêtre de `HEAD`) et
  `revert-285-std-exceptions` (`0c96b0b`, le « Revert » de #286, non fusionné)
  sont supprimées sur GitHub par `gh api -X DELETE` ; le commit de la seconde
  reste dans `refs/pull/286/head`.
- **ITF1788, #129** (*décidé le 4 novembre*, « Oui, les ajouter ») : les deux
  cas de `textToInterval` sont ajoutés au brouillon de #129 (un second brouillon
  en anglais, pour une issue à part, et un titre qui les cite) ; rien n'est
  envoyé.

### 3.16 Le 4 novembre : `pownRev()` pour p ≤ 0, #287

Les décisions du mainteneur sur #287 (hors des points), avec la pull request qui
les exécute (2.3).

- **Le sujet** (*demandé le 4 novembre*) : décrire comment ajouter `pownRev()`
  pour p ≤ 0 ; puis le mettre dans `gaol_core`, pour pouvoir le proposer à
  `gaol_ieee1788` et à `gaol` ; et assouplir le critère d'accuracy pour p < 0,
  comme pour les fonctions trigonométriques : racine puis inverse, au lieu d'un
  noyau à bornes prouvées.
- **Le nom** (*décidé le 4 novembre*, quatre réponses proposées) : une surcharge
  `nth_root_rel(J, int p, I)` de `gaol_core`, pas un nouveau nom ; un gabarit
  pour les autres entiers ; `gaol` l'exporte par son `using` existant et
  `gaol_ieee1788::pownRev()` l'appelle. Un exposant `double` ou `float` est
  refusé à la compilation (la surcharge `double` supprimée).
- **La marge** (*décidé le 4 novembre*) : 2 doubles pour p < 0 dans
  `tests/reverse.cpp` (1 pour sin, cos et tan, 0 ailleurs).
- **La branche** (*décidé le 4 novembre*) : partir de `origin/std-exceptions`
  (#285 n'était pas encore fusionnée), puis de `configure-clean` ; le test de
  `tests/expressions.cpp` qui exigeait que `what()` nomme un en-tête est
  supprimé ; la pull request est poussée et ouverte après la validation et la
  relecture, avec le rapport d'ITF1788 refait dedans.
- **Les commits tombés sur `compoundm1`** (*décidé le 4 novembre*) : trois
  commits de cette session sont arrivés sur la branche `compoundm1` de GAOL_V8,
  qu'une autre session avait prise entre-temps ; la session de `compoundm1` les
  a retirés (remise à `7c12c50`), à la demande du mainteneur.
- **Après la fusion** (*décidé le 4 novembre*) : les registres se préparent à la
  fusion ; la référence locale `pown-rel` de GAOL_V8 (`cb06c88`) est gardée
  jusqu'à la fusion, puis supprimée ; le clone de travail du scratchpad est
  supprimé tout de suite ; la saturation de p = -1 près de 2^-1074 (traiter la
  borne saturée en borne ouverte) et un noyau à bornes prouvées, qui donnerait
  le plus serré de libieeep1788, ne sont pas traités : la pull request reste
  telle quelle, ces deux points restent écrits dans sa description et dans
  `doc/accuracy.md`, pas dans `TODO_AFTER.md`.
- **La synthèse** (*décidé le 4 novembre*, « Attendre #287 ») : le texte de
  `doc/differences.md` (la ligne 1509 de `61a432b`, « only `pownRev` for p ≤ 0
  is missing ») et du `ChangeLog` (la ligne 810, « pownRev for p <= 0 is
  missing ») est dans `TODO.md`, PJ point 7, avec celui de #283 à #285 : une
  seule pull request. Le texte de #288 est déjà dans ces deux fichiers, écrit
  dans sa pull request.

### 3.17 Le 4 novembre : la tâche PK, close sans code

La tâche PK (« Des `FE_INVALID` avec Clang et les intervalles FPU », trouvée
par la relecture de #279 : en faire un point ou la reporter, à décider) a été
étudiée à la demande du mainteneur (« traite la tâche PK »).

- **Elle ne se reproduit pas avec les drapeaux de GAOL** (mesuré le 4 novembre
  sur un Xeon E3-1220 v6, AVX2 sans AVX-512, Ubuntu 24.04, `configure-clean` à
  `7b30dba`) : intervalles FPU (`-DGAOL_SIMD=OFF`), `-O3 -march=native`, avec
  `-frounding-math -fno-fast-math -ffp-contract=off -mfma`, ceux de
  `gaol::gaol`. `rounding_direction` en entier avec Clang 18 : 1 417 200
  vérifications, 0 échec, dont ses 30 boucles de relations (sans le drapeau,
  puis avec `FE_INVALID` armé). Deux bancs écrits pour l'étude (gardés dans
  `todo-notes/pk/`) ont lancé 184 et 192 boucles de `certainly_le()`,
  `certainly_leq()`, `certainly_ge()`, `certainly_geq()` et des opérateurs `<`,
  `<=`, `>`, `>=` : entre `x[i]` et `y[i]`, avec `interval(-7.5, c)` de chaque
  côté, avec des constantes (1,5, 0, -2,5, 1e300) de chaque côté, avec un point
  et avec l'ensemble vide, sur des opérandes vides un sur trois, tous ou à
  moitié. Avec Clang 18, Clang 20 et GCC 13.3, à `-O2`, `-O3`,
  `-O3 -march=native`, avec `-funroll-loops`, `-mavx2` avec et sans FMA (21
  configurations par banc) : 0 `FE_INVALID` et 0 résultat faux.
- **Le mécanisme, sans `-frounding-math`** : Clang vectorise alors les boucles
  de relations des intervalles FPU en `vcmplepd`, `vcmpnlepd` et `vcmpnltpd`,
  des comparaisons signalantes (prédicats LE_OS, NLE_US et NLT_US de SSE) :
  120 boucles sur 184 et 192 sur 192 lèvent `FE_INVALID` avec Clang 18 et 20
  à `-O3 -march=native` (105 sur 184 à `-O2 -march=native`).
  `-frounding-math` seul suffit à ramener ce nombre à 0 ;
  `-ffp-contract=off` ou `-fno-fast-math` seuls n'y changent rien. GCC 13.3
  n'en lève aucun, sauf avec `-fno-trapping-math`. Avec les intervalles SSE2 :
  0, avec ou sans les drapeaux. C'est ce que disait la relecture de #279
  (« FPU seulement », « Clang », « `-O3 -march=native` ») ; elle ne donnait pas
  ses drapeaux, et l'explication retenue n'est pas vérifiée sur sa machine.
- **Le cas est déjà documenté** : le code qui utilise GAOL se compile avec les
  drapeaux de l'arithmétique d'intervalles, que `gaol.pc` et `gaol::gaol`
  donnent (`doc/using.md`, `doc/three-builds.md`), et `doc/three-builds.md`
  dit des programmes qui les perdent (`-ffast-math` puis `-fno-fast-math` avec
  Clang) que les opérations sur un opérande vide y lèvent le drapeau
  d'opération invalide (54 vérifications de `rounding_direction` en échec) et
  que le compilateur y prend l'arrondi au plus proche.
- **Décidé le 4 novembre** (« Clore PK, sans code », parmi quatre réponses :
  vérifier d'abord sur l'i7 avec Clang 21, rendre les relations FPU
  insensibles à ce repli du compilateur, le reporter dans `TODO_AFTER.md`) : PK
  est retirée de `TODO.md` ; ni la bibliothèque, ni les tests, ni la
  documentation ne changent ; rien n'est écrit dans `TODO_AFTER.md`.
- **Non vérifié** : Clang 21 (la machine a Clang 18 et 20), et l'exécution du
  AVX-512, que le processeur n'a pas. `tests/rounding_direction.cpp` compilé
  par Clang 18 pour `-march=tigerlake` avec les drapeaux de GAOL, lu en
  assembleur, n'a aucune comparaison signalante dans ses boucles de relations
  (deux dans `loop_constructor` et deux dans `loop_floor`, comme avec
  `-march=native`, où le test passe). Si un `FE_INVALID` revient avec les
  drapeaux de GAOL, la tâche se rouvre.
- **Suite** (*demandé le 5 novembre*, après les bancs gardés dans
  `todo-notes/pk/`) : leurs boucles entrent dans les tests, et la cause dans
  la documentation. Elles sont ajoutées à `rounding_direction` (65 boucles de
  relations, dont 34 de plus, sur cinq jeux d'opérandes, et 4 qui comptent),
  non dans un programme nouveau (`process.md` §5), et `doc/three-builds.md` et
  `doc/tests.md` disent la cause : pull request #292 (`relation-loops`,
  fusionnée le 5 novembre, 2.3). Leurs dents : avec `std::isless()` et
  `std::islessequal()` remplacés par `<` et `<=` dans `gaol_port.h`, 276
  vérifications en échec avant, 352 après, avec Clang 18 et GCC 13.3 ; sans
  `-frounding-math`, avec Clang 18, 58 des 64 boucles à `-O3 -march=native`,
  mais 7 à `-O3 -mfma` et 1 à `-O3` : les `vcmp*pd` sont des instructions AVX,
  et aucun job de la CI n'est compilé avec `-march=native`.

### 3.18 Le 4 novembre : `compoundm1`, #288

Les décisions du mainteneur sur #288 (hors des points), avec la pull request qui
les exécute (2.3). Elles viennent de la session de `compoundm1` (GAOL_V8,
branche `compoundm1`), qui les a notées le jour même.

- **Le sujet et la voie** (*demandé et décidé le 4 novembre*) : fournir
  `compoundm1`, la seule fonction recommandée de la Table 10.5 qui manquait ; la
  voie « les bornes les plus serrées » (solution B), sous le nom `compoundm1`,
  dans `gaol_core`, `gaol` et `gaol_ieee1788`.
- **La suite** (*décidé le 4 novembre*) : pousser la branche et ouvrir la pull
  request ; une phase rapide « en doubles » ; la division exacte pour y = -1 ;
  `ChangeLog` et `doc/differences.md` dans la même pull request. La phase rapide
  est en entiers de 64 bits et non en doubles, pour la raison que la pull
  request donne (« Pourquoi des entiers et pas des doubles », 2.3), que le
  mainteneur a lue et fusionnée telle quelle.
- **Ce qui n'est pas fait, exprès** (*décidé le 4 novembre*) : la pull request
  reste ouverte pour la relecture du mainteneur (la session ne la fusionne pas)
  ; `TODO.md`, `TODO_DONE.md`, `TODO_AFTER.md` et `coverage/` ne sont pas
  touchés (la couverture est refaite par le job « Coverage » de `linux.yml`, pas
  dans le dépôt) ; les boules ne sont pas accélérées (`num_add` prend 40 % de
  leur temps ; la phase rapide règle déjà 71 à 95 % des couples).
- **Après #287** (*fait le 4 novembre*) : #287 a été fusionnée la première
  (19 h 12) ; `configure-clean` a été fusionnée dans `compoundm1` (`68fd774`,
  poussée sans réécriture), deux conflits de texte, les listes « non fournies »
  de `gaol_ieee1788.h` et de `gaol.tex`, où les deux entrées de `pownRev` pour
  p <= 0 ont été retirées ; puis le mainteneur a fusionné #288 (`61a432b`).
- **La synthèse** (*décidé le 4 novembre*, « Attendre #287 ») : le texte de #288
  est dans `doc/differences.md` et `ChangeLog` depuis sa pull request ; la
  synthèse #289 n'en ajoute pas, et corrige une ligne de ce texte de plus de 80
  colonnes (3.16).

### 3.19 Le 4 novembre : le tri de la fin (tâche PN)

Demandé par le mainteneur le 4 novembre, hors des tâches de `TODO.md` (la tâche
PN, de la branche `todo-pn-trie-fin` : « relire toutes les PR, les textes des
commits et les TODO*.md », « vérifie que l'on a bien tout traité ou décidé ») :
la relecture, au commit `1e0f368`, de toutes les pull requests (de #15 à #290 ;
les autres numéros sont des issues), avec leur corps, leurs commentaires et
leurs revues, des messages des 1964 commits de `configure-clean`, des marques
du code (`TODO`, `FIXME`, les renvois « point
X of TODO.md »), des issues, de `todo-notes/synthese.md` et des trois
registres, par neuf relecteurs indépendants (des sous-agents sans le contexte de
la session), dont les constats ont été revérifiés par échantillon dans le code.
Deux fichiers en sortent, sans issue :

- `TODO_fin.md` : ce qui n'est ni fait, ni décidé, ni dans `TODO.md`, ni dans
  `TODO_AFTER.md` : des questions restées sans réponse, des textes faux ou
  périmés, des textes à reporter dans `doc/differences.md` et le `ChangeLog`,
  des mesures jamais faites, des limites que rien n'inscrit, des faits et des
  décisions que ce fichier ne note pas, les incohérences des registres et des
  issues. Aucun de ces oublis ne donne une borne fausse. Supprimé le 8 novembre,
  ses articles répartis dans les trois registres (3.25) ; il se lit au commit
  `b67aa82` (`git show b67aa82:TODO_fin.md`).
- `STEP.md` : tout ce qui est fait, classé en 27 étapes (205 pull requests
  fusionnées, 32 fermées sans fusion, et le travail direct par groupes de
  commits).

Ce qui sort de `TODO_AFTER.md`, ou ce qui s'y réduit :

- [x] **Le contrôle de l'assembleur de x86-64 dans la CI** (l'ancien article
  2.2, reporté par #207 le 28 octobre ; *décidé le 29 octobre* : un seul job de
  quatre étapes, GCC 13.3 et Clang 18, avec et sans `GAOL_PRESERVE_ROUNDING`,
  avec tous les constats `BEFORE`, `AFTER` et `DENORMAL`) : fait par #228 (le
  job `asm-order-library` de `.github/workflows/linux.yml`, fusionnée le 29
  octobre ; 2.3 et 3.10). L'article, qui disait lui-même « cet article sort de
  ce fichier », est retiré, et l'ancien 2.3 (le reste (c) et (d) du 106)
  devient 2.2.
- [x] **Les pistes de `doc/simd.md`, en partie** (article 4.1, #154) : la
  division du chemin AVX-512 par l'arrondi embarqué scalaire (#191) et les
  puissances entières de NEON (#188, puis #219, qui a trouvé la cause du gain
  faible) sont faites ; l'article garde `sqrt` en SSE2, `mid()`, la réduction
  d'argument de `sin` et `cos`, RISC-V, POWER et s390x.
- [x] **Ce qui n'avait pas été exécuté, en partie** (article 4.4, #157 et
  #162) : le vrai noyau SSE2 et le test de #162 (`power_two_is_sqr()`) tournent
  dans chaque job x86 de la CI (GCC, Visual C++, clang-cl, MinGW-w64, le chemin
  AVX-512 sous Intel SDE), et le commentaire du 22 octobre de #157 a exécuté
  les builds FPU et SSE2 sur l'i7-1185G7 avec GCC 15.2 et lu les signes des
  zéros ; l'article garde le vrai matériel, l'égalité bit à bit des deux
  produits et les temps de #162.
- [x] **Le signe du zéro de `midpoint([-1, 1])`** (l'ancien article 5.4, #281) :
  la norme fixe +0 (12.12.8 : −0 pour `inf`, +0 pour les autres fonctions
  numériques quand la valeur exacte est 0), comme le dit
  `doc/compare/itf1788.md`, et le banc ITF1788 le vérifie, signe compris (23 cas
  de `mid` réussis, aucun échec) ; *décidé le 5 novembre* (3.13) : rien à faire,
  et l'article sort de `TODO_AFTER.md`.
- **Des textes périmés corrigés** : l'en-tête ; 1.2 (la référence de Doxygen
  supprimée par le commit `29f280b`, non par #29, fermée sans fusion) ; 1.4
  (`debian:trixie` et `ubuntu:24.04` supprimées le 31 octobre, 8.1) ; 2.2, le
  reste (c) (ce qui branche encore sur le signe de `d`, et ce que #191, #220
  et #250 ont changé) ; 3.3 (#225 a corrigé la perte
  de clang-cl) ; 3.4 (la ligne `GAOL_FMA` de `doc/building.md`, qui n'est plus
  une option depuis #200 ; macOS 14 est sorti de la CI par #276) ; 4.7 (sept
  jobs universels exécutent la tranche x86_64 depuis #205) ; 4.8 (le job
  « macOS 14 x86_64 (Rosetta) » n'existe plus ; deux échecs plus anciens y sont
  ajoutés, le run 39487538926 du 20 octobre et `cancel_minus` sur #162 le 22
  octobre) ; 5.1 (le lien avec la tâche PM).

Les renvois aux anciens 2.2 et 2.3 de `TODO_AFTER.md` (3.9, 3.10, section 5) et
le point AN (section 4) sont corrigés avec ce déplacement ; les autres
incohérences relevées (`TODO_fin.md`, section 7) le sont le 5 novembre (3.20).
L'issue #178 se met à jour à la fusion (`process.md` §9) : elle n'avait pas
suivi le `TODO_AFTER.md` du 3 novembre.

### 3.20 Le 5 novembre : les réponses aux questions de la tâche PN (#291)

Le mainteneur a répondu aux questions de #291 (« as-tu des questions ? propose 4
réponses par question »). Ce qui est fait le même jour est dans #291.

- **L'archive des sources** : `TODO_fin.md` et `STEP.md` en sont exclus comme
  les autres registres, dans #291 : `CPACK_SOURCE_IGNORE_FILES` et son
  commentaire (`CMakeLists.txt`), `doc/building.md` ; la liste de
  `doc/differences.md` (ligne 2313) attend la synthèse (`TODO.md`, PJ.7).
  Vérifié : `package_source` donne 775 fichiers, sans eux ; 777 avec le
  `CMakeLists.txt` de `1e0f368`, eux compris.
- **`TODO_fin.md` et `STEP.md` ne sont cités** ni dans `process.md` ni dans
  `TODO.md`.
- **Les registres, dans #291** : les incohérences de `TODO_fin.md` (section 7)
  sont corrigées dans ce fichier, `TODO_AFTER.md` et `process.md` ; #288 est
  décrite le même jour sur `configure-clean` (`6ed4441`, 2.3 et 3.18), qui a
  remplacé celle de #291. Restent pour la mise à jour qui suit la fusion :
  celles de `TODO.md` (PJ.1, PJ.5, PJ.7), que `check_branch` refuse dans une
  branche, celle de `todo-notes/synthese.md`, que #289 change, et les issues
  #178 et #179.
- **`TODO_fin.md` est gardé comme mémoire** de la relecture : ses articles ne
  deviennent pas des tâches ; ceux qui sont traités le disent. Le mainteneur est
  revenu sur cette décision le 8 novembre : ses articles sont répartis et le
  fichier est supprimé (3.25).
- **Les tests à plusieurs threads** (commentés depuis `0048c79`) : inscrire la
  limite (`TODO_AFTER.md`, 5.4) ; ni le code ni `doc/using.md` ne changent.
- **`d * x` (#171)** : l'aligner sur `x * d`, les mêmes bits sur tous les
  chemins, avec un test de ces bits ; un point à part, qui change le code, à
  mettre dans `TODO.md` avec la mise à jour qui suit la fusion de #291 ; fait
  avant par #293 (plus bas et 2.3), sans passer par `TODO.md`.
- **Le nom décoré de `float64x2_t` (#146)** : le vérifier par `nm`. Fait le même
  jour, avec GCC 13.3 pour aarch64 (`g++-aarch64-linux-gnu` d'Ubuntu 24.04) et
  Clang 18.1.3 (`--target=aarch64-linux-gnu`) : un `float64x2_t` pris par
  valeur, comme dans les noyaux exportés (`gaol_detail::add_bounds()` et les
  quatre autres, `gaol/core/gaol_interval_neon.h:327-331`), donne le même nom
  avec les deux (`13__Float64x2_t`) ; une référence `const float64x2_t&` est
  décorée `Dv2_d` par GCC et `13__Float64x2_t` par Clang, mais toutes les
  fonctions de GAOL qui en prennent une sont en ligne (`GAOL_INLINE`,
  `gaol/core/gaol_interval_neon.h:142`, `:150` et `:254`,
  `gaol/core/gaol_interval_core.h:980`). Une bibliothèque construite par l'un se
  lie donc avec un programme compilé par l'autre : sans objet (section 6, #146).
- **Le défaut de GCC 14 trouvé par #279** : l'ajouter au brouillon de l'issue
  #126, sans rien envoyer ; fait le même jour.
- **Les règles de protection de `master` (#276)** : le mainteneur s'en occupe
  (réponse du 5 novembre, après la première série) ; `TODO_fin.md` 1.6.
- **GCC pour Windows 32 bits sans FMA (#172)** : un processeur sans FMA ne fait
  plus tourner la bibliothèque de GCC pour Windows 32 bits ; *décidé le 5
  novembre* : laisser ainsi (`doc/building.md` le dit déjà).
- **`d * x` aligné sur `x * d`** : commencé le 5 novembre, à la demande du
  mainteneur (« commence maintenant »), dans une branche et une pull request à
  part, #293, fusionnée le 5 novembre (2.3).

### 3.21 Le 4 et le 5 novembre : la synthèse de #283 à #288, #289

Les décisions du mainteneur sur #289 (hors des points), avec la pull request qui
les exécute (2.3).

- **Le sujet** (*demandé le 4 novembre* : « ouvre la pull request de synthèse
  pour #283 à #288 avec la génération du PDF : doc/differences.md, ChangeLog et
  todo-notes/synthese.md, avec le texte de PJ point 7 ») : une seule pull
  request, après la fusion de #287 (*décidé le 4 novembre*, « Attendre #287 »,
  3.16) ; le texte de #288 y est déjà.
- **Ce que #289 prend en plus** (*décidé le 4 novembre*, « Dans #289 » pour
  chacun des trois) : les trois entrées d'index que `makeindex` rejetait
  (`operator|` et `operator|=`, écrites `\textbar`) ; la date d'édition du
  manuel, le 4 novembre 2026 (`GAOL_V5_UPDATED` de `configure.ac`, `configure`
  et `manual/meson.build`) ; les petits restes, le commentaire de
  `gaol/gaol_common.h` (les classes de GAOL 4 étaient dans `gaol`) et le chemin
  de `gaol/math/gaol_double_op.h` dans `TODO_AFTER.md`.
- **La tâche PM** (*décidé le 4 novembre*, « Pas maintenant ») : le cas (b) de
  12.12.7 n'est pas décidé, et #289 n'en parle pas.
- **L'ordre de #289 et de #290** (*décidé le 5 novembre*, « Je décide plus tard
  ») : le mainteneur a fusionné #289 à 9 h 02 puis #290 à 9 h 32 UTC ; le PDF
  que #289 a régénéré est donc plus vieux que `gaol.tex` depuis #290 (et #293) :
  le refaire maintenant ou au commit de la version reste à décider (`TODO.md`
  PJ.5).
- **Les branches** (*décidé le 5 novembre*, « Je les laisse ») :
  `todo-pg-relations-order` et `todo-pg-xle-exfirst` restent au mainteneur, qui
  les supprime (`process.md` §12) ; la session ne supprime aucune branche
  distante qui n'est pas la sienne.
- **Les registres** (*décidé le 5 novembre*) : #288 est décrite tout de suite et
  à part (« Maintenant, à part », 7.17) ; le reste attend les fusions (7.18).
- **Les clauses de `TODO.md` que #291 laissait** (la section 7 de `TODO_fin.md`,
  articles 18 à 20, que `check_branch` refuse dans une branche ; formulation de
  la session) : PJ.1 donne aussi la couverture de #288 (94,9 % de 6 329 lignes)
  ; le test `numbers` sous ASan et UBSan est fait (le 4 novembre) et se relance
  au commit de la version si le code a changé ; PJ.5 n'a plus la clause sur
  l'entrée de `what()` du manuel, qui n'a plus de `\defmethod` depuis #285.

### 3.22 Le 5 novembre : `overlap` d'IEEE 1788-2015, #290

Les décisions du mainteneur sur #290 (hors des points), avec la pull request qui
les exécute (2.3). Elles viennent de la session d'`overlap` (GAOL_V8, branche
`ieee1788-overlap`), qui les a notées au fur et à mesure.

- **Le sujet et la méthode** (*demandé et décidé le 4 novembre* : « mets-la dans
  GAOLv5 en utilisant la méthodologie de `process.md` », dans GAOL_V8 si aucun
  agent n'y est) : fournir `overlap` (10.6.4, Table 10.7), que
  `gaol/gaol_ieee1788.h` et le manuel rangeaient parmi les opérations non
  fournies. Les bornes se comparent avec les comparateurs bit à bit que GAOL a
  déjà (`gaol_detail::bound_key()`), non avec des doubles.
- **L'interface** (*décidé le 4 novembre*, « membre et noms de la norme ») :
  `enum class gaol_core::overlapping_state : unsigned char` aux 16 noms de la
  table et dans son ordre (de `bothEmpty`, 0, à `after`, 15), exposé dans `gaol`
  et `gaol_ieee1788` ; le membre `interval::overlap(I)` ; `overlap(a, b)` dans
  `gaol_ieee1788`.
- **Un point d'intervalle sur une borne de l'autre** (*décidé le 4 novembre*,
  « phrase de 10.6.4 ») : il n'est jamais `meets` ni `metBy`, comme le dit la
  phrase de 10.6.4 et la colonne des bornes de la table, bien que les
  spécifications d'ensembles de ces deux états soient vraies aussi pour lui,
  avec celles de `finishedBy` et de `finishes` (par exemple [2] et [1, 2]).
  L'oracle des tests applique la règle de la norme et vérifie que l'ambiguïté
  n'arrive que là. Non signalé à ITF1788 ni au groupe de la norme : le
  mainteneur n'a pas demandé de signalement (`TODO.md`, PH).
- **`operator<<`** (*décidé le 4 novembre*) : un `overlapping_state` s'écrit
  sous le nom de la table (`overlapping_state(200)` hors de 0 à 15). Ajouté
  (`d5a345e`) après la relecture du sous-agent : couvert par son test et par une
  mutation, non relu.
- **Les autres opérations de la norme** (*décidé le 4 novembre*, « aucune pour
  l'instant ») : les fonctions de pente (Table 10.6), les réductions (12.12.12
  et 12.13.5) et les décorations restent non fournies, et la session n'en
  commence aucune sans demande. Les deux premières n'étaient écrites dans aucun
  registre : elles sont dans `TODO_AFTER.md` (2.3), avec `overlap` dans
  l'analyseur de texte, que rien ne demande (2.4).
- **`ChangeLog` et `doc/differences.md` dans la pull request** (*décidé le 5
  novembre*, « commit quand même ») : leur texte est dans #290 (`6690ea7`), par
  exception à `process.md` §9 point 5, qui les réserve à la synthèse. La session
  avait d'abord proposé cette option comme recommandée, en citant le précédent
  de `compoundm1` (`26c145e`) sans citer la règle ; elle a reconnu l'erreur
  avant de commiter, et le mainteneur a gardé son choix. `check_branch` échoue
  exprès sur ces deux fichiers, et la synthèse n'a rien à reprendre pour
  `overlap`.
- **Les registres** (*décidé le 4 novembre*, « moi, sur demande ») : la session
  n'y touche que sur la parole du mainteneur (« j'ai fusionné », le 5 novembre).
  Les registres communs sont ceux de 7.18 ; la session d'`overlap` a écrit cette
  section, 7.19, `TODO_AFTER.md` (2.3 et 2.4), une phrase de `TODO.md` (PH) et
  la ligne de 8.1.
- **Après la fusion** (*décidé le 5 novembre*) : le mainteneur fusionne lui-même
  (« vous, j'attends », 9 h 32 UTC) ; GAOL_V8 revient sur `configure-clean` et
  sa branche locale est supprimée (la distante l'a été à la fusion) ; le
  scratchpad de la session est vidé.

### 3.23 Du 5 au 7 novembre : le manuel dans le style de la thèse, #294

Les décisions du mainteneur sur #294 (hors des points), avec la pull request qui
les exécute (2.3). Elles viennent de la session du manuel, qui les a posées en
questions à quatre réponses.

- **Le sujet** (*demandé le 5 novembre*) : unifier le manuel de `manual/v5` sur
  la thèse du mainteneur (mise en page, style, anglais, « we », aperçu et
  Discussion de chaque chapitre), un fichier par chapitre (*décidé le 6
  novembre*). La mise en page de la compilation à la main est celle qu'il veut
  (*dit le 6 novembre*, après avoir ouvert l'ancien `gaol.pdf` et ses notes en
  marge).
- **Le PDF** (*décidé le 6 novembre*) : écrit directement dans `manual/`
  (`manual/Manual_GAOLv5.pdf`), construit pour v5 seulement par la cible `pdf`
  (`-DWITH_DOC=ON`, `make -C manual pdf`, `meson compile pdf`) ; le mainteneur a
  commité le PDF, supprimé les deux anciens `gaol.pdf` et changé `manual.yml`
  (*décidé le 7 novembre*, réponse A) : la pull request du manuel le régénère
  dans son dernier commit, `check_branch`, `process.md` et `HOUSE_RULES.md`
  l'autorisent pour une branche `manual*` ; la date d'édition de la page de
  titre reste le 6 novembre (*décidé le 7 novembre*, réponse A).
- **Après la première relecture** (*décidé le 7 novembre*, huit réponses) : les
  contrastes avec « GAOL 4 » qui décrivent un état de v5 jamais publié gardent
  leur texte, « GAOL 4 » devenant « les versions antérieures de GAOL v5 » ; «
  les plus serrées » ne vaut que pour les fonctions élémentaires de CORE-MATH,
  ailleurs « serrées, ou à quelques doubles près » (chapitre 11) ; l'annexe B
  reproduit `COPYING.LIB` fidèlement ; `rad(-0)` (+0, IEEE 1788-2015, 12.12.8)
  et `bisect()` (pas de `FE_OVERFLOW`) se corrigent dans le code, puis le texte,
  et les drapeaux du chemin AVX-512 dans le texte seulement ; les doublons
  restent au chapitre où le sujet est le plus détaillé, les autres y renvoient ;
  les pages de `doc/` se corrigent dans la même pull request,
  `doc/differences.md` compris, **par exception à `process.md` §9 point 5, cette
  fois seulement** ; la session travaille seule, un chapitre à la fois, un
  commit par chapitre, puis une relecture indépendante des seuls passages
  modifiés.
- **Après la seconde** (*décidé le 7 novembre*, dix réponses) : le financeur du
  postdoctorat de Frédéric Goualard reste comme dans le manuel de GAOL 4 (*Swiss
  National Science Foundation* dans l'introduction, *ERCIM* sur la page de
  copyright) ; sous-titre « NOT Just Another Interval Library » ; « Codac et
  IBEX » partout, et « Copyright © 2002 IRIN » sur la page de copyright (le
  libellé de `gaol/gaol_fpu.h`) ; la phrase du chapitre 1 sur la licence de
  CRlibm est gardée si elle se vérifie, et elle ne se vérifie pas (2.3) : elle
  est réécrite ; les badges de `README.md` suivent `master` et `GIT_TAG master`
  reste dans l'exemple FetchContent (PJ.3) ; les dates disent « septembre 2026 »
  sans jour (les en-têtes des workflows en portent un, que la session n'a pas
  modifié) ; pour le quotient NEON et la racine cubique du chapitre 12, demander
  à un pair puis dire au mainteneur avant de corriger ; seuls les titres qui se
  coupent au milieu d'un mot sont refaits (quatre sections, trois entrées de la
  liste des tables) ; `check_branch` laisse une branche `manual*` corriger
  `doc/differences.md` et supprimer l'ancien `manual/v5/gaol.pdf` ; les
  répétitions (les noyaux NEON, la Remarque sur `cleanup()`) sont dites une
  fois.
- **Les chiffres** (*décidé le 7 novembre au soir*, réponses A) : le paragraphe
  sur le quotient NEON d'un Neoverse N2 est réécrit avec la CI du jour et le M2
  (son explication par les pipes vectorielles, deux contre quatre, reste, dite
  non mesurée) ; les chiffres de la racine cubique sont ceux des deux mesures
  (41 contre 89 ns sur l'i7, 24,4 contre 77,0 sur le M2), partout, le
  commentaire du code compris ; « 3,0 fois » devient « 3,2 fois » pour la ligne
  de 13 opérations. L'explication des écarts entre les trois jeux de chiffres
  d'avant (50 et 189, 67 et 179, 58 et 179 ns) n'est pas connue.
- **Le commentaire de `linux.yml` et la pull request** (*décidé le 7 novembre*)
  : le mainteneur demande de le modifier directement dans la branche, de
  commiter et de pousser ; le jeton de `gh` n'a pas la portée `workflow`, donc
  le push passe par SSH (`git push git@github.com:Jordan08/GAOL.git <branche>`).
  Une seule pull request, #294.
- **Après la fusion** (*décidé le 7 novembre*, « fait le ») : les branches
  locales sont supprimées (celle de GAOL_V9 comprise) et les registres mis à
  jour (7.20).

### 3.24 Le 8 novembre : les réponses aux questions de `TODO_fin.md`

Le mainteneur a répondu le 8 novembre aux huit questions de `TODO_fin.md` que la
session lui avait posées avec quatre réponses chacune (A à D). Les registres le
disent aux articles correspondants de `TODO_fin.md`.

- **3.3, #35 et les pull requests de la seule CI** (réponse A) : une ligne du
  `ChangeLog` pour chacune, #34, #35, #48 et #74, dans la synthèse de PJ.7.
- **3.5, `midrad`** : garder `midRad` (`gaol_ieee1788`) et `mid_rad` (`gaol`) ;
  renommer le constructeur `interval::midrad(m, r)` en
  `interval::centered_form(m, r)` (`gaol`) et `centeredForm(m, r)`
  (`gaol_ieee1788`) : le point 1 de la tâche PQ de `TODO.md`. `midrad` n'existe
  pas dans GAOL 4 (`master`) : aucun alias.
- **3.6, #140** (A) : voulu, le `ChangeLog` décrit la bibliothèque, non les
  corrections des pages de `doc/`.
- **4.4, la phase rapide de `compoundm1`** (D) : sans objet.
- **4.8, `<a, a>` avec `hexfloat`** (A) : un test d'une ligne, le point 2 de la
  tâche PQ.
- **2.9, les marques de GAOL 4 de `gaol_interval_sse.cpp`** : laisser les deux
  pour le moment ; le FIXME de la ligne 191 (le cas N1 M de `div_rel`, en code
  scalaire) devient la tâche PP : l'écrire en SSE2.
- **7.12, #163** (A) : voulu, la phrase « pas d'entrée `GAOL_PRESERVE_ROUNDING`
  pour autotools et meson sous MSYS2 » reste.
- **La section 5, les quinze limites connues** (A) : toutes dans `TODO_AFTER.md`
  §5, en une fois (ses articles 5 à 18). Le 6 (`gaol_pown()` amie d'`interval`
  sans en avoir besoin, #117 question 5) est traité tout de suite, directement
  sur `configure-clean`, sans branche ni pull request : `634e3e1` retire
  l'amitié, `gaol_pown()` n'appelant que `sqr()` et `pown_checked()`. Validé en
  local avec CMake : SSE2 et GCC 15.2 avec `-Wall -Wextra` en erreurs, 0
  avertissement, 63 tests sur 63 (`numbers` compris) ; FPU avec GCC, 59 sur 59,
  et SSE2 avec Clang 18, 62 sur 62, sans `numbers`. Non relancés : autotools et
  meson (aucun fichier de build ne change), NEON et le chemin AVX-512 (non
  compilables ici ; `gaol_pown()` est la même fonction pour tous les chemins).
- **Lu sans décision, les règles de `master`** (`TODO_fin.md` 1.6, par l'API de
  GitHub, en lecture seule) : le jeu de règles « master verif » (18 octobre,
  actif, sans contournement, même pour le mainteneur) interdit de supprimer
  `master` et d'y pousser autre chose qu'une avance rapide, et exige une pull
  request (0 approbation) ; aucun contrôle d'état n'est exigé, donc aucun job de
  macOS 14. La fusion de `MATH-CORE` dans `master` (PJ.3) passe par une pull
  request.

### 3.25 Le 8 novembre : `TODO_fin.md` réparti dans les registres, puis supprimé

Demandé par le mainteneur le 8 novembre : répartir les tâches à faire de
`TODO_fin.md` dans de nouvelles tâches de `TODO.md`, dans `TODO_AFTER.md` ou
dans `TODO_DONE.md`, puis vider et supprimer le fichier. Cela remplace la
décision du 5 novembre de le garder comme mémoire (3.20). Les articles à faire
ont été relus contre l'arbre, les issues et l'API de GitHub avant d'être placés
(7.22) ; le fichier se lit au commit `b67aa82` (`git show b67aa82:TODO_fin.md`).
Où est allé chaque article, par section de `TODO_fin.md` :

- **1, les questions sans réponse** : toutes ont leur réponse (3.20 et 3.24) ;
  la seule suite est la fusion de `MATH-CORE` dans `master` par une pull
  request (PJ.3).
- **2, les textes faux ou périmés** : la tâche PS (2.1, 2.2, 2.5 à 2.8, 2.10 et
  2.12) ; PJ.6 (2.3, `doc/continuous-integration.md`) ; faits (2.4,
  `doc/three-builds.md`, par #294) ; PP (2.9) ; pas un défaut (2.11, le `ls |
  grep` du job MSYS2, dernière commande de son étape : dit dans l'entrée de
  #202, 2.3).
- **3, les textes pour `doc/differences.md` et le `ChangeLog`** : PJ.7 (3.1 à
  3.4, avec les quatre lignes de la seule CI décidées le 8 novembre) ; PQ.1
  (3.5, `centered_form`) ; décidé (3.6, le `ChangeLog` décrit la bibliothèque :
  3.24).
- **4, les mesures jamais faites** : la tâche PT (4.2 et 4.9) ; 4.3 fait (le
  résultat de MACarm4, 2.3, #250) ; PJ.2 (4.1 et 4.10) ; PH.2 (4.11) ;
  `TODO_AFTER.md` 4.11 (4.6, `/GS`), 4.12 (4.7, ce que #200 n'a pas vérifié) et
  5.19 (4.5, `round_ties_to_even()`) ; PQ.2 (4.8) ; sans objet (4.4,
  `compoundm1`, décidé le 8 novembre).
- **5, les limites connues** : `TODO_AFTER.md` §5, articles 5 à 18 (3.24), sauf
  l'article 6 (`gaol_pown()`), fait par `634e3e1`.
- **6, les faits et les décisions que ce fichier ne notait pas** : écrits ici le
  8 novembre, en 2.1 (#15 à #28, #30 et l'heure de #48), en 2.3 (#63, #82, #118,
  #197, #201, #202, #204 et #239), en 3.4 (#140, #145, et les renvois à PG.6,
  PG.7 et PG.8), en 4 (« Autres points » : les points sans entrée), en 7.0 (les
  commits directs du 3 au 18 octobre), en 7.2 (le regroupement du 18 octobre) et
  en 8.1 (le commit de Copilot).
- **7, les incohérences des registres** : corrigées par #291 (3.20), sauf les
  renvois à PG.6, PG.7 et PG.8 de 3.4 (article 9) et l'entrée de #63 (article
  14), corrigés ce jour ; ce qui concernait `TODO.md` (18 à 20) l'est depuis le
  5 novembre, et `todo-notes/synthese.md` (21) est dans PJ.7.
- **8, les issues** : #178 et #179 sont à jour depuis le 7 novembre (8.1 et
  8.2 : 7.21) ; les chemins disparus des brouillons des issues ouvertes et les
  correctifs 3 et 8 de #125 sont dans l'introduction de PH.
- **9, en cours pour mémoire** : tout est fait (#288 à #290 : 3.18, 3.21 et
  3.22).

Le mainteneur a répondu le même jour à quatre questions de la session, avec
quatre réponses chacune :

- **Le push et les issues** : tout pousser, `configure-clean` puis les issues
  #179 et #178.
- **Le manuel (PS.2)** : corriger maintenant la phrase périmée de `doc/simd.md`
  et du chapitre 12 du manuel, et refaire le PDF : #295 (branche
  `manual-neon-pown-text`, 385 pages comme avant, la date d'édition gardée au
  6 novembre ; relue par un sous-agent, rien de bloquant, ses remarques sur ce
  que chaque rapport compare et sur la portée des mesures reprises dans deux
  commits de plus, quatre en tout) ; le commentaire de tête de
  `gaol_interval_core.cpp` reste dans PS.
- **Trois mesures mineures** (`round_ties_to_even()`, `/GS`, #200) : où elles
  sont, dans `TODO_AFTER.md` (5.19, 4.11 et 4.12) : confirmé.
- **`x op= d` de #250 (PT.3)** : demander le résultat à la session MACarm4.
  Elle l'avait mesuré le 30 octobre : « fait, sauf deux points » (`%=` et `x`
  vide avec `d` NaN ensemble, sans ligne), écrit dans l'entrée de #250 (2.3) ;
  PT.3 sort de `TODO.md`, et la session n'ajoute ces deux lignes que si le
  mainteneur le redemande.

Les tâches nouvelles sont PS et PT ; la lettre PR est laissée de côté, car «
PR » dit déjà pull request. `TODO.md`, `TODO_AFTER.md`, `process.md` et
`STEP.md` ne citent plus `TODO_fin.md` que pour dire qu'il est supprimé ; ce
fichier le cite dans ses comptes rendus datés (3.19, 3.20, 3.24, 7.21) ;
`CMakeLists.txt` et `doc/building.md` le nomment encore (PS.8).

### 3.26 Le 8 novembre : la tâche PM, close sans code

La tâche PM (« Le cas (b) de IEEE 1788-2015, 12.12.7 : les littéraux aux bornes
calculées », née le 4 novembre du rapport d'ITF1788 de #285, 3.15 ; « Pas
maintenant » le même jour, 3.21) a été traitée à la demande du mainteneur («
traite la tâche PM en faisant le choix 1 (documenter seulement...) »).

- **Décidé le 8 novembre** (le choix 1 des trois que proposait `TODO.md`) :
  documenter seulement. Aucun changement de code ni de test. Le choix 2
  (comparer en fractions d'entiers de taille arbitraire les bornes qui sont des
  opérations rationnelles, ce qui aurait rendu vide le littéral de la ligne 137
  que ITF1788 attend non vide) n'est pas fait, ni écrit dans `TODO_AFTER.md` ;
  le choix 3 (signaler l'exception) est l'article 1.4 de `TODO_AFTER.md`, qui
  garde `PossiblyUndefinedOperation`. Le texte de `doc/differences.md` est dans
  `TODO.md` PJ.7, pour la synthèse (`process.md` §7.5 : pas de registre dans
  une branche) ; rien au `ChangeLog`, qui décrit la bibliothèque.
- **Mesuré** le 8 novembre (`configure-clean` à `eb56df7`, CMake Release, GCC
  15.2, intervalles SSE2, `gaol_ieee1788::textToInterval()` sur le GAOL
  installé) : `[10000000000000001/10000000000000000,10000000000000002/
  10000000000000001]` (ligne 137 de `libieeep1788_class.itl`) rend `[1,
  0x1.0000000000001p+0]`, comme ITF1788 l'attend ; `[1/3,
  0.3333333333333333333333333333333]` rend `[0x1.5555555555555p-2,
  0x1.5555555555556p-2]` et `[sqrt(2), 1.41421356237309504880168872420969807]`
  rend `[0x1.6a09e667f3bccp+0, 0x1.6a09e667f3bcdp+0]`, deux littéraux dont l est
  au-dessus de u (de 3,3·10^-32 et de 8,6·10^-36, calculés avec `Fraction` et
  mpmath) et qui ne sont pas vides, comme celui de la ligne 137 (1,0·10^-32) ;
  `[2,1]` et `[1.0000000000000002,1.0000000000000001]` rendent l'ensemble vide.
  C'est la limite de `TODO_AFTER.md` 5.1, inchangée.
- **La norme** (12.12.7, p. 62 et 63 du texte imprimé) : dans le cas (b) le
  résultat est un intervalle qui contient l et u, et « the conditions under
  which case (b) might occur shall be documented » ; le faux positif est «
  undesirable, but permissible ». Ces conditions sont dites : le commentaire de
  `gaol_literal()` (`gaol_interval_parser.ypp`), `gaol/parser/gaol_parser.h`, le
  manuel (`09_io.tex` ligne 273, `11_accuracy.tex` ligne 932), `doc/accuracy.md`
  (ligne 205) et `doc/differences.md` (ligne 1645) ; seul
  `doc/compare/itf1788.md` (lignes 219 à 221) dit que c'est le cas (b) et que
  l'exception n'est pas signalée, d'où la phrase de PJ.7. Le manuel
  (`10_ieee1788.tex` ligne 430) et la fin de `gaol/gaol_ieee1788.h` disent
  seulement que `textToInterval` rend « l'ensemble vide sans rien dire » pour
  une chaîne qui n'est pas un intervalle, ce qui ne couvre pas le cas (b), non
  vide : à décider (PJ.7).
- **La suite, le même jour.** Les réponses du mainteneur aux trois questions
  posées après la tâche : la phrase du manuel et de l'en-tête, « pull request
  `manual*` maintenant » (#296, branche `manual-case-b-text`, PDF refait) ;
  les registres, « direct, toujours » après une décision du mainteneur qui ne
  donne pas de pull request (`process.md` §3.4, `f1d4281`) ; la tâche suivante,
  PQ (#298 et #299, 7.23). #296 corrige aussi `doc/differences.md`
  (`process.md` §7.5 : une branche `manual*` le corrige) et
  `doc/compare/itf1788.md`. Le relecteur de #296 a trouvé que « un intervalle
  qui contient l et u », écrit d'abord, est faux : pour l au-dessus de u et une
  borne calculée, le littéral est l'intervalle de la borne inférieure de l à la
  borne supérieure de u, qui peut manquer l ou u (mesuré le 8 novembre :
  `[1/3, 0x1.5555555555555p-2]` est le point `0x1.5555555555555p-2`,
  `[0.1+0, 0x1.9999999999999p-4]` le point `0x1.9999999999999p-4`,
  `[sqrt(2), 0x1.6a09e667f3bccp+0]` le point `0x1.6a09e667f3bccp+0`). C'est un
  faux positif que 12.12.7 permet, mais le cas (b) demande un intervalle qui
  contient l et u : les textes disent la restriction, et le choix de rendre
  l'enveloppe des deux encadrements est à décider (`TODO.md` PJ.7).
- **Les réponses du mainteneur aux quatre questions suivantes** (le 8 novembre,
  quatre réponses chacune) : le cas (b), « documentation seulement
  (Recommandé) » (pas d'enveloppe, #296 reste telle quelle) ; `centeredForm`,
  « fonction libre (Recommandé) » (#298) ; si la CI fait échouer le test de
  #299 sous une autre bibliothèque, « corriger l'écriture (Recommandé) » (GAOL
  écrit lui-même le hexfloat arrondi vers l'extérieur, dans la même pull
  request) ; la suite, « attendre les fusions » (aucune tâche commencée). #295
  est fusionnée le jour même à 17 h 21 UTC (`5bd52a6`) : #296 a alors un
  conflit sur le PDF, refait après le merge de la base (7.23). #296 est
  fusionnée à 17 h 29 UTC (`7bc3d05`).
- **Le PDF dans #298** (le 8 novembre, la session de la tâche PS a transmis la
  demande du mainteneur, qui l'a confirmée à la question posée ensuite : « oui,
  dans #298 (Recommandé) ») : après la fusion de #297, `configure-clean` est
  fusionné dans #298 et le PDF refait dans son dernier commit ; `check_branch`
  (`CHECK_BRANCH_PDF=1`), `HOUSE_RULES.md` et `process.md` §6.2 le disent
  (`f67843e`, dans #298). Elle ne corrige pas `doc/differences.md`.
- **Quatre réponses de plus** (le 8 novembre, quatre propositions chacune) :
  le relecteur indépendant de #299, « seulement si la CI échoue » ; l'écart de
  `doc/accuracy.md` (ni `inflate`, ni `width_enclosure`, ni `centered_form`),
  « un point à PT » (PT.3) ; la confusion possible entre `centered_form` et la
  forme centrée de l'exemple 4 (`examples/04_centered_form.cpp`, la forme
  centrée de la littérature), « ne rien faire » ; la CI de #298 et de #299,
  « surveiller et corriger #299 » (un moniteur interroge GitHub toutes les
  deux minutes).

### 3.27 Le 8 novembre : la tâche PS, #295 et #297

La tâche PS (« Les textes faux ou périmés du code et de la documentation », née
de la relecture du 4 novembre, 3.19 et 3.25) a été traitée à la demande du
mainteneur (« traite la tâche PS »), en une pull request, #297
(`todo-ps-stale-texts`), avec #295 (PS.2, le texte de `doc/simd.md` et du
manuel, décidé plus tôt le même jour : 3.25). Chaque article a été relu contre
l'arbre (`origin/configure-clean` à `593ddf3`) avant d'être corrigé : les huit
étaient encore vrais. Aucun ne change le code compilé ni une borne.

- **Les réponses du mainteneur à quatre questions** (le 8 novembre, quatre
  réponses proposées chacune) : le PDF du manuel (PS.2, PS.3 et PS.4 changent le
  manuel) est refait dans #297, après la fusion de #295 ; la phrase de
  `doc/tests.md` sur `exp10` « de 0 à 22 » et `log10` jusqu'à 10^22, que
  `tests/core_math.cpp` ne vérifiait qu'en trois points chacun, est rendue vraie
  en complétant le test ; `tan` est ajouté à « `sin()` and `cos()` » du
  commentaire de tête de `gaol_interval_core.cpp`, comme `doc/simd.md` ; les
  chiffres du commentaire de `-falign-functions=64` (14,2 ns ; 16,2 contre
  17,0 ; 15,8 contre 19,9), qui ne sont dans aucune entrée de ce fichier, sont
  notés dans l'entrée de #232 (2.3) à la mise à jour des registres : fait le
  même jour.
- **Les réponses à quatre autres questions** (le même jour, après la fusion de
  #296 et le conflit de #297) : `exp2` et `log2` ont le même défaut que `exp10`
  et `log10` (cinq et quatre points pour « un nombre entier » et « une puissance
  de deux ») : le test est complété aussi ; les registres de #295, de #297 et
  les chiffres de #232 sont mis à jour en une fois, après la fusion de #297 ; le
  PDF de #298 est refait dans #298, par la session des tâches PM et PQ, après la
  fusion de #297 (3.26) ; la tâche suivante, aucune : attendre les instructions
  du mainteneur.
- **Le conflit de #297** (signalé par le mainteneur) : #295 puis #296 ont été
  fusionnées pendant le travail, et le PDF du manuel (binaire) était dans les
  trois pull requests. Une fois la branche poussée, `origin/configure-clean` est
  fusionné dans elle (pas de rebase) : le PDF est reconstruit des sources
  fusionnées (385 pages, 0 erreur, les mêmes 7 « Overfull »), le message du
  merge tient en une ligne pour que `check_branch` ne voie pas de bloc « #
  Conflicts ».
- **Ce que les tests complétés ont montré** : rien de faux dans le code. Les
  quatre prédicats d'exactitude de `gaol_interval_core.cpp` (`exp2_is_exact()`
  pour un entier de −1074 à 1023, `exp10_is_exact()` de 0 à 22,
  `log2_is_exact()` pour `frexp` = 0,5, `log10_is_exact()` pour une puissance de
  dix de 10^0 à 10^22) ne se trompent sur aucun point des quatre intervalles ;
  les cas qui existaient ne voyaient pourtant pas un point intérieur rendu
  inexact, d'où les boucles. Les littéraux `1e0` à `1e22` sont des doubles
  exacts, et les puissances de deux, subnormales comprises, sont construites par
  leurs bits (`memcpy`), non par `ldexp()`.
- **Laissé à PJ.7** : la liste de `doc/differences.md` (ligne 2387) des fichiers
  que l'archive des sources laisse de côté ne nomme pas `STEP.md` (PS.8 l'a
  remarqué sans le corriger, `doc/differences.md` étant dans la synthèse).

### 3.28 Les 9 et 10 novembre : la tâche PP (#302) et les `friend` de `interval` (#305)

- **Les mesures de #302 sur l'i7** (le 9 novembre, à la demande du mainteneur,
  PJ.33) : voir 7.25. La branche contre la base, sur N1 M, va de -3,9 % à +2,5 %
  selon le compilateur, dans le bruit de disposition du code : #302 ne
  revendique aucun gain. Le code reste justifié par le dernier cas scalaire
  retiré du fichier et par son test, le seul qui compare N1 M à des quotients
  exacts.
- **Le cas P1 M de `div_rel()`** (deux `_mm_div_sd` de même numérateur, que #302
  remarque sans le corriger) : *à décider*, dans `TODO.md` PJ.33.
- **Les `friend` de `interval`** (#305, demandé le 10 novembre après la question
  « pourquoi `sqr` n'est disponible qu'avec le FPU dans `interval_core` ? » :
  `sqr` du FPU est une fonction de `gaol_interval_fpu.cpp`, `friend` parce
  qu'elle écrit `lb_` et `rb_`, déclarée dans `gaol_interval_core.h` sous `#if
  !GAOL_VECTOR_INTERVALS` ; celles de SSE2 et de NEON sont `GAOL_INLINE` dans
  `gaol_interval_sse.h` et `gaol_interval_neon.h`, par les accesseurs publics).
  Un `friend` ne sert que si le corps de la fonction lit un membre privé :
  `gaol_uipow`, `sqrt` et `sqrt_rel` n'en lisent aucun, le `div_rel` SSE2 passe
  par `get_xmminterval()`, et `cos` et `sin` passent par `left()` et `right()`
  (`-I.left()` est le même `double` que `left_internal()`, signe du zéro
  compris). `left_internal()` et `right_internal()` restent privées, d'autres
  fonctions les lisent.
- **Le benchmark demandé pour `cos` et `sin`** avant de les changer : GCC 15.2
  replie `-(-x)`, le code est le même instruction pour instruction, et les temps
  ne montrent que le bruit. #305 ne cite donc aucun gain ni aucune perte. Sous
  le bruit de disposition de cette machine, un écart de quelques pour cent d'un
  cas ne se voit pas avec un chronomètre : on compare les flux d'instructions
  (`objdump -d`, adresses normalisées) et les bits des résultats.
- **Non fait** : un relecteur indépendant, avant comme après l'ouverture ; NEON
  (pas de compilateur croisé dans la session, le raisonnement est écrit dans la
  description) ; autotools et meson (aucun fichier de build ne change).

### 3.29 Le 10 novembre : `gaol_interval_core.h` allégé (#306)

- **La demande** (le mainteneur, le 10 novembre, après des questions sur
  `quiet_unordered`, sur le `#if` de `is_empty()`, sur `GAOL_FPU_ALWAYS_INLINE`
  à la place de `GAOL_INLINE`, sur `mul_infinite` hors ligne, sur
  `pown_large_upward` hors de `upward_access` et sur le nombre de `#include` des
  en-têtes de `gaol/core/`) : « est-il possible de simplifier la structure de
  `gaol_interval_core.h` ». Deux changements retenus, les points 1 et 2 de la
  proposition : les aides indépendantes de `interval` dans un en-tête interne,
  et `+ - * /` de deux intervalles dans les fragments. Aucun `#include` n'est
  retiré ; `gaol_interval_core.h` inclut le nouvel en-tête.
- **Le nom de l'en-tête** : `gaol_interval_detail.h` (celui de l'espace de noms
  `gaol_detail`, dont il tient les aides), choisi à la place de
  `gaol_interval_traits.h`, le nom donné en exemple dans la proposition :
  *décidé le 10 novembre*, le nom est gardé.
- **Le job de CI** : `headers.sh` ne tourne que sur une installation par défaut,
  et le défaut trouvé à la relecture (`gaol_interval_detail.h` seul, avec
  `-DGAOL_SSE2_UNALIGNED_STORAGE=ON`) lui aurait échappé. *Décidé le 10
  novembre* : le job est ajouté dans #306 (l'autre choix était une pull request
  à part).
- **`<float.h>` (le bloc `_MSC_VER`) et `<iosfwd>`** de `gaol_interval_core.h`,
  superflus mais sans coût : *décidé le 10 novembre*, on les laisse.
- **La factorisation de `certainly_ge()`, `certainly_geq()`, `certainly_le()` et
  `certainly_leq()`** : *décidé le 10 novembre*, on y renonce.
- **Les textes pour `doc/differences.md` et le `ChangeLog`**, écrits dans la
  description sans toucher aux registres : dans `TODO.md` PJ.7.
- **Non fait** : l'ARM 32 bits, POWER9, s390x, riscv64, Visual C++ et clang-cl,
  ni en local ni par le relecteur : seule la CI les compile (le texte de
  `GAOL_FPU_SCALAR` et de `keep_ordered()` est le même, avec les mêmes
  conditions).

### 3.30 Les 10 et 11 novembre : `gaol_interval_core.cpp` découpé par domaine (#308)

- **La demande** : le point 1 de la revue d'architecture du 10 novembre,
  découper `gaol/core/gaol_interval_core.cpp` (7 306 lignes) par domaine. *Décidé
  le 10 novembre* : le noyau des puissances entières reste avec + - * / dans
  `gaol_interval_core.cpp`, qui inclut les fragments, et `gaol_pown()` et les
  autres puissances vont dans `gaol_interval_pow.cpp` ; toutes les fonctions
  `_rel` vont dans `gaol_interval_relational.cpp`, et non avec la fonction de
  leur domaine ; les exponentielles et les logarithmes ont leur propre fichier.
- **`product_up_sat()` et `product_dn_sat()`**, que seules les fonctions
  relationnelles appellent : *décidé le 11 novembre*, elles restent dans
  l'en-tête interne, à côté des quotients saturés que le même commentaire
  décrit.
- **La perte d'inlining du découpage** (sur le M2, à `60bc83e`, `pow(x, 2)`
  +21 % et `nth_root(x, -2)` +14,5 %) : *décidé le 11 novembre*, des corps
  inline partagés, les noyaux de chaque sorte d'intervalles dans des en-têtes
  non installés (`gaol_interval_{sse,neon,fpu}_kernels.h`), que
  `gaol_interval_internal.h` inclut, plutôt que de rendre ces fonctions à
  `gaol_interval_core.cpp` ; `operator-()` des intervalles SSE2 devient inline
  dans l'en-tête installé `gaol_interval_sse.h`, comme pour NEON et le FPU.
  `midpoint()` reste un appel (seul `mid_rad()` de `operator<<` l'appelle), et
  `pown_large_upward()` aussi (le noyau reste dans `gaol_interval_core.cpp`).
- **Les mesures** : un banc A/B (`performance-ab.sh`) avec GCC 15 sur l'i7, sur
  cloud1 (Xeon, GCC 13.3, Clang 18, AVX-512) et sur MACarm4 (M2, Apple clang
  21), *demandé le 11 novembre* ; les temps de toutes les lignes sur les trois
  machines ont été montrés au mainteneur.
- **Les en-têtes de `gaol/core/`** : *demandé le 11 novembre*, une description
  de deux lignes au plus en tête de chaque fichier ; les détails sont déplacés
  sous elle, dans #308.
- **`CPACK_SOURCE_IGNORE_FILES`** : l'archive de `package_source` prenait
  `manual/v5/build/` et les autres produits que les `.gitignore` ignorent ;
  *décidé le 11 novembre*, corrigé dans #308 (`aa2c1b6`).
- **L'arbre de travail** : *décidé le 11 novembre*, le clone `GAOL_split` est
  supprimé, le travail se fait dans GAOL_V9.
- **Les textes pour `doc/differences.md` et le `ChangeLog`**, écrits dans la
  description sans toucher aux registres : dans `TODO.md` PJ.7.

### 3.31 Le 11 novembre : `make dist` dans les trois builds et le workflow Release (#309)

- **La demande** : `make dist` dans le build autotools, et la même archive,
  avec les mêmes fichiers, pour CMake, meson et autotools, les listes de
  fichiers étant dans les builds, sans script. *Décidé le 11 novembre* : une
  pull request à part, empilée sur #308 (elle prend la correction de
  `CPACK_SOURCE_IGNORE_FILES`) ; l'archive s'appelle `gaol-<version>.tar.gz`
  (`meson dist --formats gztar`) ; le projet meson est renommé `gaol` (il
  s'appelait `GAOL`, et `meson dist` nomme l'archive d'après lui).
- **Les paquets** (la question du mainteneur : un `.deb`, un `.rpm`, un `.dmg`
  ou un `.exe` pour chaque plateforme) : *décidé le 11 novembre*, dans #309, un
  workflow Release déclenché par tout nouveau tag de `master`, qui construit en
  Release et attache trois paquets à la Release GitHub : Ubuntu LTS la plus
  récente avec GCC, macOS le plus récent avec AppleClang, Windows le plus récent
  avec Visual C++ le plus récent en `/MD`. Les choix : GCC 15.2 du système
  (`gcc-16` n'est qu'un instantané de développement sur Ubuntu 26.04), un
  `.pkg` arm64 seul, un `.exe` NSIS. Pas de `.rpm`.
- **Le `.pkg` vide** : la session MACarm4 a proposé deux corrections, toutes
  deux essayées ; celle qui est prise met les fichiers dans un composant
  `Development`, avec un titre pour l'installeur et obligatoire, le reçu
  s'appelant `fr.ensta.gaol.Development` ; l'autre, une ligne
  (`CPACK_COMPONENTS_ALL` à `Unspecified`), donnait un paquet
  `fr.ensta.gaol.Unspecified` sans choix affiché. MACarm4 n'a pas installé le
  `.pkg` avec `sudo` sur le Mac sans l'accord du mainteneur lui-même : seule la
  CI l'installe.
- **Non fait** : la signature et la notarisation du `.pkg` (il faudrait un
  compte Apple Developer ; Gatekeeper demande de l'ouvrir par clic droit) ;
  `make dist` sous macOS, MSYS2 et Cygwin, `meson dist` avec meson 0.53.2.
- **`.cache/` et `compile_commands.json`**, ajoutés à `.gitignore` par #310 et
  absents de `CPACK_SOURCE_IGNORE_FILES` : proposés au mainteneur le 11
  novembre, sans réponse.
- **Les textes pour `doc/differences.md` et le `ChangeLog`** : dans `TODO.md`
  PJ.7.

### 3.32 Le 12 novembre : la version va de `configure-clean` à `master`, sans `MATH-CORE` (#312)

- **Le chemin** : une fois `configure-clean` fini, une pull request fusionne
  `configure-clean` dans `master` (le jeu de règles « master verif » l'exige),
  puis l'étiquette `v5.0.0` est posée sur `master` (point 34 de `TODO.md`).
  Il remplace celui du 3 octobre (`configure-clean` dans `MATH-CORE`, puis
  `MATH-CORE` dans `master`) : le mainteneur a supprimé `MATH-CORE` sur GitHub
  le 11 novembre à 22 h 01 UTC, et le confirme le 12 (« supprime MATH-CORE et
  mets le chemin configure-clean -> master pour la version »). Rien n'est
  perdu : sa pointe sur GitHub, `e80819a` (la fusion de #30), et celle de
  GAOL_V8, `7ade167`, sont des ancêtres de `configure-clean`.
- **La CI** : les workflows ne tournent plus que sur un push vers `master` et
  `configure-clean` (#312, fusionnée le 12 novembre) ; `release.yml` part
  toujours des étiquettes d'un commit de `master`.
- **Les limites de `numbers`** (demandées le 12 novembre) : 600 s dans le job
  `macOS 26 arm64 LLVM Clang Debug ASan+UBSan` (au plus 296,87 s en 28
  exécutions, et un dépassement de 300 s), 900 s dans le job `macOS 15 x86_64
  GCC Debug ASan+UBSan` (jusqu'à 576,73 s pour 600) ; les autres jobs gardent
  les leurs (300 s, 400 s pour les quatre de `linux.yml` avec les sanitizers).
- **L'archive des sources de CMake** suit `.gitignore` : `compile_commands.json`
  en est écarté, comme `.cache/` l'était déjà.

### 3.33 Le 12 novembre : FetchContent sur `master`, `div_rel()` P1 M et #198

Le mainteneur répond à la liste de ce qui reste à faire dans le code (la
lecture de `process.md`, de `TODO.md` et de `TODO_AFTER.md` du jour) :

- **Les recettes FetchContent visent `master` tout le temps** (point 34, PJ.3),
  avant comme après l'étiquette `v5.0.0`, pour avoir la dernière version de
  GAOL. Cela remplace « les recettes et le test gardent `master` jusqu'à
  l'étiquette, puis la citent » (3.32). `doc/using.md` (ligne 169),
  `manual/v5/chapters/03_using.tex` (ligne 354) et
  `tests/fetch_content/CMakeLists.txt` (ligne 33) disent déjà `GIT_TAG master` :
  rien à changer. Elles récupèrent GAOL 4.3.2 tant que `configure-clean` n'est
  pas fusionnée dans `master`.
- **Le cas P1 M de `div_rel()`** (deux `_mm_div_sd` de même numérateur, que
  l'on pourrait ramener à une division vectorielle comme #302 pour N1 M) reste
  tel quel : `TODO_AFTER.md` 3.9.
- **L'issue #198** (`x / y` des intervalles NEON avec `FPCR.AH`, cause non
  trouvée) reste ouverte, sans tâche : `TODO_AFTER.md` 4.5.
- **Les réponses du mainteneur aux questions de la fin du travail** (12
  novembre) : il fusionne lui-même les deux pull requests ; `release.yml` va
  au `ChangeLog` seulement, non à `doc/differences.md` ; le texte du manuel sur
  l'archive des sources (« where `make dist` ... made the archive ») se corrige
  dans #314 ; la phrase de `d * x` aussi. Il ne répond pas pour les notes de
  `todo-notes/synthese.md` ni pour le commentaire de `gaol_interval_core.h`
  (1,55 et 1,03 ns), qui restent dans PJ.7.
- Les trois autres demandes du même message sont des corrections : les textes
  qui citent macOS 14 et le commentaire de `CMakeLists.txt` qui nomme
  `core_math_log_dint.h` (#313), et les textes de #279, #281, #85, #306, #308,
  #309 et #312 pour `doc/differences.md` et le `ChangeLog` (#314), PJ.6 et PJ.7.

### 3.34 Le 12 novembre : les tâches PJ.1 et PJ.2 (#315, #316 et #317)

Le mainteneur lit `process.md` et les trois registres, et demande de traiter
PJ.1 (le point 32 : la couverture) et PJ.2 (le point 33 : les temps), en prêtant
deux sessions distantes, MACarm5 (un Mac M2, macOS 27.0.1, Apple clang 21.0.0)
et cloud5 (un Xeon de famille 6 et modèle 173 d'une machine virtuelle de 4 vCPU,
Ubuntu 24.04, GCC 13.3 et Clang 18.1.3, sans Clang 21 ni gcovr) : leur demander
d'abord leurs caractéristiques techniques, accuser réception de chaque message,
puis répartir le travail.

- **Le partage** : l'i7 mesure le banc, les lignes longues, les options de x86
  et la couverture, une seule chose à la fois et la machine au repos (le banc,
  `performance-ab.sh`, la couverture et les sanitizers se suivent, jamais en
  parallèle) ; MACarm5 mesure le tableau des lignes longues ARM 64 bits
  (`run_lines_arm64.sh`) puis les chiffres de NEON (`performance-ab.sh --runs 9
  --lines`, FPU contre NEON, avec et sans préservation) ; cloud5 mesure la règle
  du chemin AVX-512 (quatre séries : GCC 13.3 et Clang 18.1.3, direction non
  préservée et préservée, SSE2 contre chemin AVX-512). Chaque session répond par
  un message « RÉSULTATS » par résultat, que la session accuse (cloud5 ne peut
  pas répondre à la session par le nom : ses messages arrivent par le serveur
  MCP distant ; son conteneur a été redémarré une fois en cours de travail, les
  fichiers ont survécu). Aucun des deux n'a rien commité ni poussé.
- **Les pièges de la mesure** : `performance-ab.sh` ne se lance pas sous
  `taskset` (il épingle aussi les compilations de CMake : un build de 4 minutes
  sur un cœur) ; on ne tue pas ses propres jobs par `pkill -f` (refusé par la
  politique de la session), mais par `kill -TERM -- -<groupe>` ; un dossier
  `work/clang21` copié se rebranche en réécrivant `work/filib-dir` et en
  supprimant `gaol-build` et `gaol-preserve-build` ; le meilleur de neuf passes
  (le tableau des options) se lit dans les fichiers `perf-before-N.md` et
  `perf-after-N.md`, la médiane dans la sortie de `compare-performance.py`.
- **Les réponses du mainteneur** à la question « as-tu des questions ? » (quatre
  questions, quatre réponses chacune) : (1) les colonnes de Visual C++ et de
  clang-cl (les rapports avant/après des noyaux de l'ancien code FPU, run
  39817973814, que ces compilateurs n'utilisent plus) : *une expérience de CI* ;
  (2) `x.midpoint()` « 17,5 ns plutôt que 27,9 » : *la valeur actuelle*, 13,2
  ns, le « plutôt que » retiré ; (3) l'ordre de fusion de #315 et de #316 : il
  avait déjà fusionné les deux (« ouvre une nouvelle pull request si nécessaire
  ») ; (4) l'écart de 15 à 30 % des temps de `gaol_performance` : *chercher la
  cause*.
- **L'expérience de CI** (#317) : la branche `experiment-pj-vs-fpu`, **à ne pas
  fusionner**, a un seul fichier de workflow,
  `.github/workflows/experiment-fpu-simd.yml`, qui se lance sur un push de cette
  branche (`on: push: branches:`) : un push vers une branche autre que `master`
  et `configure-clean` ne lance que les workflows qui la nomment, ni pull
  request ni les 200 jobs des autres. Le jeton de `gh` n'a pas la portée
  `workflow` (`gist`, `read:org`, `repo`) : le fichier se pousse par SSH (`git
  push git@github.com:Jordan08/GAOL.git <branche>`). Sept jobs de Visual Studio
  2026 (Visual C++ x86, x86 avec la direction préservée, x64 et arm64, clang-cl
  x86, x64 et arm64) font `performance-ab.sh --runs 5 --lines --options …
  --before-options -DGAOL_SIMD=OFF` : le run 43264694580 les voit tous verts, et
  les intervalles par défaut (SSE2 et NEON) sont plus rapides dans 54 des 56
  cases (de 1,01 à 4,34 fois), les deux autres étant le quotient (0,97) et la
  différence (0,99) de Visual C++ x86 avec la direction préservée. Le tableau
  est dans `doc/using.md` et le chapitre 4 du manuel, l'ancien reste comme
  historique.
- **L'écart des temps de `gaol_performance`** : un A/B de `performance-ab.sh
  --runs 9` entre `491d713^` (le 17 octobre, avant l'écriture du tableau des
  options) et `2b5e4f9`, construits et mesurés en alternance dans la même
  séance, donne le même temps à 3 % près sur l'arithmétique (`x + y` 1,22 contre
  1,24 ns, `x * y` 2,46 contre 2,39, `x / y` 2,71 contre 2,73, la ligne de 13
  opérations 20,70 contre 20,43) : l'écart de 15 à 30 % est celui de la machine
  du jour. Le code a changé de trois façons : `cos` 1,21 fois plus rapide
  (CORE-MATH), `x.midpoint()` 1,30 fois, `sqrt` plus lent de 10 % (17 % dans le
  banc de `doc/compare` ; dispersion de 1,18 : trop bruité pour une bissection,
  cause non isolée). Deux jours ne se comparent qu'avec un A/B.

### 3.35 Le 12 novembre : les restes de PJ.7 (#318), et les points faits coupés de `TODO.md`

Le mainteneur demande de traiter la tâche PJ.7 (les notes périmées de
`todo-notes/synthese.md`, le commentaire de `gaol_interval_core.h`, les quatre
entrées de CI du `ChangeLog`), qui devient #318 ; il répond au rapport de la
session, puis, #318 fusionnée, demande de couper de `TODO.md` les tâches faites,
entre chaque point, et de mettre dans `TODO_DONE.md` ce qui a été fait.

- **Les réponses du mainteneur** au rapport de #318 : (1) la phrase de
  `doc/continuous-integration.md` (ligne 24) qui dit que les badges suivent
  `configure-clean`, alors que ceux du `README.md` suivent `master` (`a9c3da8`)
  : la laisser telle quelle et ne l'écrire dans aucun registre ; (2) les vingt
  autres notes de présence de `todo-notes/synthese.md` (onze « In », cinq
  « Dans », quatre « State in ») : les laisser datées, sans les revérifier ; (3)
  les chiffres 1,56 et 1,04 ns du Neoverse N2 : les garder, sans remesure ; (4)
  après la fusion, les registres seulement (`TODO.md`, `TODO_DONE.md`,
  `process.md` §12, puis l'issue #179), et s'arrêter : pas de préparation de
  PJ.3 (la fusion dans `master`, l'étiquette) sans demande.
- **Les points de PJ coupés de `TODO.md`** : PJ.1, PJ.2, PJ.5, PJ.6 et PJ.7 sont
  faits et sortent du fichier ; leur texte est dans 2.3 et 3.34 (le point 32, la
  couverture, par #315 ; le 33, les temps, par #316 et #317), 3.23 (le manuel,
  #294, dont le PDF est refait par #316, 387 pages, puis #317, 389), 3.33 (macOS
  14, #313, et les textes de #314) et ici (PJ.7, #318). Il reste PJ.3 (le point
  34) et PJ.4 (le 71), qui gardent leur numéro, et, en tête de la tâche, ce qui
  est à refaire au commit de la version si le code ou les textes ont changé : la
  couverture (5 minutes, *décidé le 15 octobre* : pas avant ce relevé), les
  mesures de PJ.2 (25 minutes) et le PDF du manuel, avec sa date d'édition.

### 3.36 Le 12 novembre au soir : la fusion dans `master` et l'étiquette `v5.0.0` (PJ.3)

Le mainteneur demande de traiter PJ.3 (le point 34) et répond à quatre
questions de la session, `configure-clean` étant à `0ae1840` (les registres
de #318) ; il demande ensuite ce qu'il faut pour préparer la fusion, puis que
ces décisions soient écrites dans les registres avant qu'il n'ouvre la pull
request (7.33).

- **La fusion de `configure-clean` dans `master`** : « non je m'en occuperai ».
  Le mainteneur ouvre et fusionne lui-même la pull request qu'exige le jeu de
  règles « master verif » (une vraie fusion) ; la session ne l'ouvre pas et ne
  touche pas à ses conditions (la CI, la réponse d'IBEX et de Codac sur la
  licence des cas de #281).
- **L'étiquette** : `v5.0.0`, annotée comme `v4.3.2` (l'étiqueteur Jordan08, un
  message d'une ligne), posée par la session sur le commit de fusion de
  `master`, une fois la fusion faite et sur le mot du mainteneur seulement. Elle
  lance `release.yml` (#309), qui crée la GitHub Release avec les notes que
  génère GitHub et y joint les trois paquets : le `.deb` d'Ubuntu 26.04 x86_64,
  le `.pkg` de macOS 26 arm64 et l'installateur `.exe` de Windows x64. Cette
  décision remplace « pas de GitHub Release, l'étiquette suffit » du 3 octobre
  (3.2, point 34). Le message proposé, à confirmer au moment de l'étiquette :
  « GAOL 5.0.0: correctly rounded elementary functions (CORE-MATH), SSE2 and
  NEON intervals, IEEE 1788-2015 functions ».
- **Les dates** : aucune ne change ; le `ChangeLog` garde le 27 septembre 2026,
  et le manuel son édition du 12 novembre (389 pages).
- **L'ancien `master`** : rien n'en est gardé à part, pas de branche `gaol-4` ;
  les étiquettes `v4.2.3` à `v4.3.2` suffisent, et les recettes FetchContent et
  le `git clone` visent toujours `master` (3.33).
- **Vérifié le 12 novembre**, en lecture seule, `configure-clean` étant à
  `0ae1840` : la fusion d'essai (`git merge-tree`) est sans conflit et donne
  l'arbre de `configure-clean`, les deux commits de plus de `master` (`577c850`,
  `406d850`) ayant le contenu de `68fe887` et `195e4a2` ; le jeu de règles
  « master verif » est actif, sans contournement (suppression interdite, push
  en avance rapide seulement, une pull request avec 0 approbation, aucun
  contrôle d'état exigé) ; `VERSION.txt` vaut 5.0.0, `GAOL_V5_EDITION` 5.0 et
  `GAOL_V5_UPDATED` « 12 November 2026 » ; depuis #315 et #316, `gaol/` n'a
  changé que d'un commentaire (1,55 et 1,03 ns devenus 1,56 et 1,04, #318), et
  les sources du manuel n'ont pas changé depuis son PDF (`4afbf11`) : la
  couverture, les mesures de PJ.2 et le PDF n'ont pas à être refaits. La pull
  request de `configure-clean` vers `master` lancera toute la CI, et
  `release.yml` en mode pull request (`CMakeLists.txt` diffère de `master`), qui
  construit les trois paquets en artefacts, sans Release ; seul son job `tag`
  attend la vraie étiquette, sur laquelle il n'a encore jamais tourné.

### 3.37 Le 13 novembre : la relecture complète, ses constats en tâches PU à PZ

Le mainteneur demande une relecture complète du code et des documentations
(« Prends tout le temps nécessaire pour faire une relecture complète du code et
des documentations ») et choisit, parmi quatre étendues, la relecture de tout
par une trentaine de relecteurs (environ 6 M jetons annoncés ; 31 relecteurs en
ont pris 7,1 M) ; il demande ensuite d'ajouter à `TODO.md` tout ce qu'il y a à
faire.

- **Ce qui a été relu** : l'archive de `9d59e0c` (`dev` et `configure-clean`,
  725 fichiers), en 31 périmètres disjoints : le code (10), les builds et la CI
  (3), les tests (3), `doc/`, le README et les exemples (8), le manuel (7) ;
  chaque constat est revérifié par la session. Le rapport, les rapports des
  relecteurs et les programmes de preuve sont hors du dépôt, dans
  `/home/jninin/Documents/WORK/DEV/GAOL/GAOL_review_2026-11-13/`.
- **Les contrôles automatiques passent tous** : CMake avec GCC 15 (SSE2 et FPU),
  Clang 18 et Clang 21, `-Wall -Wextra -Werror` avec GCC et Clang 21, Debug avec
  ASan et UBSan (63 tests sur 63), autotools avec `make distclean`, meson,
  `headers.sh`, les tests reconstruits avec le GAOL installé, `fr_FR.UTF-8`,
  `GAOL_PRESERVE_ROUNDING` ; le lexer, le parser, les six `Makefile.in`,
  `configure` et trois des six tables de valeurs se régénèrent à l'identique
  (les trois autres à une ligne vide près, `TODO.md` PW.10) ; le texte du PDF du
  manuel est celui de ses sources, à une entrée d'index près, et ses 116
  exemples affichent ce qu'il dit.
- **Les constats** sont dans `TODO.md`, tâches PU à PZ : deux bloquants (PU.1 :
  `acos_rel()`, `asin_rel()` et `atan_rel()` rendent parfois le vide alors que
  l'intervalle contient des solutions ; PU.2 : deux threads qui affichent la
  même expression `-x` plantent), une quinzaine d'importants, et des mineurs.
- **Écartés après vérification**, à ne pas relever de nouveau : la borne « non
  sûre » de `doc/using.md` (lignes 892 et 893), qui contient la valeur exacte
  (seul reste que ce n'est pas ce qu'écrit GAOL, PY.4) ; `tanh()` sous DAZ avec
  `GAOL_PRESERVE_ROUNDING`, juste dans une construction de GAOL avec cette
  option (l'intersection compare et copie les bornes par leurs bits) ; cinq
  alertes de clang-tidy (une valeur non initialisée de `gaol_interval_core.cpp`,
  ligne 438, un décalage négatif de `gaol_interval_detail.h`, ligne 206,
  l'auto-affectation de `expression::operator=`, les branches identiques de
  `gaol_interval_relational.cpp`, ligne 319, le `catch` vide de
  `gaol_interval_io.cpp`, ligne 61).
- **Déjà fait par #319** : les renvois vers les registres et `todo-notes/` de 83
  fichiers de l'archive.
- **Le commit des registres** est fait sur `dev` seul : `configure-clean` perd
  ses notes par #321, qu'un changement de `TODO.md` y rendrait non fusionnable
  (une modification contre une suppression).

### 3.38 Le 12 et le 13 novembre : `dev` base du développement, `configure-clean` sans les notes

Le 12 novembre au soir, le mainteneur demande de créer `dev` à partir de
`configure-clean` (`9d59e0c`, poussée), puis de retirer de `configure-clean`
les `TODO*`, `todo-notes/`, `.claude/` et ce qui ne sert qu'au développement,
après lui en avoir donné la liste. Ses réponses aux quatre questions de la
session :

- **Les outils de développement restent** : `.github/` (la CI, `release.yml`,
  l'audit des trois builds), `tests/tools/`, `doc/tools.md`,
  `doc/continuous-integration.md`, `.shellcheckrc` et `coverage/`.
- **Les renvois aux registres sont récrits** (#319), non laissés ni expliqués
  par une phrase du `README.md`. Les points cités sans le nom du fichier le
  sont aussi : le mainteneur a fusionné #319 avec ce commit (`91fe10a`), que la
  session lui proposait de garder.
- **`manual/v4/` et la revue d'`examples/examples.md` restent.**
- **« dev devient la base »** : tout le développement se fait sur `dev`, base
  des pull requests ; `configure-clean` reçoit `dev` à chaque version, les notes
  retirées (`process.md` §13).

Puis :

- **Tout sauf le retrait des fichiers va dans `dev`** (« tous les commit de
  #320 devrait aller dans #319 sauf les 25 fichiers retirés ») : `dev` et
  `configure-clean` ne diffèrent que par les notes, avec les mêmes builds, la
  même archive et le même manuel (#319, #321 ; #320 fermée). `TODO` et `BUGS`
  quittent aussi `dev`.
- **La branche de #320 est supprimée** (« supprime »).
- **La CI tourne sur un push vers `dev`** (#322) ; le `paths-ignore` des
  registres est à décider (`TODO.md` PW.11).
- **`process.md` est mis à jour pour `dev` après les fusions** : la base des
  branches et des pull requests, les commits de registres sur `dev`, la
  version de `dev` à `configure-clean` (§13), et la règle de §4 : le code et la
  documentation ne renvoient plus aux notes ni à leurs points.
- **Le 13 novembre**, après les fusions de #319, #321 et #322 : « il y a encore
  des TODO. Donc ne fusionne pas dans master maintenant ». La fusion de
  `configure-clean` dans `master` et l'étiquette `v5.0.0` attendent les tâches
  PU à PZ.

### 3.39 Le 13 novembre au soir : les questions de la tâche PU

Pendant la tâche PU (« traite la tache PU »), le mainteneur répond à huit
questions de la session, posées avec leurs mesures, puis à huit autres, les
« Questions ouvertes » des pull requests #323 à #331 (« As-tu des questions ?
Propose 4 réponse par question ») :

- **PU.3** : refuser aussi `-fno-trapping-math` (`__NO_TRAPPING_MATH__`), qui
  fait lever `FE_INVALID` sur un opérande vide (52 vérifications de
  `rounding_direction` avec GCC 15.2) ; fait par #330.
- **PU.4** : la LTO n'est pas écartée de la cible `gaol` ; les textes sont
  corrigés (avec GCC 15.2, les 63 tests passent avec elle, avec et sans
  `GAOL_PRESERVE_ROUNDING`), #325. Le `-fno-lto` de configure, que le `-flto` de
  `CFLAGS` emporte, reste ; un job GCC de CI avec la LTO et
  `GAOL_PRESERVE_ROUNDING` est ajouté (PU.11, #333).
- **PU.5** : vérifier à l'initialisation que le sens réglé vers le haut arrondit
  vers le haut, et arrêter le programme avec un message, sans `#error` pour les
  cibles sans unité flottante (#331). L'arrêt sous valgrind, qui calcule SSE au
  plus près, ne demande rien de plus ; un job Debian armel est ajouté maintenant
  (PU.12, #334).
- **PU.9** : le défaut ne se produit pas (les appelants tiennent un
  `rounding_guard`) ; un garde quand même (#329), pas dans `operator<<` des
  intervalles de floats, qu'aucun build ne compile.
- **PU.1** : `kl + 2`, jamais nécessaire à gauche, reste (#323).
- **PU.2** : le constructeur `expression(const expr_node&)` devient `explicit`
  avant v5.0.0, par une pull request à part (PU.10, #332).
- **PU.6** : les mentions d'ARM64EC de `gaol/math/gaol_u128.h` et de
  `gaol/math/gaol_core_math_port.h`, que le refus de #326 rend inutiles,
  restent.

PU.6 (un `#error`), PU.7 (aligner les trois sortes d'intervalles) et PU.8
étaient tranchés par les principes de `process.md` §4 ; chaque pull request le
dit.

Fait : les douze pull requests #323 à #334, une par point, fusionnées le 13
novembre de 16 h 43 à 22 h 09 UTC (2.3, 4 et 7.37).

### 3.40 Le 13 et le 14 novembre : les questions de la tâche PV

Pendant la tâche PV (« traite la tache PV en une seule PR »), le mainteneur
répond à deux questions de la session, le 13 novembre avant d'écrire le code,
puis, le 14, aux « Questions ouvertes » de la pull request #335 et à d'autres
(« As-tu des questions ? Propose 4 réponse par question ») :

- **La forme** : une seule pull request pour les six points, non une par point
  comme le dit la tâche (#335).
- **PV.1** (13 novembre) : ajouter `erf`, `erfc`, `cancel_minus`, `cancel_plus`,
  `hull` et `intersect` à la table du lecteur de GAOL, plutôt que corriger les
  textes ; fait.
- **PV.2** (13 novembre) : `= delete` sur la copie et l'affectation
  d'`expr_node`, plutôt que documenter.
- **Les noms de la norme** (14 novembre) : `cancelMinus`, `cancelPlus`,
  `intersection` et `convexHull` entrent dans la table de
  `gaol_ieee1788::textToInterval()` dans #335 même, non dans une pull request à
  part ni dans `TODO_AFTER.md`.
- **Le repli de PV.4** (14 novembre) : il reste large (0 ou une puissance de
  dix), sans le repli serré qui réécrirait le nombre avec 17 chiffres puis
  rajouterait les zéros ; et un test Linux avec `-Wl,--wrap`, dans #335
  (`tests/bad_snprintf.cpp`).
- **Le manuel** (14 novembre) : régénérer le PDF dans #335, une exception à la
  règle du process (le PDF d'une pull request du manuel), comme pour #298 ; la
  page de trois lignes qui en résulte à la fin du chapitre 10 est laissée, PZ
  pouvant y revenir (`TODO.md` PZ.6).
- **Le saut de `bad_snprintf`** avec Clang et `_FORTIFY_SOURCE`, dont l'appel
  passe par `__vsnprintf_chk()` : gardé tel quel, dit dans le test et dans
  `doc/tests.md`.
- **`gaol_value()`** (14 novembre) : lire `error_occurred()` de l'évaluateur et
  lever une `std::logic_error` (0a83a7f), plutôt que laisser la question
  ouverte.
- **Laissés** (14 novembre) : le commentaire de `configure.ac` sur `HOST_LINUX`,
  qui ne nomme que `automatic_cleanup` ; la pull request #336, que #335 ne
  gêne pas.
- **La suite** : le mainteneur fusionne #335 lui-même, la session fait alors les
  registres ; aucune tâche n'est prise ensuite sans sa consigne.

Fait : #335, fusionnée le 14 novembre à 14 h 53 UTC (2.3, 4 et 7.38).

### 3.41 Le 14 novembre : la CI regroupée, `x += d` avec `-flto` (#336)

Le mainteneur a dit que la CI avait trop de jobs et demandé comment les réduire
sans retirer de vérification ; la proposition (jobs d'au plus 15 minutes) a été
vérifiée point par point par des essais de CI, puis migrée, avec trois
relectures indépendantes de la couverture. Décidé pendant la session, fait par
#336 :

- un job est un groupe de configurations d'une même image de runner, une
  configuration une étape qui appelle une action ; une configuration longue ou
  qui part d'une machine à elle (Cygwin, `Autotools, Clang for Visual C++ x64`,
  les cinq jobs qemu) reste un job ;
- `process.md` §10 est mis à jour dans la pull request, les registres après la
  fusion ; les trois branches d'essai de CI restent jusqu'à la fusion, puis sont
  supprimées ;
- la quatrième relecture porte sur Windows seule (un agent) ;
- l'échec de la configuration IPO sur les EPYC 7763 est étudié tout de suite sur
  une branche d'essai : la cause est le bug GCC 34678 sur le chemin SSE2 ; la
  correction et un job qui prend ce chemin à coup sûr entrent dans #336 («
  ajoute un job dédié et ajoute la correction à la RP #336 ») ;
- la correction s'étend à `*=`, `/=` et `%=` avec un double et à `%=` entre
  intervalles (« les ajouter à la PR #336 maintenant ») ; la vitesse est mesurée
  sur l'i7, avant et après ;
- après la fusion de #335 : rebaser la branche sur `dev` et vérifier qu'aucune
  CI n'y a été ajoutée (« Rebase la branche et vérifie qu'aucune CI n'a été
  ajoutée depuis tes modifs ») ; si `dev` avance encore, ne rien faire à la
  branche sans l'ordre du mainteneur ;
- `divide_general()` (le quotient par un intervalle qui contient 0) reçoit lui
  aussi son `GAOL_RND_KEEP()` dans #336 (« L'ajouter à #336 maintenant »), non
  dans une pull request à part ; des restes, seul le commentaire inexact de
  `windows-clang-msvc` entre dans #336 : PW.3 (`pipefail`), PW.4, PW.9 et PW.11
  restent des points de PW, avec un PW.12 pour les deux configurations de Meson
  seules dans leur job ;
- la fusion est celle du mainteneur, en *merge commit* comme #335 ; la session
  fait alors les registres et supprime les trois branches d'essai de CI.

Fait : #336, fusionnée le 14 novembre à 18 h 28 UTC (2.3 et 7.39).

### 3.42 Le 14 novembre : la tâche PW, les builds et la CI (#337 à #349)

Le mainteneur a demandé la tâche PW (« traite la tache PW »), sans autre
consigne : une pull request par point, comme le dit `TODO.md`. Les quatre
questions que le texte de PW laissait (*à décider*) ont été posées avec l'outil
de questions avant le premier code ; le mainteneur a pris l'option recommandée
sauf pour les étiquettes des actions. Décidé :

- PW.4 : ajouter les vérifications là où c'est possible (le contrôle de la
  locale de `numbers` et les tests reconstruits avec le GAOL installé), essayer
  Cygwin par la CI (il écrit la virgule : les contrôles passent), nommer ce qui
  reste dans la documentation et les en-têtes ; plus tard, les configurations
  sous Intel SDE restent des exceptions nommées (« Les laisser en
  exceptions ») ;
- PW.9 : les actions des workflows gardent leurs étiquettes mobiles,
  `petarpetrovt/setup-sde` reste épinglée (« Garder les étiquettes mobiles ») ;
  les autres restes sont faits (2.3, #345) sauf `CPACK_GENERATOR "TGZ;DEB"` sans
  `dpkg`, non reproduit avec CMake 4.2 (`cpack -G DEB` écrit
  `libgaol-dev_5.0.0_amd64.deb` avec un PATH sans `dpkg`), et les versions
  Mach-O de la dylib ;
- PW.11 : `paths-ignore` sur le push des cinq workflows qui construisent GAOL,
  sans `.gitattributes` (il change l'archive des sources) ;
- PW.12 : les deux configurations de Meson de Visual Studio 2026 restent seules
  dans leur job, ce que la documentation dit (« Les laisser seules ») ;
- PW.7 : `timeout` des coreutils donne 300 s à chaque test de `make check` ;
  macOS n'ayant pas `timeout`, les deux actions autotools de macOS font `brew
  install coreutils` pour avoir `gtimeout` (« Installer coreutils ») ;
- PW.8 : l'option va aux programmes de Clang 20 et plus (19 exclu faute d'un
  Clang 19 sur la machine ; l'option est entrée dans LLVM le 25 avril 2024,
  PR #80475) ;
- les versions Mach-O : MACarm5, le Mac M2 prêté par le mainteneur, a construit
  la dylib avec les trois builds (« Demander à MACarm5 ») et rendu `otool -L` ;
  sur ces chiffres le mainteneur a choisi de documenter l'écart sans rien
  changer (« Documenter l'écart, ne rien changer »), par #349 ;
- la file de CI : annuler les runs de #347 et de #348 (documentation seule),
  puis ceux des pull requests fusionnées, puis ceux de toutes les pull requests
  fusionnées sauf ceux du dernier merge dans `dev` (« kill les autres jobs de PR
  déjà fusionné, sauf ceux du dernier merge dans "dev" ») ; le mainteneur a
  fusionné les treize pull requests dans l'ordre de leur numéro, de 21 h 01 à
  22 h 18 UTC, avant la fin de leur CI ;
- la session a relancé les jobs macOS annulés de #340 à la demande du
  mainteneur, puis les a annulés de nouveau sur son mot : leur résultat est
  celui de la CI de `dev` à `ebf2efd`.

Fait : #337 à #349 (2.3 et 7.40). Ce qu'elles laissent : le manuel (`TODO.md`,
PZ.8) et `TODO_AFTER.md` (3 et 4).

### 3.43 Le 15 novembre : la tâche PY, textes faux et code mort (#356 à #370)

Pendant la tâche PY (« traite la tache PY dans le dossier GAOL_V8 »), le
mainteneur répond aux questions de la session (« As-tu des questions ? Propose 4
réponses par question »), puis aux « Questions ouvertes » des pull requests, et
décide en fusionnant :

- **Le nom de la macro** (PY.11, « à décider ») : `GAOL_ERROR` est la macro,
  dans la bibliothèque, les tests et les documents, et `gaol_ERROR` en reste un
  alias, pour les programmes de GAOL 4 (#366).
- **PY.12** : corriger `-Wshadow`, les petits restes et `override` sur les 150
  fonctions virtuelles ; ne pas corriger `-Wuseless-cast` (#367) ; `virtual`
  reste à côté d'`override` ; puis le format non littéral de `tests/numbers.cpp`
  après l'essai de GCC 12.2 pour aarch64 (#368), et les cinq `using` globaux de
  `gaol_interval_internal.h` retirés (#370). Les conversions inutiles et les
  compteurs de boucle flottants de `gaol_interval_pow.cpp` sont faits le
  lendemain (#375 à #377 : 3.44).
- **Les exemples** : les références décimales des exemples 01, 02 et 04 d'abord
  lues par `textToInterval` (#369), puis le mainteneur dit « non on ne veut pas
  de TextToInterval dans les exemples » (21 h 09 UTC) : #369 est fermée sans
  fusion, et les exemples 03, 09 et 12 de #364 reviennent aux
  `interval(décimal)` (`8a15b7a`). Les « vraies images » bâties sur les doubles
  d'`interval(0.99, 1.01)` et d'`interval(0.01, 1.0)` restent donc telles
  quelles, comme les autres références décimales des exemples (04 : lignes 170
  et 185, 05, 06, 07, 09 et 10). Consigne du mainteneur : pas de
  `textToInterval` dans les exemples.
- **Le diagnostic de l'échec sous Rosetta** : l'échec de `pow(x, [2])` de
  `arithmetic`, revenu sur #358, reçoit le diagnostic que `TODO_AFTER.md` 4.8
  prévoyait « si cela revient » (« Diagnostic dans le test », #373) ; aucun pour
  le contrôle de `pown` de `tests/ieee1788.cpp` ni pour `cancel_minus` tant
  qu'ils ne reviennent pas. Une CI qui échoue ainsi : lire le journal, relancer
  le job échoué une fois, dire s'il passe. Deux remarques de la relecture de
  #373 sont appliquées à sa demande (recalculer dans l'état d'avant, nommer les
  directions).
- **La relecture** : un seul sous-agent pour #368, #369, #370 et #373 (rien de
  bloquant).
- **Les registres et la suite** : les registres après toutes les fusions ; pas
  d'autre tâche pour le moment (PZ non commencée) ; les branches des pull
  requests de PY ne sont pas touchées (« Je ne touche à rien »), sauf une fusion
  de `dev` en cas de conflit signalé par GitHub (il n'y en a pas eu) ; `PY.12`
  reste une tâche courte dans `TODO.md`.

Fait : #356 à #368 et #370, fusionnées le 15 novembre de 13 h 31 à 21 h 58 UTC,
#369 fermée (2.3, 2.4, 4 et 7.41). Ce qu'elles laissent au manuel, à
`doc/differences.md` et au `ChangeLog` est dans `TODO.md` (PZ.2, PZ.5, PZ.6 et
PZ.9).

### 3.44 Le 16 novembre : PY.12, conversions inutiles et boucles (#375 à #378)

Le mainteneur répond à deux séries de quatre questions de la session (« As-tu
des questions ? Propose 4 réponses par question ») :

- **Les conversions inutiles** (`-Wuseless-cast`, que #367 n'avait pas retenues)
  et **les boucles flottantes** (première série) : vérifier les conversions une
  à une, avant d'y toucher ; remplacer les compteurs de boucle flottants ; une
  pull request par famille (`gaol/`, `tests/`, `gaol_interval_pow.cpp`) ; une
  matrice locale et un relecteur sans contexte. Pour `gaol_interval_pow.cpp`, la
  variable n'est pas un compteur : les boucles sont réécrites en `while`, sans
  changer le code objet (#377).
- **Après la CI verte de #375 à #377** (16 novembre) : une seule pull request
  pour les boucles à `double` de `tests/` (`arithmetic.cpp`, `elementary.cpp`,
  `gaol_tests.h`, `reverse.cpp`, `test_ibex_codac.cpp`, `core_math.cpp`), que le
  point PY.12 ne comptait pas, mais seulement après la fusion des trois pull
  requests (elle touche le dossier de #376) ; un point court dans
  `TODO_AFTER.md` (2, point 5) pour `product_of_bounds()`, que #366 a laissée
  générique avec un seul appelant, sans toucher au code ; aucun essai de plus
  avec d'autres versions de GCC pour `-Wuseless-cast` (la CI suffit : GCC 12.2,
  14.2 et 15 ont servi) ; rien d'autre en attendant les fusions (pas de PZ).
- **#373** : le mainteneur dit qu'elle ne marche pas (16 novembre) ; son contenu
  est déjà dans `dev`, pas de nouvelle branche ni de nouvelle pull request
  (2.4).

Fait : #375 à #377, fusionnées le 16 novembre de 7 h 19 à 7 h 23 UTC, et #378,
les boucles de `tests/`, à 17 h 45 UTC (2.3, 7.42 et 7.44) : la tâche PY est
faite, et l'issue #371 est fermée. La première liste de la session comptait dix
boucles de `tests/` ; clang-tidy en signale douze, dont deux de `reverse.cpp`
que la session n'avait pas vues (la mise à jour d'un `double` dans l'en-tête
d'une boucle à compteur entier).

Laissés tels quels, voulus ou non corrigeables : les 1 140 `-Wfloat-equal`
(l'arithmétique compare des bornes), les avertissements du lexer et du parser
générés (`lex.gaol_.c` : trois `-Wuseless-cast`), les huit
`static_cast<std::size_t>(gen() % points.size())` de `tests/core_math.cpp`
(utiles sous i386, que #376 garde), les conversions que seul GCC pour i386
signale, et la boucle `p10 *= 10.0` de `tests/core_math.cpp` (compteur entier,
non signalée par clang-tidy 21).

### 3.45 Les 15 et 16 novembre : la tâche PX, les tests sans dents, `==` et `!=` (#351 à #355 et #372)

Pendant la tâche PX (« traite la tache PX », puis PX.6, que le mainteneur
demande), il répond aux questions de la session et décide en fusionnant :

- **PX.3, tout réécrire** (question du 15 novembre, « Tout réécrire maintenant
  ») : les `TEST_EQ` de `trigonometric.cpp` et de `reverse_mappings.cpp`
  deviennent des enveloppes exactes (`TEST_HULL`, `hull_values.py`), avec
  `constants.cpp`, `constructor.cpp` et les quotients
  d'`arithmetic_operators.cpp`. Les `TEST_EQ` que PX.3 ne nomme pas restent
  (`TODO.md`, PX, à décider).
- **`==` et `!=`** (PX.6, #372) : ils sont l'égalité d'ensembles, et `!=` aussi
  (« oui garde operator!= ») ; une seule pull request ; le test s'appelle
  `interval_ieee_basic.cpp`, en minuscules (« sans le I majuscule ») ; le manuel
  (`03_using`, `06_relations`, `14_tests_ci`, `15_migration`),
  `doc/differences.md` et le `ChangeLog` sont corrigés dans la même pull
  request, une exception voulue au §7, point 5, de `process.md`, puis le PDF est
  régénéré (« regenere le pdf »). Les 21 vérifications que le relecteur a fait
  ajouter restent dans le fichier.
- **Le défaut de GCC 12.2 sur aarch64** (#353) : le job `Debian 12 Bookworm
  arm64` de `Linux containers` atteint ses 300 s sur `numbers`, qui dure 4 s
  ailleurs. Le mainteneur demande d'abord de porter le délai à 600 s ; la
  session montre que le programme est bloqué, non lent, et la question devient «
  comment empêcher que GCC déplace une compilation fautive à chaque changement
  de numbers.cpp ? ». Cause trouvée avec gdb sur le programme bloqué (qemu-user)
  puis dans l'assembleur : avec `-frounding-math`, GCC 12.2 écrit
  `std::numeric_limits<double>::denorm_min()` comme un long double de 16 octets
  dans une liste de doubles constante (`{ 0.1, denorm_min(), -DBL_MAX }` est
  écrite sur 32 octets et comptée pour 24), et avec `-fsection-anchors`, actif
  sur aarch64 à partir de `-O1`, les constantes qui la suivent sont lues 8
  octets trop tôt : les précisions `{1, 2, 4, 6, 15, 16, 17, 20}` de
  `decimal_output()` sont lues `{0, 1074790400, 1, 2, 4, 6, 15, 16}`, et
  `snprintf` écrit 10^9 chiffres. L'erreur dépend de la disposition des
  constantes du fichier, d'où les échecs qui se déplaçaient avec chaque
  changement de `numbers.cpp` ; GCC 11.4, 13.3 et 14.2 pour aarch64, et GCC 11.4
  à 15.2 pour x86-64, sont justes. *Décidé* (« fais le remede plus large : la
  même option pour toute la bibliothèque avec GCC 12 sur aarch64, ce qui protège
  aussi les utilisateurs de Debian 12 », puis les réponses aux questions de la
  session) : `-fno-section-anchors` pour GCC 12 sur aarch64, toute la série 12,
  dans les trois builds, parmi les flags d'arithmétique d'intervalles, donc
  exporté (`gaol::gaol`, `gaol.pc`) ; « Littéral + garder l'option » :
  `0x1p-1074` à la place de `denorm_min()` dans `numbers.cpp` (une constante
  nommée) et dans huit autres tests, l'option gardée parce qu'elle rend les
  décalages, non la liste ; un cas minimal de 40 lignes et le texte du rapport,
  mis dans l'issue #374 (« met le rapport GCC dans une issue sur github »), non
  envoyés à GCC ; GCC 13.1 et 13.2 sur aarch64, non essayés, ne reçoivent pas
  l'option (« Laisser à GCC 12 » : `doc/using.md` et le manuel le disent ;
  `TODO_AFTER.md` 4.15).
- **La course de macOS** : le job « macOS … .pkg » de `release.yml` tombe au
  hasard (`xcodebuild -version | head -1` avec `pipefail` : `head` ferme le
  tube, `xcodebuild` meurt de `SIGPIPE`, code 134) ; corrigé dans #353 par
  `xcodebuild -version | sed -n 1p`, à la demande du mainteneur (« L'ajouter à
  #353 »). Les autres `| head -1` des workflows ne sont pas touchés.
- **Les registres et la suite** : les registres après la fusion de #353 (« Après
  ta fusion »), puis aucune autre tâche lancée (« Attendre ta consigne »).

Fait : #351 à #355 et #372 (2.3 et 7.43), l'issue #374. Ce qu'elles laissent :
le reste de PX.3 (fait par #379 : 3.46), le manuel, `doc/differences.md` et le
`ChangeLog` (PZ.5, PZ.6 et PZ.10), le rapport à GCC (`TODO.md`, PH 2).

### 3.46 Le 16 novembre : la fin de PX.3 (#379)

Le mainteneur demande « traite la fin de PX » (16 novembre), ce qui tranche le
*à décider* de `TODO.md` : le reste de PX.3 vaut une pull request, pour les deux
moitiés, les bornes qui sont des doubles et les `TEST_EQ` qui restaient. À la
question « as-tu des questions ? », il répond :

- **`intervalf.cpp`** : « Les réécrire en `TEST_SEQ` » (les quatre `TEST_EQ`,
  aux doubles autour du quotient exact, comme dans `arithmetic_operators.cpp`).
  La macro `TEST_EQ`, que plus aucun test n'appelait, est retirée par la
  session, qui ne l'avait pas demandé ; `TEST_EQ4` reste.
- **Un résultat plus large sur une cible de la CI** : « Corriger la bibliothèque
  ». Un résultat sûr mais d'un double plus large qu'une borne exacte qui est un
  double est un défaut de GAOL, corrigé dans une pull request à part, sans
  affaiblir le test. Le cas ne s'est pas présenté : la CI n'a eu que des échecs
  d'infrastructure (MinGW-w64 15.2 : un 504 de chocolatey.org, deux fois ; trois
  jobs de macOS 26 sans runner), repassés à la relance.
- **Les registres** : « Après ta fusion de #379 » (process.md §9).
- **La suite** : « Aucune, j'attends ta consigne ».

Fait : #379 (2.3 et 7.45). Ce qu'elle laisse : rien au manuel, à
`doc/differences.md` ni au `ChangeLog` (des tests et `doc/tests.md` seulement :
le manuel ne cite ni les macros ni `hull_values.py`).

### 3.47 Le 16 novembre : la tâche PZ, le manuel et les registres (#380 et #381)

Le mainteneur demande « traite la tâche PZ » (16 novembre). La session travaille
dans un clone du scratchpad (GAOL_V9 est laissé tel quel), ouvre #380 (le
manuel, `doc/differences.md` et le PDF) et #381 (le `ChangeLog`), que le
mainteneur fusionne à 22 h 07 et 22 h 09 UTC. À la question « as-tu des
questions ? », il répond, chaque fois par l'option recommandée :

- **La couverture (PJ.1) et les mesures (PJ.2)** : à refaire au commit de la
  version, une seule fois, avec le PDF ; le manuel garde 95,1 % et les temps du
  12 novembre d'ici là.
- **Les textes périmés des registres** (`TODO_AFTER.md`, en-tête, qui disait
  que le développement continue dans `configure-clean` et « pas de GitHub
  Release », et `TODO.md`, PJ.3) : corrigés dans les registres, après la
  fusion (7.46), non dans une pull request ni tout de suite.
- **Le chiffre de NEON avec `GAOL_PRESERVE_ROUNDING`** : celui du tableau du
  chapitre 2 (26,5 à 27,7 ns contre 38,2 à 43,6 avec les intervalles FPU,
  mesurés le 12 novembre), « 27 ns plutôt que 38 à 44 avec les intervalles FPU
  », à la place des 37 du manuel et de `doc/differences.md` et des 39 du
  `ChangeLog`, qui précédaient le tableau ; aucune nouvelle mesure sur le M2.
- **Deux pull requests** : le `ChangeLog` seul dans #381, que `check_branch`
  refuse par construction, et le reste dans #380.

La session a aussi suivi, sans question, des décisions déjà prises : le
financement du post-doctorat de Frédéric Goualard reste comme dans le manuel de
GAOL 4 (3.23, le « à décider » de `TODO.md` était périmé), les badges de
`doc/continuous-integration.md` et du manuel ne sont pas touchés (*décidé le 12
novembre*, à ne pas inscrire), et les deux pages de trois lignes qui ferment les
chapitres 5 et 10 du PDF sont celles du PDF d'avant (le mainteneur les avait
laissées). La ligne « la 4.2.2 » du chapitre 12 n'existe plus : aucune
occurrence de « 4.2.2 » n'y reste.

Trouvé en passant, hors de PZ : `expr_eval::result()` ne lève rien (il met
l'erreur que `error_occurred()` dit), contrairement à ce que disait le texte de
#335 (le relecteur de #380), et `gaol_ERROR` est l'alias de `GAOL_ERROR`.
Le relecteur a coûté 392 000 jetons, plus que l'estimation donnée avant de le
lancer (150 000 à 250 000) : la consigne de `process.md` §7 (un relecteur par
branche) demande un budget que les précédents (160 000 à 208 000 jetons pour des
pull requests de tests) ne donnaient pas pour 100 Ko de texte.

### 3.48 Le 17 novembre : la tâche PH vidée, les issues relues

Le mainteneur demande « Vide la tâche PH en mettant à jour les issues ou en
faisant une relecture de chaque issue » (17 novembre). La session lit les 20
issues ouvertes (les 14 des signalements, #67, #198, #374 et les trois
registres) et les compare à `TODO.md` (PH) et à `A_FAIRE.md` de `GAOL_PH/`, le
dossier de travail du 13 novembre, que le mainteneur a supprimé le 16 novembre
à 9 h 22 (corbeille), puis restauré le 17 : la session l'a d'abord lu à la
corbeille, et c'est pourquoi les issues se suffisent maintenant.

- **Les issues** : #125 à #127, #129 à #138 et #175 (les 14 de PH) reçoivent une
  section « Relecture du 17 novembre 2026 » (ce qui est vérifié et ce qui ne
  l'est pas), et « la tâche PH » y devient « tous les signalements ». Les textes
  anglais prêts à coller ne changent pas. Ajouts : #125, « Côté GAOL » (les
  décisions du 24 et du 28 octobre sur `cr_pow()` et sur `cos.wc`, `cr_atan()`
  avec Visual C++, la correspondance entre la série de 8 correctifs et ceux de
  `3rd/README.md`) et « Les répliques » (les 10 fichiers de `repro/` que la
  lettre joint, qui n'étaient que dans `GAOL_PH/core-math/repro/`) ; #126, la
  cause du miscompilage de GCC 12.2 pour aarch64 (#353, rapport dans #374) et
  les commandes qui refont les trois fichiers `.i` ; #127, deux triplets du
  `fma()` de mingw-w64 11 pour x86, qui n'étaient que dans
  `todo-notes/synthese.md` ;
  #129, la question de la Table 10.7 (`overlap`, #290) ; #132, les numéros de
  ligne et un second commentaire de GAOL à corriger. Hors de PH, #198 : ses
  noms de fichiers d'avant #199 et #308, et sa décision du 25 octobre et du 12
  novembre (pas de tâche). #67, #374 et #177 à #179 ne sont pas modifiées. Les
  15 corps sont relus après l'écriture, identiques à ce qui est écrit.
- **Recalculé** (arithmétique rationnelle exacte de Python, mpmath à 2000 bits,
  glibc 2.43 de la machine) : les valeurs attendues de `fma_round.c`, de
  `round()` et de `sqrt_modes.c` (#127, #131, #175), les textes de
  `decimal_modes.c`, les six résultats les plus serrés d'ITF1788 et le `powRev2`
  de #129, et les pourcentages de `asin`, `sinh` et `tanh` de #138 (87,5, 98,6
  et 94,0 % contre 87,4, 98,5 et 94,1 % dans le texte) : aucun écart. Les
  chemins et les liens de GAOL des 16 issues existent dans `dev` et
  `configure-clean`, sauf les noms de fichiers de #198. Pas refait : l'état des
  projets visés (CORE-MATH, GCC, Boost, ITF1788...), les sorties de Windows,
  de macOS et de Cygwin du 13 novembre, les compilateurs de Debian sid.
- **`TODO.md`** : la tâche PH ne garde que les textes de GAOL que ces
  vérifications rendent faux (une pull request, S), qui n'étaient que dans
  `A_FAIRE.md` ; **`TODO_AFTER.md`** 2.6 prend les signalements : l'index par
  projet et les décisions communes (un outil d'IA, l'adresse d'auteur, les
  liens vers `configure-clean`).
- **Après la restauration** (17 novembre) : comparé aux issues par le contenu,
  tout texte, tout correctif et toute réplique à joindre y est ; n'y sont pas
  des scripts de travail et des sorties (`compilers/repro/*.sh`,
  `libs/repro/out_*.txt`...), le texte de l'annonce de #128
  (`texts/128-goualard-annonce.txt`, avec le brouillon Gmail) et les trois
  fichiers `.i` de #126 (`compilers/repro/pre/`). Le dossier a aussi donné la
  phrase de `A_FAIRE.md` sur l'arrêt de `pow` vers le bas : ce sont les lignes
  484 à 486 et 520 à 526 de `3rd/README.md` (`TODO.md`, PH).
- **Repris d'une comparaison mot à mot** de l'ancienne tâche PH avec les issues
  (17 novembre) : l'import de CORE-MATH `0b2ae6d1` et #144 dans #125, la façon
  de refaire la série (`GAOL_PH/core-math/upstream/`, branche `gaol-fixes`), la
  forme du défaut de GCC 14 de #279 dans #126, l'ordre conseillé dans
  `TODO_AFTER.md` 2.6. Le ménage que proposait `A_FAIRE.md` § 4 :
  `libs/src/tang` (4,3 Go) et `exp-clone/` de `GAOL_PH/` peuvent être
  supprimés ; aucune image Docker n'est restée.
- **Pas fait** : la fermeture de #135 et de #137, que leurs issues recommandent
  (au mainteneur) ; rien n'est envoyé. Les textes de GAOL sont dans #382 (3.49).

### 3.49 Le 17 novembre : la tâche PH par #382, la préparation de PJ (#383)

Le mainteneur demande ensuite « traite tout ce qui n'est pas dans les issues et
qui est dans la tâche PH. Une fois fini, enlève la tâche PH de `TODO.md`.
Prépare ensuite la tâche PJ » (17 novembre).

- **PH, #382** (`todo-ph-gaol-texts`, quatre commits sur `2d3b47d7`) : les sept
  textes de GAOL de l'ancien `A_FAIRE.md` § 3 que les vérifications du 13
  novembre rendent faux : les commentaires de `gaol_core_math_port.h`
  (mingw-w64 : `fesetexceptflag()` jusqu'à la 12), de `gaol_interval_internal.h`
  (le plantage de `nextafter()` que IBEX a vu sur macOS arm64 venait du mot de
  contrôle x87 de GAOL 4.2.3) et de `gaol_interval_core.cpp` (`nextafter()` sous
  denormals-are-zero, faux dès k = 1), `3rd/README.md` (la série de huit de
  #125 sur `018fa97c`, les points 9 et 10, `is_exact()` et `erfc.c`, les
  contrôles de `pow`), `doc/compare/itf1788.md` et `tang2021.md`. Code objet
  vérifié avec GCC 15.2 et Clang 18 : 54 objets, 50 identiques, les 4 autres ne
  diffèrent que par `__FILE__` et deux `__LINE__` décalés d'une ligne. Le
  relecteur (sous-agent, 151 000 jetons pour un plafond de 60 000 demandé) a
  trouvé six points, dont le seul vrai défaut de fond : la ligne `erfc.c` du
  tableau disait « not looked for » pour glibc, qui a la même construction
  (`s_erfc.c`, `30f988fbe795`) ; tous corrigés. Sur la demande « enlève la
  tâche PH de `TODO.md` », la tâche est sortie de `TODO.md` à l'ouverture de la
  pull request ; #382 est fusionnée le 17 novembre à 8 h 31 UTC (2.3).
- **PJ, #383** (`manual-pj-coverage`, trois commits) : le rapport de couverture
  au commit `2d3b47d7` (GCC 15.2, gcovr 7.2, 70 tests sur 70, `numbers` 251 s) :
  95,5 % des 6503 lignes de `gaol/` (95,1 % des 6423 le 12 novembre), 69,2 % des
  branches, 20 fichiers sur 36 à 100 % ; le tableau 14.8 du manuel et la phrase
  qui le suit, le PDF régénéré (393 pages), recoupés par script avec le rapport,
  sans sous-agent.
- **Les temps** (la vérification de PJ.2) : une comparaison A/B sur l'i7-1185G7
  (`performance-ab.sh --runs 5 --lines`, Clang 21.1.8, avant `2b5e4f9`, après
  `dev`) : les 36 lignes de `gaol_performance` et les 10 longues lignes sont
  toutes dans la dispersion (rapports de 0,96 à 1,06) ; les tableaux de l'x86
  tiennent. NEON et AVX-512 sont à mesurer sur le M2 et le Xeon, que la session
  n'a pas sollicités (le Mac est celui du mainteneur) : *à décider*.
- **La branche de version**, essayée dans un clone du scratchpad sans rien
  pousser (process.md §13, `release-5.0.0` de `configure-clean` et `dev` à
  `2d3b47d7`) : cinq conflits, tous des notes ; l'arbre est celui de `dev` moins
  les 23 fichiers de notes. La fusion de cette branche dans `master` garde
  `.claude/CLAUDE.md` de `master` : le `git archive` aurait un fichier de plus
  que les archives de CMake et de `make dist`, et le contrôle de la CI
  (`buildsystems-dist`) échouerait sur `master` ; voir `TODO.md` PJ.3.
- **La CI de `dev`** à `9a2a88b` (le dernier commit de code) : les cinq
  workflows au vert. **Gmail** (lecture seule) : le brouillon « GAOL v5.0.0 » a
  toujours son seul état du 13 novembre, sans destinataire ; aucun message des
  auteurs d'IBEX ni de Codac depuis 60 jours.
- **Après la fusion** : #382 à 8 h 31 UTC (`269c895`) et #383 à 8 h 48 UTC
  (`67f7073`), par le mainteneur, avant la fin de la CI de leurs commits de
  fusion (celle de `269c895` est annulée par la fusion de #383) ; les six
  workflows de chaque tête de pull request étaient au vert. Les branches
  `todo-ph-gaol-texts` et `manual-pj-coverage` ne sont plus sur GitHub.

### 3.50 Le 17 novembre : `configure-clean` supprimée, `dev` la remplace

Après la fusion de #382 et de #383, le mainteneur écrit : « La branche
configure-clean ne sert plus à rien. La branche dev a pris sa place. Tu peux
supprimer configure-clean et mettre à jour les registres », et répond aux quatre
questions de 3.49 :

- **`configure-clean` supprimée** : sur GitHub (sa pointe était `83e2f69`, ses
  deux seuls commits absents de `dev`, `ab44349` et la fusion de #321,
  retiraient
  les notes et restent sous `refs/pull/321/head`), et en local dans `GAOL_V9` et
  `GAOL_V8` (aucun commit qui n'était pas sur GitHub). La version va de `dev`
  dans `master` : l'essai de la fusion est sans conflit et donne l'arbre de
  `dev`
  (process.md §13, récrit). Les notes de travail seront dans l'arbre de `master`
  ;
  les archives des sources ne les ont pas (`export-ignore`). Les liens des
  issues #125, #136 et #67 vers la branche visent `dev`. Ce que le texte du
  dépôt dit encore de la branche (les déclencheurs de la CI, des commentaires,
  le
  chapitre 14 du manuel) est le point PJ.8 de `TODO.md`.
- **Réponse 1, `.claude/CLAUDE.md`** : « retire .claude du master. Déplace le
  fichier dans /home/jninin/Documents/WORK/DEV/GAOL. Indique également le
  nouvel emplacement dans mes paramètres de Claude par défaut ». Le fichier
  (le même sur `master` et sur `dev`, `50171bc`) est copié dans
  `/home/jninin/Documents/WORK/DEV/GAOL/CLAUDE.md`, que Claude charge depuis les
  clones, ses sous-dossiers ; `~/.claude/CLAUDE.md` a une section « Projet
  GAOL » qui le dit ; la pull request #384 le retire de `master` (le mainteneur
  la fusionne) et le même commit de registres le retire de `dev`, sans quoi la
  fusion de `dev` l'aurait remis dans `master`. Une fusion de `dev` donne
  l'arbre
  de `dev` quoi que `master` ait.
- **Réponse 2, les mesures** : « laisse les mesures actuelles » : le Mac M2 et
le
  Xeon ne sont pas refaits, ceux du 12 novembre restent.
- **Réponse 3, les issues** : « ferme ce qui n'est pas utile » : #135 (musl) et
  #137 (libieeep1788), que leurs issues recommandaient de fermer, sont fermées
  avec un commentaire (« non planifiée »). #132, #133, #134 et #138 (« rien, ou
  »
  un envoi facultatif) restent ouvertes, comme #126, #127, #129 à #131, #136,
  #175 et #125, dont l'envoi attend le mainteneur. #132, #133 et #138 sont pourtant fermées sur GitHub le 17 novembre à 9 h 28 UTC (« completed », sans commentaire), ce que la relecture du 20 novembre a trouvé (3.61).
- **La branche `todo-rosetta-diagnostic-pow2`** (#373, fermée) : supprimée sur
  GitHub à la demande du mainteneur, après avoir vérifié qu'elle est contenue
  dans `dev`. **La CI de #384** (le mainteneur écrit « #364 », dont la CI était
  verte : lu comme #384) : Linux, Linux containers et Autotools and meson au
  vert ; Windows échoue sur « Visual Studio 2022 arm64 » (Debug et Release,
  « could not find any instance of Visual Studio » : le workflow de `master`
  demande `windows-11-arm`, qui n'a plus Visual Studio 2022 ; les mêmes deux
  jobs échouent sur `master` depuis le 30 septembre, runs 36740571031 et
  36760984738) et deux jobs de macOS 14 sont annulés (runner absent). Rien ne
  vient de GAOL ni de la pull request, qui retire un fichier de notes ; la
  relance des jobs en échec échoue de la même façon (Windows, tentative 2).
  Aucun contrôle d'état n'est exigé sur `master`, et la fusion de `dev` remplace
  ces workflows.
- **Réponse 4, l'adresse de Goualard et la licence d'IBEX et de Codac** :
  « laisse, n'y touche pas » : PJ.4 et la phrase de PJ.3 sur #281 ne changent
  pas.

### 3.51 Le 17 novembre : `expr_visitor` supprimé (#385)

Le mainteneur demande « dis-moi si c'est possible de supprimer
`gaol/parser/gaol_expr_visitor.h` », puis, des trois façons que la session
décrit (A : le fichier seul, la classe dans `gaol_expression.h` ; B : les 30
`visit()` en `= 0` ; C : la classe aussi), « fais la façon C dans une nouvelle
branche en suivant la méthodologie de `process.md` » (17 novembre).

- **Pourquoi** : la couverture du 17 novembre (#383) donne 9 lignes sur 99 à ce
  fichier, parce que `expr_eval` redéfinit les 30 `visit()` de la base : les
  corps par défaut de `expr_visitor` ne servent à aucun visiteur de GAOL, et
  aucun test n'en définissait un. Le fichier faisait aussi les déclarations
  anticipées des nœuds et les 30 `using` qui exportent leurs noms dans `gaol`.
- **Les choix de la session** (sans question au mainteneur, l'option étant
  la sienne) : les définitions des `accept()` hors ligne, dans
  `gaol_expression.cpp` (`expr_eval` n'est complet qu'après
  `gaol_expression.h`), plutôt qu'en ligne dans `gaol_expr_eval.h` ; les `using`
  des nœuds dans `gaol_expression.h` ; pas de destructeur virtuel pour
  `expr_eval` ; `tests/misc.cpp` vérifie les 30 noms de nœuds (le relecteur a
  relevé qu'il n'en vérifiait que 18).
- **Ce qui casse** : `gaol::expr_visitor`, l'en-tête, et les nœuds ou visiteurs
  qu'un programme écrivait lui-même (GAOL 4 les permettait).
- **Reste à faire** : le rapport de couverture, le tableau 14.8 du manuel
  (qui cite le fichier supprimé) et le PDF, à refaire à la version (PJ) ; deux
  phrases de `doc/differences.md` (les cinq en-têtes de `gaol/parser/` sont
  quatre ; `-Wsuggest-override` pour une classe qui dérive de `expr_eval`) pour
  la synthèse ; `examples/examples.md` (ligne 601), l'histoire d'une relecture,
  nomme encore le fichier.

### 3.52 Le 17 novembre : les expressions sortent de `gaol` (#386)

Le mainteneur demande « enlève les `*_node` des namespace `gaol` et
`gaol_ieee1788` / garde uniquement `textToInterval` » (17 novembre), juste après
avoir fusionné #385, puis, à la question de la session sur la portée (les seuls
`*_node`, ou toute l'API des expressions de ces deux espaces, avec ou sans
l'installation de leurs en-têtes), répond « Tout cela, et ne plus installer les
en-têtes ».

- **Pourquoi** : `gaol_ieee1788` ne nommait aucun `*_node`, seulement les
  fonctions élémentaires, `pown(e, n)` et `pow(e1, e2)` des expressions ; `gaol`
  nommait tout, comme GAOL 4. Un programme lit une chaîne avec
  `textToInterval()`, l'arbre n'est qu'un détail du lecteur, et le garder dans
  `gaol` coûtait trois en-têtes installés, 30 `using`, 189 lignes de surcharges,
  et une ambiguïté à réparer (`gaol::sin(0.5)`, la surcharge d'expression de
  `gaol_ieee1788` selon l'ordre des inclusions). Rien dans `examples/` ni dans
  les sources de GAOL, hors le lecteur, n'utilisait ces noms.
- **Les choix de la session** : le test `expressions` se construit dans l'arbre
  avec les sources, et sort de `tests.sh` ; `misc`, `debugging`, `ieee1788` et
  `expressions` aussi prennent les en-têtes des sources ; `gaol_expression.h`
  inclut `gaol_ieee1788.h` avant ses surcharges (point du relecteur : le
  lecteur, `gaol_interval_parser.ypp`, incluait `gaol_expression.h` avant
  `gaol_ieee1788.h`, et les `using` de `gaol_ieee1788` auraient nommé les
  surcharges) ; `integer_power_exp`, le gabarit de `::gaol_detail` que seules
  les deux surcharges `gaol::pow(expression, T)` et
  `gaol_ieee1788::pown(expression, T)` appelaient (un `long`, un `unsigned` ou
  un `long long` au-delà des `int`), est supprimé avec elles.
- **La question du mainteneur sur `integer_power_exp`** (après l'ouverture de la
  pull request) : pourquoi l'avoir enlevé. Réponse de la session : il n'était
  pas dans `gaol_core` mais dans `::gaol_detail`, et plus rien ne l'appelait ;
  le coût est que les quatre cas de `tests/expressions.cpp` (`pow(x, 3L)`,
  `3000000000u`, `5000000000LL`, `pow(-x, 5000000001LL)`), les deux contrôles de
  `pown(e, n)` au-delà de 2^53 de `tests/ieee1788.cpp` et la mutation
  `pown-expression-beyond-rounded` de `tests/tools/pow/mutate.py` sont retirés,
  et que les réparations de GAOL v5 de ces exposants (un `unsigned` au-delà des
  `int` devenait un `int` négatif) n'ont plus de test. La session a proposé de
  remettre un `integer_power_exp` dans `gaol_core` avec ces tests ; le
  mainteneur a fusionné sans le demander : *écarté*, rien n'est reporté dans
  `TODO_AFTER.md`.
- **Ce qui casse** : `gaol::expression`, `expr_node` et ses 30 dérivés,
  `expr_eval`, `evaluate_expr()`, les opérateurs et les fonctions sur les
  expressions, `pow(e, n)` et `pow(e1, e2)` de `gaol`, `pown(e, n)` et `pow(e1,
  e2)` de `gaol_ieee1788`, et les en-têtes `gaol/parser/gaol_expression.h`,
  `gaol_expr_eval.h` et `gaol_eval_stack.h`, que GAOL v5 installait (le premier
  sous `gaol/` en GAOL 4). `textToInterval()`, `parse_interval()` et les
  intervalles ne changent pas.
- **Reste à faire** : le rapport de couverture, le tableau 14.8 du manuel et le
  PDF, à refaire à la version (PJ) ; `doc/differences.md`, pour la synthèse :
  les lignes sur les en-têtes de `gaol/parser/` (installés, `-Wsuggest-override`
  de `expr_eval`, les macros de `gaol_expression.h` et de `gaol_expr_eval.h`) et
  sur `gaol::sin(0.5)` et `pown(e, n)` des expressions sont périmées ;
  `examples/examples.md`, l'histoire des relectures, nomme encore ces noms et
  reste.

### 3.53 Le 17 novembre : `configure-clean` et `todo-notes/` (#387)

Le mainteneur demande « Traite PJ.8 » (17 novembre) ; la session ouvre #387,
puis lui pose, avec l'outil de questions, huit questions en deux séries ; ses
réponses étendent le point.

- **Première série** : (1) les textes qui disent les notes « seulement dans
  `dev` » (`doc/building.md`, le chapitre 2 du manuel, les commentaires des
  workflows) : « Les récrire dans #387 » ; (2) `.claude/`, qui n'existe plus
  mais que `.gitattributes`, `doc/continuous-integration.md` et les
  `paths-ignore` nomment encore : « Le retirer dans #387 » ; (3)
  `HOUSE_RULES.md`, réponse libre : « Dans #387, supprime le dossier todo-notes/
  », ses fichiers de `gcc12-aarch64/` « directement dans le corps de l'issue
  associée à ce problème sur github, ajoute-les dans des commentaires », les
  deux fichiers de `orchestration/bin/` dans `.github/scripts/`, `process.md`,
  `.gitattributes`, la regex de CPack de `CMakeLists.txt` (ligne 1694) et son
  commentaire et le `paths-ignore: 'todo-notes/**'` des cinq workflows mis à
  jour, ainsi que, par la liste du mainteneur, `process.md` (une quinzaine de
  renvois, dont §2, §3.3, §7.1 et §7.8), `doc/continuous-integration.md` (ligne
  19), `TODO.md` (lignes 157 et 271), `TODO_AFTER.md` (lignes 101, 228 à 233,
  245 et 730) et `STEP.md` ; (4) la suite après la fusion : « Registres, puis
  j'attends ».
- **Seconde série**, sur ce que #387 laissait ouvert : `check_branch` et
  `gcore` dans les archives des sources, `check_branch` nommant `TODO.md` :
  « Sortir le nom de `TODO.md` du code » ; `gcore`, qui fait
  `.github/corelocks/` quand il tourne dans l'arbre : « Ajouter à
  `.gitignore` » ; la phrase de
  `doc/differences.md` (ligne 2569), normalement laissée à la synthèse : « Le
  corriger dans #387 » ; l'issue choisie pour la recette de GCC 12.2 : « Oui,
  #374 en commentaires ».
- **Les choix de la session** : l'issue « associée » à `gcc12-aarch64/` est #374
  (le défaut de GCC 12.2 pour aarch64, dont la recette sert à reproduire le code
  faux), les trois fichiers (`README.md`, `Dockerfile`, `cross-test`) y sont en
  trois commentaires et non dans le corps, qui est le texte du rapport pour GCC
  ; `HOUSE_RULES.md` est supprimé avec le dossier ; `.claude` reste dans la
  liste générique des dossiers d'outils de CPack (`.vscode`, `.idea`...), qu'un
  `.claude/settings.local.json` local ne doit pas faire entrer dans l'archive ;
  `TODO_DONE.md` n'est pas touché ; `check_branch` signale désormais aussi
  `TODO_AFTER.md`, `TODO_DONE.md`, `process.md` et `STEP.md` dans une branche,
  ce que le §7.5 demande déjà d'éviter, et `doc/differences.md` pour une branche
  qui n'est pas du manuel.
- **Pièges** : `check_branch` refuse un sujet de commit qui contient `.claude`
  (« credits Claude ») ; un sujet de 102 caractères non poussé se refait par
  `cherry-pick` sur le parent, sans `rebase -i`, en vérifiant que l'arbre est
  identique ; un push sur une branche de pull request annule la CI de la tête
  précédente (`concurrency`), et l'annulation d'un job fait échouer le résumé
  de `Performance` ; l'arbre GAOL_V9 est passé sur `master` pendant le travail
  (un autre acteur, après le dernier commit de la session) : les registres sont
  faits dans un clone du scratchpad.
- **Reste à faire** : le PDF du manuel et le tableau 14.8 de couverture, avec
  les mesures, à refaire à la version (PJ) ; rien n'est reporté dans
  `TODO_AFTER.md`.

### 3.54 Le 17 novembre : la préparation de la version (PJ.3, #388)

Le mainteneur demande « Traite PJ.3 » (17 novembre), puis écrit « j'ai
fusionné » une fois #388 fusionnée. PJ.3 est la fusion de `dev` dans `master`
et l'étiquette (3.36) : la pull request vers `master` est ouverte et fusionnée
par le mainteneur, et la session ne pose l'étiquette que sur son mot. La session
prépare donc ce qui se prépare :

- **Ce qui est refait** : la couverture et le PDF, « une seule fois, à la
  version » (*décidé le 16 novembre*), par #388 : le rapport de `coverage/`
  était déjà fait (7.53), il manquait le tableau 14.8 et le PDF ; les temps de
  PJ.2 ne sont pas refaits (*décidé le 17 novembre*).
- **L'essai de la fusion** de `dev` dans `master` (`git merge-tree`, `dev` à
  `9665f49` puis à `fc8b9ac`) : sans conflit, l'arbre est celui de `dev`
  (`f54f1de`, puis `54ed853`).
- **Le texte de la pull request vers `master`** est écrit (le titre « GAOL
  v5.0.0 : fusion de `dev` dans `master` », ce que `master` reçoit : 2 333
  commits de `dev` et 980 fichiers changés, quatre commits de `master` que `dev`
  n'a pas, ceux de `.claude/CLAUDE.md` ajoutés puis retirés par #384 ; les notes
  dans l'arbre, pas dans les archives ; les workflows de `dev` qui remplacent
  ceux de `master` ; les questions ouvertes, la licence de #281 et l'annonce de
  PJ.4) ; la session ne l'ouvre pas (*décidé le 12 novembre*) et n'a pas rempli
  sa ligne « CI de `dev` », qui attend un commit vert.
- **L'étiquette** : annotée comme `v4.3.2` (de Jordan08, un message d'une ligne
  : « GAOL 4.3.2: the intersection of disjoint intervals is the empty set »),
  sur le commit de fusion, sur le mot du mainteneur ; `release.yml` vérifie
  qu'elle est sur `master` et qu'elle est la version de `VERSION.txt`. Le
  message proposé par la session, « GAOL 5.0.0: CORE-MATH bounds, IEEE
  1788-2015, three alike builds, a new manual », attend sa réponse.
- **La CI** : celle du commit de fusion de #387 (`8a308a7`) a eu deux jobs de
  macOS (« macOS 26 universal, CMake and meson, and Rosetta » et « macOS 15
  arm64 ») qui n'ont jamais eu de runner (« The job was not acquired by Runner
  of type hosted even after multiple attempts » : aucune étape ne s'est
  exécutée) ; la session les a relancés (tentative 2, `rerun-failed-jobs` par
  l'API REST) et le push de #388, que le mainteneur a fusionnée aussitôt, a
  annulé ce run (`concurrency`). La version attend une CI verte au commit de
  fusion de #388.
- **Pièges** : `check_branch` refuse un sujet de commit qui contient
  « regenerated with » (il cherche `generated with`) : écrire « regenerated,
  with » ; deux sujets de 101 et de 88 caractères, le premier refait par
  `cherry-pick` sur le parent comme en 3.53.
- **Reste à faire** : la CI de `dev` verte à `fc8b9ac` ; la pull request de
  `dev` vers `master` (le mainteneur) ; l'étiquette `v5.0.0` sur son mot, avec
  le message de l'étiquette ; PJ.4 (l'annonce à Frédéric Goualard, dont
  l'adresse manque) ; la licence de #281 (les auteurs d'IBEX et de Codac).

### 3.55 Le 17 novembre : les réponses sur la version (PJ.3, PJ.4)

Le mainteneur demande à la session si elle a des questions, avec quatre
réponses proposées par question ; la session lui en pose quatre, que la
préparation de la version laisse ouvertes, et il répond :

- **Le message de l'étiquette `v5.0.0`** : « Ma proposition » : « GAOL 5.0.0:
  CORE-MATH bounds, IEEE 1788-2015, three alike builds, a new manual », une
  ligne comme `v4.3.2` (« GAOL 4.3.2: the intersection of disjoint intervals is
  the empty set »), pour `git tag -a` sur le commit de fusion, sur son mot.
- **La licence des cas d'IBEX et de Codac (#281)** : « Publier sans attendre » :
  la version n'attend pas la réponse des auteurs (aucune depuis plus de 60
  jours), l'en-tête seul reste (2 et 5 novembre) ; ce qui reste à décider à leur
  réponse était dans `TODO_AFTER.md` 1.8, retiré le 29 novembre (7.77).
- **L'adresse de Frédéric Goualard (PJ.4)** : « Reporter (créer une issue) » :
  l'annonce attend l'adresse et la version. La session crée l'issue #389, en
  français, sans l'adresse (celle de #128 est une donnée d'un tiers, qu'une
  nouvelle issue publique n'a pas à répéter), et non en rouvrant #128, que le
  mainteneur a fermée le 18 octobre quand son texte est passé dans `TODO.md` ;
  le point sort de `TODO.md` pour `TODO_AFTER.md` 1.7 (2.6 renvoie à #389),
  retiré le 29 novembre (7.77).
- **La CI de macOS de `dev`** : « Ouvrir quand même, CI de la PR » : si les jobs
  de macOS n'ont pas de runner, le mainteneur ouvre la pull request vers
  `master`, dont la CI (les huit workflows) fait foi, et le texte de la pull
  request, que la session tient prêt, dit la CI de la pull request et non celle
  de `dev` ; ses dépendances sont vides (#388 est fusionnée).
- **Reste à faire** : la pull request vers `master` (le mainteneur), l'étiquette
  sur son mot, PJ.4 après la version.

### 3.56 Le 17 novembre : `dev` dans `master`, et l'étiquette (#390)

Le mainteneur écrit « ouvre la PR dev -> master » (17 novembre), puis « j'ai
fusionné » ; à la question de la session (l'étiquette maintenant ?) il répond
« Attendre la CI de master (Recommandé) », puis ajoute : « fait la modif des
registres sur master également avant de poser l'étiquette. Pour poser
l'étiquette, attends que toute la CI soit verte. Relance les job si
nécessaire. »

- **La pull request** : la session l'ouvre cette fois, sur sa demande explicite,
  alors que les registres disaient (3.36) qu'il l'ouvre et la fusionne lui-même
  ; elle ne la fusionne pas, et garde la règle pour la suite (ni ouvrir ni
  fusionner `dev` dans `master` sans sa demande).
- **Les registres dans `master`** : `master` n'accepte que des pull requests
  (règle « master verif »), la session fait donc les registres sur `dev` (un
  commit direct, 7.57) puis ouvre une pull request de `dev` vers `master`, #391,
  que le mainteneur fusionne ; l'étiquette est posée sur son commit de fusion.
  Les registres y disent la fusion de #390 et que l'étiquette suit sur ce
  commit.
- **L'étiquette** : annotée, de Jordan08, « GAOL 5.0.0: CORE-MATH bounds, IEEE
  1788-2015, three alike builds, a new manual » (3.55), seulement quand toute la
  CI est verte : celle du commit de fusion de #390 sur `master` (six workflows)
  et celle de #391 (les cinq workflows qu'une pull request lance sur un
  changement de notes ; Manual, Release et Performance ne tournent pas, leurs
  chemins ne changeant pas) ; les jobs qui n'ont pas eu de runner sont relancés
  par `rerun-failed-jobs` (API REST) ; une vraie erreur est remontée, jamais
  affaiblie. Un push sur `master` qui ne change que `TODO*.md` et `process.md`
  ne lance rien (`paths-ignore`), mais la pull request relance cinq
  workflows, les `paths-ignore` ne couvrant que `push`.
- **Pièges** : tant que #391 est ouverte, la tête étant `dev`, aucun push sur
  `dev` (il relancerait sa CI) ; Performance de #390 est rouge par construction
  (2.3).
- **Reste à faire** (le 17 novembre au soir) : la CI verte, la fusion de #391
  par le mainteneur, puis l'étiquette, le suivi de `release.yml` (le job `tag`,
  puis les trois paquets, la Release) et les registres de l'étiquette ; PJ.4
  après la version (#389). Fait le 18 novembre : 3.57.

### 3.57 Le 18 novembre : PJ faite, l'étiquette `v5.0.0`

Le mainteneur, la CI de #391 étant verte, demande : « met à jours les registre
comme si PJ est fini directement dans la PR #391. Pour que tout soit bon dès la
fusion du master, vu que l'on ne peux pas faire de push directe dans le master
».

- **Les registres écrits d'avance** : `master` n'accepte que des pull requests
  (3.56), donc rien ne peut y entrer après l'étiquette sans une pull request de
  plus. La session pousse sur `dev`, la tête de #391, un commit (7.58) qui dit
  la tâche PJ faite : #391 fusionnée, l'étiquette `v5.0.0` posée sur son commit
  de fusion (finalement celui de #399, 3.61), la Release lancée par
  `release.yml`. Elle écrit ces faits avant
  qu'ils soient vrais : la fusion par le mainteneur, la CI verte de la nouvelle
  tête et l'étiquette viennent après le commit. Ce commit relance la CI de #391
  (cinq workflows), qui reste la condition de l'étiquette (3.56). Les issues
  #179 et #178 ne sont mises à jour qu'après l'étiquette.
- **Ce que disent les registres** : `TODO.md` n'a plus de tâche (le tableau et
  la tâche PJ sont retirés, le texte du point 34 est dans la section 5, point
  Y) ; `TODO_AFTER.md` garde ce qui vient après la version (1.6 le ménage de la
  fin, 1.7 l'annonce à Frédéric Goualard, 1.8 la licence de #281 ; 1.7 et 1.8
  sont retirés le 29 novembre : 7.77) ; `process.md` (§1, §12 et §13) dit la
  version publiée.
- **Ce que porte l'étiquette** : le code, les tests, la documentation et le
  manuel de `fc8b9ac` (#388 : le tableau de couverture, 97,5 % des 7 822 lignes
  de `gaol/`, et le PDF de 389 pages), et ceux de #392, que le mainteneur a
  fusionnée dans `dev` le 18 novembre à 11 h 56 UTC (`cb2474b`), après la
  rédaction de ces registres et avant la fusion de #391, dont la tête est `dev`
  (3.58), puis ceux de #395 (le 18 novembre à 14 h 48 UTC : `performance.yml`
  et `doc/continuous-integration.md`, 2.3), puis ceux de #393 (9 h 58 UTC) et de
  #396 (11 h 25 UTC : les sources du manuel, et son PDF refait, 395 pages),
  fusionnées le 19 novembre (3.59) ; les
  trois commits de notes qui suivent `fc8b9ac` (`b2f04bf`,
  `c38417e`, `5b4cb29`), puis celui de 7.58, n'ont changé que `TODO*.md` et
  `process.md`, que `.gitattributes` prive des archives. La
  couverture et le PDF sont refaits le 19 novembre (7.61 et 7.62 : 97,6 % des 8 077
  lignes de `gaol/`, le manuel de 395 pages) ; les temps de PJ.2 ne le sont pas
  (*décidé le 17 novembre*, 3.55). Les trois archives des sources valent donc
  `git archive HEAD`, que `buildsystems-dist` contrôle.
- **L'étiquette** : annotée, de Jordan08, « GAOL 5.0.0: CORE-MATH bounds, IEEE
  1788-2015, three alike builds, a new manual » (3.55), posée par la session sur
  le commit de fusion de #399 (3.61 ; elle était prévue sur celui de #391, que le
  mainteneur a fusionné le 19 novembre sans qu'elle y soit posée, puis sur ceux
  de #397 et de #398) quand toute la
  CI est verte (celle de `master`, six workflows, et celle de la pull request),
  les jobs sans runner relancés par `rerun-failed-jobs`. Elle lance `release.yml` : le job `tag` (le commit est
  sur `master`, l'étiquette vaut `VERSION.txt`), les trois paquets (le `.deb`,
  le `.pkg` de macOS, l'installateur `.exe` de Windows) et la GitHub Release
  (3.36).
- **Après la version** : `dev` reste la branche du développement, `master` ne
  reçoit que les versions (process.md §13). Restent l'annonce à Frédéric
  Goualard (#389, `TODO_AFTER.md` 1.7), la licence des cas d'IBEX et de Codac
  (1.8, #281) et le ménage de la fin (1.6) : rien n'y est fait sans le
  mainteneur, qui a retiré 1.7 et 1.8 le 29 novembre (7.77).

### 3.58 Le 18 novembre : les mingw-w64 dont la bibliothèque est fausse (#392)

Le mainteneur demande si GAOL v5 fonctionnera sur toutes les CI actuelles de
Codac et d'IBEX, puis quelles versions de MinGW-w64 de Chocolatey conviennent,
leurs dates, « explique en détail le problème de mingw-w64 11 » et « est-ce
qu'il y aurait un moyen de contourner le bug de fma et de round ? » ; la session
propose `gaol_round()` et l'exigence de `-mfma`, et il répond « fait une PR avec
la proposition de contournement de round() » (18 novembre).

- **La réponse sur IBEX et Codac** : non en l'état, sans rien avoir construit
  (process.md §4.11) : ni IBEX (`ibex-lib`, `master`) ni Codac 2 n'utilisent
  GAOL v5 dans leur CI, ils embarquent GAOL 4.2.3alpha0 et mathlib (IBEX dans
  `interval_lib_wrapper/gaol/3rd/`, Codac par le fork `lebarsfa/ibex-lib`,
  étiquette `ibex-2.8.9.20260819`, `GAOL-master.zip` et `mathlib-master.zip`),
  et le CMake d'IBEX ne cherche un GAOL externe que si mathlib est trouvé. Les
  configurations de Codac (`unixmatrix.yml`) que GAOL v5 refusait : MinGW-w64
  11.2, 12.2 et 13.2 de Chocolatey en x64 et 11.2 en x86. Rien n'a été envoyé à
  ces projets ni vérifié sur eux.
- **Le défaut** : `math/fma.c` et `math/round.c` de mingw-w64, le même code des
  versions 9 à 13, sont dans `src_libmingwex` des versions 9, 10 et 11
  (`mingw-w64-crt/Makefile.am`), que tout programme lie, UCRT compris, et dans
  `src_msvcrt_common` à partir de la 12, la bibliothèque de `msvcrt.dll`
  seulement : une toolchain UCRT de la 12 ou plus prend ceux de `ucrtbase.dll`,
  une toolchain liée à `msvcrt.dll` (MSYS2 MINGW64 et MINGW32, les compilateurs
  croisés) garde ceux de mingw-w64. Ce `round()` est `ceil(x)` moins 1 si la
  différence, calculée en doubles, dépasse 1/2 : il est faux pour
  ±0x1.fffffffffffffp-2 dans tous les sens sauf vers le haut, et donne le
  mauvais signe d'un zéro vers le bas. Ce `fma()` additionne les quatre produits
  des moitiés avec quatre arrondis. Les paquets de Chocolatey :
  `11.2.0.07112021` est WinLibs (GCC 11.2, mingw-w64 9, msvcrt) ;
  `12.2.0.03042023` est MinGW-Builds `rt_v10-rev2` mais ses en-têtes disent la
  version 11 ; `13.2.0` est `rt_v11-rev0`, la version 11 aussi ; les dates de
  Chocolatey sont celles de la mise en ligne, non de la sortie de GCC.
  `__builtin_round` est appelé par `pow.c` (argument au moins 1 : le `round()`
  de mingw-w64 y est exact) et par le repli `roundeven_finite()` de quinze
  sources de CORE-MATH, utilisé sans AVX ni SSE4.1 ni ARMv8 (avec `GAOL_FMA` à
  OFF) : là le défaut se voit.
- **Les décisions du mainteneur** (les questions de la session, le 18 novembre)
  : mingw-w64 12 et plus lié à `msvcrt.dll` (MSYS2 MINGW64, les compilateurs
  croisés) reste **accepté** avec `-mfma`, la cause étant la même que pour les
  versions avant 12 ; **pas de `fma()` logicielle** dans cette session (« Ne pas
  la faire ») ; `doc/differences.md` et le `ChangeLog` sont **corrigés dans #392
  même**, une exception à la procédure (§7.5), comme #290 ; **un seul en-tête C
  partagé**, installé, pour le prédicat (`gaol/gaol_mingw_own_math.h`), à la
  place de trois copies (`gaol_config.h`, le port de CORE-MATH, le test),
  qu'aucun test ne rapprochait.
- **Ce qui reste ouvert** : #393 (hors des points : `gaol_fma()`, le `fma()`
  calculé avec des entiers, pour les mingw-w64 avant 12 et Cygwin sans FMA ;
  `mingw-soft-fma`) a été ouverte par la session « mingw FMA » sur une demande
  explicite du mainteneur dans sa session (« fait une PR avec la proposition de
  contournement avec un FMA logiciel, part de mingw-round »), alors qu'il avait
  répondu « Ne pas la faire » dans celle-ci ; la session lui a transmis cette
  réponse pour qu'il tranche, et #392 ne dépend pas de #393. #393 est fusionnée le
  19 novembre (3.59) ; la question de #205 (`TODO_AFTER.md`, mingw-w64 11
  accepté sans FMA sur x86 32 bits) n'est pas touchée par #392, et close par
  #393. Le rapport de couverture (`coverage/README.md`) ne comptait pas
  `gaol_round.h` ni `gaol_mingw_own_math.h` : refait le 19 novembre (7.62).
- **L'étiquette `v5.0.0`** : #392 est entrée dans `dev` le 18 novembre à 11 h 56
  UTC pendant que #391, dont la tête est `dev`, était ouverte : à la fusion de
  #391, `master` et l'étiquette reçoivent aussi le code, les tests et les textes
  de #392 ; les registres écrits d'avance en 3.57 le disaient autrement (trois
  commits de notes seulement après `fc8b9ac`), corrigés ici. La CI de la tête de
  #391 (`cb2474b`) se relance.

### 3.59 Les 18 et 19 novembre : le `fma()` logiciel (#393)

- **La demande** (le 18 novembre, la session « mingw FMA ») : « fait une PR avec
  la proposition de contournement avec un FMA logiciel, part de mingw-round »,
  alors que la session de #392 avait entendu « Ne pas la faire » ; le mainteneur
  tranche en demandant la pull request. #392 ne dépend pas de #393.
- **Les réponses du 18 novembre** : le job « macOS 26, Xcode universal and arm64 »,
  annulé sans runner par un GitHub saturé, est relancé jusqu'à la troisième
  tentative (« Attendre la tentative 3 ») ; deux configurations i386 de plus
  dans `containers.yml` (« Ajouter aussi GCC 15 i386 ») ; essayer GCC 15 sur i386
  et compléter l'issue #394, sans rien envoyer à GCC ; #393 laissée ouverte
  (« La laisser ouverte »). Puis, sur sa demande, lever le refus de mingw-w64 pour
  ARM 64 bits avant la version 12 : un job de CI sur un runner Windows 11 ARM avec
  llvm-mingw (la 20230320 : mingw-w64 11, dont le `fma()` est l'instruction
  `fmadd` : lu, et vérifié par un test), un test qui prouve que c'est
  l'instruction fusionnée, et le `#error` restreint à l'ARM 32 bits et aux
  cibles non testées.
- **Les mesures et les décisions du 19 novembre** : « implémente la piste 1+2+3
  plafond » (les deux premiers chemins rapides et `gaol_fma_upward()` qui suppose
  le sens vers le haut) ; la variante qui lit MXCSR et garde le code général hors
  ligne, juste dans les quatre sens, a été proposée (-21 % pour `tan`, -50 % pour
  `log` contre -37 % et -38 %), et le mainteneur a choisi le **plafond littéral**,
  sachant qu'il fait sauter une vingtaine de vérifications de CORE-MATH dans un
  autre sens là où `GAOL_SOFT_FMA` vaut 1 (annoncées huit). La lecture de MXCSR
  coûte environ 2 à 3 ns par appel pour `tan` et `pow(x, 3)`, rien pour `exp`,
  `sinh` et `log` (estimation, `stmxcsr` seule non isolée). « Un troisième chemin
  pour `tan` » (grandeurs voisines sans annulation, exact sur 128 bits) : `tan`
  304 -> 253 ns, `pow(x, 3)` 45 -> 37. « Exporte `gaol_fma()` dans le namespace
  `gaol` et `gaol_ieee1788` » : le nom `gaol_fma` (non `fma`, ambigu avec `std::fma`
  sous `using namespace gaol; using namespace std;`), et l'exemple 13 le passe de
  `std::fma` à `gaol::gaol_fma`, dans cette PR. Le refus de mingw-w64 pour ARM est
  testé avec des macros simulées sur x86, non avec une vraie toolchain : les
  textes qui disaient « non testé » sont corrigés. Le tableau de coût, avec GAOL
  4 et GAOL 5 avec FMA, est dans `doc/differences.md` et la description de la PR.
  Des mutants sont essayés sur le test du dépôt : sept sur sept du troisième chemin
  tués.
- **La suite, tranchée par le mainteneur le 19 novembre** : les registres
  directement dans un commit sur `dev` (7.60) ; une mesure sur le Xeon de la session
  Boulot6, plus proche d'un processeur ancien ; les sources `.tex` du manuel
  corrigées maintenant, le PDF à la version ; le défaut de GCC pour i386 laissé
  dans #394 seulement (aucun rapport à la Bugzilla de GCC).
- **La mesure du Xeon (Boulot6, 19 novembre)** : Intel Xeon E3-1220 v6 à 3,00 GHz
  (Kaby Lake, 4 cœurs), gouverneur `powersave` (non changé, la fréquence réelle non
  mesurée), g++ 13.3, le banc sur le cœur 0, médiane de six passes de 3000 blocs,
  l'avant (`90904b92`) et l'après (`53db4900`) construits avec `gaol_fma()`. Le gain
  tient : `tan` 691 -> 340 ns (-51 %, le i7 : -48 %), `log` 401 -> 212 (-47 %, -39 %),
  `pow(x, 3)` 115 -> 54 (-53 %, -51 %) ; contre l'instruction (42, 40 et 17 ns), le
  logiciel reste 8,1, 5,3 et 3,3 fois plus lent (le i7 : 8,7, 5,8 et 3,4). Les
  opérations sans `fma()` varient de -5 à -14 % : l'écart de placement du code entre
  les deux constructions, non un gain. Dispersion entre les passes : 1 % au médian,
  14 % au plus, venu de la colonne de l'instruction (un saut à la cinquième passe de
  `tan`, `sin` et `cos`) ; pour l'avant et l'après, 3,6 % au plus. Un processus
  `tracker-miner-fs-3` à 98 % d'un cœur sur la machine, non surveillé en continu.
- **La pull request #396** (les sources du manuel, `manual-fma-393`, vers `dev`, le
  19 novembre) : `02_installation.tex`, `04_rounding.tex`, `14_tests_ci.tex` et
  `15_migration.tex` alignés sur `doc/three-builds.md`, `continuous-integration.md`,
  `tests.md` et `differences.md` (les refus réduits aux mingw-w64 pour ARM, le refus
  testé par des macros, `gaol_fma()`, ses chemins rapides, le tableau du coût, les
  jobs, les scripts `check-no-fma-call.sh` et `check-arm64-fma.sh`) ; le manuel
  compile ; `11_accuracy.tex` et `12_computing.tex` parlent de `std::fma` pour
  les noyaux, laissés. Le mainteneur la fusionne à 11 h 25 UTC (`a30f7dd`, 2.3) ;
  le PDF est refait ensuite (7.61).
- **La CI de `dev` à `53db490`** : Linux containers, Windows, Autotools and meson
  verts ; Linux a échoué sur un job d'infrastructure (le miroir apt d'Ubuntu,
  « File has unexpected size … Mirror sync in progress? », GCC 9 sans
  `__builtin_roundeven`), vert à la relance ; macOS : « macOS 15 arm64 (4
  configurations) » annulé sans runner après 68 minutes en file (aucune étape),
  relancé, puis annulé de nouveau par le push de la fusion de #396 (`concurrency`).
- **La couverture** : refaite le 19 novembre, sur la demande du mainteneur (« refais
  la couverture maintenant dans la PR #391, n'oublie pas d'inclure les autres
  archi NEON et AVX512, utilise les sessions Boulot6 et MACarm5 », 7.62) : le
  rapport ne comptait ni `gaol/math/gaol_fma.h` ni `gaol_round.h` ni
  `gaol_mingw_own_math.h`.
- **Ce qui reste ouvert** : des chemins rapides
  pour x86 32 bits (MSYS2 MINGW32 et les mingw-w64 32 bits, sans `__int128`,
  restent à 21 ns par appel) ; `tan` reste à 253 ns contre 29 avec l'instruction ;
  la question ouverte de #205 (une pull request fusionnée le 27 octobre) est
  close par #393 (`TODO_AFTER.md` 3.5).
- **#391** : #393 est entrée dans `dev` le 19 novembre à 9 h 58 UTC pendant que
  #391, dont la tête est `dev`, est ouverte : à sa fusion, `master` reçoit aussi
  le code, les tests et les textes de #393 ; les registres de 3.57 et 3.58 le
  disent pour #392. Sur la demande du mainteneur, la CI de la pull request #391
  (les workflows de l'évènement `pull_request`, relancés par la fusion de #393)
  est annulée, et celle de `dev` (les workflows de `push`) est laissée. Le
  mainteneur fusionne #396 dans `dev` à 11 h 25 UTC : sa tête devient `a30f7dd`,
  et le manuel entre dans `master` avec le reste. Chaque push sur `dev`, même de
  notes, relance la CI de #391 (les `paths-ignore` ne couvrent que les pushes) :
  le commit de 7.61, avec le PDF, la relance une fois de plus, tous les jobs
  étant encore en file.

### 3.60 Le 19 novembre : les paquets avec FMA, et le `.pkg` pour macOS 15 (#397 et #398)

Le mainteneur fusionne #391 le 19 novembre à 16 h 11 UTC (`a3428f2`, l'arbre de
`dev`) ; la CI de `master` est verte (six workflows, 61 contrôles) et la session
dit qu'il ne manque que l'étiquette. Il pose alors des questions sur ce que
contient la version, auxquelles la session répond avant de rien changer :

- **Les archives** : celle de `git archive` de `master` (l'« Source code » de
  GitHub) a 780 fichiers, 21 Mo, sans `TODO*.md`, `STEP.md`, `process.md` ni
  `.gitattributes` ; un configure de CMake depuis elle donne `GAOL_VERSION
  "5.0.0"`. Les trois paquets sont `libgaol-dev_5.0.0_amd64.deb`,
  `gaol-5.0.0-macos-arm64.pkg` et `gaol-5.0.0-windows-x64.exe` (les options de
  chacun sont dans `release.yml`). Le `.deb` a 24 fichiers : 18 en-têtes (ceux
  que `gaol_interval.h` et `gaol_ieee1788.h` incluent ; ceux de `gaol/math/` et
  de `gaol/float/` ne sont pas installés), les 4 fichiers de CMake, `libgaol.a`
  (statique, 1 928 672 octets) et `gaol.pc`.
- **Le `.pkg`**, listé par la session MACarm5 sans l'installer (669 758 octets,
  sha256 `c39e4964…`, non signé) : 24 fichiers sous `/usr/local`, dont 18
  identiques au `.deb` (17 en-têtes et `gaolConfigVersion.cmake`) et 6 propres à
  l'architecture et au préfixe (`gaol_configuration.h` : NEON au lieu de SSE2 et
  SSE3, `libgaol.a` arm64 de 1 190 936 octets, `gaol.pc`, `gaolConfig.cmake`,
  `gaolTargets.cmake`, `gaolTargets-release.cmake`). Il est compilé avec Apple
  clang 21.0.0 (clang-2100.1.1.101), Xcode 26.6, sur l'image `macos-26-arm64` du
  2 novembre ; aucun script d'installation, aucune contrainte de système dans
  `Distribution`.
- **macOS 27 en runner** : l'étiquette `macos-27` n'existe pas (le 31 octobre
  aucun exécuteur ne la servait, #276 ; le job est passé sur `xcode-27` le 1er
  novembre, 3.12) ; le runner de macOS 27 est `xcode-27`, une image en aperçu (macOS 27.0.1, Xcode 27), déjà celle du job
  macOS 27 de `macos.yml`. La session ne le conseille pas pour le paquet :
  aperçu, et surtout aucune cible de déploiement n'était fixée. MACarm5 mesure
  que les 54 objets de `libgaol.a` du `.pkg` sont en `minos` 26.0 (SDK 26.5) et
  que `ld` donne 50 avertissements (« built for newer macOS version ») à qui se
  lie pour macOS 15, le programme se liant et tournant.

Les décisions du mainteneur :

- **FMA dans les paquets x86-64** (« fait en sorte d'avoir GAOL_FMA=ON dans le
  .deb. Tu peux le mettre par défaut », puis « pareil pour le .exe, il faut
  GAOL_FMA=ON ») : `release.yml` ne donne plus `-DGAOL_FMA=OFF` au `.deb` ni au
  `.exe` ; FMA est pris là où le runner l'exécute, `-mfma` pour le `.deb` et
  `/arch:AVX2` pour le `.exe` (le journal du job Visual Studio 2026 x64 de la CI
  du 19 novembre donne « Fused multiply-add flags: /arch:AVX2 » sur l'image
  `windows-2025-vs2026`, celui d'une configuration locale « -mfma »), et ces
  flags sont ceux du `gaol.pc` et du paquet CMake, donc du code qui l'utilise.
  `-DGAOL_PREFER_AVX512=OFF` reste. Une étape lit le journal de configure et
  échoue si la ligne ne porte pas le flag : sans elle, un runner sans FMA
  donnerait en silence un paquet sans FMA, plus lent, et aucun test ne le dirait
  (essai local : la ligne passe avec FMA, échoue avec `-DGAOL_FMA=OFF`). Le prix
  : ces deux paquets ne tournent plus que sur les processeurs qui ont les
  instructions, et AVX2 (Intel Haswell et AMD Excavator, 2013-2015, et plus ;
  `/arch:AVX2` prend AVX2, et le GCC du runner vise x86-64-v3 : voir la puce
  suivante). Le gain, sur l'i7-1185G7, GCC 15, contre le
  `fma()` logiciel (3.59) : `tan` 253 ns contre 29, `log` 169 contre 29, `pow(x,
  3)` 37 contre 11. `doc/building.md` et le `ChangeLog` le disent ; un `.deb` et
  un `.exe` sans FMA, pour les autres processeurs, sont reportés
  (`TODO_AFTER.md` 5.21).
- **Ce que la CI de #397 montre du `.deb`** : son `libgaol.a` (1 928 672 octets,
  sha256 `70e3803b…`) est identique, octet pour octet, à celui du `.deb` de
  #391, construit avec `-DGAOL_FMA=OFF` et des flags de FMA vides (le journal de
  configure le dit) ; tous deux ont 1 636 lignes de FMA (`vfmadd`, `vfmsub`,
  `vfnmadd`), 2 888 lignes d'instructions BMI et des instructions AVX2 sur
  entiers, alors qu'un `libgaol.a` local `-DGAOL_FMA=OFF` n'a ni FMA ni `ymm` (7
  lignes du motif BMI, 2 122 872 octets) et qu'un `libgaol.a` local par défaut
  (`-mfma`) a les 1 636 lignes de FMA et ces 7 lignes de BMI. Le GCC de l'image
  `ubuntu-26.04` du 11 novembre (GCC 15.2.0, les paquets en variante `amd64v3`
  d'après les journaux d'apt) vise donc x86-64-v3 par défaut ; le GCC local, du
  même numéro de version, vise `x86-64` (déduit : ce GCC du runner n'est pas
  inspecté directement). Le `.deb` de #391 n'était donc déjà pas pour tout
  processeur : il demandait AVX2, BMI et FMA, et `-mfma` n'ajoute que les flags
  du `gaol.pc` et du paquet CMake. Les textes de #397, qui disaient AMD
  Piledriver pour le `.deb`, sont corrigés par #398. Le mainteneur choisit, entre «
  x86-64-v3 explicite », « FMA seul : `-march=x86-64` et `-mfma` » et « laisser
  tel quel, corriger les textes » : **laisser tel quel** (la session
  recommandait le premier) ; si GitHub ou Canonical change le GCC par défaut du
  runner, le `.deb` change sans que rien le dise. Le manuel et `doc/building.md`
  disent que `-DGAOL_FMA=OFF` fait un paquet pour tout processeur : faux avec un
  compilateur qui vise plus haut par défaut, reporté (`TODO_AFTER.md` 5.21, le PDF
  est à refaire alors). #398 ajoute le `-march=x86-64` à la section des paquets
  de `doc/building.md` ; d'autres phrases de ce fichier et du manuel le disent
  encore (5.21, revu le 3 décembre : 3.77).
- **La fusion de #397 et la correction (#398)** : le mainteneur fusionne #397 le
  19 novembre à 20 h 22 UTC (`f4b691d`, tête `54dc207`), pendant que la session
  mesure le `libgaol.a` du `.deb` ; le commit de correction des textes, poussé
  après, n'est pas dans `master` (la branche, supprimée à la fusion, est recréée
  par ce push ; la description de #397 le dit). La session demande : étiqueter
  sur `f4b691d` (la Release dit le bon prérequis, mais l'archive des sources de
  v5.0.0 garde les phrases fausses) ou corriger d'abord ; réponse du mainteneur
  : « Corriger d'abord (#398) ». #398 part d'une branche neuve,
  `release-fma-texts`, de `f4b691d`, avec ce commit et les registres, qui disent
  #397 fusionnée et l'étiquette sur le commit de fusion de #398.
- **Le `.pkg` pour macOS 15 et plus** (réponse « Cible 15.0 », la session ayant
  proposé 15.0, « ne pas changer » ou 26.0 explicite) :
  `-DCMAKE_OSX_DEPLOYMENT_TARGET=15.0`, le `.pkg` restant construit sur
  `macos-26`, et une étape lit `otool -l build/libgaol.a` : tous les `minos`
  doivent valoir 15.0. MACarm5 le mesure avec le CMake de `master` : 54 objets
  en 15.0, 0 avertissement de `ld` pour un programme lié avec
  `-mmacosx-version-min=15.0`, contre 50 sans la cible ; la commande de l'étape
  donne le bon format. L'exécution sur macOS 15 n'est pas mesurée (aucun Mac n'y
  était, `nm -u` n'est pas lu).
- **Le chemin** (réponse « PR directe vers master ») : la branche
  `release-fma-packages`, à partir de `a3428f2`, vers `master`, sans passer par
  `dev` ; sa CI est celle de la pull request, où le workflow Release construit
  les trois paquets, installe chacun et refait les tests avec lui, la pull
  request changeant `release.yml`. Le mainteneur la fusionne le 19 novembre à
  20 h 22 UTC (`f4b691d`), avant le commit de correction de la puce suivante ;
  l'étiquette `v5.0.0` est prévue sur le commit de fusion de la dernière pull
  request (#399, 3.61), non sur celui de #391 que 3.57 prévoyait. `dev` n'a pas ces
  commits, ni ceux de #398, ni la fusion de #391 : une fusion de `master` dans
  `dev` les lui donnera, et reste à faire (celle du mainteneur, `0173d0a`, le 19
  novembre à 11 h 57 UTC, avant #391, n'apportait que `313ef2d` : 7.62).
- **Après l'étiquette** (réponses aux questions de la session) : l'étiquette, la
  Release avec ses trois paquets, puis la correction des issues #179 et #178
  (registres), pas avant ; le texte de la Release est un court paragraphe en
  anglais (trois ou quatre lignes : ce qui change, la compatibilité avec GAOL 4,
  les plateformes refusées, un lien vers `doc/differences.md`), qui remplace les
  notes de GitHub (`release.yml` crée la Release avec `--generate-notes` : son
  corps est à remplacer après le job), et il dit que le `.deb` et le `.exe`
  demandent AVX2 et FMA (Intel Haswell et AMD Excavator, 2013-2015, et plus, non
  AMD Piledriver : la puce de la CI de #397 ci-dessus) et le `.pkg` macOS 15 ;
  aucune tâche ensuite tant que le mainteneur n'en donne pas, et aucun rapport
  envoyé aux autres projets (PH).
- **La couverture du lexeur et du parseur des chaînes**
  (`gaol/parser/gaol_interval_lexer.cpp` et `gaol_interval_parser.cpp`) : la
  session Boulot6 puis la session constatent que ces deux fichiers, générés, ne
  sont dans aucun rapport de couverture (les directives `#line` ont des noms
  nus, `gaol_interval_parser.ypp`, `y.tab.c`, `gaol_interval_lexer.lpp` et
  `lex.gaol_.c`, que gcov ne trouve pas ;
  `--gcov-ignore-errors=no_working_dir_found` cache les deux erreurs) : les 97,6
  % de 8 077 lignes ne les comptent pas. Le mainteneur : « Laisse tel quel. Ce
  n'est pas important si ces fichiers ne sont pas couverts. » Rien n'est changé.


### 3.61 Les 19 et 20 novembre : la relecture complète avant l'étiquette (#399)

Le 19 novembre au soir, la CI de #398 tournant, le mainteneur écrit : « Dès que
la CI est bonne, tu peux fusionner. S'il y a des jobs qui échouent, relance-les
ou corrige la PR. Après la fusion, ne marque pas l'étiquette tout de suite. Fais
une relecture complète : mets tous les sous-agents dont tu as besoin. Et
fais-moi un rapport. » La session fusionne #398 à 22 h 10 UTC (`e733f87`), la CI
de `master` est verte (cinq workflows, 60 contrôles), et l'étiquette attend.

- **La relecture** : 17 relecteurs, un par dimension (le cœur, les noyaux, les
  fonctions élémentaires, les relations et IEEE 1788, les entrées-sorties, la
  configuration, CMake, autotools et meson, la CI, les tests, les textes pour
  l'utilisateur et pour les développeurs, le manuel en deux moitiés, les
  exemples, ce que publie la version, les registres), sur une copie figée de
  l'arbre de `master` à `e733f87` (tree `4376a4c`), sans rien compiler ; chaque
  constat donné à un ou deux sceptiques chargés de le réfuter. 161 agents,
  environ 14 millions de tokens, en deux passes : la première est coupée par la
  limite d'usage de 5 heures, la seconde reprend du cache. 130 constats, tous
  confirmés, aucun bloquant : 2 majeurs, 40 mineurs, 88 textes ; 29 autres vus
  et non rapportés (15 au plus par relecteur). Aucune borne fausse n'est trouvée
  dans le code de l'arithmétique. Le rapport, les données et les programmes de
  preuve étaient dans un dossier temporaire, hors du dépôt
  (`GAOL_review_2026-11-19/`) ; sur la demande du mainteneur (« fais en sorte
  que tous les détails soient dans TODO.md », le 20 novembre), les 24 constats
  qui restent y sont recopiés en entier (`TODO.md`, annexe 1 : le constat, la
  correction proposée, la preuve, ce que la session a vu en l'exécutant, l'avis
  de chaque sceptique), avec ce que chaque relecteur a lu (annexe 2). Les 106
  autres sont corrigés par #399, ici et en 7.65.
- **Vérifié en exécutant** : la session lance les commandes de sept constats,
  avec au plus 4 cœurs : `exact_string()` écrit `-0x0p+0` (R17), `powRev1` lève
  FE_OVERFLOW (R12), Clang 20 et 21 prennent `-mno-daz-ftz` pour aarch64 (R32),
  `-DCMAKE_BUILD_TYPE=debug` est sans `GAOL_DEBUGGING` (R34), meson construit
  GAOL sans `-frounding-math` avec `-Dcpp_args=-Wstrict-prototypes` (R41) et
  laisse un `-ffp-contract=fast` de l'utilisateur l'emporter (R42), l'exemple 13
  se contredit avec le chemin AVX-512 (R94). Puis : CMake fait de même pour R41
  (« Interval arithmetic flags: » vide, SSE2 OFF, aucun `-frounding-math`), et
  la bibliothèque ainsi construite échoue à 15 des 56 tests.
- **Les réponses du mainteneur** (20 novembre, « Fait la PR que tu proposes vers
  master ») : R41, « Refuser avec un message » : CMake et meson s'arrêtent et
  disent pourquoi ; les licences (R103), « share/doc/gaol, trois builds » :
  `COPYING.LIB` et `LICENSE.CORE-MATH`, les deux textes dans l'écran de licence
  du `.pkg` et du `.exe` ; le périmètre : « La liste, plus les 88 constats de
  texte, commentaires de code compris, plus l'ordre des drapeaux de meson (R42)
  et la parité de meson et d'autotools (R43 à R47) ; le reste réuni et trié en
  une dizaine de tâches dans TODO.md » ; les crédits : « Ajoute Chenouard et son
  copyright dans les six fichiers de meson. Enlève les références à IBEX et à sa
  licence dans le CMakeLists.txt (il ne reste plus grand chose d'IBEX dans le
  CMake) ».
- **#399** les fait (2.3). Six agents corrigent les textes, fichier par fichier,
  sans conflit, puis un septième les suites qu'ils trouvent hors de leurs
  fichiers ; la session fait le code des builds, les tests et la CI, relit tout,
  régénère le PDF du manuel et écrit les registres. Les 22 constats qui restent
  deviennent les tâches VA à VI de `TODO.md`. Laissé : R93 (la seconde moitié du
  manuel) ne tient pas : « 1.5 to 2.1 » est juste à la mesure (30,984 / 21,350 =
  1,451), le manuel le garde ; les crédits d'IBEX hors de `CMakeLists.txt`
  (`doc/differences.md`, le chapitre des contributeurs,
  `cmake/gaol_configuration.h.in`) étaient à décider (VG ; décidé : ils restent,
  3.66). Trouvé en chemin : #132,
  #133 et #138 sont fermées sur GitHub depuis le 17 novembre (section 1 et 3.50
  corrigées).
- **L'étiquette** : sur le commit de fusion de #399, sur le mot du mainteneur,
  quand la CI de `master` est verte ; puis la Release, son court paragraphe (le
  `.deb` et le `.exe` demandent AVX2, BMI et FMA, le `.pkg` macOS 15), les
  issues #179 et #178 (3.60).

### 3.62 Le 23 novembre : l'issue #400, puis la version 5.0.1 (#401 et #402)

Le mainteneur ouvre l'issue #400 (`gaol::pow` n'est pas monotone pour
l'inclusion, `pow_rel` et `pow_exponent_rel` ne sont pas ses réciproques) et
demande à la session de la traiter (« Traite l'issue #400 ») : #401, vers `dev`.
Il demande ensuite la version : « Fait une PR de dev vers master en changeant la
version vers 5.0.1, fusionne et ensuite met le tag 5.0.1 » : #402.

- **Décidé par la session, à valider** : `pow_standard_rel` et
  `pow_standard_exponent_rel` pour les réciproques de la `pow` d'IEEE 1788 (les
  noms que l'issue propose « par exemple », sur le modèle de `pow_standard()`) ;
  la base `[+∞]` ou `[-∞]` d'un registre sans contrôle n'a aucune puissance
  (`holds_no_real`) ; les entiers extrêmes d'une réciproque se déplacent de 2
  vers l'intérieur au plus deux fois.
- **Une exception à la règle de `process.md` §3.2** (« Ne fusionne jamais une
  pull request », « ne pose pas d'étiquette ») : la session fusionne #402 sur la
  demande écrite du mainteneur (« fusionne »), et l'étiquette se pose sur le
  commit de fusion, après la CI de `master`, les jobs sans runner relancés. Elle
  vaut pour cette demande ; la pull request des registres reste à fusionner
  par le mainteneur.
- **L'étiquette `v5.0.1`** : la session l'a créée dans son conteneur (annotée,
  « GAOL 5.0.1: gaol::pow monotone for inclusion, pow_rel and pow_exponent_rel
  its reverses (#400) », comme `v5.0.0`) ; le proxy de la session a refusé de la
  pousser (HTTP 403, `git push`, puis l'API REST `git/tags`). Le mainteneur l'a
  poussée sur `dc16487`. `release.yml` a démarré à 18 h 11 UTC ; le `.pkg` n'a
  pas eu de runner macOS arm64 (annulé après 15 minutes, aucune étape lancée),
  la relance du seul job a construit le `.pkg` et la Release « GAOL 5.0.1 » avec
  `libgaol-dev_5.0.1_amd64.deb`, `gaol-5.0.1-macos-arm64.pkg` et
  `gaol-5.0.1-windows-x64.exe`.
- **Les registres de 5.0.1** : ce fichier, `TODO.md` (la tâche VJ, les restes
  de #401), `process.md`, `ChangeLog` et `doc/differences.md` sont mis à jour
  dans la pull request qui suit #402, de `master` dans `dev`, sans le PDF du
  manuel (`pdflatex` n'est pas installé dans la session) ni les issues #178 et
  #179, qui se mettent à jour par `gh` après la fusion.
- **Remarqué** : les descriptions de #401 et #402 portent la ligne
  « Generated with Claude Code » que l'outil de la session ajoute et qu'elle ne
  peut pas retirer (`process.md` §3.1 : aucune ligne de crédit) ; les notes de
  la Release étaient celles que GitHub engendre, avec les titres des pull
  requests en français.

### 3.63 Le 24 novembre : GCC 10.2 pour aarch64 et Debian 11 arm64 (#404)

Le mainteneur demande de regarder si le job « Debian Bullseye arm64 » de la CI
de Codac (codac-team/codac#475) montre un bogue de GAOL : c'est une erreur
interne de GCC 10.2 pour aarch64 (2.3, #404), que GAOL contourne.

- **Décidé** (réponses du mainteneur aux questions de la session) : une pull
  request vers `dev` avec le contournement et une configuration Debian 11 arm64
  dans la CI, comme test qui a des dents (« PR vers dev + job CI »), plutôt que
  le refus de ces GCC ou une issue ; la correction va dans `master` avec la
  prochaine version (« dev, puis master à la version suivante »), sans pull
  request à part vers `master` : le job de Codac reste rouge jusque-là.
- **Fait avec d'autres sessions** : la session de Codac avait écrit le même
  contournement (`vsetq_lane_f64()` aux trois mêmes endroits, et dans le
  `rnd_keep()` de Visual C++, que #404 ne touche pas) et un exemple minimal qui
  a corrigé la cause que la session donnait d'abord (une seconde voie +0) ; la
  session MACarm5 (Apple M2, macOS 27, Apple clang 21, sans Docker) a construit
  et testé la branche, comparé les objets et mesuré l'A/B (2.3). Le mainteneur
  demande d'accuser réception de chacun de ses messages (« ok »).
- **À décider** : Debian 11 amd64 et armhf dans la CI (`TODO.md` VD.9), décidé
  le même jour (3.64).
- **Remarqué par la relecture de #404, sans correction** : la configuration
  Debian 11 arm64 ne construit qu'en Release (`-O3`) ; le 24 novembre, les 16
  sources de `gaol/` compilent avec GCC 9.3 et 10.2 pour aarch64 à `-O1`, `-O2`,
  `-Os` et `-O3`, et le `vcombine_f64()` de `pown`
  (`gaol_interval_neon_impl.h`), qui recombine les voies d'un paramètre,
  pourrait voir une première voie constante si un autre niveau le mettait en
  ligne autrement.

### 3.64 Le 24 novembre : la version 5.0.2 (#405)

Le mainteneur demande : « Fait une PR de dev dans master avec un passage a la
version 5.0.2 » : #405.

- **Décidé** (sa réponse à la question de la session) : la pull request porte
  la version, l'entrée du `ChangeLog` et de `doc/differences.md`, le PDF du
  manuel refait et les registres (« Version, PDF, registres »), comme le veut
  `process.md` §13.4 (*demande du 19 novembre*), et non la seule version comme
  #402 ; la couverture n'est pas refaite : le tableau 14.8 et `coverage/`
  gardent celle du 19 novembre (7.62), alors que #401 et #404 ont changé le
  code.
- **Décidé ensuite** (ses réponses aux questions de la session, le même jour) :
  - la date de l'édition du manuel (`GAOL_V5_UPDATED`, « 12 November 2026 »)
    reste, comme pour 5.0.1 : elle ne suit pas les versions correctives ;
  - le mainteneur fusionne #405, puis la session pose l'étiquette annotée
    `v5.0.2` sur le commit de fusion, quand la CI de `master` est verte, et suit
    `release.yml` ;
  - Debian 11 reste dans la CI pour arm64 seulement : amd64 et armhf
    construisent les intervalles SSE2 et FPU, que Debian 12 et 13 couvrent
    (`TODO.md` VD.9, close sans code) ;
  - la session prévient la session de Codac (codac-c2, codac-team/codac#475,
    qui télécharge `master`) une fois l'étiquette posée.

### 3.65 Le 26 novembre : la tâche VA (#412 et #413), et les tâches VK et VL

Le mainteneur ajoute à `TODO.md` les tâches VK (aucune option pour le code qui
utilise GAOL) et VL (les suites de l'étude d'un passage au C), deux estimations
faites en lisant le code (`cf27dff`), puis demande « traite la tache VA » : #412
(VA.1) et #413 (VA.2), une pull request par point.

- **Décidé** (sa réponse à la question de la session sur VA.2) : l'option (a) de
  R17, « 0x0p+0 partout » : une borne nulle s'écrit `0x0p+0` quel que soit son
  signe et se relit +0, le même ensemble, plutôt que garder `-0x0p+0` et le dire
  comme un écart à 13.4.1 ; l'exemple 15 et les textes qui promettaient une
  relecture « bit for bit » sans exception changent en conséquence (#413).
- **Décidé ensuite** (ses réponses aux questions de la session, le même jour) :
  - chaque session fait les registres de ses propres pull requests après leur
    fusion (« Chacune les siennes ») : une autre session traite VB, VC et VG en
    même temps ;
  - la synthèse (`doc/differences.md`, le `ChangeLog`) et le PDF du manuel se
    font par une pull request après chaque tâche, donc celle de VA dès #412 et
    #413 fusionnées ;
  - la version qui portera le changement de texte de VA.2 (un correctif 5.0.x ou
    5.1.0) se décide à la version ;
  - les cinq écarts que la session a relevés dans les registres en les lisant
    (VJ.1, l'issue #400, fermée le 23 novembre ; VJ.4, le PDF refait pour 5.0.2
    par `a6f399b` ; « l'enveloppe de h » de VJ ; « il ne reste aucune tâche »
    dans l'en-tête de `TODO.md` ; le §12 de `process.md` sans VK ni VL) se
    corrigent avec les registres de VA (7.70).
- **Fait** : #412 et #413, fusionnées le 27 novembre (2.3).
- **À décider** : le zéro signé du format `bounds` avec `std::hexfloat` et du
  décimal (`TODO.md` VF.6), la question ouverte de #413, sans réponse.

### 3.66 Les 26 et 28 novembre : la tâche VG (#414) et l'index du manuel (#415)

- **Décidé le 26 novembre** (ses réponses aux questions de la session sur VG) :
  la dérivation du CMake d'IBEX retirée de `doc/differences.md` et de
  `cmake/gaol_configuration.h.in`, une origine seulement dans le manuel, la
  demi-phrase « with the compilation flags of the IBEX fork of Fabrice Le Bars »
  retirée, une pull request `manual*` avec le PDF refait : #414.
- **Décidé le même jour** : le PDF de #414 gardé tel quel (d'un répertoire de
  build déjà rempli, son index juste) ; la correction de `manual/build-pdf.sh`
  dans une pull request à part (#415) ; la branche `release-fma-packages` (#397)
  supprimée (8.1).
- **Décidé le 28 novembre**, à la place des décisions du 26 sur les crédits :
  dans le dernier commit de #414 (`89988a01`, « relecture et corrections »),
  fait par le mainteneur juste avant la fusion, les textes d'avant reviennent
  dans `doc/differences.md`, `cmake/gaol_configuration.h.in`, `15_migration.tex`
  et `contributors.tex`. À la question de la session : « VG
  close, crédits gardés ». De #414 ne restent dans `dev` qu'une phrase de
  `contributors.tex` et le PDF, que ce commit n'a pas refait.
- **Décidé le même jour** : « Phrase retirée, PDF à la synthèse » : la phrase,
  qui double l'entrée remise, sort, et le PDF se refait, dans la pull request de
  synthèse de VA (`TODO.md`, « Les tâches restantes »).
- **À décider** : les deux défauts que #415 a remarqués (`TODO.md` VF.7 et
  VF.8).

### 3.67 Le 26 novembre : la tâche VB (#408 à #411)

Le mainteneur demande « traite la tache VB » : #408 à #411, une pull request par
point, relues par un sous-agent indépendant avant d'être poussées, dont les
remarques sont corrigées (dans la description de chacune). Deux changements de
#411 sont venus ensuite et n'ont pas été relus : les `<xmmintrin.h>` de
`gaol/gaol_fpu_fenv.h` et le passage de la configuration à Ubuntu 24.04.

- **Décidé** (ses réponses aux questions de la session, le même jour) :
  - les trois motifs de `.gitignore` hors du constat R108 (`*/*/build`,
    `*/*.libs/`, `manual_gaolv5.*`) restent dans #410 (« Garder dans #410 ») ;
  - les deux `<xmmintrin.h>` que `gaol/gaol_fpu_fenv.h`, un en-tête installé,
    incluait dans `gaol_core` passent au niveau global dans #411 (« Les déplacer
    dans #411 ») ; ils étaient sans effet, aucun test ne peut échouer sans ce
    changement ;
  - rien n'est fait de `-mno-daz-ftz` avec les Clang de macOS, remarqué en
    relisant #408 et déjà dans `dev` (« Ne rien faire », `TODO_AFTER.md` 3.13) ;
  - la branche `release-fma-packages` (#397) est à supprimer sur GitHub : la
    session de VG l'avait déjà fait (3.66 et 8.1). Son commit hors de `master`,
    `5952951e`, y a un équivalent (`git cherry`), dont quatre lignes de
    registres ont été récrites depuis.
- **Fait** : #408 à #411, fusionnées le 28 novembre (2.3).

### 3.68 Le 26 novembre : la tâche VC (#416 à #421)

Le mainteneur demande « traite la tache VC » : #416 à #421, une pull request par
point. Un sous-agent indépendant a relu les six branches le 26 novembre, sans
rien compiler ; ses remarques sont corrigées, et dites dans la description de
chacune. Ce qui a été changé ensuite n'a pas été relu : les corrections de ces
remarques, les bornes entières et la borne 1 de cosh de #417, et
`random_double()` de #419 ; les deux derniers sont éprouvés par des mutants.
Celui de cosh a montré, avant l'ouverture de la pull request, que le contrôle
ajouté à `at_intervals()` ne tournait jamais (la table a 0 parmi les arguments
de cosh, le cas « even » n'est jamais pris) : il est hors du `switch`.

- **Décidé** (ses réponses aux questions de la session, le 26 novembre) :
  - VC.3 : « Corriger les commentaires », sans test de l'en-tête réel (le
    relecteur de R20 proposait un fichier compilé comme CORE-MATH) ;
  - six pull requests, une par point ;
  - les deux tirages au hasard trouvés en chemin, `tests/reverse.cpp` et
    `random_double()` de `tests/core_math.cpp`, restent dans #419 (« Les deux
    dans VC.4 ») ;
  - les autres bornes exactes de la table de `elementary` (0 d'exp et de log, 0
    et 2 de sqrt, 1 de cosh), hors de R67, sont exigées dans #417 (« Les exiger
    dans VC.2 ») ;
  - l'ordre des deux appels de `gen()` dans `random_double()` est corrigé dans
    #419 (« Corriger dans VC.4 »).
- **Fait** : #416 à #421, fusionnées le 28 novembre (2.3).
- La question ouverte de #420 (`TEST_EQ4`) et ce qui n'a pas été relu : tranchés
  le 28 novembre (3.69).

### 3.69 Le 28 novembre : après la tâche VC

Ses réponses aux questions de la session, après la fusion de #416 à #421 et la
CI de `dev` au vert :

- **Les synthèses** de VA, de VB et de VC en une seule pull request (« Une seule
  pour les trois »), à la place d'une par tâche (*décidé le 26 novembre*,
  3.65) : #422, fusionnée le même jour ;
- **Ce qui n'a pas été relu** de #416 à #420 (3.68) : « Laisser tel quel » ;
- **`TEST_EQ4`** (la distance de Hausdorff de 1e-5 entre `interval2f` de
  `tests/unit_tests.h`, sous `GAOL_FLOAT_INTERVALS`, que seules des lignes
  commentées de `tests/interval2f.cpp` emploient) : « Laisser ». Le VF.9 de
  `TODO.md` d'alors est clos sans code (le numéro sert depuis à une question de
  #422) ;
- **#407** (`AUTHORS`, fusionnée par le mainteneur dans `master` le 26
  novembre, `61f0597`) : « merge directe de master vers dev ». Fait par la
  session, sans pull request (`339555a`, « Merge branch 'master' into dev »,
  comme `0173d0a` du mainteneur le 19 novembre) : seul `AUTHORS` change.

### 3.70 Les 28 et 29 novembre : la tâche VD (#423 à #430, #434)

Le mainteneur demande « traite la tache VD » : #423 à #430, une pull request par
point. Un relecteur indépendant (un sous-agent) a relu chaque branche, puis les
commits faits après ; ses remarques sont corrigées, et dites dans la description
de chacune. Les corrections faites après la dernière relecture ne sont pas
relues (le commentaire de l'action et l'étape de #429, entre autres). Ce que la
machine ne peut pas lancer a été essayé sur les runners par deux branches
jetables, supprimées, `experiment-vd` (run 46195629360) et `experiment-vd3` (run
46221981817).

- **Décidé** (ses réponses aux questions de la session, le 29 novembre) :
  - VD.3 : « Celle de macOS » ; l'autre choix était de lier la libc++ et la
    libunwind de Homebrew avec `ASAN_OPTIONS=detect_stack_use_after_return=1` ;
  - `numbers` sous couverture : « 600 s », dans une pull request à part (#434) ;
  - la clé du cache des jobs Linux de `performance.yml`, hors de R56 :
    « Corriger dans #425 » ;
  - la synthèse : « VD seule », sans attendre VE : #437, fusionnée le même jour.
- **Fait** : #423 à #430, #434 et #437, fusionnées le 29 novembre (2.3).
- **À décider** : la clé du cache qui porte le nom du job et non ses options
  (`TODO.md` VF.10, la question ouverte de #425) et la lenteur de `numbers` sous
  couverture sur certains runners (VF.11, celle de #434), et l'audit des trois
  builds dit tourner sur chaque sorte de machine (VF.12, celle de #437) ; faits
  par #440, #443 et #441 (3.72).

### 3.71 Les 28 et 29 novembre : la tâche VE (#431 à #433, et leurs suites)

Le mainteneur demande « traite la tache VE » : #431 à #433, une pull request par
point, faites dans GAOL_V9/GAOL, GAOL_V8 étant à la session de VD. Un relecteur
indépendant (un sous-agent) a relu les branches de #431 à #433, de #435 et de
#436 deux fois, la seconde sur les corrections, et celles de #438 et de #439 une
fois ; les corrections faites après la dernière relecture ne sont pas relues.
Les questions ouvertes de ces pull requests et leurs suites sont #435, #436,
#438 et #439.

- **Décidé** (ses réponses aux questions de la session, les 28 et 29 novembre) :
  - VE.3 : « Entiers, comme le manuel » (le 28) ;
  - les exemples dans la CI : « Étape permanente », dans une pull request à part
    (#435) ;
  - les phrases sur les puissances de l'ensemble vide et sur la portée du noyau
    AVX-512 : « Branche à part maintenant » (#436) ;
  - les exemples avec `GAOL_PRESERVE_ROUNDING` dans la CI : « Aussi macOS et
    Windows » ; les autres choix étaient les deux configurations d'Ubuntu
    seules, rien ou une issue (#438) ;
  - la formule courte sur la portée du noyau AVX-512, qui restait dans les
    commentaires et les messages : « Tout corriger » (#439) ;
  - la synthèse : « VE seule, après VD ».
- **Fait** : #431 à #433, #435, #436, #438 et #439, fusionnées le 29 novembre
  (2.3). Un mutant où les opérations ne rendent pas la direction passe avec
  l'exemple 13 d'avant #431, même préservé, et échoue avec celui de #431 :
  l'étape de #438 n'a ses dents qu'avec elle.
- **Non garanti par la CI** : le chemin AVX-512 n'est pris que si le runner a
  ces instructions, et l'exemple 13 n'y passe donc pas à chaque fois ; préservé,
  il y est passé sur le dernier passage de #438 (Ubuntu et Visual C++). Avec
  la préservation, « le chemin AVX-512 ne fixe aucune direction » vient de la
  macro `GAOL_AVX512_ARITHMETIC` : la direction rendue et celle jamais changée
  ne se distinguent pas après l'opération (#431).
- **La synthèse** : #442, seule, fusionnée le 29 novembre (2.3) ; elle laisse
  une question, le drapeau « inexact » des puissances entières négatives sur le
  chemin AVX-512 (VF.14, fait par #446 : 3.73).
- **Laissé** : `make -C examples check` et `meson test --suite examples` n'ont
  pas l'équivalent de `--no-tests=error` (préexistant, remarqué par le relecteur
  de #438 : VF.13, fait par #444, 3.73) ; les largeurs et les nombres mesurés
  que les exemples impriment sont des mesures, non vérifiées au chiffre près
  (#432).

### 3.72 Le 29 novembre : VF.10, VF.11 et VF.12 (#440, #443 et #441)

Le mainteneur demande « traite VF.10, VF.11 et VF.12 » : une pull request par
point, faites dans un clone du scratchpad. Un relecteur indépendant (un
sous-agent) a relu les branches de #440 et de #441, un autre celle de #443 ; les
corrections faites ensuite ne sont pas relues.

- **Choisi**, les trois points laissant le choix, et dit dans chaque pull
  request :
  - VF.10 : les options dans la clé, plutôt que le commentaire corrigé ;
  - VF.11 : chercher, plutôt que laisser ; écarté : ne pas instrumenter les
    tests (`-fprofile-exclude-files`), qui change les trois builds et peut
    retirer du rapport les fonctions `always_inline` des en-têtes, et
    `-fprofile-update=single`, qui compte mal les threads ;
  - VF.12 : la liste, plutôt que laisser.
- **Trouvé** : la durée de `numbers` sous couverture suit le coût d'un
  `lock incq` du processeur du runner et, sur les Xeon, les quatre tests lancés
  à la fois ; AWS n'a donné que des Xeon 6975P-C, Azure trois EPYC et trois
  Xeon. Les durées de #434 s'en déduisent (145 s, l'EPYC 9V45 ; plus de 300 s,
  sans doute le Xeon 8573C), les anciens journaux ne donnant pas le processeur.
- **Fait** : #440, #441 et #443, fusionnées le 29 novembre (2.3).
- **Décidé** (ses réponses aux questions de la session, le 29 novembre, après
  les fusions) :
  - les délais relevés de `numbers` (VF.15, ajouté par les registres et clos le
    même jour : 600 s sous couverture, 400 s avec les sanitizers de Linux, 600
    et 900 s dans deux jobs de macOS) : « Laisser les délais » ; les autres
    choix étaient de revenir aux 300 s par défaut pour la couverture et Linux,
    ou partout, ou une issue ;
  - la synthèse : « Avec toute la tâche VF », quand VF.1 à VF.9, VF.13 et VF.14
    seront faits ; elle reprend le `ChangeLog` de #440 et de #443, et le PDF du
    manuel ;
  - les autres tests, lents sous couverture sur les Xeon parce que les tests
    sont instrumentés : « Laisser » ; l'exclusion des tests
    (`-fprofile-exclude-files`) n'est pas étudiée.

### 3.73 Les 29 et 30 novembre : VF.13, VF.14 et Chocolatey (#444 à #446)

Après la synthèse de VE (#442), la session de VE pose au mainteneur les
questions que cette tâche laisse. Une pull request par réponse, faites dans
GAOL_V9/GAOL, GAOL_V8 étant à une autre session. Un relecteur indépendant (un
sous-agent) a relu les trois branches ; les corrections faites ensuite ne sont
pas relues.

- **Décidé** (ses réponses aux questions de la session, le 29 novembre) :
  - VF.14, « inexact » sur le chemin AVX-512 : « Corriger le code », plutôt que
    les trois textes (#446) ;
  - VF.13, les étapes « The examples » : « Compter les exemples » (#444) ;
  - les pannes de Chocolatey : « Réessayer » (#445), sans cache de MinGW-w64 ;
  - la CI de #442 dans les registres : « Tout de suite » (`a2ae663`).
- **Fait** : #444, #445 et #446, fusionnées le 30 novembre (2.3).
- **Non vu** : ce que le contrôle des drapeaux donne sous Intel SDE quand le
  runner n'a pas AVX-512. Il y passe, mais les neuf configurations de la CI de
  #446 sous SDE ont tourné sur des processeurs qui l'ont (EPYC 9V45 et 9V74,
  Xeon 8573C et 6975P-C) : rien ne dit que SDE y supprime lui-même les
  exceptions des instructions à arrondi porté (`{ru-sae}`).
- **À décider** : compter les tests dans trois autres étapes (`TODO.md` VF.16,
  la question ouverte de #444), réessayer `choco install nsis` (VF.17, celle de
  #445), et des textes sur les drapeaux qui oublient le chemin AVX-512 ou
  l'ensemble vide (VF.18, celle de #446). Le texte de #446 dit « dans le build
  par défaut » des drapeaux de l'ensemble vide : c'est, pour ce chemin, sans
  `GAOL_PRESERVE_ROUNDING` (VF.18, vérifié au moment des registres).
- **La synthèse** : avec toute la tâche VF (3.72) ; elle prend les lignes du
  `ChangeLog` de #444 à #446, rien dans `doc/differences.md` ni dans le manuel.

### 3.74 Le 1er décembre : CORE-MATH importé à l'amont (#450)

Le mainteneur demande de regarder si l'amont de CORE-MATH a corrigé ce que GAOL
en utilise, et de faire une pull request vers `dev` pour les intégrer : « Va
voir s'il y a eu des corrections sur le dépôt de CORE-MATH dans la partie que
l'on utilise dans GAOL. S'il y en a, fait une PR pour les intégrer à la branche
dev. Pose moi des questions si tu as des doutes ou que tu préfères que je
choisisse ». Une seule pull request, faite dans `/home/user/GAOL` (la session
est dans le nuage, hors de GAOL_V8 et de GAOL_V9) ; un relecteur indépendant (un
sous-agent sans le contexte de la session) a relu la branche, et ses corrections
ont été faites avant la fusion.

- **Décidé** (ses réponses aux deux questions de la session, le 1er décembre) :
  - le commit de l'amont : « Tête de master », `c8f7570f` au moment de la
    question ; `master` a avancé de deux commits pendant le travail, dont un
    correctif de `pow` de plus, et la session a importé la nouvelle tête,
    `4531625f`, en le disant dans la pull request, que le mainteneur a fusionnée
    ainsi ;
  - la méthode : « Copie complète de l'amont » (la procédure « To update
    CORE-MATH » de `3rd/README.md`), plutôt qu'un choix des commits de
    correction, qui aurait laissé un arbre égal à aucun commit de l'amont.
- **Fait** : #450, fusionnée le 1er décembre (2.3).
- **Non vu** : la vitesse. `performance.yml` a tourné sur la pull request (il ne
  fait échouer aucun job pour un temps) et son tableau n'a pas été relu ; la
  session n'a rien mesuré, ni `cos` au-delà de 2^31, qui a un chemin rapide à
  part, ni `pow`. Les temps de PJ.2 ne sont pas remesurés (*décidé le 17
  novembre*).
- **À décider** : rien de nouveau. Les patches 1 et 6 de la série #125 sont à
  refaire sur la tête de l'amont du jour de l'envoi (`TODO_AFTER.md` 2.6). Les
  commits de la session ont pour auteur `Jordan08` (`process.md` §3.1) et ne
  sont pas signés : GitHub les affiche « Unverified » ; un hook de
  l'environnement demandait l'identité de la session, que la session n'a pas
  prise.
- **La synthèse** : avec toute la tâche VF (3.72) ; elle prend les puces de la
  description de #450 : CORE-MATH vendu mis à jour, le `pow` d'une puissance de
  deux à exposant énorme et celui de juste au-dessus de 2^-1075 corrigés, le
  chemin rapide de `cos` pour |x| ≥ 2^31 (`ChangeLog`, et
  `doc/differences.md` si elle décrit ce `pow`).
- **À retenir pour le prochain import de CORE-MATH** : l'amont se lit par un
  clone partiel (`git clone --filter=blob:none --no-checkout`) et un
  `git sparse-checkout` sans cône (`/*`, `!/src/`, `/src/binary64/`, `!*.wc`) ;
  `git ls-tree -l`, `git cat-file -s` et `git archive` de tout l'arbre
  téléchargent les `.wc` (plus de 500 Mo) et sont à éviter ;
  gitlab.inria.fr affiche parfois une page de maintenance (attendre). Un motif
  de plus dans le `.gitignore` de CORE-MATH va dans `CPACK_SOURCE_IGNORE_FILES`
  de `CMakeLists.txt`, un fichier de plus dans `EXTRA_DIST` de
  `3rd/Makefile.am` et dans son `Makefile.in` (`process.md` §6.3). Si `cos.c`
  ou `sin.c` changent, compter avec une copie instrumentée les arguments de
  `cos_accurate_path()` qui prennent encore le chemin précis
  (`tests/tools/cos/README.md`), et lancer `mutate.py`.

### 3.75 Du 30 novembre au 3 décembre : la tâche VK (#448, #449, #451 à #454 et #458)

Le mainteneur donne la tâche VK le 30 novembre. Deux pull requests : #448
(VK.1, et des en-têtes justes sans les options) et #449 (les options retirées
des trois builds, les tests et les textes). Le travail est fait dans des
clones du scratchpad, GAOL_V8 servant aussi à d'autres sessions. #448 est relue
en sept passages par cinq relecteurs indépendants (des sous-agents), dont un
neuf sur toute la branche, à la demande du mainteneur, le 1er décembre, et
#449 par deux ; chaque point bloquant est corrigé avant la fusion (2.3).

- **Décidé** (ses réponses aux questions de la session) :
  - le 30 novembre : VK.5, garder `-msse2 -mfpmath=sse` et `-faligned-new=8`
    sur x86 32 bits seulement, sans changer l'ABI ; VK.10, le documenter
    seulement, sans cible à part ; Clang : corriger les en-têtes, plutôt que lui
    garder `-frounding-math` (#448) ;
  - le 1er décembre : `-fno-fast-math` devient la tâche VM de `TODO.md` (#449
    reste comme elle est) ; `dev` fusionnée dans les deux branches, une
    relecture indépendante et toute la CI avant qu'il fusionne ; la synthèse de
    VK avec toute la tâche VF, où se décide la version qui la portera ; le
    téléchargement de ninja dans VF.17, en ne relançant que le job rouge ; les
    quatre remarques hors de la tâche (`is_entire()`, `rounding_direction` à
    `-O0` sur i386, les symboles en double de 5.0.x sous Windows, les
    avertissements d'automake), une pull request chacune ; les corrections de
    la dernière relecture dans #448, et `is_empty()` par l'octet de `setae`
    partout, sans saut dans l'asm, avec son coût pour GCC (`x <= y` +0,2 ns,
    `x | y` +11 à 17 %) ;
  - le 2 décembre : `gaol_fma()` de nouveau en ligne, l'instruction dans une asm
    volatile, dans #448 (« Fait le dans #448 » : l'appel de la bibliothèque
    coûtait 0,84 ns avec `libgaol.a` et 1,7 ns avec `libgaol.so`, contre 0,1 à
    0,8 en ligne) ; `gaol_core::gaol_pown()` et `gaol_uipow()` retirées de
    nouveau, comme #447 les avait retirées (ce qui annule la décision du 1er
    décembre de les rétablir) : un programme de 5.0.x qui calcule une puissance
    entière est à recompiler, et la version, donc le soname, se décide à la
    synthèse ; #451 et #452 ouvertes avant la fusion de #449 ; l'échec
    intermittent de `reverse` sous Rosetta dans la CI de #449 : « Relancer
    seulement » (aucun diagnostic poussé ; `TODO_AFTER.md` 4.8) ;
  - le 3 décembre : la version de la synthèse de VK et de VF est 5.1.0, le
    soname `libgaol.so.5` gardé malgré la rupture d'ABI (la session conseillait
    6.0.0 et `libgaol.so.6`, les trois builds tirant le soname du numéro
    majeur) : un programme de 5.0.x qui calcule une puissance entière meurt au
    chargement sur `gaol_core::gaol_pown()` ou `gaol_uipow()` indéfinie, ce
    que dit le paragraphe de #454 ; VF.21, la question ouverte de #458 : des
    boucles de choix de doubles faits sur `strictly_less()` et
    `set_strictly_contains()` dans `rounding_direction`, sans changer ces deux
    fonctions ; l'image Docker `gaol-vk-a64` de la session supprimée.
- **Fait** : #448 et #449, fusionnées le 2 décembre à 21 h 17 et 21 h 42 UTC,
  puis #452 et #451, deux des quatre remarques, à 21 h 46 et 21 h 47 UTC (2.3).
  Entre les deux, le mainteneur a fusionné `dev` dans #451 par GitHub
  (`e442c56`, l'arbre de la fusion que la session préparait), et la session
  dans #452 (`d566ecd`) ; la CI de ces deux têtes n'était pas finie à leur
  fusion. La CI de `dae160ae` est rouge, avec Clang 14 seulement : #449 et #451
  ensemble ; la session la répare par #458, fusionnée le 3 décembre à 16 h 36
  UTC (`8f991fb6` ; 2.3). Puis #453 et #454, les deux autres remarques, à 16 h
  42 et 16 h 43 UTC (`697b63a3` et `e25e55b0` ; 2.3), sans que `dev` y ait été
  fusionnée après #458 : leur CI n'échouait qu'avec Clang 14 ; celles de
  `8f991fb6`, de `697b63a3` et de `e25e55b0` sont annulées par les fusions
  suivantes, et celle de `24063575` (la fusion de #462, de la session de VH),
  qui porte les trois, tournait au moment des registres. La question ouverte
  de #451, le coût du test des bits avec GCC (+8 à +21 % dans une boucle qui
  compte), est tranchée par sa fusion,
  telle qu'elle était.
- **Non vu** : Visual C++, clang-cl, MinGW, macOS, musl et les autres
  architectures, autrement que par la CI ; une asm volatile n'a pas de place
  promise par le manuel de GCC par rapport à un appel de fonction (GCC et Clang
  la gardent du même côté, et le contrôle d'une valeur dans deux directions le
  verrait ; le commentaire de `gaol_fma()` le dit).
- **À décider** : `/arch:AVX2` donné à clang-cl pour arm64 (`TODO.md` VF.19, la
  question ouverte de #448) ; les mesures de `doc/compare`, dont les scripts
  prennent les options de GAOL dans `gaol.pc`, qui n'en a plus (VF.20, celle
  de #449). Les autres questions
  ouvertes sont traitées : `is_entire()` (#451),
  `rounding_direction` à `-O0` sur i386 (#452), toutes deux fusionnées, le
  téléchargement de ninja
  (VF.17), `-fno-fast-math` (la tâche VM), la version (5.1.0, le soname
  gardé : *décidé le 3 décembre*, ce qui laisse juste le paragraphe de #454 et
  répond à sa question ouverte), les bornes comparées à ±∞ par `==` dans
  `strictly_less()` et `set_strictly_contains()` (VF.21, celle de #458 : des
  boucles de test seulement, *décidé le 3 décembre*) ; les symboles en double
  sous Windows et les avertissements d'automake : #454 et #453, fusionnées le 3
  décembre ; l'échec
  intermittent de `reverse` sous Rosetta, cause non trouvée (`TODO_AFTER.md`
  4.8).
- **La synthèse** : avec toute la tâche VF (3.72) ; elle prend les puces de la
  description de #448 : les fonctions passées dans la bibliothèque,
  `gaol_fma()` et `GAOL_USING_FMA_INSTRUCTIONS`, les comparaisons des bornes
  (ni « invalid » ni erreur sous DAZ avec Clang sans `-frounding-math`), les
  constantes sous DAZ ou FZ, `interval(n)` de l'entier 0, les symboles retirés
  (5.0.x à recompiler), et trois passages de `doc/differences.md` (ligne 2595 ;
  1370, 1996 et 2069 ; 1681 à 1693) ; et celles de #449 : les cibles ne donnent
  plus que l'en-tête et la bibliothèque (sauf sur x86 32 bits), `/fp:strict`
  n'est plus exigé du code utilisateur, un projet en `-ffast-math` est refusé
  sauf suivi de `-fno-fast-math`, `-mno-daz-ftz` n'est plus donnée,
  `GAOL_FMA_FORCE_SOFTWARE` est écrit dans `gaol_configuration.h`, et cinq
  lignes de `doc/differences.md` (2460, 2473, 2510, 2782 et 2898) ; et celle de
  #451 : `x.is_entire()` ne lève plus « invalid » pour un `x` vide dans une
  boucle compilée par GCC 12 à 15 avec les intervalles FPU (rien pour #452) ;
  et celle de #458 : `is_entire()` teste les bits des bornes avec tous les
  compilateurs, Clang 14 faisant de son test des comparaisons signalantes dans
  une boucle ; et celles de #453 et de #454 : plus d'avertissement d'automake
  sur les `CXXFLAGS` des tests et des exemples ; un programme compilé avec les
  en-têtes de 5.0.0 à 5.0.2 est à recompiler (les puissances entières ; sous
  Windows, les fonctions passées dans la bibliothèque), à dire avec la version
  qui portera VK.

### 3.76 Le 2 décembre : la tâche VL retirée

- **Décidé** (le mainteneur, après la tâche VK) : « supprime VL. On ne le fera
  pas. » La tâche VL, les suites de l'étude d'un passage au C (3.65), sort de
  `TODO.md` et de l'issue #179, et ne va pas dans `TODO_AFTER.md`. Elle gardait
  deux pistes de l'étude du 25 novembre, qui concluait qu'un passage au C ne
  valait pas son coût (3,5 à 7 mois, sans gain de vitesse attendu) : une API C
  mince (`gaol_c.h`, `extern "C"`, 1 000 à 2 000 lignes et leurs tests), et un
  constructeur de copie trivial pour `interval` (`= default`, un résultat rendu
  dans un registre plutôt que par un pointeur caché sous l'ABI Itanium : un
  changement d'ABI). Son texte reste dans l'historique (`git show
  c329cf86:TODO.md`).

### 3.77 Le 3 décembre : la tâche VH, ses constats en points

Le mainteneur donne la tâche VH (« traite la tâche VH ») : relancer, sans
plafond, les dix dimensions de la relecture des 19 et 20 novembre qui avaient vu
29 constats sans les rapporter, et en faire des points. La session trouve sa
prémisse fausse : ces 29 constats sont décrits, en une ligne chacun, dans
l'annexe 2 de `TODO.md`. Elle les revérifie sur `dev` (`ab6ff7ba`), en lisant
le code et les fichiers, sans rien construire : 4 ne tiennent plus, 25 restent
vrais, aucun ne touche une borne ; le relecteur des textes pour l'utilisateur
en avait vu deux de plus en passant.

- **Ne tiennent plus** : le « not tested » du refus ARM, que `configure.ac` et
  `meson.build` n'écrivent plus ; `doc/using.md`, qui dit maintenant que le
  build CMake avec Visual C++ n'installe pas `gaol.pc` ; la liste des fusions
  par le mainteneur de la section 1 de ce fichier, réécrite depuis ;
  l'étiquette `v5.0.0` que `TODO.md` disait posée avant qu'elle le soit.
- **Décidé** (ses réponses aux quatre questions de la session) : pas de
  nouvelle relecture ; les 25 constats et les deux vus en passant deviennent
  des points (`TODO.md`, VH.1 à VH.23, et les quatre des registres, corrigés
  ci-dessous), corrigés dans la même session ; cinq pull requests vers `dev`,
  une par thème (les builds, la CI, les tests, les textes de `doc/` et du
  README, le manuel avec `doc/differences.md`) ; `manual/v4/meson.build`, mort,
  est supprimé (une exception à la règle qui ne touche pas `manual/v4` : le
  fichier a été écrit pour GAOL v5, le 22 septembre) ; avec MinGW-w64, CMake
  donne `libgaol-5.dll`, comme libtool et meson (il donnait `libgaol.dll`).
- **Les quatre constats des registres, corrigés par le commit de ces
  registres** (7.91) : #384 n'avait pas d'entrée en 2.3 (ajoutée) ; celle de
  #388 disait « 3 fichiers ... plus le PDF », le PDF étant l'un des trois ;
  `TODO_AFTER.md` 5.17 attendait « la remesure de PJ.2 », faite par #316 ; 3.60
  et `TODO_AFTER.md` 5.21 disaient sans nuance que `doc/building.md` présente
  `-DGAOL_FMA=OFF` comme un paquet pour tout processeur, alors que #398 y a
  ajouté le `-march=x86-64` (lignes 349 et 350) : seules les lignes 224 et 377
  le disent encore, avec le manuel (`02_installation.tex`, lignes 1034 et
  1173).

### 3.78 Le 3 décembre : VJ.2, VJ.5 et VJ.7 clos, VM documentée seulement

- **Décidé** (ses réponses aux deux questions de la session, le 3 décembre,
  après la revue de VJ et de VM du 2 : 7.90 et `TODO.md`) :
  - VM : « Documenter seulement » : `gaol::gaol`, les deux `gaol.pc` et
    `gaol_dep` ne redonnent pas `-fno-fast-math`, et la documentation nomme
    `-fno-honor-nans` et `-fno-honor-infinities` de Clang, seules ou sans
    `-fno-fast-math` après elles, parmi les options interdites, avec leurs
    effets mesurés. Les autres choix étaient de rendre `-fno-fast-math` aux
    trois cibles (conseillé par la session : elle répare tout ce qui est
    mesuré), une cible CMake facultative qui la donne, ou une issue ;
  - VJ : « Clore seulement » : VJ.2 (les noms `pow_standard_rel` et
    `pow_standard_exponent_rel`, dans les en-têtes installés de 5.0.1 et de
    5.0.2, sont gardés), VJ.5 (le désaccord avec le cas 323 de Codac, déjà
    expliqué par un commentaire de `codac_cases.py`) et VJ.7 (la marge de
    2^-51 du test de monotonie de `gaol::pow`, gardée) sont clos sans code ;
    VJ.3, VJ.4, VJ.6, VJ.8 et VJ.9 attendent un autre mot de lui. Les autres
    choix étaient la proposition de la session (une branche pour VJ.3, VJ.8 et
    VJ.9, VJ.4 et VJ.6 avec la synthèse de VK et de VF), une branche pour tout,
    ou une issue.

### 3.79 Le 3 décembre : VM.2, refuser les deux options de Clang

- **Décidé** (sa réponse à la question de la session, après la relecture de
  #464, VM.1) : « Oui, PR à part ». GAOL refuse `-fno-honor-nans` et
  `-fno-honor-infinities` avec Clang 18 et plus, par un
  `#pragma clang diagnostic error "-Wnan-infinity-disabled"` autour de ses
  en-têtes, dans une pull request à part, après #464, qui reste telle quelle.
  La question rappelait ce que la relecture avait trouvé : avec Clang 21 et
  `-fno-honor-infinities`, `interval(x)` d'un double est vide pour tout x, et
  avec Clang 20 les programmes plantent. Les autres choix étaient d'ajouter le
  refus à #464, de documenter seulement (la décision de 3.78), ou une issue.

## 4. Les points faits, par lettre

Les points qui ne sont pas (ou pas entièrement) faits ont leur reste dans
`TODO.md` (tâche PJ) ou dans `TODO_AFTER.md` ; leur partie faite est
dite ici ou dans la section 5.

### Même changement, ou même code

- [x] **A.** Le correctif 6 de CORE-MATH, MinGW-w64 et Cygwin (anciens 31, 6,
  56, 3, 47) : fait par #111 et #113 ; envoi reporté (#125), mingw-w64 (#127)
- [x] **B.** pow et pown (1, 2, 8, 51, 72, 73, 74) : fait par #117, #118 et #121
  ; décidé pendant le travail (13 et 14 octobre) : la méthode du prototype P1y
  dans les `int`, `cr_pow` au-delà seulement, un double de trop accepté où x^n
  est à moins de 2K d'un double, `gaol_pown_ll`, x^(2^31 − 1) à 1,64 fois GAOL
  4.2.3, le produit `pow(e, [h])·e^l` pour les expressions au-delà de 2^53, le
  test `__int128` limité aux modes GNU, les mesures avec Clang 21
- [x] **C.** Formats d'affichage et vitesse d'`operator<<` (16, 17, 67) : fait
  par #71.
- [x] **D.** Le constructeur, les exceptions flottantes, les entiers et les
  en-têtes (24, 62, 21) : fait par #83, #84, #85 et #87 ; le signalement à GCC
  de la comparaison rendue signalante reste dans #126
- [x] **E.** Le parser et les longues sommes (12, 40, 45 ; #98) : fait par #105
  ; décisions ci-dessus

### Même fichier de test ou de documentation

- [x] **F.** La lecture des nombres et `operator>>` (11, 15, 18, 46, 58, 59, 60, 61)
  : fait par #114 (vérification unique par #116) ; la lecture par mot : un
  intervalle par ligne, comme avant (*décidé le 22 octobre*, Q4 ; #64 fermée) ;
  `-Wundef` devient le point Z
- [x] **G.** Les options refusées (5, 53, 54, 55, 40), fait par #91 (et c7915a7,
  ccf694a) ; la vérification à l'exécution, essayée, n'est pas gardée (décidé le
  6 octobre).
- [x] **H.** Le sens d'arrondi (23, 36, 48, 27) : les anciens 23, 36 et 48 faits
  par #86 (`restore_rounding()`, la garde `rounding_guard`, `rnd_keep()` qui
  corrige `cancel_minus` sous GCC -O3, la documentation de ce que l'arrondi vers
  le haut fait au programme) ; le 27 par #88 (AVX-512 embedded rounding for +,
  -, *, /, sqrt) ; la partie manuel par #140
- [x] **I.** La documentation pour l'utilisateur (35, 37, 38) : fait par #140 :
  un programme dans `README.md`, `examples/tutorial.md`, table des noms, pièges
  dans le manuel et dans `doc/using.md` (dont les réglages de format non
  atomiques, décidé le 18 octobre) ; le site GitHub Pages (70) est au point AK

### Ordre imposé

- [x] **J.** Les en-têtes, puis `-Werror` (19, 20, 68, 16) : fait par #76
  (`gaol::sin(0.5)`, en-têtes internes non installés, macros préfixées `GAOL_`,
  un job GCC et un job Clang en `-Wall -Wextra -Werror`), puis dans
  `configure-clean` les jobs AppleClang et Visual C++ ; suites ci-dessus
- [x] **K.** clang-cl (49, puis 47) : fait par #72 (`GAOL_INFINITY` =
  `std::numeric_limits<double>::infinity()`) et #73 (refus sans `/fp:strict`,
  `-msse2` pour clang-cl x86, clang-cl de VS 2026 x86, x64 et arm64 dans la CI)
  ; la partie Cygwin du 47 reste au point A.
- [x] **L.** Les workflows de la CI (29, 43, 69) : locale à virgule hors de
  Linux, `TIMEOUT` de 400 s sous macOS Debug ASan+UBSan, Ubuntu 24.04 avant le
  17 avril 2027, `push` seulement sur `master`, `MATH-CORE` et
  `configure-clean`, puis les badges : fait par #74

### Autres points

- [x] **M.** `tan` (9, 57), fait par #89.
- [x] **N.** `cpack_stale_configure` (44, 63), fait par #94, avec
  `CPACK_VERBATIM_VARIABLES` (CMP0010) ajouté à la demande.
- [x] **O.** meson et les fichiers de build (41, 42, 52, 65) : fait par #95 ;
  décidé pendant le travail : le Release par défaut dans les trois builds, aussi
  en sous-projet, `enable-debug` et `GAOL_DEBUG` pour le débogage, la macro
  `GAOL_DEBUG_VERBOSE`, `pipefail` ; Visual C++ avant meson 0.57 et le backend
  Visual Studio de meson gardent le type de build du projet (accepté,
  documenté).
- [x] **P.** Les outils et ITF1788 (25, 30) : fait par #99 ; décisions ci-dessus
- [x] **Q.** Le flush-to-zero et DAZ hors du lecteur (4, 45 ; #68) : fait par
  #100 ; le test de `<a, b>` du parser va au point E
- [x] **R.** `atanh` et `hausdorff()` (7, 50), fait par #92 et #139
  (`atanh([1])` et `atanh([-1])` dans `doc/compare/special_cases.md`).
- [x] **S.** Les exceptions de GAOL (14), fait par #90.
- [x] **T.** Les exemples (39, 66) : fait par #93
- [x] **U.** Petites erreurs (40, 64) : fait par #97 ; décidé pendant le travail
  : les tests sans exceptions et deux jobs de `build-systems.yml`, l'exemple 15
  adapté, `gaol_ieee1788::textToInterval` sans exceptions reporté au point E
  (#98)
- [x] **V.** Un ordre total pour les conteneurs (22) : fait par #96 ; pas de
  spécialisation de `std::less`, décidé par le mainteneur (#70 fermée le 19
  octobre), la mise en garde par #140
- [x] **Z.** `-Wundef` (75) : les macros testées par `#if` dans les en-têtes
  installés toujours définies, à 0 ou 1, puis `-Wundef` dans `headers.sh` : fait
  par #120 ; décisions ci-dessus
- [x] **AA.** Shekel 5, plus lent qu'avec GAOL 4 (76) : fait par #122 ; décidé
  pendant le travail : le chemin AVX-512 à la configuration et le défaut gardé
  (15 octobre), le `combo` de meson, l'arrêt dans `init()` et GCC pour Windows
  écarté (16 octobre) ; décidé le 14 octobre : les points AG et AH le suivent,
  et la phrase « sqr et pown passent par uipow » de la décision du point H est
  retirée
- [x] **AB.** Des exceptions flottantes levées à tort (77 à 80) : le 77 (`pow`
  près du dépassement) par #144, le 78 et le 80 (`cancel_minus`, `cancel_plus`,
  `1/[0, 1]`) par #151, le 79 par #182 (la lecture de `1e400` et de `1e-310`) et
  #184 (les fonctions, et la phrase d'introduction de `doc/using.md` et du
  manuel)
- [x] **AC.** Les réciproques de `pow` et `nth_root` (81, 82) : le 81
  (`nth_root` d'un sous-normal) par #158, le 82 (`[+oo]` et `[-oo]` dans
  `pow_rel` et `pow_exponent_rel`) par #183
- [x] **AD.** La lecture et l'écriture des intervalles (83 à 89, 114) : les 83
  et 84 par #149, le 114 (`parse_interval(nullptr)`) par #147, les 87, 88 et 89
  (documentés) par #164, le 85 (l'exposant du lexeur en `long long`) par #182 ;
  le 86 (`_iv` au-delà de 2^64) est sans objet depuis le retrait du littéral
  `_iv`
- [x] **AG.** Le banc de `doc/compare` sur l'i7-1185G7 (104) :
  `doc/compare/performance.md` et les temps AVX-512 de `doc/using.md`, mesurés
  avant #122 : fait par #124
- [x] **AL.** Les restes des relectures de pull requests, de `process.md` et de
  la documentation (117 à 124) : fait par #164 (la phrase de `pow`
  d'`accuracy.md`, le manuel « not tested », le piège de `namespace gaol { }`,
  `.continue/` dans `.gitignore`, `gaol_performance` en C++14) ; le 118,
  `process.md`, fait par #155 ; le 123, les lignes de crédit, fait le 20 octobre
  (décidé le 19 octobre : les laisser, sans réécrire l'historique) ; fermer #70
  fait le 19 octobre
- [x] **AM.** Les suites du point Z (125) : clos le 22 octobre (Q3) :
  `GAOL_SIZEOF_INT` et `GAOL_SIZEOF_LONG_LONG_INT` ont déjà des valeurs par
  défaut dans `gaol/gaol_config.h` (4 ou 8 selon `UINT_MAX`, 8 selon
  `ULLONG_MAX`), l'en-tête installé suffit
- [x] **AN.** Les pistes SIMD et FMA (126, issue #101) : fait par #154
  (`doc/simd.md`, qui répond aux quatre étapes de l'issue ; une voie AVX2, SVE,
  VSX ou RISC-V seulement après des mesures, NEON étant fait par #146), et
  `pow(x, 2)` par `sqr` par #162 ; des gains que la page liste, la division du
  chemin AVX-512 par #191 et les puissances entières de NEON par #188, puis
  #219 (3.19) ; ce qui reste est dans `TODO_AFTER.md` (4.1 et 4.6)
- [x] **AO.** Des macros de configuration que rien ne lit (127) :
  `GAOL_IX86_LINUX`, `GAOL_AARCH64_LINUX` et `GAOL_HAVE_AVX512_TARGET`, comme
  #141 l'a fait pour `GAOL_USING_ASM` et `GAOL_HAVE_ROUNDING_MATH_OPTION` :
  gardées (décidé le 19 octobre), la phrase qui disait que les sources les
  lisent corrigée par #143, celle de `doc/differences.md` par la synthèse de la
  tâche PI (`16a21ab`, 30 octobre)

- [x] **Hors des points (26 octobre).** Les options des trois builds : fait par
  #200 ; décidé pendant le travail : voir 3.4.

- [x] **Hors des points (4 novembre), la tâche PL.** Les exceptions de la
  bibliothèque standard à la place de celles de GAOL : fait par #285 et la
  fusion `221c8d4` ; décidé pendant le travail : voir 3.15. Les restes sont dans
  `TODO.md` (PJ, point 7).

- [x] **AE.** Les trois builds : le 90 (le compilateur C vérifié comme le C++)
  par #145, les 91 et 94 par #164, le 93 (code mort exporté) le 15 octobre, le
  95 en partie par #200 (les sondes d'exécution de FMA et d'AVX-512 dans les
  trois builds). Le 92 est fait par #201 (fusionnée le 26 octobre). Le reste du
  95 (les sondes liées, le C des drapeaux de FMA avec CMake) est fait par #204
  (fusionnée le 27 octobre) : AE est faite en entier.
- [x] **Les points qui n'avaient pas d'entrée ici** (relecture du 4 novembre) :
  les anciens 10 et 13, faits avant les lettres du 3 octobre (le 10 par #41, le
  13 par #43 puis #57) ; **AH**, le 105, non adopté (3.10) ; **AP**, les anciens
  128 à 133, faits aux réponses du 22 et du 23 octobre (section 5, AP) ; et
  **ZZ**, la vitesse de `+ - * /` et de `sqr()` (#124, fusionnée le 18 octobre :
  2.3 et 3.4, Q15), hors de la plage « A à AP » de l'ancien « Comment lire ce
  fichier » et citée par environ 26 commentaires « point ZZ of TODO.md »
  (`gaol/gaol_fpu.h`, `gaol/core/gaol_interval_sse.cpp`,
  `doc/three-builds.md`...).
- [x] **PU** (la relecture complète du 13 novembre) : les bornes, les refus de
  compilation et les plantages, une pull request par point, toutes fusionnées le
  13 novembre : PU.1 par #323, PU.2 par #324, PU.3 par #330, PU.4 par #325, PU.5
  par #331, PU.6 par #326, PU.7 par #327, PU.8 par #328, PU.9 par #329, PU.10
  par #332, PU.11 par #333 et PU.12 par #334 ; décidé pendant le travail : voir
  3.39. Ce qu'elles laissent au manuel, à `doc/differences.md` et au `ChangeLog`
  est repris par la tâche PZ (#380 et #381 : 3.47).
- [x] **PV** (le lecteur et les expressions de la relecture du 13 novembre) :
  les six points en une seule pull request, #335, fusionnée le 14 novembre :
  PV.1 les six noms de GAOL, puis quatre noms de la norme, dans les tables du
  lecteur ; PV.2 les nœuds d'expression non copiables ; PV.3 la pile
  d'évaluation vide et l'erreur de `result()` et de `gaol_value()` ; PV.4 le
  repli de `move_to_side()`, avec le test `bad_snprintf` ; PV.5 le § perdu ;
  PV.6 la lecture d'un nombre très long en temps linéaire au-delà des doubles ;
  décidé pendant le travail : voir 3.40. Ce qu'elle laisse au manuel, à
  `doc/differences.md` et au `ChangeLog` est repris par la tâche PZ (#380 et
  #381 : 3.47).
- [x] **PW** (les builds et la CI de la relecture du 13 novembre) : une pull
  request par point, toutes fusionnées le 14 novembre : PW.1 par #337, PW.2 par
  #338, PW.3 par #339, PW.4 par #340, PW.5 par #341, PW.6 par #342, PW.7 par
  #343, PW.8 par #344, PW.9 par #345 (et #349 pour les versions Mach-O), PW.10
  par #346, PW.11 par #347 et PW.12 par #348 ; décidé pendant le travail : voir
  3.42. Ce qu'elles laissent au manuel, à `doc/differences.md` et au `ChangeLog`
  est repris par la tâche PZ (#380 et #381 : 3.47).
- [x] **PY.1 à PY.12** (les textes faux hors du manuel, le code mort, le nom de
  `GAOL_ERROR` et les avertissements de la relecture du 13 novembre) : une pull
  request par point, fusionnées le 15 novembre : PY.1 par #356, PY.2 par #357,
  PY.3 par #358, PY.4 par #359, PY.5 par #360, PY.6 par #361, PY.7 par #362,
  PY.8 par #363, PY.9 par #364 (sans `textToInterval` : #369 fermée), PY.10 par
  #365 et PY.11 par #366, avec #370 pour les `using` globaux ; PY.12 par #367,
  #368 et #375 à #378 (le 16 novembre) ; décidé pendant le travail : voir 3.43
  et 3.44. Ce qu'elles laissent au manuel, à `doc/differences.md` et au
  `ChangeLog` est repris par la tâche PZ (#380 et #381 : 3.47).
- [x] **PX.1 à PX.5** (les tests sans dents de la relecture du 13 novembre) :
  une pull request par point, fusionnées : PX.1 par #351 et PX.2 par #352 le 15
  novembre à 13 h, PX.4 par #354 et PX.5 par #355 à 22 h, PX.3 par #353 le 16 à
  7 h 16 UTC et, pour ce qui restait (les bornes qui sont des doubles, 57
  `TEST_EQ`), par #379 à 20 h 39 UTC, avec #372 pour `==` et `!=` entre
  intervalles, que le mainteneur a demandé ; décidé pendant le travail : voir
  3.45 et 3.46. Ce qu'elles laissent au manuel, à `doc/differences.md` et au
  `ChangeLog` est repris par la tâche PZ (#380 et #381 : 3.47).
- [x] **PZ.1 à PZ.10** (le manuel, `doc/differences.md`, le `ChangeLog` et le
  PDF, les restes de la relecture du 13 novembre et les corrections de PU à PY)
  : le manuel et `doc/differences.md` par #380 et le `ChangeLog` par #381,
  fusionnées le 16 novembre à 22 h 07 et 22 h 09 UTC (2.3) ; PZ.4 ne change pas
  le financement du post-doctorat de Frédéric Goualard (décidé le 7 novembre :
  3.23) ; la couverture et les mesures de PZ.6 sont à refaire au commit de la
  version, avec le PDF (PJ ; décidé le 16 novembre : 3.47) ; décidé pendant le
  travail : voir 3.47.
- [x] **PH** (les textes de GAOL que les vérifications des signalements rendent
  faux) : #382, fusionnée le 17 novembre à 8 h 31 UTC (2.3) ; les signalements
  à d'autres projets sont dans leurs issues, rien n'est envoyé (3.48 et 3.49,
  `TODO_AFTER.md` 2.6).
- [x] **VA** (deux défauts du code de la relecture des 19 et 20 novembre) : une
  pull request par point, fusionnées le 27 novembre : VA.1 (R12, le drapeau de
  dépassement de `pow_rel()` et de `powRev1()`) par #412 et VA.2 (R17, une borne
  nulle écrite `0x0p+0`) par #413 ; décidé pendant le travail : voir 3.65. Ce
  qu'elles laissent à `doc/differences.md`, au `ChangeLog` et au PDF du manuel
  est repris par #422.
- [x] **VG** (les crédits d'IBEX hors de `CMakeLists.txt`) : close le 28
  novembre, les crédits gardés (3.66) ; #414, fusionnée le même jour, ne
  laissait qu'une phrase de `contributors.tex`, à retirer, et un PDF à refaire :
  fait par #422.
- [x] **VB** (le build CMake : quatre constats de la relecture des 19 et 20
  novembre) : une pull request par point, fusionnées le 28 novembre : VB.1 (R32,
  `-mno-daz-ftz` de `gaol::gaol` avec GCC hors de x86) par #408, VB.2 (R34, le
  type de build en minuscules) par #409, VB.3 (R108, l'archive de CMake et les
  `.gitignore`) par #410 et VB.4 (R6, les en-têtes du système dans `gaol_core`)
  par #411 ; décidé pendant le travail : voir 3.67. Ce qu'elles laissent à
  `doc/differences.md`, au `ChangeLog` et au PDF du manuel est repris par #422.
- [x] **VC** (les tests qui protégeaient moins que ce qu'ils disaient : six
  constats de la relecture des 19 et 20 novembre) : une pull request par point,
  fusionnées le 28 novembre : VC.1 (R66, les racines n-ièmes au hasard) par
  #416, VC.2 (R67, les bornes exactes de `elementary`) par #417, VC.3 (R20, les
  commentaires sur `GAOL_SOFT_FMA`) par #418, VC.4 (R68, les sous-normaux des
  tirages) par #419, VC.5 (R69, `TEST_PEQ`) par #420 et VC.6 (R71, l'expression
  vide) par #421 ; décidé pendant le travail : voir 3.68. Ce qu'elles laissent à
  `doc/differences.md` et au `ChangeLog` est repris par #422 ; le manuel ne
  change pas.
- [x] **VD** (la CI : huit constats de la relecture des 19 et 20 novembre) : une
  pull request par point, fusionnées le 29 novembre : VD.1 (R52, le chemin
  AVX-512 sous SDE) par #423, VD.2 (R54, gcovr 8) par #424, VD.3 (R55, la libc++
  des sanitizers LLVM de macOS, à l'inverse de ce qu'il propose) par #429, VD.4
  (R53, Cygwin) par #430, VD.5 (R56, la clé du cache de `performance.yml`) par
  #425, VD.6 (R57, `manual.yml`) par #426, VD.7 (R58, `VERSION.txt`) par #427 et
  VD.8 (R59, `/MD`) par #428 ; décidé pendant le travail : voir 3.70. Ce
  qu'elles laissent au `ChangeLog` et au PDF du manuel est repris par #437.
- [x] **VE** (les exemples : trois constats de la relecture des 19 et 20
  novembre) : une pull request par point, fusionnées le 29 novembre : VE.1 (R94,
  l'exemple 13 et la direction avec le chemin AVX-512) par #431, VE.2 (R95, les
  facteurs des exemples 03 et 12 prouvés par intervalles) par #432 et VE.3
  (R102, les entiers du manuel dans l'exemple 16) par #433 ; leurs suites, #435,
  #436, #438 et #439, sont fusionnées le même jour ; décidé pendant le travail :
  voir 3.71. Ce qu'elles laissent au `ChangeLog`, à `doc/differences.md` et au
  PDF du manuel est repris par #442.
- [x] **VF.10, VF.11 et VF.12** (trois restes des corrections de la relecture ;
  les autres points de VF sont dans `TODO.md`) : une pull request par point,
  fusionnées le 29 novembre : VF.10 (la clé du cache de `performance.yml`) par
  #440, VF.11 (`numbers` sous couverture) par #443 et VF.12 (les machines de
  l'audit des trois builds) par #441 ; voir 3.72. Ce qu'elles laissent au
  `ChangeLog` et au PDF du manuel est pour la synthèse de toute la tâche VF
  (`TODO.md`, « Les tâches restantes »). VF.15 (les délais de `numbers`) est
  clos sans changement : voir 3.72.
- [x] **VF.13 et VF.14** (deux restes de plus, les questions que #438 et #442
  laissaient ; les autres points de VF sont dans `TODO.md`) : fusionnées le
  30 novembre : VF.13 (les étapes « The examples » d'autotools et de meson) par
  #444 et VF.14 (« inexact » sur le chemin AVX-512) par #446 ; voir 3.73. Ce
  qu'elles laissent au `ChangeLog` est pour la synthèse de toute la tâche VF.
- [x] **VK** (aucune option pour le code qui utilise GAOL ; ajoutée le 26
  novembre) : deux pull requests, fusionnées le 2 décembre : VK.1 (les
  fonctions qui arrondissent dans la bibliothèque) par #448, qui rend aussi les
  en-têtes installés justes sans les options de GAOL, ce que les points 2 à 4 et
  6 supposaient, et VK.2 à VK.10 (les options retirées des trois builds, les
  tests compilés sans elles, les textes) par #449 ; VK.5 garde les options de
  x86 32 bits et VK.10 est documenté seulement (*décidés le 30 novembre*) ; voir
  3.75. Ce qu'elles laissent à `doc/differences.md` et au `ChangeLog` est pour
  la synthèse de VK, avec toute la tâche VF.

### Trouvé par la relecture de `configure-clean` du 14 octobre (62dad3a) : ce qui est fait

Six relecteurs indépendants (puissances entières, `pow` réel et réciproques,
autres opérations, lecture et écriture, trois builds, documentation), chaque
défaut reproduit par un programme sauf ceux dits non vérifiés dans l'ancien
`TODO.md`,
contre des références calculées à part (rationnels exacts, mpmath, MPFR). Aucune
borne fausse : environ 1,3 million de puissances entières, 550 000 `pow` réels,
600 000 autres opérations et 760 lectures de nombres encadrent tous la valeur
exacte. Le détail est dans l'ancien `TODO.md` du commit `62dad3a`, anciens 77
à 103.
- [x] **AF.** Des textes que le code contredit (96 à 103), fait par #140 avec le
  point I : « tightest » sans la limite acceptée de `pown`, `mulRevToPair` dit
  absent, le signe d'un exposant, des comptes de tests, `GAOL_USING_ASM`, les
  temps de `pow(x, 3)` d'avant le point B, « keeps its names and its results »,
  le signe d'une borne nulle de `x * d` entre les chemins AVX-512 et SSE2
  (décidé le 18 octobre : une exception acceptable au « bit for bit », à dire
  dans la documentation et les commentaires, sans changer le calcul)

### Les points partiellement faits

Les points suivants gardent un reste (voir `TODO.md` et `TODO_AFTER.md`) ; voici
leur partie faite.

- **AI.** La vitesse sur macOS, Windows et ARM : le 106 pour arm64 (intervalles
  NEON) par #146, pour Visual C++ et clang-cl x64 (SSE2) par #148, pour Windows
  32 bits avec GCC et Clang (SSE2 avec `-faligned-new=8`) par #152, pour ARM 32
  bits avec GCC (lecture directe de FPSCR) par #150, pour tous les intervalles
  FPU (noyaux sans branche) par #157, pour Visual C++, clang-cl, MinGW-w64 et
  MSYS2 sur arm64 (NEON, le 106 a) par #192, pour Visual C++ et clang-cl sur
  Windows 32 bits (SSE2, bornes en deux `double`) par #193 et pour le build
  universel de macOS (NEON et SSE2 par tranche) par #194 ; le 107 (FPCR en ligne
  sur arm64) par #146 ; le 108 (x87 et MXCSR en ligne sur x86 32 bits) par #156,
  puis son reste (CORE-MATH, les tests des registres, les outils) par #206 ; le
  109 (Visual C++ x64) par #209 ; écrire le registre seulement s'il change par
  #210 et #215 ; l'alignement de la pile 32 bits par #208 ; le contrôle de
  l'assembleur de x86-64 par #207 ; le 110 (GCC pour Windows, `-mfma
  -mprefer-vector-width=128`) par #163, puis le 133 (x86 32 bits et Cygwin) par
  #172, #173 et #174, et les jobs qui manquent de #152, #173, #174, #193 et #194
  (MSYS2 MINGW32, Cygwin avec autotools et meson, Clang vers Visual C++, macOS
  15, Xcode) par #205 ; les 111 et 115 (banc A/B, dix lignes de `run_lines.sh`)
  par #160 et #166 ; le 112, le défaut de CMake et les descriptions d'options
  par #161, le test des bits du signe de `x * d` par #171 ; le 116 par #222 et
  #224 (PG.2). Le 105 (AH) n'est pas adopté (3.10) et le reste du 112 est
  refusé (3.5, Q15c) ; restent, reportés, les 106 (b), (c) et (d)
  (`TODO_AFTER.md`, 2.2 et 4.10).
- **AJ, AK, W, X.** Rien n'est fait ; voir `TODO_AFTER.md`.
- **Y.** La synthèse des textes de la version (la tâche PI) est faite par #263
  à #274, avec #275 pour les phrases hors de `doc/differences.md` et du
  `ChangeLog` et #280 pour leurs restes ; dans la tâche PJ, le 32 (#315), le 33
  (#316 et #317), le manuel (#294), macOS 14 (#313) et les restes de la synthèse
  (#313, #314 et #318) sont faits (3.34 et 3.35), puis la publication (PJ.3,
  décidée le 12 novembre au soir : 3.36), qui attendait PU à PZ, faites le 16
  novembre (*décidé le 13 novembre* : 3.38) : la fusion de `dev` dans `master`
  par #390 le 17 novembre, les registres par #391 et l'étiquette `v5.0.0` le 18
  (3.56 et 3.57) ; le texte du point 34 est dans la section 5, point Y. PJ.4
  (l'annonce à Frédéric Goualard) est reportée après la version (#389, fermée le
  23 novembre ; `TODO_AFTER.md` 1.7, retiré le 29 : 7.77).

- **PX.3, le reste.** Les `TEST_EQ` à 1e-8 que PX.3 nomme sont remplacés par
  #353 (`TEST_HULL`, `hull_values.py`) ; les 57 autres
  (`tests/non_arithmetic.cpp` 50, `input_output.cpp` 2, `assignment.cpp` 1 et
  `intervalf.cpp` 4) et les 31 `TEST_HULL` dont une borne est un double le sont
  par #379 (2.3 et 3.46).

## 5. Les anciens numéros faits

Les cases cochées de l'ancienne issue #142, avec leur compte rendu, par point.

### AB. Des exceptions flottantes levées à tort

- **77.** `pow([2], [1023.9999])` (et `pow(I, d)`, `gaol_pown_ll()`, `pow_rel`,
  `pow_exponent_rel`, `textToInterval`) lève `FE_INVALID` près du dépassement :
  `exp_1()` de CORE-MATH calcule ∞ − ∞. Décidé le 14 octobre : le correctif dans
  `3rd/math-core/src/binary64/pow/pow.c`, ligne marquée `/* GAOL */`, correctif
  8 de `3rd/README.md` (à proposer en amont, #125), et un cas dans
  `extreme_powers[]` de `tests/rounding_direction.cpp`. Fait le 19 octobre par
  #144 : `RHO2` abaissé à `0x1.62e42d29db3f0p+9` (le plus grand double tel que
  rh·`INVLOG2` ≤ 4194303,5 − 2^−31), cas dans `powers_near_overflow[]` de
  `rounding_direction.cpp` et dans `core_math.cpp`.
- **78.** `cancel_minus([DBL_MAX], [-DBL_MAX])` et `cancel_plus([DBL_MAX],
  [DBL_MAX])` lèvent `FE_INVALID` (`two_sum()` calcule ∞ − ∞) : e = 0 quand la
  somme est infinie, et [M] − [−M] dans le test. Fait le 20 octobre par #151 :
  `two_sum()` donne e = 0 pour une somme infinie, puis le Fast2Sum de Dekker
  (l'opérande de plus grand module en premier), qui corrige aussi une somme
  finie à mi-chemin de deux doubles que la relecture a trouvée ;
  `cancels_next_to_the_largest[]` dans `tests/rounding_direction.cpp`, 9 cas.
- **79 (la lecture).** Lire `1e400`, ou tout nombre au-delà du plus grand
  double, lève `FE_OVERFLOW` : le `strtod()` du lexeur (`gaol_enclose_number()`)
  le calcule, et un programme qui a activé le piège meurt à la lecture ; relevé
  par #149, ajouté au 79 le 20 octobre. Fait le 24 octobre par #182 : un nombre
  qui peut dépasser le plus grand double est comparé à DBL_MAX avant `strtod()`,
  qui n'est plus appelé s'il est au-dessus ; `FE_UNDERFLOW` de `strtod()` pour
  les nombres sous 2^-1022 est réglé de la même façon (décidé le 24 octobre) ;
  `readings_above_the_largest_double[]` et
  `readings_below_the_least_normal_double[]` de `tests/rounding_direction.cpp`.
- **79 (les fonctions).** `sqrt([1, DBL_MAX])`, `nth_root([DBL_MAX], 3)`,
  `sin([-1, DBL_MAX])`, `tan([DBL_MAX])`, `div_rel([1], [2^-1074, 1], [1, 2])`,
  `sqrt_rel([DBL_MAX], [-3, 0])` et d'autres levaient `FE_OVERFLOW` pour un
  résultat fini, alors que `doc/using.md` et le manuel disent que `FE_OVERFLOW`
  ou `FE_DIVBYZERO` signalent une borne infinie. Décidé le 14 octobre : corriger
  le code, non les textes ; mettre à l'échelle les vérifications de `sqrt` et
  des racines, et chercher les autres débordements intermédiaires. Fait le 24
  octobre par #184 (voir 2.3) : la sonde a trouvé 34 formes fautives sur 131,
  dont `pow_rel`, `pow_exponent_rel`, `atanh_rel` (division par zéro) et
  `nth_root` jusqu'à l'ordre 2^32, que le point ne nommait pas ; quotients et
  produits saturants, racines mises à l'échelle (et non le produit fusionné
  `fma(u, u, -v)`), `pow_up_without_overflow_exception()` ; la phrase « An
  infinite bound comes from a division by zero or from an overflow » est
  supprimée de `doc/using.md` et du manuel (décidé le 24 octobre) ;
  `flag_functions_raise_no_exception_for_a_finite_result()` et `trap_cases()` de
  `tests/rounding_direction.cpp`.
- **80.** `1/[0, 1]` ne lève plus la division par zéro depuis #121, mais
  `doc/using.md` et le manuel le donnent encore en exemple : garder `log([0,
  1])` seul. Fait le 20 octobre par #151 : `1/[0, 1]` retiré de `doc/using.md`
  et du manuel, où il reste `log([0, 1])` et `[1e308]*10`.

### AC. `nth_root` d'un sous-normal et réciproques de `pow`

- **81.** `nth_root([2^-1074], 33)` et `rootn` d'un sous-normal (n ≥ 4) sont à
  des milliers, voire des milliards de doubles des bornes les plus serrées que
  `doc/accuracy.md` promet : les preuves `ipow_hi()` et `ipow_lo()` passent par
  une puissance sous-normale. Prouver avec une puissance mise à l'échelle, ou
  corriger les textes. Fait le 20 octobre par #158 : pour x < 2^-1020, les
  preuves prennent des puissances mises à l'échelle (`ipow_hi_scaled()`,
  `ipow_lo_scaled()`, `compare_scaled()`), choisies une fois par des gabarits
  (`plain_proofs`, `scaled_proofs`) pour que les autres x gardent le code
  d'avant ; `roots_of_tiny_numbers()` dans `tests/arithmetic.cpp`, qui échoue 17
  fois avec les sources de `configure-clean` ; une borne peut être à 2 doubles
  de la plus serrée (4 pour q < 0), pour tout x, ce que disent le commentaire de
  `newton_root()` et `doc/accuracy.md`.
- **82.** `pow_rel` et `pow_exponent_rel` (`powRev1`, `powRev2`) n'avaient pas
  la garde de `[±oo]` de `pow` : `powRev1([+oo], [2], R)` rendait [1, 1 +
  2^-52], `powRev2([+oo], [2], R)` [0, 2^-1074], `powRev1([2], [+oo], R)`
  [DBL_MAX, +oo] et `powRev1([-oo], [0, 1], R)` [1, +oo], là où `pow(x, [±oo])`
  est vide ; ces arguments ne se construisent qu'avec `interval(__m128d)` ou son
  équivalent NEON. Fait le 24 octobre par #183 : `holds_no_real()` dans
  `pow_rel_upward()` et `pow_exponent_rel_upward()`, et
  `pow_reverse_infinite_arguments()` de `tests/reverse.cpp` (287 vérifications
  échouent sans la correction). Le reste, décidé le 24 octobre, une garde dans
  le constructeur public, est fait le 25 octobre par #189.

### AD. La lecture et l'écriture des intervalles

- **83.** Un exposant entier hors des `int` est refusé dans un texte
  (`nth_root(8,3000000000)`, `rootn`, `pown`), alors que `nth_root(8,
  3000000000LL)` est calculé. Fait le 20 octobre par #149 : le second argument
  est un `long long` (`gaol_integer_exponent()`), saturé à ±(2^63 − 2) à partir
  de 2^63 ; `integer_exponents()` dans `tests/expressions.cpp`.
- **84.** `[l, u]` avec l > u est lu comme un intervalle non vide quand les deux
  nombres s'arrondissent au même double (`[9007199254740993, 9007199254740992]`
  donnait [2^53]). Fait le 20 octobre par #149 : le vide dans les deux espaces
  de noms ; les nombres qui ne sont pas des doubles sont des `inside_node`,
  strictement dans leur encadrement, et deux d'entre eux entre les mêmes deux
  doubles sont comparés exactement (`compare_numbers()` du lexeur) ; pi contre
  un autre nombre, les nombres loin au-delà des doubles et les bornes calculées
  restent non départagés (sur-ensemble sûr) ; `<a, b>` refuse une borne qui
  n'est pas un double ; `reversed_bounds()` et `degenerate_bounds()` dans
  `tests/expressions.cpp`.
- **85.** Le plafond de l'exposant déborde un `long` de 32 bits (Windows, i386,
  armhf) : `"1e"` suivi de 536,8 millions de 9 était lu [0, 2^-1074] au lieu de
  [DBL_MAX, +oo]. Fait le 24 octobre par #182 : `k`, `k2`, `kb`, `exponent`,
  `q`, `places` et les comptes de chiffres du lexeur en `long long` ; le test de
  512 Mio qui la gardait est retiré (1,5 Gio sur les jobs Windows x64), la
  preuve est dans la description de #182 (conteneur Debian i386).
- **87.** Un nombre incertain juste après un `+` ou un `-` binaire est refusé
  (`10-3.56?1`, `[1,2]+3?`), alors que le manuel dit qu'ils se combinent dans
  n'importe quel ordre : décidé le 19 octobre : le documenter sans changer le
  lexeur (une espace est nécessaire : `10 - 3.56?1`). Fait le 23 octobre par
  #164 : documenté dans le manuel (paragraphe « The uncertain form ») et dans
  `doc/using.md` (section « Common errors »).
- **88.** Lire un long nombre prend un temps quadratique en ses chiffres (0,28 s
  pour 80 000 chiffres, 4,4 s pour 320 000), donc un texte venu d'ailleurs peut
  bloquer un programme. Décidé le 19 octobre : garder la décision du 3 octobre
  de l'ancien 18 (« on ne fait rien ») et documenter dans le manuel et `doc/`
  que la lecture est quadratique en le nombre de chiffres. Fait le 23 octobre
  par #164 : documenté dans le manuel (paragraphe « Numbers ») et dans
  `doc/using.md`, avec les temps (0,017 s pour 20 000 chiffres, 0,28 s pour 80
  000, 4,4 s pour 320 000).
- **89.** Le format `agreeing` écrit `interval(4.0)` `4.000000000000000`, quand
  `bounds` écrit `[4]` : à documenter dans le commentaire d'`interval_format` et
  dans le manuel. Fait le 23 octobre par #164 : documenté dans le commentaire
  d'`interval_format` (`gaol/core/gaol_interval_core.h`) et dans le manuel
  (section « Output format ») ; un zéro s'écrit `[0]` dans tous les formats.
- **114.** (nouveau, issue #107) `parse_interval(nullptr)` plante (`strlen` d'un
  pointeur nul) : rendre `false`, avec un test dans `tests/expressions.cpp` et
  une note Doxygen dans `gaol/parser/gaol_parser.h`. Fait le 20 octobre par #147
  : `parse_interval()` rend `false` pour un pointeur nul, `null_pointer()` dans
  `tests/expressions.cpp`.
- **`<a, b>` et une borne calculée** (question de #149). `<a, b>` acceptait une
  borne calculée qui n'est pas un double (`<[0.1], 0x1.9999999999999p-4>`) ;
  seuls les nombres écrits et pi étaient refusés. Fait le 24 octobre par #182 :
  toute borne dont la valeur n'est pas un point est refusée par
  `input_format_error` ; huit entrées de plus à `degenerate_bounds()` de
  `tests/expressions.cpp`.

### AE. Les trois builds

- **90.** autotools et meson ne vérifient que le compilateur C++ pour Clang sur
  ARM 32 bits, et `-frounding-math` que le C++ dans les trois builds, alors que
  CORE-MATH est compilé en C. Non vérifiable ici. Fait le 19 octobre par #145 :
  le compilateur C vérifié comme le C++ dans les trois builds, les jobs
  `clang-arm32` et `clang-14-arm64` vérifient les neuf refus.
- **91.** `tests/refused_options.sh` se dit sauté (77) au lieu d'échouer quand
  le programme ne compile pas : prétraiter `/dev/null`. Fait le 23 octobre par
  #164 : le script sonde le compilateur avec `$GAOL_CXX $GAOL_CXXFLAGS -dM -E -x
  c++ /dev/null` ; sans les en-têtes de GAOL, il échoue (FAIL) au lieu de se
  dire sauté.
- **94.** `make_probe.py` sonde `GAOL_RND_SSE_REGISTER`, que `compare.py` ne
  compare pas. Fait le 23 octobre par #164 : `GAOL_RND_SSE_REGISTER` ajouté aux
  `MACROS` de `compare.py`.

### AP. Les suites des réponses du 22 et du 23 octobre

- **128.** `gaol::textToInterval(nullptr)`, `textToInterval(nullptr, "1")`,
  `gaol_ieee1788::textToInterval(nullptr)` et `exactToInterval(nullptr)`
  construisent un `std::string` d'un pointeur nul avant GAOL (indéfini ;
  `std::logic_error` avec libstdc++). Décidé le 22 octobre (Q13) : lever
  `input_format_error`. Fait le 24 octobre par #180 : des surcharges `const
  char*` ; `null_text()` de `tests/expressions.cpp`.
- **Un `file` nul dans une `gaol_exception`** (question de #147). Écrit sur un
  flux, il le met à l'état `bad` avec libstdc++. Décidé le 24 octobre : «
  (unknown file) ». Fait le 24 octobre par #181, avec le message nul de
  `gaol_warning()` et de `gaol_error()` (texte vide).
- **133.** GCC pour Windows : x86 32 bits sans FMA et Cygwin. Fait par #172
  (`-mfma -mprefer-vector-width=128` aussi à 32 bits, `pow(x, 3)` de 70 à 12 ns,
  un job sans FMA qui garde le `fma()` x87 de mingw-w64 11) puis #173 et #174
  (Cygwin x86-64 pris en charge : `_mm_malloc`,
  `previous_float()`/`next_float()` aux bords des doubles, `fma_once()` et le
  test d'exécution de `GAOL_FMA` en `__builtin_fma`, refusé sans FMA, pas de
  `package_source` sous Cygwin, un job de CI ; `is_bisectable()` par
  `next_float()`). Fusionnées les 23 et 24 octobre. Le Debug complet de Cygwin,
  et autotools et meson sous Cygwin, sont faits par #205 (27 octobre).
- **131.** Les noyaux de SSE2 (`add_bounds()`, `sub_bounds()`, `mul_bounds()`,
  `div_bounds()`, `sqr_bounds()`) exportés dans `gaol_core` : dans
  `gaol_detail`, comme les autres aides internes. Décidé le 22 octobre (Q15a,
  #124) ; Q15b (garder le plus rapide) et Q15c (ne pas passer le sens d'arrondi
  à `3rd/math-core`) sont des « non ». Fait le 25 octobre par #186, avec les
  noyaux NEON (voir 2.3).
- **129.** Durcir `sqrt_bounds()` des intervalles NEON par un masque sur le bit
  de signe, à la place du maximum, contre `FPCR.AH`. Décidé le 22 octobre (Q10a,
  #154) : validé sur une copie, bit à bit identique, dans une pull request à
  part. Fait le 25 octobre par #187.
- **130.** `process.md` : une phrase pour Ubuntu 24.04 au §6.1 à la place du
  paragraphe que #155 avait retiré, une date et un commit dans l'en-tête, rien
  pour `GAOL_V9/GAOL` au §3.3. Décidé le 22 octobre (Q9a à Q9c, #155). Fait le
  25 octobre par #196.
- **132.** Porter le noyau empaqueté de `pown` (`GAOL_POWN_PACKED`) sur arm64.
  Décidé le 22 octobre (Q14a, #146) ; Q14b (un test des bits du signe d'un zéro)
  et Q14c (jobs Clang 15 à 17 et GCC 9 à 10, test `mrs` et `msr` sur Neoverse)
  sont des « non ». Fait le 25 octobre par #188, avec la répartition des noyaux
  par sorte d'intervalles (voir 2.3) : gain de 1,03 à 1,07 sur un M2.
- **`bisect(ratio)` et `is_bisectable()` sous FZ** (reste du point Q, #146).
  Décidé le 24 octobre : revérifier le défaut, puis le corriger par les bits,
  avec un test qui échoue sans la correction. Fait le 25 octobre par #190.
- **Les restes de la tâche PD** (25 octobre) : les cinq pièges de #149, #150,
  #192 et #194 dans `process.md` §11 ; `doc/accuracy.md` sans `interval(sl, su)`
  (#149) ; le nom du build par défaut dans `itf1788.py` (#146) ; les tests de
  `std::pow` (#158), rien à changer ; le masquage des exceptions de #184 (#185),
  gardé ; les mutants de `mutate.py` (#188), dont les dix `neon-*` lancés sur un
  Apple M2 ; l'échec de CI de #189, passé dans `TODO_AFTER.md`. Faits par #196
  et #197 (voir 2.3).

### Restes des relectures de pull requests, de `process.md` et de la documentation (AL, nouveau)

- **117.** `doc/accuracy.md`, ligne de `pow` : supprimer la phrase « 4 doubles
  on the special cases » (décidé le 18 octobre, question de #99). Fait le 23
  octobre par #164 : la phrase est supprimée.
- **118.** `process.md` : retirer au §6.1 le paragraphe du 12 octobre sur une
  machine Ubuntu 24.04 (décidé le 18 octobre) ; `git switch --no-track -c` au
  §7.3 (question de #109) ; refaire le §12 « Où en est le travail » et l'en-tête
  « État au 13 octobre » ; au §6.2, `-DGAOL_ARM64=OFF` avec `-DGAOL_SIMD=OFF`
  pour la variante FPU (l. 289, comme l. 107 de
  `todo-notes/orchestration/HOUSE_RULES.md`). Fait le 20 octobre par #155 : le
  paragraphe d'Ubuntu 24.04 retiré du §6.1, `git switch --no-track -c` au §7.3,
  `-DGAOL_ARM64=OFF` avec la variante FPU au §6.2 et dans `HOUSE_RULES.md`,
  l'en-tête et le §12 refaits ; et, au-delà du point, les §2 et §9.
- **119.** Manuel, « Compilers and options refused » : « Each of the following
  gave bounds not enclosing the exact results » est suivi de l'entrée MinGW-w64
  pour ARM « not tested » (remarqué par #111). Fait le 23 octobre par #164 :
  reformulé en « Each of the following gave bounds not enclosing the exact
  results or was not tested ».
- **120.** Documenter que le code écrit dans `namespace gaol { }` voit les
  using-declarations de `gaol` (`sqrt(2.0)` n'y compile plus) : pièges de «
  Common errors » (remarqué par #87). Fait le 23 octobre par #164 : ajouté aux
  pièges de « Common errors » de `doc/using.md` et du manuel.
- **(AI, #148)** `/W4 /WX` en Debug : `textToInterval()` de `gaol_interval.cpp`
  a un `return` après `gaol_ERROR()`, inatteignable à `/Od` pour Visual C++
  19.44 et 19.51 (C4702, vu sur Compiler Explorer) ; aucun job ne compile en
  `/W4 /WX` en Debug. Fait le 23 octobre par #164 : les `return` retirés de
  `textToInterval()`, un job « Visual Studio 2026 x64 Debug, /W4 /WX » dans
  `windows.yml`, `/wd4702` pour le parser bison dans `CMakeLists.txt`.
- **121.** `.continue/` dans `.gitignore` (question de #103 ; décidé le 22
  octobre, Q2). Fait le 23 octobre par #164 : `.continue/` ajouté au
  `.gitignore`, avec un commentaire.
- **122.** `gaol_performance` est compilé en C++17 dans les trois builds sans en
  avoir besoin (remarqué par #95). Fait le 23 octobre par #164 : C++14 dans les
  trois builds (CMake `CXX_STANDARD 14`, autotools `-std=c++14`, meson
  `cpp_std=c++14`).
- **123.** Lignes de crédit qui restent : les descriptions de #15 à #24 («
  Generated with Claude Code »), de #60 à #63 et un commentaire de chacune de
  #58 et #60 à #63 à nettoyer ; 24 commits (14 au 21 septembre, dont 16 dans
  `master`) portent « Co-Authored-By: Claude Opus 5 » et 6 commits de #99 «
  Co-authored-by: Jordan08 » : on ne les corrige pas sans réécrire l'historique
  de branches partagées. Décidé le 19 octobre : les laisser, sans réécrire
  l'historique avant la fusion dans `MATH-CORE` et `master`. Fait le 20 octobre
  pour les descriptions et les commentaires de pull requests ; les commits
  restent (décidé le 19 octobre).
- **124.** Fermer #70 (le mainteneur y a répondu : pas de `std::less` pour
  `gaol::interval`) et retirer de #49 « la spécialisation de `std::less` reste
  reportée » : fait le 19 octobre.
- **127.** (AO, question de #141) `GAOL_IX86_LINUX`, `GAOL_AARCH64_LINUX` et
  `GAOL_HAVE_AVX512_TARGET` sont définies par les trois builds et lues par aucun
  code (celle-ci par l'audit seulement) : décidé le 19 octobre, on les garde, et
  #143 corrige les phrases « les macros que lisent les sources de GAOL, et rien
  d'autre » (celle de `doc/differences.md` par la synthèse de la tâche PI,
  `16a21ab`, 30 octobre) : fait le 19 octobre.
- **125.** (AM) `GAOL_SIZEOF_INT` et `GAOL_SIZEOF_LONG_LONG_INT` laissés à
  `<limits.h>`, sans valeur par défaut (question de #120, case de #49) ; les
  tests et les `.cpp` de la bibliothèque ne sont pas sous `-Wundef`. Clos le 22
  octobre (Q3) : `gaol/gaol_config.h` a déjà les valeurs par défaut (4 ou 8
  selon `UINT_MAX`, 8 selon `ULLONG_MAX`) ; point retiré de `TODO.md` le 23
  octobre.

### Études de vitesse, toutes avant v5.0.0 (décidé le 19 octobre), sauf le 113 (reporté après la version le 22 octobre)

- **107.** `GAOL_PRESERVE_ROUNDING` : 45 à 50 ns par opération sur macOS arm64
  (trente fois le build par défaut) ; lire et écrire FPCR en ligne (`mrs`,
  `msr`). Fait le 19 octobre par #146 : FPCR lu par `mrs` et écrit seulement
  s'il change, `GAOL_PRESERVE_ROUNDING` de 39 à 27 ns par opération sur un M2 ;
  les 27 ns qui restent (deux `msr`) sont dans le 113.
- **110.** GCC pour Windows : `pow(x, 3)`, `log` et `cos` 5 à 10 fois plus lents
  que Clang, probablement faute de `-mfma` (`fma()` logiciel) ; mesurer avec
  `-mfma` donné à la main. Fait le 23 octobre par #163 : GCC pour Windows x86-64
  reçoit `-mfma -mprefer-vector-width=128` (aucune instruction `%ymm` dans les
  objets, ce que `.github/scripts/check-gcc-windows-fma.sh` vérifie à chaque
  build) ; sur le runner (MSYS2 UCRT64, GCC 16.2), `pow(x, 3)` de 52,3 à 8,7 ns,
  `log` de 106,4 à 33,6 et `cos` de 260,5 à 55,4. Deux défauts de
  `GAOL_PRESERVE_ROUNDING` avec mingw-w64 13 et plus sur x86-64, que les
  nouvelles entrées du job MSYS2 ont montrés, sont corrigés : `fesetround()`
  efface les indicateurs de MXCSR (`gaol::cleanup()` et `restore_rounding()`
  aussi, sans la préservation) et `fegetround()` joint par OU les champs RC des
  deux unités ; GAOL lit et écrit maintenant lui-même les registres.
- **111.** Les temps de la CI ne se comparent pas d'un passage à l'autre :
  mesurer deux builds alternés dans le même job, ou garder le meilleur de
  plusieurs passages (à décider). Décidé le 22 octobre (deux builds alternés) et
  fait par #160 (fusionnée dans la nuit du 22 au 23 octobre) :
  `.github/workflows/performance.yml` construit et mesure, dans le même job, la
  base d'une pull request (le premier parent de son commit de fusion) et sa
  tête, en trois passages alternés (Ubuntu 24.04 avec GCC, Clang et
  `GAOL_PRESERVE_ROUNDING`, macOS 26 arm64, Visual Studio 2026 x64 et x86,
  MSYS2), et écrit dans le résumé du job un tableau base / pull request /
  rapport, sans qu'aucun temps ne fasse échouer un job ;
  `.github/scripts/performance-ab.sh`, `compare-performance.py` et un test des
  outils.
- **115.** (nouveau) `make perf` et l'étape « Performance » de la CI ne lancent
  pas les dix lignes de `run_lines.sh` (question de #124). Fait par #160 : `make
  perf` lance les dix lignes dans les trois builds (aussi sur macOS), et l'outil
  de la CI les compare entre la base et la pull request.
- **126 (AN).** Évaluer les pistes SIMD et FMA : fait par #154 (`doc/simd.md`,
  qui répond aux quatre étapes de l'issue #101 ; le `// TODO: Rewrite as many
  functions as possible to use SIMD instructions` de
  `gaol/core/gaol_interval_core.cpp` est remplacé). Ce qui reste (durcir
  `sqrt_bounds()` contre `FPCR.AH`, fait par #187 le 25 octobre ; l'arrondi
  embarqué scalaire de `/` sur Intel, fait par #191 le 25 octobre ; RISC-V
  scalaire, POWER, s390x) est dans `TODO_AFTER.md` ; `pow(x, 2)` par `sqr` est
  fait par #162 (3,3 fois plus rapide avec NEON, 2,5 avec la FPU, au signe d'un
  zéro et aux indicateurs de `sqr` près).
- **106 (a).** NEON pour Visual C++ arm64 (`arm64_neon.h`), qui n'y était pas
  pris, ni avec clang-cl ni avec MinGW-w64. Fait le 25 octobre par #192, puis, à
  la demande du mainteneur (NEON avec tous les compilateurs de l'arm64, SSE2
  avec tous ceux de l'x86, le FPU là où l'on n'a pas le choix), par #193 (SSE2
  pour Visual C++ et clang-cl sur x86 32 bits) et #194 (le build universel de
  macOS) : voir 2.3 pour les mesures et la section 1 pour la règle.
- **PG.6** (tâche PG, nouveau). La division du chemin AVX-512 : essayer deux
  `vdivsd {er}` scalaires pour `/` (`doc/simd.md`, tableau « Verdicts »). Fait
  le 25 octobre par #191 : `x / d` de 3,62 à 2,76 ns sur l'i7-1185G7 ; le `x /
  y` de l'interface le faisait déjà depuis cf60ef6, ce que la description du
  point ignorait ; les divisions du dispatch et du `1/h` sont converties sans
  gain (les trois questions restées ouvertes sont dans #220).
- **PG.1, le 105 (AH).** `-mbranches-within-32B-boundaries` pour les builds de
  GAOL : *décidé le 28 octobre*, non adopté ; voir 3.10 et `TODO_AFTER.md`, 3.6.
  (Numéros de `TODO.md` d'avant le 29 octobre pour PG.1 à PG.10.)
- **PG.2, le 116 (AI).** Des écarts de temps sans cause trouvée : un seul se
  reproduit avec Clang 21 (`nth_root(x, -2)` avec la préservation), fait par
  #222 ; `sqrt(x)` 16 fois plus lente avec GCC sur Intel : fait par #224.
- **PG.4.** Le seuil de la liste du banc A/B : 1,5, fait par #217.
- **PG.5, le 112 (AI).** Rien à faire pour les fonctions élémentaires avec
  `GAOL_PRESERVE_ROUNDING` : décidé le 22 octobre (Q15c), reporté
  (`TODO_AFTER.md`, 3.2).
- **PG.6 (#182).** La lecture d'un nombre sous-normal prend 3 à 10 fois plus de
  temps qu'avant : *décidé le 28 octobre*, laissé tel quel.
- **PG.7 (#188).** La cause du gain faible du noyau de `pown` de NEON : fait par
  #219 (Clang scalarise les comparaisons vectorielles avec `-frounding-math`).
- **PG.8 (#192, #195).** Le quotient des intervalles NEON plus lent qu'avec le
  FPU avec clang-cl : fait par #225 (le noyau court, 1,35 fois avec Clang 18).
- **PG.10 (#210).** `set_rounding()` et `set_rounding_and_flush_modes()` sans
  écrire pour rien : fait par #218.
- **PG.3, le 106 (AI), le reste (b), (c) et (d)** : reportés (`TODO_AFTER.md`,
  2.2 et 4.10) ; **PG.9** : (a) et (c) faits par #220, (b) inchangé.
- **Les écarts de GCC avec Clang** (tâche PG, *décidé le 29 octobre*). `x + y`,
  `x - y` et les lignes d'additions avec GCC : fait par #230 ; le placement de
  Clang 21 : #232 ; `x | y` et `x &= y` de SSE2 : #234 ; `x * y` de NEON : #235.
  `max(x, y)` et `min(x, y)` : #236. Le contrôle de
  l'assembleur avec GCC : #223, puis son garde `DENORMAL` #227 et son job de CI
  #228 ; la grille de `diffarith` : #229 ; les masques d'exceptions de
  `pow_rel()` : #231.
- **Les autres noyaux NEON** (PG, point 2, *décidé le 29 octobre*). Fait après
  `max` et `min` (#236) : `inverse()` par #242 (avec le test #245), `interval(l,
  r)` par #248, `x * y` par #249, `x op= d` par #250, et le noyau de `max` et
  `min` lui-même raccourci par #239 (F4b2). `x / y` et `x %= y` : les tests de
  NaN et de zéro sur les bits perdent sur le M2 (#243, #244, fermées), le
  diviseur borne le N2. `add`, `sub`, `sqr`, `sqrt`, `x &= y`, `x |= y`, `hull`,
  `x <= y`, `contains` et `midpoint` n'ont aucun motif (la revue de #248).
- **`x <= y`** (GCC 13 sur Intel, 4 à 6 ns dans un état de placement lent) :
  #279, après les essais #246, #247, #277 et #278 ; le prix et les pertes sont
  dans 2.3, #279 (`TODO_AFTER.md`, 5).
- **Le bruit de placement de Visual C++ arm64** (`x + y`, `x - y`, `line of 15
  +` bougeaient de 8 à 17 % pour toute pull request) : #262.
- **Le tableau de Clang 21** (PG, point 1) : dans PJ (*décidé le 30 octobre*),
  avec la mesure de la version.

### Décisions du mainteneur attendues, puis prises

- **F (46, #64).** `operator>>` : garder un intervalle par ligne, n'accepter que
  les littéraux lus jusqu'au crochet fermant, ou une fonction à part pour lire
  un intervalle dans un flux. Décidé le 22 octobre (Q4) : garder un intervalle
  par ligne (comportement actuel, documenté), pas de changement ; l'issue #64
  est fermée le 23 octobre.
- **W (26, #67).** Décorations d'IEEE 1788, simple indicateur de sortie de
  domaine local au thread, ou seulement documenter. Décidé le 22 octobre (Q5) :
  rien pour l'instant, GAOL reste un intervalle nu et les pièges sont documentés
  (#140) ; reporté indéfiniment.
- Les décisions à prendre des sections 1 à 3 : 121 (fait par #164, décidé le 22
  octobre, Q2) et 125 (clos le 22 octobre, Q3).

### Y. La publication de v5.0.0 (34, PJ.3)

Le texte du point 34 de `TODO.md` quand PJ est faite (18 novembre), coupé de ce
fichier-là ; les décisions sont en 3.32, 3.33, 3.36, 3.55 à 3.57. La pull
request de `dev` dans `master` est #390, que la session a ouverte sur la demande
du mainteneur, contre ce que dit le texte plus bas (3.56).

- **34** : les recettes FetchContent récupèrent GAOL 4 : `doc/using.md`, le
  manuel et `tests/fetch_content` prennent la branche `master` de
  `Jordan08/GAOL`, et le `git clone` de `doc/building.md` la branche par défaut.
  `master` est GAOL 4.3.2, avec lequel les programmes de la documentation ne
  compilent pas, et il n'y a pas d'étiquette `v5.0.0`. *Décidé le 12 novembre*
  (à la place du chemin du 3 octobre, par `MATH-CORE`, que le mainteneur a
  supprimée sur GitHub le 11 novembre) : fusionner la branche des versions dans
  `master`, puis étiqueter `v5.0.0` ; *décidé le 17 novembre*, cette branche est
  `dev` : `configure-clean`, supprimée, ne sert plus à rien. C'est une vraie
  fusion : `master` a deux commits de plus, `577c850` et `406d850`, ceux de
  `.claude/CLAUDE.md`, que `dev` a par `68fe887` et `195e4a2`. *Décidé le 17
  novembre* : ce fichier sort du dépôt, pour `master` comme pour `dev` ; il est
  dans `/home/jninin/Documents/WORK/DEV/GAOL/CLAUDE.md`, dossier parent des
  clones, et noté dans `~/.claude/CLAUDE.md` ; la pull request #384 l'a retiré
  de `master` (fusionnée le 17 novembre à 9 h 42 UTC), et `dev` ne l'a plus
  (7.50), de sorte que la fusion donne l'arbre de `dev`. Les notes de travail
  (`TODO*.md`, `process.md`, `STEP.md`) sont dans l'arbre de `master` après la
  fusion ; les archives des sources, celles de la Release comprises, ne les ont
  pas (`.gitattributes`, `export-ignore`, que `buildsystems-dist` contrôle).
  *Décidé le 12 novembre au soir* (`TODO_DONE.md` 3.36) : le mainteneur ouvre et
  fusionne lui-même cette pull request, la session ne l'ouvre pas ; une fois la
  fusion faite, et sur son mot seulement, la session pose sur le commit de
  fusion l'étiquette `v5.0.0`, annotée comme `v4.3.2`, qui lance `release.yml` :
  la GitHub Release, avec les notes que génère GitHub et les trois paquets
  (`.deb`, `.pkg` de macOS, `.exe` de Windows) ; aucune date ne change, et rien
  n'est gardé de l'ancien `master` (pas de branche `gaol-4`, les étiquettes
  `v4.*` suffisent). *Décidé le 12 novembre* : les recettes FetchContent
  (`doc/using.md`, le manuel, `tests/fetch_content`) et le `git clone` de
  `doc/building.md` visent `master` tout le temps, avant comme après
  l'étiquette, pour avoir la dernière version de GAOL ; elles ne citent donc
  jamais `v5.0.0`, et rien n'est à y changer à la publication (elles disent déjà
  `GIT_TAG master`). *Vérifié le 8 novembre* par l'API de GitHub (lecture seule)
  : `master`, la branche par défaut, n'a pas de protection classique, mais le
  jeu de règles « master verif » (18 octobre, actif, sans contournement, même
  pour le mainteneur) interdit de la supprimer et d'y pousser autre chose qu'une
  avance rapide, et exige une pull request (0 approbation, fusion, squash et
  rebase permis) ; aucun contrôle d'état n'est exigé, donc aucun job de macOS 14
  ; rien ne vise les étiquettes (les quatre `v4.*` existent). La fusion de `dev`
  dans `master` passe donc par une pull request, non par un push direct. La CI
  de `master` échoue sans rapport avec GAOL : ses workflows d'avant la version
  demandent « Visual Studio 2022 » à l'image `windows-11-arm`, qui ne l'a plus
  (les deux jobs arm64 de Windows échouent depuis le 30 septembre), et des
  runners de macOS 14 ; ceux de `dev` les remplacent à la fusion (pull request
  #384 : 3.50). Après v5.0.0, le développement continue dans `dev` (*décidé le
  12 novembre*, process.md §13) et `master` ne reçoit que les versions de `dev`.
  Les commits à ligne de crédit (123) restent (*décidé le 19 octobre*). La
  licence est dite (LGPL pour GAOL, MIT pour CORE-MATH) dans la section «
  Licences » de `README.md` et dans le manuel : fait. Pour #281, les cas de
  `tests/test_ibex_codac.cpp` viennent de tests d'IBEX et de Codac sous LGPL v3
  (leur `COPYING.LESSER`), alors que le `README.md` dit GAOL sous LGPL v2
  (`COPYING.LIB`) ; l'en-tête du fichier donne les copyrights et les deux
  licences sans conclure (*décidé le 2 novembre* : l'en-tête seul). *Décidé le 5
  novembre* : le mainteneur écrit aux auteurs d'IBEX et de Codac (Gilles
  Chabert, Simon Rohou) pour leur accord, et l'en-tête seul reste en attendant.
  *Décidé le 17 novembre* : la version n'attend pas leur réponse ; ce qui reste
  *à décider* à leur réponse (une ligne dans la section « Licences » du
  `README.md`, voire un `COPYING.LESSER`) était dans `TODO_AFTER.md` 1.8, retiré
  le 29 novembre (7.77). *Décidé le 17 novembre* aussi : le message de
  l'étiquette annotée est « GAOL 5.0.0:
  CORE-MATH bounds, IEEE 1788-2015, three alike builds, a new manual » ; si les
  jobs de macOS de `dev` manquent de runner (capacité des runners macOS arm64 de
  GitHub), le mainteneur ouvre quand même la pull request vers `master` et sa
  propre CI fait foi : le texte de la pull request dit celle-là (3.55).

## 6. Les questions ouvertes des pull requests, tranchées

Les « Questions ouvertes » des descriptions de #146 à #163, que l'ancien
`TODO.md` gardait sous « Remarqué par #NN, à trier », avec leur sort. Les
questions qui restent sans réponse sont dans `TODO.md` (tâches PH et PJ)
et `TODO_AFTER.md` ; elles ne sont pas répétées ici.

### #146

- **`pow(x, 3)` à 6,5 ns sur arm64** : le noyau empaqueté de `pown`
  (`GAOL_POWN_PACKED`, FMA sur deux voies) n'existe que pour SSE2 ; un
  `vfmaq_f64` ne gagnerait qu'un facteur de l'ordre de 1,5, pour 150 lignes
  d'intrinsèques SSE2 à porter sans pouvoir les tester avec GCC. *Décidé le 22
  octobre (Q14a)* : le porter, c'est le 132.
- **Le signe d'un zéro** diffère de celui des intervalles FPU et SSE2 avec NEON
  (documenté, comme pour AVX-512) : aucun test ne compare les bits d'un zéro.
- **Pas de job** pour Clang 15 à 17 ni GCC 9 à 10 sur arm64, et aucun test de
  `mrs` et `msr` sur Neoverse (le coût et la présence de FIZ ne sont pas mesurés
  ; #150 mesure seulement, sur les runners arm64 de GitHub, les intervalles NEON
  avec FPCR 1,4 à 2,0 fois plus rapides que les intervalles FPU avec la
  bibliothèque C, avec `GAOL_PRESERVE_ROUNDING`). *Décidé le 22 octobre (Q14b,
  Q14c)* : ni test des bits du signe d'un zéro, ni ces jobs.
- **Le nom de `float64x2_t` est décoré autrement** par GCC et par Clang sous
  Linux : une bibliothèque installée construite par l'un et liée à un programme
  compilé par l'autre ne lierait pas, comme pour `__m128d` avec SSE2 (`gaol.pc`
  et `gaol::gaol` donnent le compilateur du programme). *Décidé le 5 novembre* :
  le vérifier par `nm`, fait le même jour (3.20) : les noyaux exportés prennent
  leurs vecteurs par valeur, dont GCC 13.3 et Clang 18 décorent le nom de la
  même façon (`13__Float64x2_t`) ; sans objet pour l'édition de liens.

### #147

- **`gaol::textToInterval(nullptr)`**, `textToInterval(nullptr, "1")`,
  `gaol_ieee1788::textToInterval(nullptr)` et `exactToInterval(nullptr)`
  prennent un `const std::string&` : le `std::string` est construit à l'appel,
  avant GAOL, ce que le standard laisse indéfini. Avec libstdc++ (GCC 13.3), les
  quatre lèvent `std::logic_error` (« basic_string: construction from null is
  not valid »), ni `input_format_error` ni l'ensemble vide ; avec libc++ et
  Visual C++, probablement un plantage dans `strlen`, non vérifié. Le changer
  demande une surcharge `const char*` : un choix d'interface. *Décidé le 22
  octobre (Q13)* : lever `input_format_error`, c'est le 128, fait par #180.

### #149

- **Le contexte d'une lecture garde le texte de chaque nombre qui n'est pas un
  double**, qu'un littéral `[l, u]` le compare ou non : une somme de 200 000
  termes `0.1` passe de 4,9 Mo et 0,106 s à 6,0 Mo et 0,134 s. Ne garder que les
  textes des bornes demande de savoir, à la lecture d'un nombre, s'il sera une
  borne. *Décidé le 22 octobre* (3.5, Q12) : garder le texte de tous les
  nombres, le coût étant connu et documenté.

### #150

- **Les sujets de deux commits** de la branche de #150 font plus de 100
  caractères (117 et 101) : déjà poussés, non réécrits.

### #154

- **`FPCR.AH` (FEAT_AFP) n'est pas effacé** par les intervalles NEON
  (`GAOL_RND_FLUSH_BITS` : FZ et FIZ). Avec AH, `FMAX` renvoie le second
  opérande pour deux zéros de signes différents ; modélisé en logiciel sur 25,8
  millions de résultats, les bornes sont celles des noyaux, au signe d'un zéro
  près. Une seule dépendance : `sqrt_bounds()` suppose l'ordre des opérandes de
  `vmaxq_f64`, que Clang 21 traite comme commutatif ; un compilateur qui les
  permuterait donnerait l'ensemble vide pour `sqrt([-0, r])` sous AH. Défaut
  théorique, documenté dans la page. Un masque sur le bit de signe à la place du
  maximum, validé sur une copie (bit à bit identique), en une pull request à
  part. *Décidé le 22 octobre (Q10a)* : c'est le 129.
- **Les runners arm64 de GitHub exécutent l'armhf en natif** : Neoverse N2, «
  32-bit EL0 Support » au démarrage, aucune entrée `qemu-arm` (job jetable du 20
  octobre). Les temps de #150 ne sont donc pas ceux d'un émulateur.
- **Le chemin générique de `round_upward()`** (`gaol/gaol_fpu_fenv.h`) appelle
  `fesetround(FE_UPWARD)` sans en lire le retour ; `NI` de POWER et `FS` de
  MIPS, états du même ordre que FTZ et DAZ, ne sont pas effacés par les
  intervalles FPU de ces processeurs. *Décidé le 23 octobre* : le dire sans rien
  changer ; fait par #165 (fusionnée).
- **Trois pièges de compilation**, qu'aucun code de GAOL n'emploie : la pragma
  `FENV_ROUND` (ignorée sans erreur par GCC, Visual C++ et Clang), le
  `_mm256_add_round_pd` de Clang 20 avec `-mavx10.2` et l'assembleur `vaddpd
  {ru-sae}, %ymm...` (assemblé par GNU as, `#UD` d'après le manuel d'Intel
  d'aujourd'hui).

### #155

- **Le paragraphe retiré du §6.1 reste vrai sur une machine** : l'arbre
  `GAOL_V9/GAOL`, les 19 et 20 octobre, avait les outils qu'il décrivait (Ubuntu
  24.04, GCC 13.3, Clang 18 et 20, CMake 3.28, python 3.12, sans autoconf,
  automake, libtool, meson ni ninja, 4 cœurs) : autoconf 2.72 s'y construit
  depuis le tarball de ftp.gnu.org (sha256 vérifié), meson et ninja s'installent
  dans un environnement virtuel. Une phrase plus courte à la place du paragraphe
  ? *Décidé le 22 octobre (Q9a)* : oui, c'est le 130.
- **Les cœurs** : le §3.3 dit 4 cœurs au plus (« la machine en a 8 ») ; sur
  cette machine, qui en a 4, le mainteneur en a demandé 2 au plus. Une ligne au
  §3.3 pour l'arbre `GAOL_V9/GAOL` ? *Décidé le 22 octobre (Q9b)* : non.
- **L'en-tête** de `process.md` renvoie au §12 au lieu de donner une date et un
  commit, qui se périmeraient à la fusion suivante. *Décidé le 22 octobre (Q9c)*
  : une date et un commit, c'est le 130.
- La branche distante `todo-ai-msvc-avx512` n'avait pas de pull request : son
  dernier commit (`fbb962c`) est un ancêtre de `configure-clean`, elle ne
  portait rien de plus ; supprimée sur GitHub le 24 octobre, sur décision du
  mainteneur (qui avait répondu de la garder le 22, Q16).

### #158

- **Un x sous-normal, ou de [2^-1022, 2^-1020[, prend 1,3 à 2,2 fois plus de
  temps** (chemin mis à l'échelle, sans pas de Newton pour un sous-normal : 129
  ns avant et 286 après pour `nth_root([1e-310], 5)`, 86 et 153 pour n =
  33) ; les x ordinaires sont inchangés. Acceptable, ou donner à `newton_root()`
      des puissances mises à l'échelle ? Temps pris sur une machine non au repos
      : à refaire au point Y. *Décidé le 23 octobre* : accepter le
      ralentissement.

### #157

- **Une piste non essayée** : un noyau mixte qui garde le chemin à une branche
  quand les deux opérandes ont le même signe, et le noyau à huit produits sinon.
  La variante hybride essayée (l'ancien chemin pour les opérandes positifs,
  mesurée hors de l'arbre) donne sept `*` positifs en 20,5 ns, mais `x * y` de
  signes aléatoires en 8,5 ns et sept `*` aléatoires en 49 ns contre 35 pour le
  noyau : une branche sur un signe de nouveau. *Décidé le 23 octobre* :
  l'essayer, sur la machine du mainteneur et par le banc A/B de la CI. Fait : la
  pull request brouillon #168 ; en local (i7-1185G7, médianes de 5 passes
  alternées) la ligne de 7 `*` gagne 1,44 fois avec GCC 15.2 mais `x * y` de
  signes aléatoires, `mul8` et `mix_tree` perdent 11 à 24 %, et avec Clang 21
  rien ne gagne (`x * y` 0,94, la ligne de 7 `*` 0,83). Le banc A/B de la CI
  (base / PR, médianes de 3 passages) dit autre chose : la ligne de 7 `*` gagne
  1,96 fois (GCC x86-64), 1,70 (arm64 GCC), 1,46 (Visual C++ arm64), 1,67
  (clang-cl arm64) et 1,43 (armhf), et `x * y` de signes aléatoires perd 5 à 19
  % (0,89 GCC x86-64, 0,93 Visual C++ arm64, 0,81 clang-cl arm64, 0,91 armhf),
  sauf arm64 GCC (1,30) ; rien avec Clang x86-64 (0,90 la ligne de 7 `*`) ni
  Visual C++ x86 (0,95). Le mainteneur l'a fermée sans fusion le 23 octobre, ces
  tableaux lus : l'essai est un changement de `mul_finite()` dans
  `gaol/core/gaol_interval_fpu.cpp` (commit `f86ada7`, lisible dans #168), qu'on
  reprendrait si les signes réguliers deviennent le cas qu'on veut servir (rang
  11).
- **`gaol_performance` apprend ses opérandes par cœur** : 1 024 opérandes
  répétés, que le prédicteur du M2 apprend (`x * y` de signes aléatoires 5,7 ns
  contre 12,4 sur 16 384). Ses lignes « signes aléatoires » sous-estiment donc
  le coût d'une branche sur les signes : passer ces trois lignes à 16 384
  opérandes, ou en ajouter trois ? Seul un commentaire de
  `tests/performance.cpp` a changé, pour ne pas rompre la comparaison avec les
  tableaux de `doc/three-builds.md`. *Décidé le 23 octobre* : ne rien changer.
- **`fmax()` pour le plus grand de deux doubles** : une instruction sur arm64,
  RISC-V et POWER (2,2 ns contre 2,9 pour `x * y` dans un banc hors de l'arbre),
  mais elle classe +0 au-dessus de −0 (le signe d'un zéro serait celui de NEON)
  et appelle la bibliothèque sur ARM 32 bits et x86 ; utile surtout à Visual C++
  et clang-cl pour arm64, qu'on ne peut pas mesurer. *Décidé le 23 octobre* :
  non.
- **`GAOL_RND_KEEP()` sur la sortie de `*=`, `/=` et `%=` ?** Aujourd'hui non :
  les bornes de `*this` sont de la mémoire de l'appelant, donnée aussi par
  adresse aux fonctions des cas rares, si bien que le compilateur place les
  stores avant un appel ou un `asm` à clobber « memory ». C'est une protection
  de fait, qu'aucun test ne tient ; la remettre en ferait une règle, pour 2,6 ns
  (`x * y`) et 5 ns (`x / y`) avec `GAOL_PRESERVE_ROUNDING` (sans lui, la macro
  est vide). *Décidé le 23 octobre* : ne pas la remettre, tenir la protection
  par un test, avec GCC et la préservation du sens ; fait par #170 (fusionnée) :
  les `tight_cases` de `rounding_direction.cpp` la tiennent déjà (deux mutants
  de `operator*=`, `/=` et `%=` les font échouer, 20 035 vérifications avec GCC
  et Clang pour le noyau calculé après `GAOL_RND_LEAVE()`), il manquait des jobs
  qui les lancent avec les intervalles FPU et la préservation sur x86-64 et
  arm64 GCC ; pas de job avec `-flto`.
- **`mid()` et `div_rel()`** ne sont pas touchés (`mid()` coûte 7,7 ns avec NEON
  comme avec la FPU) ; les opérations avec un double (`x * d`, `x / d`) ont
  encore une branche sur le signe de `d`, comme avec SSE2 (#124).
- **La seconde relecture de `process.md` §7 n'a pas été faite** (la première,
  sur `b584d78`, n'a pas eu de point bloquant ; *décidé le 23 octobre* : ne pas
  la faire). Non vérifiés : l'exécution sur ARM 32 bits, POWER, s390x et RISC-V,
  le noyau SSE2 (comparé à un modèle, jamais exécuté) et la vitesse sur ces
  processeurs.

### #160

- **Le sens du rapport** vaut base sur pull request (au-dessus de 1, la pull
  request est plus rapide, comme le « Gain » de #150) ; beaucoup de lecteurs
  attendent l'inverse. C'est une ligne de `compare-performance.py` et de son
  test. *Décidé le 23 octobre* : garder base sur pull request.
- **Le filtre de chemins** de `performance.yml` n'a ni `Makefile.am`,
  `configure.ac`, `meson.build` et `meson_options.txt` (l'outil ne mesure que le
  build de CMake), ni `doc/compare/code/run_perf.sh`, que lit le test des
  outils. *Décidé le 23 octobre* : ajouter `run_perf.sh` seulement ; fait par
  #166 (fusionnée).
- **Les jobs** : CMake et Ubuntu 24.04 seulement, ni arm64 Linux, armhf, i386,
  macOS x86_64, clang-cl ni Visual C++ arm64 ; le job armhf/arm64 de #150
  compare toujours deux options d'un arbre, non la base et la pull request. Un
  cache (`actions/cache`, clé : le SHA de la base) du binaire de la base
  éviterait de la reconstruire à chaque poussée, sous Windows surtout ; non
  essayé. *Décidé le 23 octobre* : faire les jobs absents et le cache ; fait par
  #166 (fusionnée) : dix jobs de plus (FPU x86-64 avec GCC et Clang, arm64,
  macOS Intel, Visual Studio arm64, clang-cl) et deux conteneurs (i386, armhf)
  sans cache, le cache des programmes de la base étant sur la clé de la base, du
  job, de l'image du runner et du processeur.
- **`gaol_bench` avec Visual C++** n'avait jamais été compilé avant #160 ; les
  dix lignes ne se comparent qu'avec une base qui a la cible, et un
  avertissement du job dit quand elles sont sautées.
- **L'élargissement de `make perf` à macOS et de la cible `gaol_bench` à tous
  les systèmes** (CMake, meson) vient de l'outil : à garder ou à restreindre.
  *Décidé le 23 octobre* : garder.
- **`LINE_LIST` vide** ne lance aucune ligne dans `run_perf.sh` et les dix dans
  `run_lines.sh` ; harmoniser ferait changer `run_lines.sh` (le README dit la
  différence). *Fait le 23 octobre* par #166 (fusionnée) : une `LINE_LIST` vide
  ne lance aucune ligne dans les deux.
- **`process.md` §10** liste les workflows, sans `performance.yml`. *Fait le 23
  octobre* par #165 (fusionnée).

- **Le seuil de la liste** (sa question 2) : fait par #217 (1,5 au lieu de 2,
  PG.4).

### #161

- **Une option à trois valeurs `AUTO`, `ON`, `OFF`** pour `GAOL_PREFER_AVX512`
  (comme `auto` de meson) lèverait les limites 2 et 3 du commentaire de
  `CMakeLists.txt` (le texte d'aide de la ligne de commande sert à reconnaître
  une demande ; la variable ordinaire d'un projet englobant), mais change le
  type de l'option et ce que lit un projet englobant. *Décidé le 23 octobre* :
  garder `ON`/`OFF` (remplacé le 26 octobre : plus une option, #200).
- **`configure` a été édité à la main** (par #161 et par #163), sans autoconf
  2.72 : vérifié le 23 octobre à `601fc63`, `autoconf` 2.72 (celui de cette
  machine), lancé sur une copie des fichiers suivis, régénère un `configure`
  identique au commité.
- **Les commentaires de la CI et de `doc/compare/code/`** qui disent encore « +,
  -, *, / et sqrt » (`.github/scripts/sde-tests.sh`, `linux.yml`, `windows.yml`,
  `build_benchmarks.sh`, `run_bench.sh`) : à mettre à jour ou non. *Décidé le 23
  octobre* : les mettre à jour ; #164 étant déjà fusionnée, c'est dans #165
  (fusionnée).
- **`doc/compare/code/setup.sh`** garde `-UGAOL_PREFER_AVX512`, utile à un
  dossier configuré avant #161 ; il peut disparaître quand plus aucun ne
  subsiste. *Décidé le 23 octobre* : le retirer et nettoyer les dossiers ; les
  sept dossiers de build sont supprimés, et #165 (fusionnée) fait supprimer par
  `setup.sh` lui-même un `gaol-preserve-build` d'avant #161 (sans cela,
  `FORCE_GAOL=1` sur un ancien dossier aurait refusé le chemin AVX-512 sans le
  dire).
- **Le test des bits du signe de zéro de `x * d`** (112) : *décidé le 23
  octobre*, saut à l'exécution sans AVX-512 ; fait par #171 (fusionnée).

### #162

- **Le test `e == 2` dans les en-têtes** (`pow` de `gaol/gaol_interval.h` et
  `pown` de `gaol/gaol_ieee1788.h`) : `pow(x, 2)` y coûterait 1,35 ns avec NEON
  au lieu de 1,66, le coût de `sqr`, au prix d'un second endroit à tenir (la
  décision reste dans `gaol_pown`). *Décidé le 23 octobre* : non, la décision
  reste dans `gaol_pown`.
- **Les puissances 3 à 5 avec les intervalles FPU coûtent environ 0,3 ns de
  plus** (+5 %), `gaol_pown` étant maintenant un saut vers `pown_checked`
  (`pow(x, 3)` de 6,41 à 6,93 ns sur un M2, de 6,43 à 6,79 chez le relecteur) ;
  à remesurer sur x86, où un appel de plus coûtait 0,4 à 0,6 ns sur un
  i7-1185G7. *Remesuré le 23 octobre* (#169, fusionnée le même jour) : +0,8 ns
  sur x86 (FPU et SSE2, GCC et Clang), la cause étant l'appel, le cadre et la
  garde de `-fstack-protector-strong` de `gaol_pown` ; un essai d'appel terminal
  ne marche pas (GCC ne fait pas d'appel terminal d'une fonction qui rend un
  `interval` par pointeur) ; laissé tel quel et dit. Le remesurage a trouvé un
  `sqr` FPU 1 ns trop lent depuis #162 (GCC n'inlinait pas `sqr_upward()`),
  corrigé par #169.
- **L'ensemble vide et le sens d'arrondi** : `pow(vide, 2)`, `2u`, `2LL` et
  `gaol_ieee1788::pown(vide, 2)` laissent le sens du programme, comme
  `sqr(vide)`, mais `gaol_pown_ll(vide, 2)`, `pow(vide, 2.0)`, `pow(vide, [2])`
  et `gaol_ieee1788::pow(vide, [2])` le mettent vers le haut avant de rendre le
  vide. Sans conséquence sur les bornes ; `doc/using.md` ne promet rien. *Décidé
  le 23 octobre* : harmoniser vers « le sens du programme » ; fait par #169
  (fusionnée), un test de quinze formes qui échoue sans la correction.
- **Le texte de #154** (« +0 avec `pow` et −0 avec `sqr` ») était inexact pour
  NEON et FPU (`doc/simd.md` est corrigé) ; les intervalles SSE2, où le signe de
  l'ancien `pow` n'est pas mesuré, peuvent avoir un autre profil.

### #163

- **`GAOL_PRESERVE_ROUNDING` avec autotools et meson sous MSYS2** : les entrées
  de `build-systems.yml` ne l'ont pas, seules celles de `windows.yml` (CMake) le
  font. Le contrôle des indicateurs depuis les six directions n'est lancé que
  pour mingw-w64 : l'étendre à Visual C++ x64, Linux, macOS et ARM est une
  décision de plus, avec le risque de trouver d'autres défauts. *Décidé le 23
  octobre* : l'étendre à toutes les plateformes (six directions avec SSE, quatre
  ailleurs) ; fait par #167 (fusionnée), dont la CI est le test ; pas d'entrée
  `GAOL_PRESERVE_ROUNDING` pour autotools et meson sous MSYS2.
- **`-mavx512f` ou `-march` donnés par l'utilisateur** : avec le Clang croisé,
  `-mavx512f -mfma -mprefer-vector-width=128` laisse 2 lignes `%ymm` et 2 887
  `%zmm`, et `-march=skylake-avx512 -mprefer-vector-width=128` 406 `%ymm` ; le
  relecteur a compté 0 et 0, puis 4 `%ymm`, et l'écart n'est pas élucidé. Rien
  n'est vérifié avec GCC (le relecteur a lu le réglage de GCC 14.2 sans
  l'exécuter ; GCC 15.2 sur une petite boucle : aucun `%ymm` ni `%zmm` avec
  `-mavx512f -mfma`, `-march=skylake-avx512` ou `-march=native`). Faut-il le
  dire dans `doc/using.md` ? *Décidé le 23 octobre* : le documenter, avec « peut
  » ; fait par #167 (fusionnée).
- **Cygwin** reçoit `-mfma` seul, sans `-mprefer-vector-width=128`, comme
  avant : les trois détections ne le prennent pas pour « GCC pour Windows »
  (`WIN32` de CMake, `_WIN32` de configure et de meson), alors que celles
  d'AVX-512 testent aussi `__CYGWIN__`. Lui donner les mêmes drapeaux ? Non
  vérifié (ni Cygwin ici, ni dans la CI). *Décidé le 23 octobre* : oui ; fait
  par #167 (fusionnée), sans job de CI, que #173 ajoute (Cygwin et
  l'environnement MSYS de MSYS2 reçoivent les mêmes drapeaux).
- **x86 32 bits** (MinGW-w64 12.2 à 15.2) reste sans FMA et n'est pas mesuré ;
  **`-mstackrealign`** n'a pas été essayé. *Décidé le 23 octobre* : l'essayer
  par la CI ; fait par #172 et #173.
- **Le `-faligned-new=8` pour un fichier C** (#152) : GCC avertit (« valid for
  C++/ObjC++ but not for C »), et avec `-Werror` c'est une erreur ; `gaol.pc` et
  `gaol_dep` de meson le donnent à tous les langages. *Décidé le 23 octobre* :
  le dire dans `doc/using.md` ; fait par #167 (fusionnée).

## 7. Le travail direct sur `configure-clean`

### 7.0 Du 3 au 18 octobre : des commits directs décrits nulle part ailleurs

Relevés par la relecture du 4 novembre, qui en comptait 31 décrits nulle part et
6 décrits en partie depuis le 1er octobre ; `STEP.md` les range avec le travail
direct de leur étape. La section 7.1 commence au 15 octobre.

- **3 octobre** : `aac4e05`, `doc/compare/performance.md` et les résultats de
  `doc/compare/code/` remesurés.
- **4 octobre, `/W4` et gardes d'inclusion** (`cdbde99` à `0867109`) :
  `headers.sh` ne prend les en-têtes SSE du système que sur x86 (ils s'arrêtent
  sur un `#error` sous macOS arm64) ; les gardes de `gaol/` et de `tests/`
  s'appellent `GAOL_NAME_H` et non `__gaol_name_h__` (identifiants réservés) ;
  CORE-MATH à `/W4` (`1ll` dans `cos.c` et `tan.c`, `1ull` dans `hypot.c`,
  quatre avertissements de Visual C++ coupés pour ses sources) ; plus de retour
  inaccessible dans `nb_fp_numbers()` (C4702), plus de variable locale `output`
  dans `operator std::string()` (C4458), et les tests et un exemple sans
  variable locale qui en cache une autre.
- **4 octobre, le reste** : `dc036c6`, 600 s pour `numbers` dans le job macOS 15
  x86_64 GCC avec les sanitizers (146 à 367 s, et une fois plus de 400) ;
  `ea8f36d`, le `using namespace gaol_core` du lexeur et du parser ; `d1d3498`,
  `TODO.md` ; `8d9c90b`, `interval(double)`, `expression(double)` et
  `expression(interval)` deviennent `explicit`, et `=`, `&=`, `|=` et les
  relations prennent un `double` (que seul `doc/differences.md` décrit).
- **5 octobre** : `2d80cc4`, `examples.md` dit qu'un bloc au plus proche coûte
  environ 13 ns, non 7.
- **15 octobre** : `2ac9d4e`, `gaol_interval_core.h` et `.cpp` (le cœur) et
  `gaol_interval.h` et `.cpp` (l'espace de noms `gaol`).
- **16 octobre**, les commits de code et de documentation de `3ffde94` à
  `6dd3321` : `gaol/dllmain.cpp` retiré (aucun build ne le compilait),
  `gaol_profile.*`, `gaol_literals.h`, `gaol_limits.h`, `operator""_iv`,
  `ipow_up`, `ipow_dn`, `pow_up` et `pow_dn` retirés ; `textToInterval` lit les
  nombres en base 16, 8 et 2 ; les noms que `gaol` garde et ceux qu'il laisse à
  `gaol_core`, les déclarations de `gaol_internal.h` remises dans leurs
  en-têtes, `gaol_ieee1788.cpp` séparé de `gaol_interval_core.cpp` ; cinq
  d'entre eux sont décrits en partie en 3.4.
- **18 octobre** : `26bb495`, `README.md` décrit Jordan Ninin avant Frédéric
  Goualard, les listes de publications étant laissées à leurs sites ; `cd90a58`
  et `eb4f45a`, les signalements à d'autres projets sont dans les issues #125 à
  #138.
- **24 octobre** : `fa8bc14`, `doc/tools.md` : les scripts du dépôt et à quoi
  sert chacun.
- **1er novembre** : `57650a4`, le job sur l'étiquette `xcode-27` (macOS 27
  arm64), cité seulement en 3.13.

### 7.1 Le 15 octobre (commits directs)

- **Déplacement du parser et des expressions dans `gaol/parser/`** (35866d6) :
  13 fichiers, les trois builds, la CI et la documentation ; les 5 en-têtes
  publics (`gaol_expression.h`, `gaol_expr_eval.h`, `gaol_expr_visitor.h`,
  `gaol_eval_stack.h`, `gaol_parser.h`) sont installés dans
  `include/gaol/parser/` — décision du mainteneur : on garde ce chemin, tant pis
  pour la rétrocompatibilité. Validé : matrice complète de `process.md` 6.2, les
  trois builds, `headers.sh`, `tests.sh`, le manuel.
- **Ménage** : `gaol_exact.h`, `gaol_exact.c` et `sysdeps/` (756e29c),
  `gaol_flags.h` (`prec_t` déplacé dans `gaol/parser/gaol_expression.h`) et
  `s_nextafter.c` (10a3cad), `gaol_assert.h` (5d106b3 : `GAOL_ASSERT` remplacé
  par `assert`, `GAOL_DEBUGGING` ne gouverne plus que `GAOL_DEBUG_VERBOSE`). Le
  point 93 de AE est fait.
- **Textes corrigés** (1f9d294) : ceux qui disaient que les builds Debug
  vérifient les assertions de GAOL avec `GAOL_DEBUGGING` disent maintenant que
  l'absence de `NDEBUG` garde `assert()` actif ; `doc/using.md` liste
  `gaol_assert.h` parmi les en-têtes de GAOL 4 retirés.
- **`gaol/float/`** (3e869cb) : `gaol_intervalf.*`, `gaol_interval2f.*` et
  l'outil de l'auteur `gaol_generator_mul_i2f.py` déplacés ; cast explicite dans
  `gaol_profile.cpp:52` (avertissement `-Wconversion` sur armhf). Validé avec
  `-DGAOL_FLOAT_INTERVALS=1` : `intervalf` et `interval2f` ne sont plus sautés
  et passent.
- **TODO.md** à jour (7c353ae) : relecture du 15 octobre, trouvailles CC.m4 à
  CC.m6, questions CC.q5 à CC.q7 répondues.
- **Pull requests** : #123 (`-Wno-psabi`) fusionnée le 16 octobre, #122 (point
  AA) le 17 ; #124 (point ZZ) et #139 (`atanh([1])` et `atanh([-1])` dans les
  cas particuliers) le 18 octobre.
- **CI** : verte sur les derniers commits de `configure-clean`.

### 7.2 Du 18 au 23 octobre

- **Pull requests** : #139, #140 et #141 fusionnées. En commits directs sur
  `configure-clean` : `f_negate`, `f_negate_simple`, `gaol_opposite` et
  `reset_fpu_cw` supprimés (a6786af), puis `get_fpu_cw` (4fb9f6a), et
  `GAOL_HAVE_ROUNDING_MATH_OPTION` avec #141, et le commentaire gâché de
  `gaol_roundeven.h` corrigé (79746c2, le 23 octobre).
- **Relecture de cette issue, de `TODO.md`, de `todo-notes/` et des notes et
  commentaires des pull requests fermées (#15 à #140)** : `TODO.md` nettoyé (1
  669 lignes à 976 : il ne garde que ce qui reste à faire) et trié par priorité,
  quatorze tâches nouvelles (114 à 127) ; le reste à faire est dans #142.
- **Le regroupement du 18 octobre** (noté le 8 novembre) : les issues « À
  communiquer… » #125 à #138 sont créées pour les signalements à d'autres
  projets, et #65, #66, #69, #80, #102 et #104, qu'elles regroupent, fermées à
  10 h 07 et 10 h 08 UTC. Ces six issues et #1 à #14 (les issues de GAOL 4.3.1,
  fermées du 16 au 18 septembre, que #15 à #24 citent) ne sont citées nulle part
  ailleurs : leurs raisons sont dans leurs commentaires.
- **Le 19 octobre** : #70 fermée (pas de `std::less`), la branche `todo-zz-perf`
  supprimée, #143, #144, #145, #146 et #147 fusionnées (points AO.127, AB.77,
  AE.90, AI.106, AI.107 et AD.114), cette issue mise à jour.
- **Le 20 octobre** : #148 fusionnée (point AI.106 pour Visual C++ et clang-cl
  x64), la branche `todo-ai-msvc-sse2-avx512` supprimée, `TODO.md` renuméroté
  (43 rangs, un rang nouveau en C pour le `/W4` en Debug), cette issue mise à
  jour. #149 fusionnée (points AD.83 et AD.84), la branche
  `todo-ad-83-84-reader` supprimée, `TODO.md` renuméroté (41 rangs), cette issue
  mise à jour. #150 fusionnée (point AI.106 pour ARM 32 bits, en partie), les
  branches `todo-arm32-fpscr` et `todo-ARM-perf` supprimées en local, `TODO.md`
  mis à jour (les rangs ne changent pas), cette issue mise à jour ; #153, qui
  avait la même correction, fermée sans fusion, sa branche supprimée. #151
  fusionnée (points AB.78 et AB.80), la branche `todo-ab-cancel-invalid`
  supprimée, `TODO.md` renuméroté (40 rangs), cette issue mise à jour. #155
  fusionnée (point AL.118), la branche `todo-al-process-md` supprimée, `TODO.md`
  renuméroté (38 rangs), cette issue mise à jour.
- **Le 22 octobre** : #158 fusionnée le 20 (point AC.81), la branche
  `todo-ac-nth-root-subnormal` supprimée, `TODO.md` renuméroté (37 rangs), cette
  issue et #142 mises à jour.
- **Le 22 octobre, suite** : #156 fusionnée le 20 (point AI.108, la lecture en
  ligne de x87 et de MXCSR ; ses suites, décidées le 22 octobre, restent), les
  lignes de crédit du 123 retirées des descriptions et des commentaires de pull
  requests (le 20 octobre), `TODO.md` renuméroté (36 rangs), cette issue et #142
  mises à jour.
- **Le 23 octobre, soir** : réponses aux questions des dix dernières pull
  requests (vingt-et-une) reportées dans `TODO.md` (rangs 32, tâches 128 à 133),
  les branches `exp-110-gcc-windows-fma`, `exp-110b-stack-alignment` et
  `exp-157-ab` supprimées sur GitHub, sept dossiers de build de
  `doc/compare/code/` supprimés, et huit pull requests ouvertes pour les
  décisions : #165 (textes de la CI, `setup.sh`, `process.md` §10, `NI` et
  `FS`), #166 (banc A/B : dix jobs de plus, cache de la base), #167 (GCC pour
  Windows : Cygwin, six directions partout, documentation), #168 (fermée sans
  fusion : noyau mixte du produit FPU), #169 (le vide dans `pow`, le carré FPU),
  #170 (la protection des stores de `*=`, `/=`, `%=`), #171 (bits du signe de `x *
  d`), #172 (GCC pour Windows en 32 bits avec `-mfma`), #173 (brouillon : un job
  Cygwin). #164 avait été fusionnée avant la reprise de ses textes de CI, d'où
  #165.
- **Le 23 octobre** : #152 et #154 (fusionnées le 20 octobre, omises jusqu'ici
  de cette issue) ajoutées ; #157 (point AI.106), #160 (points AI.111 et AI.115)
  et #161 (point AI.112) fusionnées dans la nuit du 22 au 23 octobre, #162
  (suite du point AN) et #163 (point AI.110) le 23 ; les branches
  `todo-ai-fpu-kernels`, `todo-ai-111-115-ab-bench`,
  `todo-ai-112-cmake-options`, `todo-an-pow2-sqr` et
  `todo-ai-110-gcc-windows-fma` supprimées sur GitHub à la fusion, et celle de
  #156 n'y est plus ; `TODO.md` renuméroté (33 rangs), cette issue et #142 mises
  à jour. #164 (point C : textes, tests et ménage) fusionnée, la branche
  `todo-QB-text-doc` supprimée sur GitHub à la fusion et en local le 23 octobre,
  `TODO.md` renuméroté (28 rangs), cette issue et #142 mises à jour. Le
  commentaire gâché de `gaol/gaol_roundeven.h` (ligne 73, « doublegaol_cr_ »)
  corrigé par le commit direct 79746c2 sur `configure-clean`, cette issue mise à
  jour.

### 7.3 Le 24 octobre

- #173, #174 et #176 fusionnées (Cygwin x86-64 pris en charge, ses restes,
  l'étape de CPack retirée du job) ; la branche `todo-ai-msvc-avx512` supprimée
  sur GitHub ; `TODO.md` et `TODO_mistral.md` mis à jour pour #173 et #174
  (c35298d, 88b003c), puis #176 notée en cours (f204b7b).
- Ménage des registres : #177, #178 et #179 créées, #49, #142, #107 et #159
  fermées, `TODO_mistral.md` supprimé, `process.md` mis à jour pour les trois
  registres.
- #180, #181 et #182 (la tâche PA) fusionnées par le mainteneur ; `TODO.md`,
  `TODO_DONE.md` et `process.md` (§12) mis à jour pour elles, les branches
  fusionnées supprimées en local.
- #183 et #184 (la tâche PB) fusionnées par le mainteneur ; `TODO.md`,
  `TODO_DONE.md` et `process.md` (§12) mis à jour pour elles, l'issue #185 créée
  pour le masquage des exceptions de `pow`, les branches fusionnées supprimées
  en local.

### 7.4 Le 25 octobre

- #186, #187, #188, #189 et #190 (la tâche PC) fusionnées par le mainteneur le
  25 octobre, #186, #187 et #190 le matin, #188 et #189 ensuite après la fusion
  de `configure-clean` dans leurs branches ; `TODO.md`, `TODO_DONE.md`,
  `TODO_AFTER.md` et `process.md` (§12) mis à jour pour elles, les branches
  fusionnées supprimées en local.
- #191, #192, #193 et #194 (la tâche PG en partie : la division du chemin
  AVX-512, NEON et SSE2 avec tous les compilateurs) fusionnées par le mainteneur
  le 25 octobre, #191 le matin, #192 en fin d'après-midi, puis #193 et #194
  après la fusion de `configure-clean` dans leurs branches (la CI de #194
  n'avait pas commencé sur ce dernier commit quand il l'a fusionnée) ; #195
  (l'expérience du quotient NEON) fermée sans fusion ; `TODO.md`,
  `TODO_DONE.md`, `TODO_AFTER.md` et `process.md` (§12) mis à jour pour elles,
  les branches fusionnées supprimées en local.
- #196 et #197 (la tâche PD) fusionnées par le mainteneur le 25 octobre, dans la
  soirée, avant la fin de leur CI (aucun échec parmi les jobs finis, après la
  relance du job « Ubuntu 26.04 arm64 Clang » de #196) ; l'issue #198 créée
  pour le défaut de `x / y` sous `FPCR.AH`, #185 fermée ; `TODO.md`,
  `TODO_DONE.md`, `TODO_AFTER.md` et `process.md` (§12) mis à jour pour elles,
  au-dessus du commit local du mainteneur « update README.md. », poussé avec ;
  les branches fusionnées supprimées en local.

### 7.5 Le 26 octobre

- #199 (le déplacement des sources des intervalles dans `gaol/core/`) fusionnée
  par le mainteneur le 26 octobre au matin, la CI de son dernier commit verte
  (201 jobs) : la CI du commit de fusion, redondante (même arbre que le dernier
  commit de la branche), n'est pas attendue (§10) ; `TODO.md`, `TODO_DONE.md`,
  `TODO_AFTER.md` et `process.md` (§12) mis à jour pour elle, l'issue #198 reste
  ouverte, la branche supprimée sur GitHub à la fusion et en local le 26
  octobre.
- #200 (les options des trois builds, hors des tâches) fusionnée par le
  mainteneur le 26 octobre à 18 h 45 UTC, ses 206 jobs verts sur le dernier
  commit ; la CI du commit de fusion, redondante, n'est pas attendue (§10) ; la
  branche supprimée sur GitHub à la fusion et en local le 26 octobre ;
  `TODO.md`, `TODO_DONE.md` et `process.md` (§12) mis à jour pour elle. La pull
  request #201 (le point 92, PE.2) ouverte juste après, sur `todo-ae-c-flags` où
  `configure-clean` est fusionnée. #201 fusionnée par le mainteneur le 26
  octobre à 21 h 03 UTC, ses 205 jobs verts sur le dernier commit ; la CI du
  commit de fusion, redondante, n'est pas attendue (§10) ; la branche supprimée
  sur GitHub à la fusion et en local le 27 octobre ; `TODO.md`, `TODO_DONE.md`
  et `process.md` (§12) mis à jour pour elle. #202 (le point 4 de PE) fusionnée
  par le mainteneur le 27 octobre à 8 h 39 UTC, ses 185 jobs verts sur le
  dernier commit ; la CI du commit de fusion, redondante, n'est pas attendue
  (§10) ; la branche supprimée sur GitHub à la fusion et en local le 27
  octobre ; `TODO.md`, `TODO_DONE.md` et `process.md` (§12) mis à jour pour
  elle. #203 (le point 6 de PE) fusionnée par le mainteneur le 27 octobre à 8 h
  41 UTC, ses 205 jobs verts sur le dernier commit ; la CI du commit de fusion,
  redondante, n'est pas attendue (§10) ; la branche supprimée sur GitHub à la
  fusion et en local le 27 octobre ; mêmes registres mis à jour pour elle, avec
  #202, dans le même commit. #204 (le reste du 95 et le 5 de PE) fusionnée par
  le mainteneur le 27 octobre à 8 h 44 UTC, ses 205 jobs verts sur le dernier
  commit ; la CI du commit de fusion, redondante, n'est pas attendue (§10) ; la
  branche supprimée sur GitHub à la fusion et en local le 27 octobre ; mêmes
  registres mis à jour pour elle. #205 (le point 3 de PE) fusionnée par le
  mainteneur le 27 octobre à 11 h 18 UTC, ses 222 jobs verts sur le dernier
  commit ; la CI du commit de fusion, redondante, n'est pas attendue (§10) ; la
  branche supprimée sur GitHub à la fusion et en local le 27 octobre ; mêmes
  registres mis à jour pour elle ; la tâche PE est faite

### 7.6 Le 27 octobre (après #205)

- Le CORE-MATH vendu (`3rd/math-core`) mis à jour de l'amont `6b84457` au master
  du 27 octobre, `0b2ae6d1`, directement sur `configure-clean` à la demande du
  mainteneur : `cb731c0` (56 fichiers, dont 48 modifiés et 8 ajoutés : `cos.c`
  réécrit par l'amont et porté sur `gaol_u128` d'après `sin.c`, `sin.c` ramené à
  l'amont avec ses conversions refaites, `cosh.c`, `sinh.c`, `cospi.c`,
  `rsqrt.c`, `hypot.c`, `pow.c`, `log/dint.h`, des tables et des scripts) et
  `2927cfe` (`3rd/README.md`, commentaire de `core_math_port.h`). Fusion à trois
  voies avec le fichier amont d'avant pour base ; `cospi.c` et le morceau de
  `rsqrt.c` en conflit prennent la version de l'amont, qui a corrigé les mêmes
  défauts. 21 fichiers diffèrent encore de l'amont, tous marqués `/* GAOL */`.
  Vérifié : les 17 fonctions dont le fichier a changé, compilées depuis l'arbre
  avec le type natif et avec les moitiés forcées, donnent les mêmes bits que
  l'amont compilé sans changement dans les quatre sens sur 20 millions
  d'arguments chacune ; avec gcov toutes les lignes `/* GAOL */` de `sin.c` et
  de `cos.c` s'exécutent ; six erreurs mises dans le port sont toutes vues ;
  Debian i386 et aarch64 (GCC 12.2, qemu) passent. La CI de `2927cfe` : 5
  workflows et 200 jobs verts (Linux 45, conteneurs 22, macOS 21, Windows 64,
  autotools et meson 48).
- Ouvertes le même jour : #212 (le test de `cos` sur son chemin précis, les
  outils de `tests/tools/cos/`) et #213 (les contournements de `cr_pow` que
  `c01f08c5` rend inutiles) ; `TODO.md`, `TODO_DONE.md` et `process.md` (§12)
  mis à jour pour l'import et pour elles, sans attendre leur fusion pour
  l'import seul. Elles sont fusionnées le 28 octobre (voir 7.7).

### 7.7 Le 28 octobre (après #206, #212 et #213)

- Le mainteneur a fusionné #206 (la tâche PF, d'une autre session) à 8 h 31
  UTC, #212 à 8 h 51 et #213 à 8 h 53 : `configure-clean` est au commit
  `5a6683c`. Les registres sont mis à jour pour #212 et #213 (2.3, ci-dessus) ;
  #206 n'y est pas encore, c'est à la session PF de l'y mettre.
- Fait le même jour dans #125 : le brouillon du défaut d'`is_exact()`
  (réplique, correctif d'une ligne, 50 896 000 appels comparés dans les quatre
  arrondis) ajouté à la demande du mainteneur (point 9 et brouillon anglais,
  avec `repro.c`, `is_exact.patch` et `diff.c` dans un bloc repliable ; rien
  n'est envoyé, rien n'est dans `3rd/README.md`), et la case « retirer le
  contournement du `<` de `cr_pow` » cochée par la fusion de #213. Les
  décisions du jour sont dans 3.8.
- La CI du commit de fusion `5a6683c` (#206, #212 et #213 ensemble ; #206 et
  #212 touchent tous deux `tests/core_math.cpp`) n'avait pas commencé (jobs en
  file d'attente) quand le push des registres l'a annulée ; le commit des
  registres, qui ne change que des fichiers Markdown, la remplace pour le même
  code.

### 7.8 Le 28 octobre (après #207 à #210, #215 et #216)

- Le mainteneur a fusionné #207 à 9 h 19 UTC, #210 à 10 h 16, #208 à 13 h 24,
  #215 à 13 h 30 et #209 à 14 h 41 : `configure-clean` est au commit `2ceeb51`
  et la tâche PF est faite. Les registres sont mis à jour pour #206 à #210 et
  #215 (2.3), et pour les deux pull requests jetables #211 et #214 (2.4).
- Les échecs de CI du jour, repassés au vert à la relance sans changement de
  code : l'installation de MinGW-w64 13.2.0 par Chocolatey (une réponse 504,
  dans #215) ; les deux jobs « MSYS2 CLANGARM64 Clang arm64 » de #215
  (`FPCR.AH`, issue #198 : les mêmes 52 échecs sur 441 et les mêmes cinq cas que
  sous Ubuntu le 25 octobre, sur l'image 20261025.196.1 ; verts sur la
  20261022.194.1 ; `TODO_AFTER.md`, 4.5) ; `automatic_configuration` du job
  « macOS 26 Xcode generator, universal » de #215, au-delà de son délai de 600 s
  sur un exécuteur lent (256 s à la relance ; `TODO_AFTER.md`, 4.9) ; le
  contrôle de `pown` de `ieee1788` sous Rosetta pour #208 (« macOS 26 universal,
  meson »), que la session MACarm3 n'a pas reproduit en 16 000 passages (Release
  `-O3`, Debug, `-O0` et `-O2`, sous Rosetta et en arm64) ; un job macOS 14
  arm64 de #209 annulé faute d'exécuteur. L'installation de MinGW-w64 par
  Chocolatey a aussi échoué dans deux runs de `configure-clean`, aux fusions de
  #207 (la 13.2.0 sans FMA) et de #210 (la 11.2.0) : non relancés, la CI des
  fusions suivantes les remplace.
- Sur #209, la session a fusionné `configure-clean` à `39d65f6` (après #210) et
  à `3a8e914` (après #208 et #215), refait chaque fois les sept configurations
  de CMake, autotools et meson avant le push, et mis à jour le corps de la pull
  request.
- #216 a été fusionnée à 18 h 25 UTC, huit minutes après le début de sa CI :
  `configure-clean` est au commit `b270147`. Le push des registres qui suit
  annule la CI de ce commit, qui n'a changé ni `gaol/` ni les tests.
- L'issue #177 ne peut plus recevoir `TODO_DONE.md` : GitHub borne le corps
  d'une issue à 262 144 octets et ignore sans erreur une mise à jour plus
  grosse (HTTP 200, rien d'enregistré) ; le texte joint en fait plus de 270 000.
  *Décidé le 28 octobre* : la laisser telle quelle, avec le texte d'avant la
  tâche PF, `TODO_DONE.md` faisant foi (les autres choix étaient de condenser
  environ 10 Ko, ou de couper le corps et de mettre les sections 5 à 8 dans un
  commentaire, plafonné à 65 536 octets) ; #178 et #179 sont à jour.

### 7.9 Le 29 et le 30 octobre (après #217 à #236)

- Le mainteneur a fusionné #217 le 28 à 23 h 19 UTC, puis le 29 #218 à 9 h 41,
  #219 à 11 h 12, #222 à 11 h 16, #223 à 11 h 18 et #225 à 12 h 57 ; #224 à 18 h
  04, #220 à 18 h 05, #227 à 18 h 08, #228 à 18 h 12, #229 à 18 h 13, #230 à 18
  h 18 et #231 à 18 h 19 ; #232 à 19 h 55, #234 à 19 h 56, #235 à 19 h 57 et
  #236 à 23 h 42 : `configure-clean` est au commit `063e800`. Les registres sont
  mis à jour pour ces dix-sept pull requests (2.3), pour #221, #226 et #233
  (2.4) et pour les décisions de la tâche PG (3.10) : une première fois après
  les six du matin (`49430ce`), une deuxième après #235 (`20f1f07`), comme le
  mainteneur l'a demandé (« après #232, #234 et #235 »), et une troisième après
  #236.
- Une seule session a traité la tâche PG, avec la session MACarm4 (un Apple M2,
  Remote Control) pour NEON et la session cloud1 (un Xeon dans le nuage) pour
  l'étude du 105, de `denorm_min()`, de l'alignement et de `max` et `min` ; elle
  a ouvert vingt pull requests, #217 à #236 (17 fusionnées, 3 fermées sans
  fusion, toutes des brouillons jetables).
- Les échecs de CI du jour : l'outil d'assembleur avec un chemin `--build`
  relatif (`cc1plus: cannot open build-gcc/asm-order/...` : le compilateur
  tourne dans le répertoire du build ; défaut de #207, trouvé par le premier
  passage de #228 et corrigé dans #228) ; le script `configure` versionné qui
  n'avait pas suivi `configure.ac` dans #232 (« The builds agree » : corrigé par
  `autoconf`, process.md 6.3) ; un job « Debian 12 i386 » de #230 qui a reçu une
  erreur 500 de Docker (repassé au vert à la relance) ; un job « macOS 14 arm64
  » de #224 et un job « macOS » de #235 annulés faute d'exécuteur (relancés) ;
  un job MinGW de #233 (Chocolatey, relancé) ; dix jobs de #236 : un test qui
  utilisait `FlushMode` et `set_flush_bits` là où les en-têtes de test ne les
  définissent pas (le chemin FPU de POWER, s390x et RISC-V), une variable locale
  `inf` qui masquait une déclaration globale (C4459 de Visual C++ avec `/W4
  /WX`), et la sauvegarde du cache de MSYS2 CLANGARM64 (`paccache`, code 127),
  tous repassés au vert par `de64d94`.
- Deux pièges de la machine : le dossier `/tmp` est un tmpfs de 16 Go, que les
  dossiers de construction et de relecture de la session ont rempli («
  Débordement du quota d'espace disque » dans `cc1plus`) ; les dossiers créés
  par Docker en root ne s'effacent pas sans lui (lancer les conteneurs avec
  `--user`).
- Les pièges de la mesure : les mêmes binaires donnent des médianes qui varient
  jusqu'à 1,4 fois d'une série à l'autre sur le Xeon de cloud1 (la machine
  redémarre entre les demandes, une machine virtuelle partagée), si bien qu'une
  série de 9 passes ne tranche pas un écart de 5 à 25 % sur une ligne que le
  changement ne touche pas : 21 passes et un second passage avec les mêmes
  binaires, et un témoin de placement quand un motif revient ; le Mac ne mesure
  pas pendant une veille ni capot fermé sur batterie ; un banc dont les
  opérandes n'ont jamais de voies égales ne voit pas le chemin lent d'un noyau
  (trouvé par le relecteur de #236).
- Le piège de GCC d'Ubuntu, revu avec `max()` : la protection de pile par défaut
  (`-fstack-protector-strong`) posait un cadre et un canari sur le chemin rapide
  de `max()` quand le chemin rare, hors ligne, rendait un `interval` (une
  variante d'essai) ; il n'y en a plus quand ce chemin rend les bornes dans un
  registre (`__m128d`) ; la cause exacte n'est pas établie.

### 7.10 Le 30 et le 31 octobre (après #237 à #279)

- Le mainteneur a fusionné #237 et #238 le 30 octobre à 11 h 04 UTC, #245 à 19 h
  57, #242 à 19 h 59, #249 à 20 h 07, les douze pull requests des textes de la
  version de #274 à #263 de 20 h 24 à 20 h 40, #275 à 21 h 10, #262 à 21 h 13,
  #250 à 21 h 21, #239 à 21 h 29, #248 à 21 h 32 et #276 à 21 h 37 ; #279 l'a
  été le 31 octobre à 9 h 32 par la session, à sa demande (« fusionne telle
  quelle »), avec l'API REST de `gh` (la tête `7b54dbe` vérifiée, un commit de
  fusion comme les autres) : `configure-clean` est au commit `5aef739`. Les
  workflows lancés par ces fusions sont annulés à la main, comme il l'a demandé.
  Les registres sont mis à jour pour ces vingt-quatre pull requests (2.3), pour
  les dix-neuf fermées sans fusion (2.4) et pour les décisions de 3.11.
- Une seule session a traité la fin de la tâche PG et la tâche PI, avec la
  session MACarm4 (un Apple M2, Remote Control) pour NEON et `x <= y` et la
  session cloud1 (un Xeon dans le nuage, GCC 13.3 et Clang 18) pour `x <= y` :
  elle a ouvert quarante-trois pull requests, #237 à #279 (24 fusionnées, 19
  fermées sans fusion, toutes des brouillons jetables).
- Les échecs de CI de la période : #246 échoue au job riscv64
  (`rounding_direction`, « relations with empty operands raises no
  invalid-operation flag ») ; le job Coverage de #247 dépasse son délai dans
  `numbers` (infrastructure) ; #277 échoue à `rounding_direction` sur le job «
  Debian 13 Trixie amd64 » (le défaut de GCC 14, 12 `FE_INVALID`) ; les jobs
  `macOS 27` restent en file d'attente, y compris sur `configure-clean`, faute
  d'exécuteur ; le 29 octobre la file de GitHub avait des heures de retard.
- Les pièges : `gh pr create` échoue par l'API GraphQL (« Projects (classic) »)
  : `gh api repos/Jordan08/GAOL/pulls -X POST -F body=@fichier`, et `-X PATCH`
  pour le texte ; `git fetch origin <sha abrégé>` est refusé (« couldn't find
  remote ref ») : récupérer les branches par leur nom ; une variable locale `c`
  cachait un vecteur `c` (C4456 de Visual C++ en `/W4 /WX` : compiler avec
  `-Wshadow` avant de pousser) ; un test de la suite peut ne pas mordre dans
  l'ordre livré (le contrôle de `rounding_direction` ne voit un retour à `==`
  que quand les tests d'ensemble vide passent d'abord, donc sur RISC-V : d'où le
  job à l'ordre inversé) ; une mesure d'un Mac sur secteur attend que le capot
  soit ouvert et que le mode économie d'énergie soit coupé ; la base d'un même
  job de CI varie de 1,03 à 1,55 ns pour `x <= y` d'un passage à l'autre (les
  coureurs n'ont pas tous le même processeur) : un gain sur GCC et x86 peut
  n'être que la sortie d'un état de placement lent.

### 7.11 Le 2 novembre (après #280)

- Le mainteneur a fusionné #280 le 2 novembre à 19 h 36 UTC : `configure-clean`
  est au commit `1fbde53`. La pull request #281 (les cas des tests d'IBEX et de
  Codac, hors des points) est ouverte.
- Les échecs de CI de la période : des jobs macOS (`macOS 26 universal`, `macOS
  26 arm64 AppleClang`, `macOS 15 universal`, `macOS 26 Xcode generator`, `macOS
  26 arm64 LLVM Clang Debug ASan+UBSan`, `Meson, macOS 15 arm64` et d'autres)
  sont annulés avec « The job was not acquired by Runner of type hosted even
  after multiple attempts » (GitHub : « capacity constraints »), sans exécuter
  d'étape, sur #280, #281 et le commit de fusion ; `gh api -X POST
  repos/Jordan08/GAOL/actions/runs/<id>/rerun-failed-jobs` les relance.
- Les pièges : `gh` prend par défaut le dépôt `goualard-f/GAOL` (le remote
  `upstream`) : toujours `--repo Jordan08/GAOL` ou `gh api
  repos/Jordan08/GAOL/...` (sans lui, `gh run list` répond 404) ; sur une
  machine sans automake (Ubuntu 24.04), le classifieur de permissions refuse de
  lancer le `configure` d'un tarball téléchargé, même avec son sha256 et sa
  signature GPG vérifiés ; les journaux d'un job de CI donnent les mesures d'un
  processeur qu'on n'a pas (armhf) ; `git archive HEAD` d'une branche et un
  `cmake --build --target package_source` montrent ce que l'archive des sources
  contient.

### 7.12 Le 3 novembre (après #281)

- Le mainteneur a fusionné #282 le 3 novembre à 11 h 38 UTC, #283 et #284 à 11 h
  40 et 11 h 41 puis #281 à 16 h 51 : `configure-clean` est au commit `60aa5b3`,
  aucune pull request n'est ouverte. #283 (les en-têtes de CORE-MATH dans
  `gaol/math/`, `3rd/math-core` réduit à binary64) et #284 (les opérateurs de
  `gaol_ieee1788`) ne sont pas de la session qui a fait ces registres : leurs
  entrées de 2.3 et leurs décisions de 3.14 sont écrites en 7.13.
- La machine (Ubuntu 24.04) : le mainteneur a installé `ninja-build` et
  `autotools-dev` (les seuls `config.guess` et `config.sub`, ni automake ni
  autoconf), puis `automake` (1.16.5, avec autoconf 2.71) et `meson` (1.3.2). La
  1.16.5 n'est pas la 1.18.1 des `Makefile.in` du dépôt : pour ajouter
  `test_ibex_codac` à `tests/Makefile.in`, `aclocal -I m4` et `automake` de la
  1.16.5 ont écrit le `Makefile.in` de l'ancien et du nouveau `Makefile.am` dans
  deux copies de l'arbre, leur `diff -u` a été appliqué avec `patch` au fichier
  de la 1.18.1, et les 100 lignes qui séparent la sortie de la 1.16.5 du fichier
  de la 1.18.1 sont les mêmes avant et après (`process.md` §6.3). meson se met
  aussi dans un environnement virtuel (`pip install meson`, 1.12.1) ;
  `-Dwarning_level=3` ajoute `-pedantic`, que les sources de CORE-MATH
  n'acceptent pas.
- Les échecs de CI de #281 : le job « Ubuntu 26.04 x86_64 Clang Debug ASan+UBSan
  » de `linux.yml` a dépassé les 300 s de `numbers` sur `a32321f`
  (`test_ibex_codac` y passait en 0,13 s ; `numbers` y a pris 109 à 287 s dans
  les exécutions vertes), d'où les 400 s de `6fe4857` ; le job armhf de
  Performance a échoué sur `exec /usr/bin/sh: exec format error` (l'émulation du
  runner) et passe aux commits suivants ; un job macOS, `macOS 26 Xcode
  generator`, a été annulé faute d'exécuteur sur le commit fusionné et n'a pas
  été relancé.
- Les pièges : `apt install autotools-dev` n'installe pas automake ; une
  installation annoncée se vérifie par `command -v automake meson` et
  `/var/log/apt/history.log` ; `git archive HEAD` donne deux copies propres de
  l'arbre pour comparer deux sorties d'automake.

### 7.13 Le 3 novembre (après #283 et #284)

- Le mainteneur a fusionné #283 et #284 à 11 h 40 et 11 h 41 UTC, avant #281
  (7.12) : leurs entrées (2.3) et leurs décisions (3.14) sont écrites par la
  session qui les a faites. Leurs branches `gaol-math-dir` et
  `ieee1788-operators` n'existent plus sur GitHub (supprimées à la fusion) ;
  celles de la machine sont supprimées par `git branch -d`.
- Les outils : automake 1.18.1, autoconf 2.72, flex 2.6.4 et bison 3.8.2
  (`process.md` §6.3), GCC, Clang 18, CMake 4.2 et meson 1.10 ; `gh pr create`
  échoue (« GraphQL: Head sha can't be blank... »), les pull requests et leurs
  textes passent par `gh api` (`repos/Jordan08/GAOL/pulls`).
- Les pièges : `cmake --install` sans `--prefix` ni `CMAKE_INSTALL_PREFIX`
  installerait dans `/usr/local` ; `.github/scripts/tests.sh` écrit ses
  programmes de test dans le répertoire courant, d'où le lancer dans une copie
  de l'arbre ; les builds CMake et meson lisent l'arbre en cours : on ne le
  modifie pas pendant qu'ils tournent.

### 7.14 Le 4 novembre (après #285)

- Le mainteneur a fusionné #285 le 4 novembre à 8 h 22 UTC (`7c12c50`), puis le
  « Revert » #286 a été ouvert et fermé 11 secondes plus tard, sans fusion
  (2.4). Les neuf commits qui suivent (2.3) sont sur la branche `std-exceptions`
  de la machine, jamais poussée (sur GitHub elle est restée à `c746b8d`, la tête
  de #285, jusqu'à sa suppression) ; à la demande du mainteneur (« fusionne la
  branche dans configure-clean et push (pas besoin de PR pour cette fois) »), la
  branche est fusionnée sans avance rapide dans `configure-clean` : `221c8d4`,
  poussé sans forcer. #287 (`pown-rel`, `pownRev` pour p ≤ 0) est ouverte depuis
  le même jour, et contient déjà `221c8d4` (fusionnée le soir : 7.15).
- La CI du commit de fusion : Linux (47 jobs), Windows (64), Autotools et meson
  (48), Linux containers (23), macOS (20) et Manual (1), 203 jobs, tous
  `success`, aucun échoué, annulé ni sauté ; Performance ne tourne pas sur un
  push. Lue par `gh api repos/Jordan08/GAOL/actions/runs` et
  `.../runs/<id>/jobs` (GraphQL échoue).
- Les pièges : `pkill -f ci_wait3.sh` a tué le shell qui avait le nom du script
  dans sa ligne de commande (code 144) ; `ctest --timeout` ne change pas la
  propriété `TIMEOUT` d'un test, et `numbers` (300 s) a échoué deux fois pendant
  le relevé de couverture parce qu'une autre session occupait des cœurs : `ctest
  -j2 -E '^numbers$'`, puis `gaol_test_numbers` à la main ;
  `.github/scripts/tests.sh` laisse ses programmes et ses journaux dans le
  répertoire courant (18 fichiers à la racine, supprimés par leur nom) ; sans
  exceptions activées, `<stdexcept>` doit quand même être inclus, le
  `static_assert` de `gaol_ERROR` nommant la classe ; dans le rapport d'ITF1788,
  la révision de GAOL citée est `1ad5ccb`, la mesure venant du run de `75e1440`
  (la différence est un commentaire).

### 7.15 Le 4 novembre (après #287)

- Le mainteneur a fusionné #287 le 4 novembre à 19 h 12 UTC (`368446d`) ; sa
  branche `pown-rel` n'existe plus sur GitHub depuis. La CI de ce commit a été
  annulée sept minutes plus tard par le push de la fusion de #288 à 19 h 19
  (`61a432b`, dont la branche `compoundm1` avait déjà reçu #287 par `68fd774`).
  La CI de `61a432b` n'est pas attendue : le mainteneur demande de pousser les
  registres tout de suite (« commit et push directement sur configure-clean »),
  ce qui l'annule ; celle de #287 est verte sur `63d4a1c` (2.3).
- Les registres ont été mis à jour après la fusion (`process.md` §9) :
  `TODO.md` et l'issue #179, ce fichier et `process.md` ; `TODO_AFTER.md` ne
  change pas (l'issue #178, elle, n'avait pas suivi le `TODO_AFTER.md` du 3
  novembre : 3.19), et #177 reste gelée (7.8). #288 (`compoundm1`), ouverte à
  16 h 10 UTC, n'était pas dans les registres ; fusionnée à 19 h 19, elle n'y
  était que citée, et est décrite le 5 novembre (2.3, 3.18).
- Les pièges : `git switch -c compoundm1` d'une autre session, entre la création
  de `pown-rel` et ses commits dans GAOL_V8, a emporté les modifications et les
  trois commits (3.16) : `git branch --show-current` juste avant chaque `git
  add`, et un clone dans le scratchpad quand les deux arbres servent ; deux `git
  clone --no-hardlinks` de V8 (4,6 Go chacun) ont rempli les 80 % du tmpfs de 16
  Go (« Disk quota exceeded »), `git clone --shared` n'en copie rien ; le push
  par SSH a répondu « Permission denied (publickey) » et celui par HTTPS avec
  `gh auth git-credential` a réussi après un « remote: fatal error in
  commit_refs » ; `gh pr create` échoue (GraphQL), `gh api -X POST
  repos/Jordan08/GAOL/pulls` marche ; la fusion de `configure-clean` dans la
  branche donne un message de trois lignes avec `# Conflicts:`, que
  `check_branch` refuse (réécrit avec `git commit-tree`, même arbre) ; un
  inverse simple levait `FE_OVERFLOW` pour un résultat fini (`quotient_sat()`),
  et une comparaison à 0 hors de la fenêtre d'arrondi doit passer par
  `gaol_detail::bound_equal()` : le test de DAZ n'a de dents qu'avec
  `-DGAOL_PRESERVE_ROUNDING=ON`.

### 7.16 Le 4 novembre (la tâche PK)

- Le mainteneur a demandé la tâche PK, puis répondu à la question posée après
  l'étude : la clore sans code (3.17). Les registres sont mis à jour
  directement sur `configure-clean` (`process.md` §9) : `TODO.md`, ce fichier
  et `process.md` ; `TODO_AFTER.md` ne change pas. #289 et #290, ouvertes
  depuis 21 h UTC par d'autres sessions, y sont citées (section 1), sans plus.
- Les pièges : la machine de cette session n'est pas l'i7-1185G7 de `process.md`
  §6.1 (Xeon E3-1220 v6 sans AVX-512, Ubuntu 24.04, GCC 13.3, Clang 18 et 20,
  CMake 3.28, automake 1.16.5) ; un banc compilé à la main sans les drapeaux de
  `gaol.pc` lève des `FE_INVALID` que le même banc avec eux ne lève pas
  (3.17) : toujours compiler un banc avec `-frounding-math -fno-fast-math
  -ffp-contract=off -mfma`, ou par CMake ; sur un banc, un témoin (une boucle
  `l[i] <= 1.5` sur des NaN, qui doit lever) prouve que `fetestexcept()` voit
  bien le drapeau. Les bancs, leurs scripts et ce témoin sont dans
  `todo-notes/pk/`, pour les rejouer avec Clang 21 ou sur un AVX-512.

### 7.17 Le 5 novembre (la description de #288)

- Le mainteneur a répondu « Maintenant, à part » à la question de savoir quand
  décrire #288 (avec #289, tout de suite et à part, par la session de
  `compoundm1`, ou pas du tout) : `TODO_DONE.md` (1, 2.3, 3.18, cette section et
  8.1), `TODO.md` et `process.md` §12 sont mis à jour directement sur
  `configure-clean` (`process.md` §9), sans attendre la fusion de #289, dont la
  CI est verte au commit `857704a` (Linux, Linux containers, Autotools et meson,
  Windows, macOS, Manual, Performance). `TODO_AFTER.md` ne change pas, l'issue
  #178 non plus ; #177 reste gelée (7.8) ; l'issue #179 prend le texte de
  `TODO.md`.
- Les faits de 2.3 viennent du texte de la pull request, de l'API de GitHub (les
  commits, les fichiers, les runs de la CI de `3f3d14f` et de `68fd774`) et des
  notes de la session de `compoundm1` ; le code n'a pas été relu pour cette mise
  à jour, sauf pour les fichiers et les noms cités
  (`gaol/math/gaol_compoundm1.h`, `tests/compoundm1.cpp`,
  `tests/compoundm1_values.{h,py}` existent).
- Les pièges : le résumé de la CI d'un workflow (« failure ») ne dit pas si un
  test a échoué : le macOS de `68fd774` est en échec pour un job annulé après
  1 h 12 sans runner, aucune étape n'ayant tourné (`gh api
  repos/Jordan08/GAOL/actions/runs/<id>/jobs`, les étapes de chaque job) ; la CI
  du commit de fusion de #288 (`61a432b`) n'a pas été attendue (7.15).

### 7.18 Le 5 novembre (après #289 à #293)

- Le mainteneur a fusionné #289 à 9 h 02, #290 à 9 h 32, #291 à 9 h 56 et #293 à
  10 h 02 UTC, puis a dit « j'ai fusionné » à la session de #289 ; il a fusionné
  #292 à 10 h 08, pendant la mise à jour. Les registres communs sont mis à jour
  directement sur `configure-clean` (`process.md` §9), après `git fetch origin`
  : `TODO.md` (l'en-tête, PJ.1, PJ.5 et PJ.7), ce fichier (1, 2.3, 3.21, cette
  section et 8.1) et `process.md` (l'en-tête et §12) ; les issues #178 (le corps
  de `TODO_AFTER.md`, qui n'avait pas suivi depuis le 31 octobre) et #179 (celui
  de `TODO.md`) ; #177 reste gelée (7.8).
- Les trois sessions qui travaillaient encore (celle de #290, la tâche PK et
  `boulot1`) ont été prévenues avant, et ont promis de ne pas toucher aux
  registres jusqu'au message « poussé » de la session ; celle de #290 écrit ses
  décisions en 3.22 et sa ligne en 7.19, la tâche PK décrit #292 (2.3) après ce
  push ; la session de #291 (la tâche PN) était à l'arrêt et n'a pas été
  prévenue. Les entrées 2.3 de #290, #291 et #293 sont tirées de leur pull
  request et de l'API de GitHub, non du code ; les chiffres de #290 viennent de
  sa session.
- Les pièges : `boulot1` n'a pas pu mettre à jour les corps de #178 et #179 (le
  classificateur de permissions de sa session a refusé le PATCH) et y a laissé
  un commentaire chacune ; les corps de cette mise à jour contiennent ses
  changements (la phrase de licence de PJ.3, `TODO_AFTER.md` sans l'article
  5.4). Un job de macOS en échec ne dit pas que du code est faux : « macOS 15
  x86_64 GCC Debug ASan+UBSan » du dernier commit de #291 (`a6a3ece`, sans code
  compilé) a échoué parce que `numbers` a dépassé les 600 s (les 45 autres tests
  passent) ; le macOS et Autotools et meson du dernier commit de #293 étaient
  encore en attente d'un exécuteur à 10 h 07 UTC, plus d'une heure après la
  fusion, et toute la CI de #292 aussi à sa fusion ; la CI de `130acea` n'est
  pas attendue, ce push l'annule.
- Complété le même jour par la session de #291 et de #293 (la tâche PN), après
  ce push et celui de #292 (`717edb4`) : le texte de #293 « Pour
  `doc/differences.md` et `ChangeLog` », que ni #289 ni ce push ne reportaient,
  entre dans `TODO.md` PJ.7 ; 2.3 (#293 : ce texte, et l'échec C4459 de Visual
  C++ au commit de l'ouverture) et 3.20 (`d * x`, fait par #293) le disent ;
  `TODO_fin.md` dit faits son article 1.1 (`d * x`) et les articles 18 à 20 de
  sa section 7 (les clauses de PJ.1 et de PJ.5) ; l'issue #179 reprend
  `TODO.md`.

### 7.19 Le 5 novembre (la fusion de #290)

- Le mainteneur a dit « j'ai fusionné » à la session d'`overlap` (#290 : 9 h 32
  UTC, `d0b7712`). Elle a laissé la mise à jour des registres communs à la
  session de #289 (7.18, après un message de celle-ci), et a écrit 3.22, cette
  section, `TODO_AFTER.md` (2.3 et 2.4), une phrase de `TODO.md` (PH, la Table
  10.7) et la ligne de 8.1 sur `configure-clean` après le push de l'autre, puis
  a mis à jour les issues #178 et #179 avec ces changements.
- Les faits de 2.3 viennent de la session. Validés en local au commit `d5a345e`
  (Ubuntu 26.04, GCC 15.2, Clang 18, 4 cœurs au plus) ; les commits suivants ne
  changent que `doc/compare/itf1788.md`, `ChangeLog` et `doc/differences.md` :
  CMake SSE2 avec `-Wall -Wextra -Werror` (63 tests sur 63), FPU (60 sur 60),
  Clang 18 (63 sur 63), ASan + UBSan sur `ieee1788`, `relations`,
  `rounding_direction` et `misc`, autotools (31 réussis, 2 ignorés) et meson (31
  et 2), `headers.sh` (98 macros préfixées), le manuel (116 exemples sur 116) ;
  ITF1788, SSE2 et FPU : les 48 cas de `overlap` passent (7 415 réussis, 22 en
  échec, 418 non fournis, 1 687 sans objet).
- Les tests ont des dents, par mutation dans une copie : `meets` et `overlaps`
  échangés fait échouer `ieee1788` et `relations` ; des comparaisons de doubles
  à la place des entiers des bornes ne font échouer que `rounding_direction`,
  avec denormals-are-zero (sur des points sous-normaux comme [100·2^-1074]) ;
  deux noms échangés dans `operator<<` font échouer le nouveau contrôle. Le
  relecteur (un sous-agent sans le contexte, en lecture seule) a rejoué le
  modèle en Python avec 3, 4 et 7 points par trou (mêmes résultats) et attrapé
  trois mutants (`au <= bl`, `starts` et `startedBy` échangés, `meets` testé en
  premier) ; sans bogue bloquant, avec des erreurs de texte toutes corrigées :
  `1 << s` donné pour le masque de la note de 10.6.4, qui est `0x8000 >> s`
  (`bothEmpty` à gauche, `disjointMask` = 0xF001), et « aucune comparaison de
  doubles », trop fort (`is_empty()` compare les bornes).
- La CI : les sept workflows de `cf7f78f` verts (Windows à la deuxième
  tentative : le job « MinGW-w64 15.2.0 x86 Release, rounding direction
  preserved » avait échoué sur un `504 Gateway Timeout` de Chocolatey, avant
  toute compilation, et `gh api -X POST .../actions/runs/<id>/rerun-failed-jobs`
  l'a relancé seul) ; ceux de `6690ea7` aussi, le dernier job de macOS ayant
  fini à 10 h 04 UTC, après la fusion. La CI de `d0b7712` (Autotools et meson,
  Linux containers, Windows et macOS) a été annulée par les pushes suivants ;
  Linux et Manual y sont verts.
- Les pièges : le texte de la pull request avait un exemple de mutation
  inventé ; il a été remplacé par ce qu'on observe,
  `overlap([-oo, -DBL_MAX], [-DBL_MAX, -1])` rend `overlaps` au lieu de `meets`
  quand les bornes se comparent comme des doubles : ne citer que ce qu'on a fait
  tourner. Les commits non poussés ont été refaits par `git reset --soft
  origin/configure-clean` pour que l'étiquette d'ITF1788 (le dernier commit de
  `gaol/` et de `3rd/`) soit juste. Un sous-agent doit avoir son propre dossier
  de travail : le relecteur a écrasé celui d'ITF1788. Une option « recommandée »
  se vérifie contre `process.md` avant d'être proposée (3.22 : `ChangeLog` et
  `doc/differences.md`).

### 7.20 Le 7 novembre (la fusion de #294)

- Le mainteneur a fusionné #294 à 21 h 17 UTC (`1e23540`), puis a dit « fait le
  » à la session du manuel, qui a supprimé les branches locales et mis à jour
  les registres communs directement sur `configure-clean` (`process.md` §9),
  après `git fetch origin` : `TODO.md` (l'en-tête, PJ.5 et les numéros de ligne
  de PJ.6 et de PJ.7, que #294 a déplacés), ce fichier (1, 2.3, 3.23, cette
  section et 8.1) et `process.md` (l'en-tête et §12), puis l'issue #179.
  `TODO_AFTER.md` (le paragraphe du quotient NEON, `4350bda`) et l'issue #178
  ont suivi dans un second temps, à 22 h 38 UTC (7.21) ; #177 reste gelée (7.8).
  Aucune autre session ne touchait aux registres (`ListAgents` : les autres
  sessions étaient à l'arrêt).
- Les faits de 2.3 viennent de la session du manuel et de l'API de GitHub (le
  nombre de commits, de fichiers et de lignes, l'heure de la fusion, les
  workflows du dernier commit) ; les mesures de l'Apple M2 sont celles d'une
  autre session, sur le Mac, qui a dit à chaque fois ce qu'elle avait mesuré et
  ce qu'elle avait déduit.
- Les pièges. Un paragraphe écrit d'après une mesure ancienne se périme : celui
  du quotient NEON d'un Neoverse N2 décrivait l'état d'avant c42f95e (5,36 ns au
  lieu de 3,96), et ses chiffres du M2 (2,38 à 2,76 ns : la division vectorielle
  et l'essai de deux divisions scalaires de #195 ; 2,15 ns pour `x * y`) étaient
  ceux d'avant #225 (le quotient) et #249 (le produit), que le début du même
  chapitre (2,08 et 1,52 ns) ne reprenait pas : ils n'étaient pas faux, ils
  étaient périmés, et #294 ne garde pas ceux de l'essai de #195 (2.4) : relire
  les chiffres cités quand le code qu'ils décrivent a changé. Trois
  jeux de chiffres pour la même racine cubique (50 et 189, 67 et 179, 58 et 179
  ns) ne se retrouvaient ni sur l'i7 ni sur le M2 : refaire la mesure avec un
  programme dont on donne la source, sur les deux commits.
  `tests/performance.cpp` n'avait pas de ligne `nth_root(x, 3)` aux commits
  `0e74c94` et `fffb862` : un petit programme à part, avec le même tirage des
  opérandes. Les logs d'un job de la CI se lisent par `gh run view <run> --log
  --job <id>`, non par `gh api .../jobs/<id>/logs`, qui rend zéro octet ici. Un
  contrôle « zéro erreur » doit chercher aussi `ignored error` (les `longtable`
  de TeX Live 2025). Une phrase de licence se vérifie dans les sources avant
  d'être gardée (CRlibm et la glibc : 2.3). Le jeton de `gh` n'a pas la portée
  `workflow` : un push qui touche `.github/workflows/` passe par SSH. Les
  sous-agents de relecture ont pris 175 à 236 000 jetons chacun (la première
  relecture : 1,6 million en tout), 300 à 500 000 chacun pour la troisième :
  fixer le total avant de les lancer.

### 7.21 Le 8 novembre (les registres, puis les réponses de `TODO_fin.md`)

- Une relecture de `TODO.md` et de `TODO_fin.md` contre l'arbre, les issues et
  l'API de GitHub (`e68ff0d`) : rien n'avait été fusionné ni poussé depuis
  `4350bda` (aucune pull request ouverte, `origin/configure-clean` inchangé), et
  presque tout était juste. Trois changements : PJ.2 (le chemin AVX-512,
  remesuré le 7 novembre par #294 sur le même i7-1185G7 : la règle tient, 0,83
  et 2,87), PJ.3 et l'article 1.6 de `TODO_fin.md` (les règles de `master`,
  3.24) et les articles 8.1 et 8.2 (#178 et #179 étaient à jour depuis le 7
  novembre à 22 h 38 UTC, leur texte étant celui des fichiers aux sauts de ligne
  près). L'issue #179 est mise à jour. La boîte d'envoi de Gmail, lue en lecture
  seule, n'a aucun message depuis le 5 novembre qui cite Chabert, Rohou, IBEX ou
  Codac : l'accord de licence de PJ.3 reste ouvert.
- Les réponses aux huit questions (3.24) : `634e3e1` (le code de l'article 5.6
  de `TODO_fin.md`), puis le commit des registres qui le suit : `TODO.md` (les
  tâches PP et PQ, PJ.7), `TODO_fin.md` (les décisions), `TODO_AFTER.md` (les
  articles 5 à 18 de la section 5), ce fichier (1, 3.24 et cette section),
  `process.md` (l'en-tête et §12) et les issues #178 et #179 (titres compris).
- Les pièges. Une commande lancée avec `&` dans une tâche de fond de l'outil est
  déclarée finie tout de suite : la notification arrive au lancement, non à la
  fin du build (attendre avec `pgrep`, ou lancer sans `&`).
  `branches/master/protection` répond 404 quand la protection est un jeu de
  règles (le `protected: true` de `branches/master` venait de lui) : lire
  `rulesets` et `rules/branches/master`. Un `Edit` qui remplace le début d'une
  ligne laisse sa fin sur la même ligne (une ligne de 132 colonnes est entrée
  dans `e68ff0d`, en PJ.3, corrigée ici) : contrôler `awk 'length($0) > 80'`
  après chaque modification.

### 7.22 Le 8 novembre (`TODO_fin.md` réparti et supprimé)

- Les registres, directement sur `configure-clean`, sans branche ni pull
  request : `TODO.md` (les tâches PS et PT, l'introduction de PH, PJ.2, PJ.6 et
  PJ.7, les renvois de PP et de PQ), `TODO_AFTER.md` (les articles 4.11, 4.12 et
  5.19, l'introduction de §5 et la fin des renvois à `TODO_fin.md`), ce fichier
  (3.25 et les articles que son 6 demandait), `process.md` (l'en-tête et §12),
  `STEP.md` (la phrase qui nommait `TODO_fin.md`) et la suppression de
  `TODO_fin.md` (`git rm`). Les issues #178 et #179 sont mises à jour le même
  jour (`process.md` §9).
- Avant d'écrire, les articles à faire de `TODO_fin.md` ont été relus contre
  l'arbre : les articles 2.1, 2.2, 2.5 à 2.8 et 2.10 sont encore vrais (les
  numéros de ligne
  ont bougé : `gaol_interval_core.h` 1078 est 1134, `doc/using.md` 1613 est
  1651, `tests/ieee1788.cpp` 1119 est 1431) ; 3.1, 3.2 et 3.4 manquent encore à
  `doc/differences.md` et au `ChangeLog` ; 2.11 n'est pas un défaut ; et les
  faits de l'article 6 (#82, #118, #63, le commit `849384a`, les corps de #197,
  #201, #202 et #204, le commentaire de #241) ont été vérifiés par `gh api` et
  `git log`, non recopiés.
- La pull request #295 (branche `manual-neon-pown-text`, quatre commits,
  ouverte le même jour par l'API REST) : le paragraphe « The integer powers on
  NEON » de `doc/simd.md` et du chapitre 12 du manuel, puis le PDF refait avec
  `manual/build-pdf.sh` (385 pages, 7 « Overfull » comme avant) ; travaillée
  dans un clone du scratchpad (`git clone --shared`, `origin` remis sur GitHub),
  l'arbre partagé restant sur `configure-clean`. Reconstruire les sources de la
  base donne le PDF commité, à un numéro de page de l'index près (« accuracy,
  205 » au lieu de 206). Relue le même jour par un sous-agent à la demande du
  mainteneur : rien de bloquant, neuf remarques de rédaction (ce que chaque
  rapport compare, appels indépendants et dépendants, la portée M2 et
  AppleClang 21, `a * b - c` et non « chaque soustraction fusionnée », « 80
  lines » devenu 86), reprises dans un commit de texte et le PDF refait ; il a
  consommé 131 848 jetons au lieu des 60 000 demandés.
- Le micro-banc de `x op= d` de #250 : MACarm4 a répondu le même jour (2.3,
  entrée de #250) ; PT n'a plus que deux points. `gh issue view` échoue ici sur
  GraphQL après un `gh api -X PATCH` réussi : vérifier le corps par `gh api
  repos/Jordan08/GAOL/issues/N --jq .body`.
- Les pièges. Un `Edit` qui remplace le début d'une ligne en laisse la fin sur
  la même ligne (deux lignes de plus de 80 colonnes, trouvées par un contrôle de
  longueur en caractères). Un script qui retire des renvois en fin de ligne
  laisse une ligne vide quand le renvoi était seul sur la sienne. Une ligne qui
  commence par `#NN` est lue comme un titre par le vérificateur Markdown : ne
  pas couper une phrase devant un numéro de pull request.

### 7.23 Le 8 novembre (la tâche PM)

- Le mainteneur a demandé la tâche PM avec le choix 1 : les registres sont mis à
  jour directement sur `configure-clean`, sans branche ni pull request
  (`process.md` §9) : `TODO.md` (la tâche PM sort du fichier et du tableau, son
  texte entre dans PJ.7), `TODO_AFTER.md` (les renvois à la tâche PM de 1.4, de
  l'article 4 de la section 1 et de 5.1), ce fichier (1, 3.26 et cette
  section) et `process.md` (§12). Les issues #178 et #179 sont mises à jour le
  même jour par `gh api -X PATCH`.
- La mesure de 3.26 vient d'un petit programme du scratchpad (non gardé), lié au
  GAOL installé par `pkg-config`, avec les drapeaux de `gaol.pc`.
- Le dernier commit du code reste `634e3e1` : les en-têtes de `TODO.md` et de
  `TODO_AFTER.md` ne changent pas de commit. Le push annule la CI de `eb56df7`,
  un commit de registres sans effet sur le code, encore en file d'attente.
- La suite du même jour, travaillée dans des clones `--shared` du scratchpad
  (`origin` remis sur GitHub, SSH), l'arbre partagé restant sur
  `configure-clean` : #296 (`manual-case-b-text`, 2 commits, le texte puis le
  PDF de 385 pages comme la base), #298 (`todo-pq-centered-form`, 1 commit : 38
  lignes de 11 fichiers, la déclaration, `centeredForm(m, r)` de
  `gaol_ieee1788`, ses trois vérifications dans `tests/ieee1788.cpp`) et #299
  (`todo-pq-hexfloat-point`, 2 vérifications de 152 cas chacune, dans
  `tests/ieee1788.cpp` après le déplacement décrit plus bas). Les validations
  de #298 : CMake SSE2, FPU, Clang 18, `-Werror` avec GCC et Clang 18,
  autotools, meson, le GAOL installé,
  `manual/check_examples.py` (116 exemples) et le manuel ; #296 (des textes) et
  #299 (un test) n'en demandaient pas autant, leurs descriptions disent ce qui
  a été lancé.
- #295 est fusionnée par le mainteneur à 17 h 21 UTC (`5bd52a6`) : #296 a eu
  un conflit sur le PDF (binaire). `origin/configure-clean` a été fusionné
  dans `manual-case-b-text` (le PDF pris de la base, le message du merge en une
  ligne), puis le PDF refait dans un dernier commit (385 pages, 0 erreur, les
  mêmes 7 « Overfull » qu'une reconstruction de la base) ; #296 est de nouveau
  fusionnable. Les descriptions de #296 et de #298 portent les réponses du
  mainteneur (3.26). Les registres de #295 (PS.2) ne sont pas faits ici : ils
  restent à faire (la session de la tâche PS, #297, peut s'en charger).
- #296 est fusionnée par le mainteneur à 17 h 29 UTC (`7bc3d05`), avant la fin
  de sa CI : les registres de sa partie (2.3, 1, `TODO.md` PJ.7, `process.md`
  §12) sont faits ici, ceux de #295 restent à la session de la tâche PS. Les
  heures de `git log --date=format` sont celles du fuseau local (UTC+1) : les
  fusions de #295 et de #296 sont à 17 h 21 et 17 h 29 UTC, non à 18 h (une
  première version de ce fichier disait 18 h 21).
- Le job « Debian 12 Bookworm arm64 » (GCC 12.2) de la CI de #299 a fait échouer
  `numbers` (18 vérifications existantes, celles de la lecture des lignes
  vides) : le défaut de `process.md` §11, que 29 lignes de plus dans
  `stream_settings()` avaient fait passer d'un endroit du fichier à un autre.
  Reproduit avec
  l'image `gaol-bookworm-cross` (GCC 12.2 pour aarch64, Release, qemu) : la base
  0 échec, #299 18. Essais : le bloc dans une fonction non inlinée, 18 échecs
  encore ; un appel par cas pour les lignes vides, avec un `std::vector<double>`
  ou un tableau de doubles, `numbers` ne se termine plus (il reste dans
  `decimal_output()`, trouvé en affichant le nom de chaque fonction sur stderr).
  Le bloc est donc dans `tests/ieee1788.cpp`, à côté de
  `text_of_a_point_interval()`, et `numbers.cpp` est celui de la base ;
  `ieee1788` sous GCC 12.2 : 131 898 vérifications, 0 échec. Le mainteneur
  avait choisi de ne lancer le relecteur de #299 que si la CI échoue : il a lu
  la correction (18 appels d'outils) et ses quatre remarques sont reprises : le
  commentaire sans source, une vérification du texte `0x`, libstdc++ qui
  ignore la précision (dit dans le commentaire et `doc/tests.md`), et les
  sous-normaux négatifs (19 doubles). Le mainteneur a aussi demandé le PDF dans
  #298 (3.26) : `check_branch` admet le PDF avec `CHECK_BRANCH_PDF=1`
  (`f67843e`, dans #298). #297 est fusionnée à `5392bbc` : `configure-clean`
  est fusionné dans #298 sans conflit (`24b97d9`) et le PDF refait dans son
  dernier commit (`72ec3d4`, 385 pages, 0 erreur, les 7 « Overfull » de la
  base ; la reconstruction de la base redonne le texte du PDF commité).
  `CHECK_BRANCH_PDF=1 check_branch` répond OK, et FAILED sans la variable.
- Les pièges. (1) `f1d4281` (la règle de `process.md` §3.4), commité en local
  sur `configure-clean` dans l'arbre partagé, était déjà sur GitHub quand la
  session voulait le pousser : la synchronisation de VS Code l'a fait, après
  avoir rapatrié `593ddf3` (`process.md` §7.3). (2) Un `sed` qui met `\_` dans
  un exemple du manuel casse `manual/check_examples.py` : dans les
  environnements `example` le code est brut, et `\_` n'est que pour `\code`,
  `\findex` et les arguments de `defstaticmethod`. (3) Un nom de 7 caractères
  de plus fait déborder un paragraphe du chapitre 15 de 21 pt : ni
  `\allowbreak` ni une autre coupure des lignes de la source n'y ont rien
  changé, `\hfill\break` oui. (4) Un `rm -rf` de dossiers de build du
  scratchpad a été refusé une fois par le contrôle de sécurité de l'outil : les
  dossiers ont été laissés, et les builds suivants ont pris de nouveaux noms.

### 7.24 Le 8 novembre (la tâche PS)

- La tâche PS est travaillée dans un clone du scratchpad (branche
  `todo-ps-stale-texts` créée avec `--no-track` depuis
  `origin/configure-clean`), l'arbre partagé restant sur `configure-clean`. Les
  registres de #295 et de #297 sont faits ensuite, en une fois, directement sur
  `configure-clean` après la fusion de #297 (3.27) : `TODO.md` (la tâche PS sort
  du fichier et du tableau, l'en-tête prend `5392bbc`, la liste des pull
  requests ouvertes ne garde que #298 et #299), ce fichier (1, 2.3 pour #295 et
  #297, l'entrée de #232, 3.27, cette section et 8.1) et `process.md` (l'en-tête
  et §12). `TODO_AFTER.md` n'a rien de nouveau : son en-tête garde `634e3e1` et
  l'issue #178 n'est pas touchée. L'issue #179 est mise à jour avec le texte
  joint de `TODO.md`.
- Le dernier commit du code passe de `634e3e1` à `5392bbc` : #297 change des
  commentaires, le message de deux `#error` et un test, que `performance.yml` et
  les autres workflows ont vus. Le mainteneur a fusionné #297 à 19 h 38 UTC,
  avant la fin de la CI de macOS (20 jobs, le dernier terminé à 19 h 46 UTC,
  tous verts, comme les six autres workflows).
- Les pièges. (1) La cible CMake de `tests/core_math.cpp` est
  `gaol_test_core_math` : `cmake --build <dir> --target core_math` ne fait rien
  et ne dit rien. (2) Un `git add` de `CMakeLists.txt` qui prend deux
  changements sans rapport : `git apply --cached --unidiff-zero` sur le diff
  d'un seul l'isole. (3) Des sujets de commit de 101 à 113 caractères, réécrits
  avant le push (`process.md` §3.1 : 100 au plus). (4) Un script qui attend la
  CI d'un commit dont le push suivant a annulé les runs (`concurrency`) rend «
  tout terminé » avec des runs annulés : ne regarder que les runs de la tête,
  par `gh run list --commit <sha entier>`. (5) Pour montrer qu'un test complété
  voit quelque chose quand aucun bogue n'est à corriger : casser temporairement
  le prédicat en un point intérieur, montrer que seules les nouvelles
  vérifications échouent, puis ne pas commiter la cassure. (6) Le relecteur
  indépendant de #297 a consommé 131 000 jetons au lieu des 60 000 demandés, et
  un de ses points était faux (vérifié contre l'arbre avant d'y toucher).
- Le mainteneur a fusionné #299 à 20 h 31 UTC (`36b4f93`) puis #298 à 20 h 44
  UTC (`0f469e7`), leurs CI vertes (vérifié après la fusion). Les registres de
  leur partie sont faits ici (2.3, 1, `TODO.md` : la tâche PQ sort du fichier et
  du tableau, PT.3 devient faisable, `process.md` §12), ceux de #295 et de #297
  l'avaient été par la session de la tâche PS (`7f93f68`). Aucune pull request
  n'est ouverte.
- Les réponses du mainteneur à la dernière série de questions (le 8 novembre,
  quatre propositions chacune) : la tâche suivante, « rien pour l'instant » ;
  `tests/numbers.cpp` sous GCC 12.2 aarch64, « ne rien faire » (la règle du
  §11 suffit : rien de nouveau dans ce fichier) ; la compilation croisée dans la
  matrice de `process.md` §6.2, « non » (la CI le dit, comme avant) ; le
  scratchpad, « garder les bancs de reproduction » : la recette est dans #300
  (`todo-notes/gcc12-aarch64/`, ouverte à 21 h 27 UTC, 2 commits, un
  `Dockerfile` et `cross-test`, essayés sur `97c76c2` : 18 échecs, comme la CI,
  et sur `ieee1788` : aucun) ; le reste du scratchpad est laissé.
- Le mainteneur a fusionné #300 à 21 h 38 UTC (`ac9f130`) : les registres de sa
  partie sont faits ici (2.3, 1, `TODO.md`, `process.md` §12). Aucune pull
  request n'est ouverte, et rien n'est commencé : le mainteneur n'a pas
  demandé de tâche.

### 7.25 Le 9 novembre (la tâche PP, #302)

- `TODO.md` est mis à jour à la fusion de #302 (`9058352`, signé `Jordan
  <jordan.ninin@ensta.fr>`, comme les commits de la branche) : la tâche PP sort
  du fichier et du tableau. `TODO_DONE.md` et `process.md` n'étaient pas touchés
  : leurs parties sont faites avec celles de #305 (7.26), ici (1, 2.3, 3.28,
  cette section, 8.1) et dans `process.md` (l'en-tête et §12). Même constat pour
  #301 (la tâche PT : `doc/accuracy.md`, deux exemples et le chapitre 11 du
  manuel), #303 et #304 (les registres de PT, `TODO.md` seul) : `TODO.md` les
  dit faites, leurs entrées de ce fichier restent à écrire (écrites le 12
  novembre : 2.3 et 7.33).
- Les mesures de #302 refaites sur l'i7-1185G7 (le mainteneur l'a demandé le 9
  novembre, PJ.33). Un portable sur batterie, profils `performance`. Le
  `bench.cpp` de la description n'est plus sur un disque : il est réécrit, hors
  de l'arbre (1 024 triplets, 20 000 tours, 15 passes, épinglé sur le cœur 2, 12
  exécutions alternées de chaque binaire, médiane des médianes ; trois cas : N1
  M, et N1 P1 et P1 M qui ne changent pas, comme témoins). Un objet du banc par
  compilateur, lié à deux `libgaol.a` de CMake en Release : `configure-clean` à
  `7053c74` et la tête de #302 (`d78170d`), dont seul `gaol_interval_sse.cpp`
  diffère.
- Résultat sur N1 M, la branche contre la base : Clang 21 +2,5 %, Clang 20 -3,2
  %, Clang 18 -3,9 %, GCC 15.2 -1,6 %, tous dans le bruit. Les témoins, que #302
  ne touche pas, bougent jusqu'à -9,9 % (GCC 15.2, N1 P1) et +7,4 % (Clang 18,
  N1 P1), et un même binaire va de 13,3 à 15,7 ns d'une exécution à l'autre. Les
  15 % de Clang 18 de la description (un Xeon virtuel) ne se reproduisent pas.
  Un écart de moins de 10 % d'un cas demande une méthode indépendante de la
  disposition du code (les cycles du cas seul, des copies de fonction alignées).
- Piège : Clang 18 refuse `-mno-daz-ftz` à l'édition de liens ; prendre
  `pkg-config --libs gaol` de chaque préfixe plutôt que d'écrire les drapeaux.

### 7.26 Le 10 novembre (les `friend` de `interval`, #305)

- La question du mainteneur sur `sqr` et les `friend` (3.28) : les essais sont
  faits dans un clone `--shared` du scratchpad, l'arbre de GAOL_V9 portant une
  modification non commitée du mainteneur (`gaol_interval_fpu.cpp`). La branche
  `friend-cleanup` (`--no-track`, depuis `origin/configure-clean` à `9058352`)
  est importée dans GAOL_V9 par `git fetch <clone>
  friend-cleanup:friend-cleanup`, qui crée la référence sans changer l'arbre,
  puis poussée par `git push -u origin friend-cleanup` ; la pull request est
  ouverte par `gh api` (REST).
- Essai de retrait : retirer les `friend` dans une copie de `HEAD` et compiler
  `gaol_interval_core.cpp` (SSE2 et FPU) ; seul `div_rel` de SSE2 échoue, avec
  46 erreurs (`xmmbounds` est privé), toutes dans `gaol_interval_sse.cpp`. Le
  chemin AVX-512 de `sqrt` n'est compilé que par `GAOL_PREFER_AVX512=ON` : la
  configuration par défaut de cette machine laisse `GAOL_AVX512_ARITHMETIC`
  indéfini, et la matrice de #305 le prend donc à part.
- Piège : `check_branch` signale deux espaces en fin de ligne dans
  `gaol_interval_sse.cpp`, qui existaient et que #305 touchait en changeant ces
  lignes ; corrigés par un `git commit --fixup` et `GIT_SEQUENCE_EDITOR=true git
  rebase --autosquash`, sur une branche non poussée.
- La CI de #305 (224 jobs, tous verts) est suivie par une boucle en arrière-plan
  qui interroge `check-runs` du commit toutes les deux minutes (18
  interrogations) ; le mainteneur a fusionné à 8 h 52 UTC (`39ce501`). Les
  registres de #302 et de #305 sont faits ici, en un commit direct sur
  `configure-clean` : `TODO.md` (l'en-tête prend `39ce501`, la liste des pull
  requests, le point 33 de PJ), ce fichier, `process.md` (l'en-tête et §12) et
  l'issue #179. `TODO_AFTER.md` n'a rien de nouveau.

### 7.27 Le 10 novembre (`gaol_interval_core.h` allégé, #306)

- Le travail se fait dans l'arbre de GAOL_V9, sur la branche
  `core-detail-header` (`--no-track`, depuis `origin/configure-clean` à
  `3d8c7b9`), avec trois commits `Jordan08`, un par changement ; les builds et
  les essais sont dans le scratchpad (`check/`, `cross/`, `b-gcc/`), hors de
  l'arbre. Cet arbre porte des modifications non commitées qui ne sont pas de
  cette session (des en-têtes de fichiers dans `gaol_interval_neon.cpp`,
  `gaol_interval_neon.h` et `gaol_interval_sse.cpp`) : laissées telles quelles,
  et la branche locale est donc encore là (8.1).
- La relecture : un sous-agent sans contexte, avec un texte de consignes
  (`reviewer_brief.md` du scratchpad). Il trouve deux défauts, reproduits avant
  d'être corrigés. (1) `gaol_interval_detail.h` ne compile pas seul avec
  `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` : `'__m128d' does not name a type` (GCC 15
  et Clang 18 avec les avertissements de `headers.sh`), parce que `gaol_port.h`
  n'inclut `<emmintrin.h>` que pour Visual C++ ; corrigé par l'inclusion de
  `<emmintrin.h>` sous cette condition, repliée dans le premier commit par
  `git commit --fixup` et `GIT_SEQUENCE_EDITOR=true git rebase --autosquash`
  (branche non poussée), et couvert ensuite par le troisième commit (la CI). (2)
  `doc/differences.md` lignes 1966 et 1967 devient inexact : registre, non
  touché dans la branche, le texte est dans la description et dans `TODO.md`
  PJ.7.
- Pièges : `.github/scripts/tests.sh` lancé depuis la racine y laisse ses
  exécutables de test et ses journaux (retirés un à un, l'arbre est redevenu
  propre) ; un sujet de commit faisait 100 caractères, ramené à 89 par
  `git commit --amend` (branche non poussée) ; `gh pr create` échoue en GraphQL
  (« Head sha can't be blank... »), la pull request est ouverte par
  `gh api -X POST repos/Jordan08/GAOL/pulls`.
- La CI de la tête (`3a4c61f`, 226 jobs) : Linux containers (23 jobs), Linux
  (49), Windows (64) et Autotools and meson (48) sont verts, dont les deux jobs
  `warnings` ajoutés ; Performance (22 jobs) et macOS (20) ont chacun des jobs
  annulés, 4 en tout (`macOS 26 arm64` de Performance ;
  `macOS 15 universal (arm64 and x86_64), autotools`,
  `macOS 26 universal (arm64 and x86_64), meson` et
  `macOS 15 arm64, FPU intervals` de macOS), les 222 autres étant verts. Ces 4
  jobs sont partis à 16 h 41 UTC, sans exécuteur (`runner_name` vide) et sans
  une étape, et ont été annulés après 43 à 52 minutes : le dernier commit ne
  change que `linux.yml` et `doc/continuous-integration.md`, et le précédent
  (`281375e`, le même code) avait passé les six workflows en entier ; un manque
  d'exécuteurs macOS, non une régression. La CI du commit de fusion (`99229cc`,
  les cinq workflows de `push`, sans Performance) : 204 jobs, tous verts
  (Autotools and meson 48, Linux containers 23, Linux 49, Windows 64, macOS 20,
  dont les 3 jobs macOS annulés sur la tête), vue avant le push des registres,
  qui l'aurait annulée (process.md §10) : le manque d'exécuteurs de la tête est
  confirmé.
- Les registres de #306 sont faits ici, en un commit direct sur
  `configure-clean`, depuis un clone `--shared` du scratchpad : `TODO.md`
  (l'en-tête prend `99229cc`, la liste des pull requests, PJ.7), ce fichier,
  `process.md` (l'en-tête et §12) et l'issue #179. `TODO_AFTER.md` n'a rien de
  nouveau.

### 7.28 Le 11 novembre (le découpage, #308 ; `make dist` et Release, #309 ; #310 et #311)

- Le travail se fait dans l'arbre de GAOL_V9, sur `core-split-domains` puis
  `make-dist` (`--no-track`), avec des commits `Jordan08` ; les builds et les
  essais sont dans le scratchpad. Les branches sont poussées par SSH
  (`git push git@github.com:Jordan08/GAOL.git <branche>`), ce qui ne met pas à
  jour `origin/<branche>` en local, et les pull requests sont ouvertes par
  `gh api -X POST repos/Jordan08/GAOL/pulls`.
- Les sessions MACarm4 (M2) et cloud1 (Xeon) ont mesuré les bancs A/B de #308 ;
  MACarm4 a reproduit et diagnostiqué le `.pkg` vide : CPack voit un seul
  composant, `Unspecified`, sans liste de composants, fait le paquet du
  composant mais écrit une `Distribution` sans `choice` ni `pkg-ref`, et
  `productbuild` fait un produit sans paquet ; `CMAKE_INSTALL_DEFAULT_COMPONENT_NAME`
  n'agit qu'écrit par `set()` avant les `install()` (un `-D` de `cmake` ne
  change rien), et `CPACK_COMPONENTS_ALL` doit être donné à la configuration,
  non à `cpack -D`. Il a envoyé un diff, appliqué tel quel (`8e5142f`).
- Une panne des serveurs DNS des exécuteurs de GitHub, l'après-midi du 11
  novembre (`Temporary failure resolving 'archive.ubuntu.com'`, puis
  `ports.ubuntu.com`, `security.ubuntu.com`, et `Network is unreachable`), fait
  échouer à `apt-get` tous les jobs Ubuntu qui installent des paquets. Un
  script du scratchpad (`rerun3.sh`) attend les runs et ne relance les jobs en
  échec que si leur journal montre la panne, trois fois au plus par run ;
  jusqu'à quatre relances ont été nécessaires. Le job `macOS 15 arm64, FPU
  intervals` de `83667a7` n'a pas eu d'exécuteur, et a réussi relancé.
- Pièges : le workflow Release a `cancel-in-progress: false` (une Release ne
  doit pas s'interrompre), si bien qu'un nouveau push n'annule pas le run d'une
  tête dépassée, qui fait attendre le suivant : il est annulé à la main ; une
  relance d'un run de `pull_request` garde son commit de fusion d'origine, et
  ne teste donc pas une nouvelle base (d'où la fermeture et la réouverture de
  #309) ; `gh api …/jobs/<id>/logs` refuse un journal qui contient des
  séquences d'échappement sans `--allow-escape-sequences`.
- `numbers` sous ASan et UBSan sur macOS 26 arm64 (Debug) prend de 230 à 252 s
  pour une limite de 300 s (`GAOL_NUMBERS_TIMEOUT`, que `macos.yml` règle par
  configuration avec `matrix.cfg.timeout`) : sur un exécuteur lent, il la
  dépasse (300,39 s dans la CI de `dcce690`, réussi à la relance). Relever la
  limite de ce job est proposé au mainteneur, non fait.
- `<stdint>` : vu en regardant les commits de la fusion de #308 (#310), avant
  que sa CI ne tourne ; la correction, #311, est faite à la demande du
  mainteneur. Les deux motifs ajoutés à `.gitignore` par #310 lui sont dits
  absents de `CPACK_SOURCE_IGNORE_FILES` et proposés pour #309, sans réponse :
  à tort pour `.cache/`, qui y était déjà (7.29).
- Les registres de #307 à #311 sont faits ici, en un commit direct sur
  `configure-clean`, depuis l'arbre de GAOL_V9 : `TODO.md` (l'en-tête prend
  `dcce690`, la liste des pull requests, PJ.7), ce fichier (1, 2.3, 3.30,
  3.31, 7.28 et 8.1), `process.md` (l'en-tête et §12) et l'issue #179.
  `TODO_AFTER.md` n'a rien de nouveau. Le commit est poussé une fois la CI de
  `dcce690` finie, qu'il aurait annulée (process.md §10).

### 7.29 Le 12 novembre (`MATH-CORE` supprimée, #312)

- Le mainteneur répond aux trois questions du 11 novembre : « supprime
  MATH-CORE et mets le chemin configure-clean -> master pour la version », le
  temps limite à 600 s pour le job qui s'était arrêté, `.cache/` et
  `compile_commands.json` dans `CPACK_SOURCE_IGNORE_FILES`. `MATH-CORE`
  n'existait plus sur GitHub ; sa branche locale de GAOL_V8 (`7ade167`, un
  ancêtre de `configure-clean`) est supprimée. `.cache/` était déjà dans
  `CPACK_SOURCE_IGNORE_FILES` (depuis `faecc3d`) : la question du 11 novembre
  le disait à tort absent, seul `compile_commands.json` manquait.
- Le chemin de la version est écrit dans les registres par le commit direct
  `f27c6c2` (`process.md` point Y et §12, `TODO.md` point 34, ce fichier 1, 3.32
  et 8.1, l'issue #179), poussé avant l'ouverture de #312 ; le reste va dans
  #312, depuis l'arbre de GAOL_V9 (`ci-branches-timeout`, `--no-track`,
  poussée par SSH, ouverte par `gh api -X POST …/pulls`).
- Les temps de `numbers` viennent des journaux des jobs de macOS avec les
  sanitizers des 40 derniers runs terminés de `macos.yml` (du 9 au 11
  novembre ; `gh api --allow-escape-sequences …/jobs/<id>/logs`, la ligne
  `Test #n: numbers` de ctest). Piège : la liste des jobs d'une relance
  (`…/attempts/2/jobs`) reprend les jobs non relancés, si bien qu'un même job
  compte deux fois ; il faut dédoublonner avant de compter. Le relecteur l'a
  vu (« 30 runs » pour 29 exécutions, dont 28 réussies).
- Le job `macOS 15 x86_64 GCC Debug ASan+UBSan`, à 600 s depuis octobre, est
  monté jusqu'à 576,73 s (`5aeea74`, le 10 novembre) : signalé dans les
  questions ouvertes de #312, le mainteneur demande 900 s (« ok passe à 900 »),
  ajouté en quatrième commit (`cea3737`), que seule la session a relu.
- Au push de `cea3737`, les runs de `a4166b9` encore en cours sont annulés à
  la main (Release, à `cancel-in-progress: false`, avait déjà fini). Le
  mainteneur autorise la session, exceptionnellement, à fusionner : fusion par
  `gh api -X PUT repos/Jordan08/GAOL/pulls/312/merge -f sha=<tête> -f
  merge_method=merge` (le message par défaut de GitHub, l'auteur `Jordan`),
  puis la CI de `cea3737`, qui testait le même arbre que le commit de fusion,
  est annulée pour libérer les exécuteurs ; celle de `f27c6c2` est annulée par
  la `concurrency` au push de la fusion. La branche est supprimée sur GitHub à
  la fusion (le réglage du 11 novembre) et en local.
- Les registres de #312 sont faits ici, en un commit direct sur
  `configure-clean` poussé une fois finie la CI de `269c12e`, depuis un clone
  du scratchpad : `TODO.md` (l'en-tête, la liste des pull requests, PJ.7), ce
  fichier (1, 2.3, 3.32, 7.28, 7.29 et 8.1), `process.md` (l'en-tête et §12)
  et l'issue #179 ; `TODO_AFTER.md` n'a rien de nouveau.

### 7.30 Le 12 novembre (trois décisions, #313 et #314)

- Le mainteneur lit `process.md` et demande ce qui reste dans le code ; la
  réponse (PJ.2, PJ.3, PJ.6 et PJ.7, les restes de `TODO_AFTER.md`) mène à six
  demandes, dont trois décisions sans code (3.33) et trois corrections.
- Les corrections vont dans deux pull requests, depuis des clones du
  scratchpad (`git clone --shared`, poussées par https avec le jeton de `gh`,
  ouvertes par `gh api -X POST …/pulls`) : #313 (`manual-macos-14-texts`, trois
  commits, dont le PDF du manuel refait : 387 pages au lieu de 385, le PDF
  commité datant de `72ec3d4`) et #314 (`synthese-279-312`). À la question
  « as-tu des questions ? », quatre questions (la fusion, `release.yml`, le
  manuel, les restes de PJ.7) ; les réponses (3.33) ajoutent à #314 quatre
  commits : `release.yml` au `ChangeLog` et `d * x`, trois passages du manuel,
  le PDF, et la fusion de `origin/configure-clean` (#313 était déjà fusionnée).
- Les décisions sont écrites en un commit direct sur `configure-clean`
  (`7528253` : `TODO.md` PJ.2, PJ.3 et la liste des pull requests ouvertes,
  `TODO_AFTER.md` 3.9 et 4.5, ce fichier 1, 3.33 et 7.30, `process.md` §12,
  l'issue #179 et l'issue #178) avant la fusion des deux pull requests ; le
  mainteneur fusionne #313 à 12 h 31 UTC, #314 à 12 h 42, alors que la CI de la
  tête de #314 n'était pas finie. Les registres des deux pull requests sont
  faits ici, en un commit direct poussé une fois finie la CI de `2b5e4f9`,
  depuis un clone du scratchpad : `TODO.md` (l'en-tête, la liste des pull
  requests, PJ.6 et PJ.7), ce fichier (l'en-tête, 1, 2.3, 3.33, 7.30 et 8.1),
  `process.md` (l'en-tête et §12) et l'issue #179 ; `TODO_AFTER.md` n'a rien de
  nouveau.
- Pièges : `gh api 'repos/…/actions/runs?head_branch=<branche>'` ne filtre
  pas toujours (il a rendu les runs de tous les commits) : filtrer par
  `head_sha`. Le relecteur lit l'arbre du clone pendant qu'on l'édite : ne rien
  modifier dans le clone avant son rapport, ou travailler sur une copie. Un
  relecteur sonnet a coûté 185 000 tokens malgré un plafond de 60 000 écrit
  dans son prompt (`feedback-gaol-agent-token-budget`).

### 7.31 Le 12 novembre (après #316 : les registres)

- Les registres de #315 et de #316 sont faits en un commit direct sur
  `configure-clean`, depuis un clone du scratchpad (`git clone --shared`, poussé
  par https avec le jeton de `gh`) : `TODO.md` (l'en-tête, la pull request
  ouverte, la table, PJ.1 à PJ.5 : les points 32 et 33 sont faits, il reste PJ.3
  à PJ.7), ce fichier (l'en-tête, 1, 2.3, 3.34, 7.31 et 8.1), `process.md`
  (l'en-tête, le délai de `numbers` du §5 et le §12) et l'issue #179 ;
  `TODO_AFTER.md` n'a rien de nouveau. Le mainteneur a fusionné #315 puis #316
  avant la fin de leur CI : les jobs de macOS qui attendaient un runner ont été
  annulés, et sept jobs de macOS sur vingt du commit de fusion de #315 ont été
  annulés (sans doute par le push suivant, du même groupe de `concurrency`). La
  CI du commit `1afb90a` n'a
  lancé aucun run (vérifié par l'API) : le code de `gaol/` n'a de toute façon
  pas changé depuis `2b5e4f9`, dont la CI a été verte (206 jobs).

### 7.32 Le 12 novembre (après #318 : les registres)

- Les registres de #318 sont faits en un commit direct sur `configure-clean`,
  depuis l'arbre de GAOL_V9 (propre, à `f006421`, qu'aucune autre session
  n'utilisait : les pairs de `ListAgents` étaient inactifs ou hors ligne) :
  `TODO.md` (l'en-tête, la liste des pull requests, la table et PJ : les points
  faits PJ.1, PJ.2, PJ.5, PJ.6 et PJ.7 sont coupés, il reste PJ.3 et PJ.4 avec
  ce qui est à refaire à la version), ce fichier (l'en-tête, 1, 2.3, 3.35, 4,
  7.32 et 8.1), `process.md` (l'en-tête et §12) et l'issue #179 ;
  `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau.
- La CI du commit de fusion `f006421` tournait encore (Linux verte, les autres
  workflows en file) : le push des registres l'annule (§10) ; le commit des
  registres porte le même code et a sa propre CI.

### 7.33 Le 12 novembre au soir (les décisions de PJ.3 : les registres)

- Les décisions de 3.36 sont écrites en un commit direct sur `configure-clean`
  (`process.md` §3.4 : une décision sans pull request), sur la demande du
  mainteneur, avant qu'il n'ouvre la pull request vers `master`, pour que
  `v5.0.0` porte des registres à jour ; depuis l'arbre de GAOL_V9 (propre, à
  `0ae1840`) : `TODO.md` (PJ, PJ.3 et PJ.4, la table), ce fichier (1, 2.3,
  3.2, 3.36, 4, 7.33 et 8.1), `process.md` (§1 et §12, et des défauts de
  forme : une ligne de plus de 80 colonnes au §4, deux lignes du §12 qui
  commençaient par « : » ou « ; », des coupures irrégulières) et l'issue #179.
  `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau.
- Les entrées de #301, #303 et #304 (la tâche PT), que 7.25 disait à écrire,
  sont en 2.3, d'après les textes que leurs descriptions donnaient pour ce
  fichier, avec le résultat du banc A/B de #219 (PT.2) dans l'entrée de #219.
  Ces textes proposaient aussi deux sections, 7.25 et 7.26, dont les numéros
  ont servi depuis ; leur contenu est ici : les registres de PT sont passés par
  des pull requests, la session de #303 et de #304 n'ayant pas de jeton git et
  `TODO_DONE.md` étant trop gros pour l'API de contenu de GitHub ; les
  résumés des jobs du run `40788291535` ne se lisaient pas sans compte GitHub,
  et le mainteneur en a collé trois ; ses journaux se gardent jusqu'à la fin
  de janvier 2027.
- La CI de `0ae1840` est verte avant ce push (Linux, Windows, Linux
  containers, Autotools and meson, et macOS, 20 jobs sur 20 : vérifié par
  l'API) ; le commit des registres porte le même code et a sa propre CI, et la
  pull request vers `master` aura la sienne.

### 7.34 Le 13 novembre (la relecture complète : les registres)

- `TODO.md` (l'en-tête, « Comment lire ce fichier », la table et les tâches PU à
  PZ), ce fichier (3.37 et 7.34) et l'issue #179, en un commit direct sur `dev`
  (process.md §3.4 : une décision sans pull request), depuis un clone privé du
  scratchpad ; `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau, et
  `process.md` n'est pas touché, sa mise à jour pour `dev` attendant les fusions
  de #319 et de #321. Aucune CI ne part : un push sur `dev` n'en lance pas avant
  #322.
- Un second commit, après la fusion de #319 dans `dev` (`45efbd1`), ajoute ce
  que le premier avait laissé de la relecture : PV.6 (la lecture d'un nombre
  très long), PY.12 (les avertissements de plus et les remarques de clang-tidy),
  une référence de `tanpi` jamais atteinte (PX.4) et une piste pour
  `doc/using.md` (PY.4) ; l'en-tête de `TODO.md` dit #319 fusionnée, ses
  registres restant à faire.

### 7.35 Le 13 novembre (après #319, #321 et #322 : les registres et `process.md`)

- Les registres de #319, #321 et #322 et les décisions de 3.38, en un commit
  direct sur `dev`, depuis un clone privé du scratchpad (une autre session
  était active, et l'arbre de GAOL_V9 sur `dev`) : `process.md` (l'en-tête, §1,
  §2, §3.1, §3.4, une règle de plus en §4, §5, §7, §9, §10, §11, §12 et une
  section 13, la version de `dev` à `master`), `TODO.md` (l'en-tête, la liste
  des pull requests, PW.11 et l'introduction de PJ), ce fichier (l'en-tête, 1,
  2.3, 2.4, 3.38, 4, 7.35 et 8.1) et l'issue #179. `TODO_AFTER.md` (l'issue
  #178) n'a rien de nouveau.
- Ce push sur `dev` est le premier depuis #322 : il annule la CI de la fusion
  `f7046b9`, dont il porte le code, et a la sienne.

### 7.36 Le 13 novembre au soir (la tâche PU : les décisions)

- Les décisions de 3.39, et les neuf pull requests ouvertes de la tâche PU
  (#323 à #331), en un commit direct sur `dev` (process.md §3.4 : des décisions
  sans pull request), depuis un clone privé : `TODO.md` (l'en-tête, la table, la
  tâche PU et ses points PU.10 à PU.12), ce fichier (3.39 et 7.36), `process.md`
  (§12) et l'issue #179. `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau.

### 7.37 Le 13 novembre au soir (après #323 à #334 : les registres)

- Les registres des douze pull requests de la tâche PU, en un commit direct sur
  `dev`, depuis le clone privé de la tâche : `TODO.md` (l'en-tête, la liste des
  pull requests, « Comment lire ce fichier », la table, la tâche PU retirée, son
  introduction reprise par PV, PX, PZ.5 à PZ.7 et l'introduction de PJ), ce
  fichier (l'en-tête, 1, 2.3, 3.39, 4, 7.37 et 8.1), `process.md` (l'en-tête et
  §12) et l'issue #179. `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau.
- La CI : sur la demande du mainteneur (« supprime la CI des PR déjà
  fusionnées », puis « kill les jobs de la CI de "dev" (jusqu'à la fusion de
  #331) pour libérer de la place sur github action », et de même jusqu'à #334),
  la session a annulé les runs restés en cours des pull requests fusionnées, et
  ceux des pushes sur `dev` des fusions de #327 (`063e445`) à #333 (`3ea4f46`),
  pour laisser les runners de macOS aux pull requests ouvertes ; ceux des
  fusions de #323 à #326 l'avaient été par le push suivant (la concurrence de
  chaque workflow), celui de la fusion de #326 (`014b0c2`) ayant fini Linux,
  Linux containers et Windows au vert. Le dernier run complet de `dev` est celui
  de `03f3783` (les registres de 7.35), vert. Ce commit annule celui de la
  fusion de #334, `998e61c`, dont il porte le code, et a le sien, qui vérifie
  ensemble les douze pull requests.
- Les temps : les tableaux du workflow Performance de #327, #328 et #330 à #334
  (22 jobs chacun) ne montrent aucun coût des changements ; les lignes à 1,5
  fois d'écart ou plus sont sur des opérations qu'ils ne touchent pas, dans les
  deux sens, aussi pour #330, #332 et #333, qui ne changent pas le code mesuré
  (`pow(x, 3)` à 0,36 sur Visual Studio 2026 x64, la direction préservée, sans
  AVX-512, dans #333). Sur le job GCC x86_64 à la direction préservée, `line of
  7 /` prend 162 ou 254 ns selon le binaire, un effet du placement du code :
  celui de `dev` à `014b0c2` est à 162, celui de #331, qui ne touche pas la
  division, à 254.

### 7.38 Le 14 novembre (après #335 : les registres)

- Les registres de la tâche PV, en un commit direct sur `dev`, depuis le clone
  de la session : `TODO.md` (l'en-tête, la liste des pull requests, « Comment
  lire ce fichier », la table, la tâche PV retirée, son introduction reprise par
  PW, PZ.3 et PZ.5 à PZ.7), ce fichier (l'en-tête, 1, 2.3, 3.40, 4, 7.38 et
  8.1), `process.md` (l'en-tête et §12) et l'issue #179. `TODO_AFTER.md`
  (l'issue #178) n'a rien de nouveau.
- La CI : le dernier run complet de `dev` est celui de `079687e` (les registres
  de 7.37), vert. Ce commit annule celui de la fusion de #335, `773d6a1` (le
  workflow Manual fini, les autres en attente), dont il porte le code, celui de
  la tête de #335, `0a83a7f`, vert (2.3).

### 7.39 Le 14 novembre au soir (après #336 : les registres)

- Les registres de #336, en un commit direct sur `dev`, depuis GAOL_V9 (propre,
  sur `dev`) : `TODO.md` (l'en-tête, la liste des pull requests, l'introduction
  de PW, PW.3, PW.4, PW.9, PW.11, le nouveau PW.12, PY, PZ.2 et PZ, et la
  table), ce fichier (1, 2.3, 3.41, 7.39 et 8.1), `process.md` (l'en-tête et
  §12) et l'issue #179. `TODO_AFTER.md` (l'issue #178) n'a rien de nouveau. Les
  points de PW qui citaient des lignes de `.github/workflows/` citent les
  actions et les étapes, que la fusion ne déplace pas.
- La CI : les sept workflows de la tête de #336, `27f2be2`, sont verts (2.3).
  L'arbre du commit de fusion, `89cd896`, est celui de cette tête (aucune
  différence), de sorte que la CI de son push n'ajoute rien ; ce commit annule
  ces runs, encore en file ou en cours au moment du push. Le dernier run complet
  de `dev` est celui de `e3acf0a` (les registres de 7.38), vert. Comme tout
  commit de registres sur `dev` depuis #322, celui-ci lance les 59 jobs de la CI
  (PW.11).
- L'outillage de la session, hors du dépôt, est gardé dans
  `/home/jninin/Documents/WORK/DEV/GAOL/GAOL_V9/GAOL_CI_regroupement/` (le
  générateur `ci_migrate.py`, les vérifications `verify_*.py` et
  `compare_logs.py`, le journal `NOTES.md`, le corps de la pull request, les
  brouillons de ces registres, les essais de l'IPO et le banc de la vitesse) ;
  un changement des workflows regroupés se fait à la main, le générateur ne
  servant qu'à vérifier que le texte des actions est celui des anciens jobs.

### 7.40 Le 14 novembre au soir (après #337 à #349 : les registres)

- Les registres de la tâche PW, en un commit direct sur `dev`, depuis GAOL_V9
  (propre, sur `dev` à `ebf2efd`) : `TODO.md` (l'en-tête, la liste des pull
  requests, la table, l'introduction de PW déplacée en tête de PX, PY.3, PZ.5 et
  PZ.7, le nouveau PZ.8, et la section PW retirée), ce fichier (1, 2.3, 3.42, 4,
  7.40 et 8.1), `TODO_AFTER.md` (3 et 4, l'issue #178), `process.md` (l'en-tête,
  §10 et §12) et l'issue #179.
- Comme #347 est fusionnée, ce commit ne change que des fichiers que les cinq
  workflows ignorent (`TODO*.md` et `process.md`) : il ne lance aucun workflow
  et n'annule pas la CI de `ebf2efd`, qui tourne (PW.11).
- Les branches : les treize `todo-pw*` de GitHub étaient supprimées à la fusion,
  sauf `todo-pw3-pipefail`, supprimée à la main (dans `dev`) ; en local `git
  branch -d` pour toutes (8.1).

### 7.41 Le 15 novembre (après #356 à #368 et #370 : les registres)

- Les registres de la tâche PY, en un commit direct sur `dev`, depuis GAOL_V8
  (propre, sur `dev` à `1efa1c4`) : `TODO.md` (l'en-tête, la liste des pull
  requests, la table, PY réduite à PY.12, PZ.2, PZ.5 et PZ.6 complétés, le
  nouveau PZ.9), ce fichier (en-tête, 1, 2.3, 2.4, 3.43, 4, 7.41),
  `TODO_AFTER.md` (4, point 8, l'échec revenu sous Rosetta et #373),
  `process.md` (l'en-tête et §12) et les issues #179 et #178.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow et n'annule pas la
  CI du commit de fusion.
- Les branches : les 14 branches `todo-py*` de GitHub et les locales de GAOL_V8
  sont gardées, ainsi que `todo-py9b-reference-decimals` de #369 (le
  mainteneur : « Je ne touche à rien »).
- #373 (`todo-rosetta-diagnostic-pow2`, deux commits dont celui des deux
  remarques de la relecture) est ouverte : sa CI est verte sauf macOS, en
  attente d'un runner ; `TODO_AFTER.md` 4.8 est à reprendre à sa fusion et quand
  l'échec reviendra.

### 7.42 Le 16 novembre (après #375 à #377 : les registres)

- Les registres de PY.12, en un commit direct sur `dev`, depuis GAOL_V8 (propre,
  sur `dev` à `a42d016`) : `TODO.md` (l'en-tête, la liste des pull requests,
  PY.12 réduite aux boucles de `tests/`), ce fichier (en-tête, 1, 2.3, 2.4,
  3.43, 3.44, 4 et 7.42), `TODO_AFTER.md` (2, point 5, `product_of_bounds()`, et
  4.8, #373), `process.md` (l'en-tête et §12) et les issues #179 et #178.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow.
- Les branches : celles de #375 à #377 ne sont plus sur GitHub, ni les autres
  `todo-py*` ; les locales de GAOL_V8 (`todo-py12*` et
  `todo-rosetta-diagnostic-pow2`) sont gardées (la consigne du 15 novembre, « Je
  ne touche à rien », n'est pas levée). `todo-rosetta-diagnostic-pow2` reste sur
  GitHub, #373 étant fermée sans fusion (2.4).
- L'issue #371 reste ouverte jusqu'à la pull request des boucles de `tests/`.

### 7.43 Le 16 novembre (après #351 à #355 et #372 : les registres)

- Les registres de la tâche PX, en un commit direct sur `dev`, depuis le clone
  privé GAOL_PX (propre, sur `dev` à `7205e5c`, les registres de PY.12) :
  `TODO.md` (l'en-tête, la liste des pull requests, la table, PX réduite au
  reste de son point 3, PZ.5 complété, le nouveau PZ.10, PH 2 pour la cause du
  défaut de GCC), ce fichier (1, 2.3, 3.45, 4, 7.43), `TODO_AFTER.md` (4.15 :
  GCC 13.1 et 13.2 sur aarch64), `process.md` (l'en-tête et §12) et les issues
  #179 et #178.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow.
- Les branches `todo-px1-u128-schoolbook` à `todo-px5-reference-comments` et
  `todo-px6-ieee-basic-example` ne sont plus sur GitHub (vérifié le 16 novembre)
  ; les locales sont supprimées le même jour, à la demande du mainteneur, dans
  GAOL_PX (le clone privé, supprimé lui aussi, avec les textes des pull requests)
  et dans GAOL_V9 (aussi `manual-macos-14-texts`, `todo-py11-dead-code`,
  `todo-rosetta-diagnostic-pow2` et `todo-px3-tolerances`). L'issue #374 (le
  rapport pour GCC et son cas minimal, non envoyé) est ouverte.
- Pas dans ces registres : #350 (une suite de PW.6, `todo-pw6b-audit-mingw32`),
  fusionnée le 15 novembre à 7 h 37 UTC.

### 7.44 Le 16 novembre au soir (après #378 : les registres)

- Les registres de la fin de la tâche PY, en un commit direct sur `dev`, depuis
  GAOL_V8 (propre, sur `dev` à `41fa78a`) : `TODO.md` (l'en-tête, la liste des
  pull requests, la table, la section PY retirée), ce fichier (en-tête, 1, 2.3,
  3.44, 4 et 7.44) et `process.md` (l'en-tête et §12) ; `TODO_AFTER.md` n'est
  pas changé. L'issue #179 est mise à jour.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow.
- L'issue #371 (« Restes de PY.12 ») est fermée avec un commentaire qui cite
  #375 à #378.
- Les branches : `todo-py12c-useless-casts-lib`,
  `todo-py12d-useless-casts-tests`, `todo-py12e-float-loops` et
  `todo-py12f-tests-float-loops` ne sont plus sur GitHub ; les locales de
  GAOL_V8 (celles de PY) sont gardées, la consigne du 15 novembre (« Je ne
  touche à rien ») n'étant pas levée pour elles.

### 7.45 Le 16 novembre au soir (après #379 : les registres)

- Les registres de la fin de la tâche PX, en un commit direct sur `dev`, depuis
  un clone `--shared` du scratchpad (GAOL_V9 est laissé tel quel : d'autres
  sessions s'en servent) : `TODO.md` (l'en-tête, la liste des pull requests, la
  table, la section PX retirée et son premier paragraphe, la relecture du 13
  novembre, déplacé dans PZ ; « PZ.1 à PZ.8 » devient « PZ.1 à PZ.10 » dans la
  table), ce fichier (en-tête, 1, 2.3, 3.45, 3.46, 4 et 7.45) et `process.md`
  (l'en-tête et §12, dont le titre du 16 novembre) ; `TODO_AFTER.md` n'est pas
  changé. L'issue #179 est mise à jour, #178 non.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow.
- La branche `todo-px3b-test-eq-rest` n'est plus sur GitHub (supprimée à la
  fusion). Le clone du scratchpad (ses branches `todo-px3b-test-eq-rest` et
  `registers-px3b`, les arbres de build) est supprimé à la fin de la session ;
  GAOL_V8 et GAOL_V9 ne sont pas touchés.

### 7.46 Le 16 novembre au soir (après #380 et #381 : les registres)

- Les registres de la tâche PZ, en un commit direct sur `dev`, depuis un clone
  `--shared` du scratchpad (GAOL_V9 est laissé tel quel) : `TODO.md` (l'en-tête,
  la liste des pull requests, la table, la section PZ retirée avec son premier
  paragraphe, la relecture du 13 novembre, déplacé ici en 3.47 ; PJ : la
  couverture, les mesures et le PDF à refaire à la version, la phrase de PJ.3
  sur `configure-clean`), `TODO_AFTER.md` (l'en-tête : `dev` est la base, la
  Release de `release.yml`, le 16 novembre et `9a2a88b`), ce fichier (en-tête,
  1, 2.3, 3.47, 4 et 7.46) et `process.md` (l'en-tête et §12). Les issues
  #178 et #179 sont mises à jour, #177 non.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow et n'annule donc pas
  la CI du commit de fusion `9a2a88b`.
- Les branches `manual-pz-review-fixes` et `synthese-pu-py` ne sont plus sur
  GitHub (supprimées à la fusion). Le clone du scratchpad (ses branches, les
  arbres de build, le PDF et les textes des pull requests) est supprimé à la fin
  de la session ; GAOL_V8 et GAOL_V9 ne sont pas touchés.

### 7.47 Le 17 novembre (la tâche PH vidée : les registres)

- Les registres de la demande du mainteneur (3.48), en un commit direct sur
  `dev`, depuis un clone `--shared` du scratchpad (GAOL_V9 est laissé tel
  quel) : `TODO.md` (la tâche PH réduite et le tableau), `TODO_AFTER.md` (2.6 et
  la date de l'en-tête), ce fichier (en-tête, sommaire, 1, 3.48 et 7.47) et
  `process.md` (l'en-tête, 2 et 12). Les issues #178 et #179 sont mises à jour,
  #177 non ; les 15 issues de 3.48 l'ont été avant, par l'API REST.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md` et `process.md`) : il ne lance aucun workflow.
- Le clone du scratchpad est supprimé à la fin de la session.

### 7.48 Le 17 novembre (la tâche PH sortie de `TODO.md`, PJ préparée)

- Les registres de la demande du mainteneur (3.49), en un commit direct sur
  `dev`, depuis un clone `--shared` du scratchpad : `TODO.md` (la tâche PH et sa
  ligne du tableau retirées, les pull requests #382 et #383 ouvertes, PJ : la
  préparation, la fusion dans `master`), `TODO_AFTER.md` (2.6), ce fichier
  (1, 3.49 et 7.48) et `process.md` (§12). #179 et #178 sont mises à jour, #177
  non. Les registres de #382 et de #383 se font après leur fusion.
- Ce commit ne change que des fichiers que les cinq workflows ignorent : il ne
  lance aucun workflow.

### 7.49 Le 17 novembre (après #382 et #383 : les registres)

- Les registres de #382 et de #383, en un commit direct sur `dev`, depuis un
  clone `--shared` du scratchpad (GAOL_V9, propre, est avancé de `2d3b47d` à
  `67f7073` par un fast-forward avant) : `TODO.md` (l'en-tête, les pull
  requests, PJ), `TODO_AFTER.md` (l'en-tête et 2.6), ce fichier (en-tête, 1,
  2.3, 3.49, 4 et 7.49) et `process.md` (l'en-tête et §12). Les issues #178 et
  #179 sont mises à jour, #177 non.
- Ce commit ne change que des fichiers que les cinq workflows ignorent : il ne
  lance aucun workflow et n'annule donc pas la CI du commit de fusion
  `67f7073`, qui tournait.
- Le clone du scratchpad est supprimé à la fin de la session.

### 7.50 Le 17 novembre (`configure-clean` supprimée : les registres)

- Les registres de 3.50, en un commit direct sur `dev`, depuis un clone
  `--shared` du scratchpad : `TODO.md` (l'en-tête de PJ, PJ.3 récrit pour la
  fusion de `dev` dans `master`, le point PJ.8), `TODO_AFTER.md` (l'en-tête et
  2.6), `process.md` (§1, §2, §10, §12 et §13 récrit, les listes de notes), ce
  fichier (en-tête, 1, 3.50 et 7.50) et le retrait de `.claude/CLAUDE.md`. Les
  issues #178 et #179 sont mises à jour, #177 non.
- Ce commit ne change que des fichiers que les cinq workflows ignorent
  (`TODO*.md`, `process.md` et `.claude/`) : il ne lance aucun workflow.
- La pull request #384 (`remove-claude-instructions`, un commit sur `master`)
est
  ouverte, le mainteneur la fusionne.

### 7.51 Le 17 novembre (après #385 : les registres)

- Les registres de #385, en un commit direct sur `dev`, depuis un clone
  `--shared` du scratchpad (GAOL_V9, propre, est avancé par un fast-forward
  avant) : `TODO.md` (l'en-tête, les pull requests, la couverture de PJ), ce
  fichier (en-tête, 1, 2.3, 3.51 et 7.51) et `process.md` (l'en-tête et §12).
  Les issues #178 et #179 sont mises à jour, #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent. La branche
  `remove-expr-visitor` n'est plus sur GitHub (supprimée à la fusion).

### 7.52 Le 17 novembre (après #386 : les registres)

- Les registres de #386, en un commit direct sur `dev`, depuis un clone du
  scratchpad (GAOL_V9, propre, avancé par un fast-forward après) : `TODO.md`
  (l'en-tête, les pull requests, la couverture de PJ), ce fichier (en-tête, 1,
  2.3, 3.52 et 7.52) et `process.md` (l'en-tête, §11 et §12). Les issues #178 et
  #179 sont mises à jour (#178 : rien de changé dans `TODO_AFTER.md`), #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent. La branche
  `internal-expressions` n'est plus sur GitHub (supprimée à la fusion) ; la
  branche locale que le clone du scratchpad a créée dans GAOL_V9 par un push
  vers son `origin` est supprimée.
- Pièges : le clone du scratchpad a pour `origin` le dépôt local GAOL_V9, pas
  GitHub : un `git push -u origin <branche>` y crée une branche locale dans
  l'arbre partagé (supprimée aussitôt), et il faut pousser vers GitHub par `git
  -c credential.helper= -c credential.helper='!gh auth git-credential' push
  https://github.com/Jordan08/GAOL.git <branche>`. Un relecteur (opus) a coûté
  173 000 jetons malgré un plafond de 60 000 écrit dans son prompt
  (`feedback-gaol-agent-token-budget`, troisième fois) : prévoir le total avant
  de le lancer. Le conteneur armhf de la CI n'a pas démarré (`exec format
  error`) : un `rerun-failed-jobs` par l'API REST relance ce seul job.

### 7.53 Le 17 novembre (après #386 : le manuel et la couverture)

Six commits directs sur `dev`, d'une autre session, demandés par le mainteneur
(« Refais le rapport de couverture sur cet ordinateur, sur MACarm5 et sur
Boulot6. Travaille directement dans dev sans PR » et les demandes qui suivent) ;
leurs registres n'étaient pas faits :

- `c46a6a2` : le chapitre 14 du manuel ne cite plus `gaol_expr_visitor.h`, que
  #385 a retiré (le PDF n'a pas été refait : voir #387).
- `7436ff5` : le rapport de couverture de `coverage/` (`README.md` et
  `coverage.html`) à `608af36` sur l'ordinateur à i7-1185G7 (GCC 15.2, gcovr
  7.2, Debug, les exemples, 70 tests) : 96,9 % des 6 388 lignes de `gaol/`. Les
  deux autres machines, mesurées de la même façon, donnent 96,9 % des 6 387
  lignes (Xeon E3-1220 v6, AVX2 et FMA, sans AVX-512) et 95,9 % des 6 789 lignes
  (Apple M2, Apple clang 21, NEON ; clang compte plus de lignes que GCC).
- `058bf9f` : un seul rapport pour les intervalles SSE2, NEON et FPU, trois
  exécutions réunies par `gcovr --add-tracefile` (NEON : les trois fichiers
  `gaol_interval_neon*.h` du Mac seuls) : 97,5 % des 7 293 lignes ;
  `coverage/coverage_summary.py` gagne `--run` et une section « The intervals of
  each processor family ».
- `c1110ef` et `e48c106` : `tests/misc.cpp` essaie les trois fonctions de
  `gaol_interval_sse_impl.h` que rien n'exécutait (le `operator new` et le
  `operator delete` de placement de la classe, et l'affichage d'un registre
  `__m128d`), avec leurs dents vérifiées par trois mutations ; `doc/tests.md` ;
  le rapport passe à 97,7 % des 7 293 lignes.
- `5d07c3a` : l'exécution avec `-DGAOL_PRESERVE_ROUNDING=ON` (le chemin AVX-512
  de l'i7) est réunie aux trois autres : 97,5 % des 7 822 lignes de `gaol/`
  (192 non exécutées), `gaol_interval_avx512_impl.h` à 93,2 % (les 20 lignes
  non exécutées : `div_unguarded()` pour un diviseur sans zéro, que
  `div_bounds()` n'envoie jamais là, et une ligne de `sqrt_unguarded()`).
- Pièges, écrits dans les notes de cette session : gcovr 8.x écrit une entrée
  par fonction et par ligne dans `coverage.json`, et `coverage_summary.py` les
  compte comme des lignes (94,9 % de 7 356 au lieu de 96,9 % de 6 387) : le
  rapport se fait avec gcovr 7.2 ; la couverture d'une ligne de
  `gaol_parser.cpp` dépend d'une locale turque installée sur la machine.
- Le tableau 14.8 du manuel et son PDF gardent les chiffres de #383 (95,5 % de
  6 503 lignes) : à refaire à la version (`TODO.md` PJ).

### 7.54 Le 17 novembre (après #387 : les registres)

- Les registres de #387 et de ces commits directs, en un commit direct sur
  `dev`, depuis un clone du scratchpad (l'arbre GAOL_V9 était sur `master`, que
  quelqu'un y avait extrait) : `TODO.md` (l'en-tête, les pull requests, le
  tableau et PJ sans PJ.8, la couverture de PJ, l'essai de la fusion de `dev`
  dans `master`), ce fichier (en-tête, 1, 2.3, 3.53, 7.53 et 7.54) et
  `process.md` (l'en-tête, §11, §12 et §13). `TODO_AFTER.md` n'a que les
  changements de #387. Les issues #178 et #179 sont mises à jour : #178 parce
  que #387 a changé `TODO_AFTER.md`, #177 non.
- Le dernier essai de la fusion de `dev` dans `master` (`git merge-tree`, `dev`
  à `8a308a7`) : sans conflit, l'arbre est celui de `dev` (`3755177`), #384
  étant fusionnée dans `master` le 17 novembre à 9 h 42 UTC.
- Ce commit ne change que des fichiers que les workflows ignorent
  (`paths-ignore`). Les branches de #387 (`todo-pj8-configure-clean-traces`) et
  de #384, #385 et #386 ne sont plus sur GitHub (supprimées à la fusion), et
  `dev` et `master` en sont les seules.

### 7.55 Le 17 novembre (après #388 : les registres)

- Les registres de #388, en un commit direct sur `dev`, depuis le clone du
  scratchpad : `TODO.md` (l'en-tête, les pull requests, PJ : la couverture, la
  CI et la préparation de la version), ce fichier (en-tête, 1, 2.3, 3.54 et
  7.55) et `process.md` (l'en-tête, §12 et §13). L'issue #179 est mise à jour ;
  #178 non (`TODO_AFTER.md` n'a pas changé), #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent
  (`paths-ignore`) : il n'annule pas la CI du commit de fusion de #388, qui
  tournait. La branche de #388 (`manual-pj3-coverage`) n'est plus sur GitHub
  (supprimée à la fusion) ; `dev` et `master` en sont les seules.

### 7.56 Le 17 novembre (après les réponses sur la version : les registres)

- Les registres de ces réponses, sans pull request (*décidé le 8 novembre*), en
  un commit direct sur `dev`, depuis le clone du scratchpad : `TODO.md` (le
  tableau, PJ : PJ.4 sortie, le message de l'étiquette, la licence, la CI),
  `TODO_AFTER.md` (1.7, 1.8, 2.6 et l'en-tête), ce fichier (3.55 et 7.56) et
  `process.md` (§12). Les issues #178 et #179 sont mises à jour, #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent
  (`paths-ignore`) : il n'annule pas la CI du commit de fusion de #388.

### 7.57 Le 17 novembre (après #390 : les registres)

- Les registres de #390, en un commit direct sur `dev`, depuis le clone du
  scratchpad : `TODO.md` (l'en-tête, les pull requests, le tableau et PJ),
  ce fichier (en-tête, 1, 2.3, 3.56 et 7.57) et `process.md` (§1, l'en-tête, §12
  et §13). L'issue #179 est mise à jour ; #178 non (`TODO_AFTER.md` n'a pas
  changé), #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent
  (`paths-ignore`) : il n'annule pas la CI du commit de fusion de #390 sur
  `master`. Il est ensuite dans `master` par la pull request #391, avant
  l'étiquette (3.56).

### 7.58 Le 18 novembre (PJ faite : les registres dans #391)

- Les registres de la demande du mainteneur (3.57), en un commit direct sur
  `dev`, depuis le clone du scratchpad, poussé alors que #391 était ouverte : sa
  tête étant `dev`, il y entre et passe dans `master` à la fusion. `TODO.md`
  (l'en-tête, le tableau vide, la tâche PJ et son point 34 coupés),
  `TODO_AFTER.md` (l'en-tête, 1.6, 1.7), ce fichier (l'en-tête, 1, 2.3, 3.56,
  3.57, 4, 5 et 7.58) et `process.md` (§1, l'en-tête, §12 et §13). Les issues
  #179 et
  #178 sont mises à jour après l'étiquette, #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent sur un push
  (`paths-ignore`) : aucun workflow ne tourne sur `dev` ; la pull request #391
  relance ses cinq workflows, dont la CI verte précède l'étiquette (3.57).

### 7.59 Le 18 novembre (après #392 : les registres)

- Les registres de #392, en un commit direct sur `dev` : `TODO.md` (l'en-tête et
  les pull requests), ce fichier (en-tête de la section 1, 1, 2.3, 3.57, 3.58 et
  7.59) et `process.md` (l'en-tête, §12 et §13). `TODO_AFTER.md` n'a pas changé.
  Les issues #179 et #178 ne sont pas mises à jour : elles ne le sont qu'après
  l'étiquette (3.57) ; #177 non.
- Ce commit ne change que des fichiers que les workflows ignorent sur un push
  (`paths-ignore`) : aucun workflow ne tourne sur `dev` ; la pull request #391,
  dont `dev` est la tête, relance ses workflows (3.57).

### 7.60 Le 19 novembre (après #393 : les registres)

- Les registres de #393, en un commit direct sur `dev` (la demande du mainteneur,
  3.59) : `TODO.md` (l'en-tête et les pull requests), `TODO_AFTER.md` (l'en-tête,
  le point 3.5, la question ouverte de #205, et le nouveau point 5.20), ce fichier
  (l'en-tête de la section 1, 1, 2.3, 3.58, 3.59 et 7.60) et `process.md`
  (l'en-tête et §12). Les issues #179 et #178 ne sont pas mises à jour : elles ne
  le sont qu'après l'étiquette (3.57) ; #177 non. #205 est une pull request
  fusionnée le 27 octobre : il n'y a rien à fermer, la question est close dans
  `TODO_AFTER.md` seulement.
- Ce commit ne change que des fichiers que les workflows ignorent sur un push
  (`paths-ignore`) : aucun workflow ne tourne sur `dev` pour lui ; la CI de `push`
  du commit de fusion de #393 (`53db490`) continue.

### 7.61 Le 19 novembre (après #396 : le PDF et les registres)

- Le mainteneur écrit « attention pour une PR vers master, il faut que les
  registres soient à jour dans la PR, ainsi que le manuel, et tout le reste.
  Vérifie », puis « je viens de faire un merge » (#396, 11 h 25 UTC). La
  vérification de la tête de #391 (`a30f7dd`) : le code, les tests, la
  documentation (`doc/`, `ChangeLog`, `README.md`) disent #392 et #393 sans
  reste (aucun « non testé » pour ARM, aucun refus de mingw-w64 x64 ni de
  Cygwin) ; les registres disaient #396 ouverte ; le PDF du manuel (389 pages,
  du 17 novembre) ne portait pas #396 ; la couverture n'est pas refaite (7.62).
- **Le PDF** : `manual/Manual_GAOLv5.pdf` refait par la cible du projet
  (`cmake -S . -B <build> -DWITH_DOC=ON`, `cmake --build <build> --target pdf`) :
  395 pages (389 avant), aucune erreur, aucune référence indéfinie ; l'édition
  garde sa date du 12 novembre (*décidé le 12 novembre*).
- Les registres de ce commit : `TODO.md` (l'en-tête, #396), ce fichier (l'état de
  `dev`, 2.3, 3.57, 3.59 et cette section) et `process.md` (l'en-tête, §12 et §13).
  La description de #391 est récrite (#393 et #396 y sont).

### 7.62 Le 19 novembre (la couverture refaite, #391)

- Le mainteneur écrit « refais la couverture maintenant dans la PR #391 » et
  demande d'y inclure NEON et AVX-512, avec les sessions Boulot6 et MACarm5. Il
  fait aussi, le 19 novembre à 11 h 57 UTC, une fusion de `master` dans `dev`
  (`0173d0a`) et demande de vérifier qu'elle est sans erreur : l'arbre est celui
  de `fd1194f` (`daa77b1`), `master` n'a aucun commit que `dev` n'a pas, le commit
  de fusion de #390 (`313ef2d`) entre dans l'ascendance de `dev`, la pull request
  #391 reste fusionnable (53 commits, 72 fichiers) ; aucune erreur. Son push a
  annulé la CI de `fd1194f` et lancé celle de `0173d0a`.
- **Les runs** (copie privée des sources à `0173d0a`, Debug, `-DWITH_TESTS=ON
  -DWITH_EXAMPLES=ON -DGAOL_COVERAGE=ON -DGAOL_NUMBERS_TIMEOUT=3600`, gcovr 7.2,
  4 cœurs) : SSE sur le i7-1185G7 (GCC 15.2, 75 tests passés, 641 s : 97,1 % de
  6 643 lignes), FPU (`-DGAOL_SIMD=OFF`, 72 tests, 792 s : 97,6 % de 6 347) et
  AVX-512 (`-DGAOL_PRESERVE_ROUNDING=ON`, 75 tests, 813 s : 97,2 % de 6 928), aucun
  échec, `intervalf` et `interval2f` sautés. **NEON** : MACarm5 (Apple M2, Apple
  clang 21, `llvm-cov gcov`, gcovr 7.2, sur secteur) à `fd1194f`, 62 tests dont 60
  passés et 2 sautés, 45 s ; sa découpe des trois fichiers `gaol_interval_neon*.h`
  est identique octet pour octet à celle du 17 novembre (sha256 `1f608cb4…`,
  `sha256(zlib)` `c737a9fd…`, les huit hash de blocs), les fichiers n'ayant pas
  changé depuis `608af36` : 118/118, 222/222 et 124/125 lignes (la 413, la borne
  NaN de `upward_access::inverse()`, jamais exécutée). Le Mac était à 6 % de
  batterie à la première demande : il a attendu que le mainteneur le branche.
- **Boulot6** (Xeon E3-1220 v6, GCC 13.3, gcovr 7.2, sans AVX-512) a recoupé SSE et
  FPU à `fd1194f` : SSE 97,1 % de 6 642 lignes (75 tests, 407 s), FPU 97,6 % de
  6 346 (72 tests, 405 s), les trois fichiers FPU à 100 %, `gaol_parser.cpp:54`
  non couverte faute de locale turque (le i7 a `tr_TR`) ; à une ligne près des
  runs du i7, GCC 13 et GCC 15 ne comptant pas les mêmes lignes. Son JSON n'est pas
  fusionné.
- **Le report fusionné** (`gcovr --add-tracefile` des quatre) : 97,6 % de 8 077
  lignes de `gaol/` (7 881 couvertes, 196 non couvertes), contre 97,5 % de 7 822 ;
  les branches 70,6 % (70,1 %) ; CORE-MATH 6 741 sur 8 172, 82,5 % ; 26 fichiers
  sur 44 à 100 % ; `gaol_fma.h` 228 lignes à 98,2 %, `gaol_round.h` 23 à 100 % ;
  les trois fichiers les moins couverts sont les mêmes (`gaol_expr_eval.h` 88,2 %,
  `gaol_interval_avx512_impl.h` 93,2 %, `gaol_expression.cpp` 94,5 %).
  `coverage/README.md`, `coverage/coverage.html`, le tableau 14.8 et le paragraphe
  du chapitre 14 du manuel (`14_tests_ci.tex`), le PDF (395 pages, refait) et la
  phrase de `doc/differences.md` sont mis à jour dans le même commit.
- Le piège : la cible `coverage` écrit `coverage.json` dans le dossier de build,
  non dans `coverage/` de l'arbre des sources.

### 7.63 Le 19 novembre (les paquets avec FMA : #397)

- Les commits de #397 sur la branche `release-fma-packages`, à partir de
  `a3428f2` (rebasée sur `master` avant tout push) : `release.yml` (la ligne de
  configuration du `.deb` et du `.exe` sans `-DGAOL_FMA=OFF`, un champ `fma` par
  paquet et l'étape qui lit « Fused multiply-add flags » du journal, le champ
  `minos` du `.pkg` et l'étape de `otool -l`, l'en-tête), `ChangeLog`,
  `doc/building.md`, puis les registres : `TODO.md` (l'en-tête, #391 et #397,
  les tâches restantes), `TODO_AFTER.md` (l'en-tête, 1.6, 1.7, le point 5.21), ce
  fichier (l'en-tête, 1, 2.3, 3.57, 3.60 et 7.63) et `process.md` (l'en-tête,
  §1, §12 et §13).
- Vérifié avant le push : `actionlint` ne dit que l'étiquette `ubuntu-26.04`,
  inconnue de sa liste comme avant ; l'étape de FMA essayée contre deux journaux
  de configure locaux, avec FMA (elle passe) et avec `-DGAOL_FMA=OFF` (elle
  échoue) ; la commande `otool` par MACarm5 sur un build du CMake de `master`
  avec la cible 15.0 (une ligne, « 54 15.0 »). Pas vérifié : l'étape de FMA sur
  Visual C++ (c'est la CI de la pull request qui la lit sur le runner), et
  l'exécution du `.pkg` sur macOS 15.
- Le manuel n'est pas changé : il décrit les options des paquets en général
  (`-DGAOL_FMA=OFF` pour un paquet pour tout processeur), non ceux de la Release
  ; le PDF, la couverture et les temps ne sont pas refaits. Les issues #179 et
  #178 sont mises à jour après l'étiquette.
- Après la CI de la pull request (tout vert, 65 contrôles) : les étapes ont
  tourné sur les runners (le `.deb` « -mfma », le `.exe` « /arch:AVX2 », le
  `.pkg` « minos 15.0 »), et la comparaison des `.deb` de #391 et de #397 montre
  un `libgaol.a` identique (3.60) : les textes qui disaient AMD Piledriver pour
  le `.deb` sont corrigés par #398 (7.64).

### 7.64 Le 19 novembre (les textes du `.deb` : #398)

- Les commits de #398 sur la branche `release-fma-texts`, à partir de `f4b691d`
  (la fusion de #397) : la correction des textes (cherry-pick de `5952951`, les
  cinq fichiers de 3.60) et les registres : `TODO.md` (l'en-tête, #397 et #398,
  les tâches restantes), ce fichier (l'en-tête, 1, 2.3, 3.57, 3.60, 7.63 et
  7.64) et `process.md` (l'en-tête, §1, §12 et §13). Les issues #179 et #178
  sont mises à jour après l'étiquette.

### 7.65 Le 20 novembre (la relecture : #399)

- La branche `release-review-fixes`, à partir de `e733f87`, dans un clone à part
  et temporaire, puis dans `GAOL_V9` : les commits du code des builds et des tests,
  des textes, du PDF du manuel et des registres (`TODO.md` : l'en-tête, #398 et
  #399, les tâches restantes et VA à VI ; `TODO_AFTER.md` : l'en-tête, 2.6, 6, 7
  ; ce fichier : l'en-tête, 1, 2.3, 3.50, 3.57, 3.60, 3.61 et 7.65 ;
  `process.md` : l'en-tête, §1, §12 et §13), et les corrections des registres de
  la relecture (R2 à R130 de ces fichiers).
- Vérifié avant le push : un build complet avec les tests et les exemples
  (CMake, Release, 4 cœurs), tous les tests passés ;
  `tests/automatic_configuration.cmake` passe, et échoue contre le
  `CMakeLists.txt` d'avant ; les installations de CMake, d'autotools (avec la
  désinstallation) et de meson mettent les deux licences dans `share/doc/gaol` ;
  `refused_options.sh` avec `GAOL_SSE2_UNALIGNED_STORAGE` ; `actionlint` (seules
  les étiquettes de runner qu'il ne connaît pas). Le piège : `autoreconf` lance
  autoheader, qui écrase `gaol/gaol_configuration.h.in`, écrit à la main ; il
  est restauré de sa copie `~`. Régénérer `configure` et les `Makefile.in` avec
  `aclocal -I m4`, `autoconf` et `automake`, jamais `autoreconf`.
- Deux corrections du test `automatic_configuration` après la CI de #399 : le
  GCC du runner `ubuntu-26.04` donne FMA sans drapeau (x86-64-v3), et
  l'avertissement de `-DGAOL_FMA=OFF` y est attendu, ce que le test lit dans
  `__FMA__` du préprocesseur ; les vérifications de CMake 3.14 ne comptent pas
  l'avertissement « command-line option ... is valid for C/ObjC but not for
  C++ » (leur motif lit « command line option »), passent, et GAOL garde ses
  drapeaux : le test l'accepte en lisant le cache (chaque vérification à 1).
  Vérifié avec CMake 3.14.4 et 4.2.3, et contre un `CMakeLists.txt` qui laisse
  tomber les drapeaux sans rien dire (C++ et C) : le test échoue.
- Le `README.md` simplifié par le mainteneur : le démarrage rapide avec `make`,
  `make test` et `make install` dans `build/`, et le premier programme avec
  `interval(0.4, 0.6)` (il affiche `[0.16, 0.36]` et
  `[0.2399999999999999, 0.25]`, vérifié) ; la phrase sur `cmake --install` et
  `ctest --test-dir` remplacée par les commandes des autres générateurs, et
  `gaol::cleanup()` gardé à la fin du programme, que le `README` demande.
- La relecture recopiée dans `TODO.md`, sur la demande du mainteneur (« fais en
  sorte que tous les détails soient dans TODO.md » ; le dossier de la relecture
  est temporaire) : l'annexe 1 donne les 24 constats qui restent, en entier
  (constat, conséquence, correction proposée, preuve, ce que la session a vu en
  l'exécutant, l'avis de chaque sceptique), avec la ligne de `e733f87` et celle
  de l'arbre de #399 ; l'annexe 2, ce que chacun des 17 relecteurs a lu.
  `TODO.md` passe de 36 à 188 Ko, sous la limite de 262 144 octets du corps
  d'une issue (#179). Les sorties de R12, R17, R32, R34 et R94 sont relancées
  le 20 novembre pour être recopiées.

### 7.66 Le 23 novembre (les registres de 5.0.1)

- La branche `ccr-d1f3c85b-cy4e5l`, à partir de `dc16487` : `ChangeLog`
  (l'entrée de 5.0.1), `doc/differences.md` (`pow(I, J)` comme enveloppe de h,
  `pow_rel` et `pow_exponent_rel` réciproques de `gaol::pow`,
  `pow_standard_rel`), `TODO.md`
  (l'en-tête, les tâches restantes, la tâche VJ), ce fichier (l'en-tête, 1, 2.3,
  3.62 et 7.66) et `process.md` (l'en-tête et §13). Les valeurs que ces textes
  donnent pour `pow`, `pow_rel`, `pow_exponent_rel`, `powRev1` et `powRev2` sont
  exécutées sur le `libgaol.a` de cet arbre ; les durées sont celles de la
  mesure ad hoc de #401.
- Pas faits : le PDF du manuel (`pdflatex` n'est pas installé), les issues #177
  à #179 (après la fusion), `doc/compare/special_cases.md` (VJ.3).

### 7.67 Le 24 novembre (#404 : les registres)

- Directement sur `dev`, après la fusion de #404 (`eeb1f1c`) : `TODO.md`
  (l'en-tête, VD.9), ce fichier (l'en-tête, 1, 2.3 pour #403 et #404, 3.63, 7.67
  et 8.1), `process.md` (l'en-tête et §12) et l'issue #179 (le texte joint de
  `TODO.md`, que #403 n'avait pas mis à jour) ; `TODO_AFTER.md` ne change pas.
- Pas fait : le PDF du manuel, que la pull request du manuel refera (les sources
  de `02_installation.tex` et `14_tests_ci.tex` changent avec #404).

### 7.68 Le 24 novembre (la version 5.0.2 : #405)

- La branche `release-5.0.2`, à partir de `13f2705` : `VERSION.txt` et
  `configure`, `ChangeLog`, `doc/differences.md`, le chapitre 15 du manuel et
  son PDF, et les registres : ce fichier (l'en-tête, 1, 2.3, 3.64 et 7.68),
  `TODO.md` (l'en-tête) et `process.md` (l'en-tête, §12 et §13.7).
- La CI de `dev` à `eeb1f1c` (la fusion de #404) tournait quand #405 s'est
  ouverte ; celle de #405 porte sur l'arbre de la version.

### 7.69 Le 24 novembre (la publication de 5.0.2 : l'étiquette et la Release)

- Après la fusion de #405 (`c4438d9`) et la CI de `master` au vert, la session
  pose l'étiquette annotée `v5.0.2` (« GAOL 5.0.2: builds with GCC 9.3 and 10.2
  for aarch64 (#404) », l'objet `07184ee`) et la pousse par SSH depuis GAOL_V8 ;
  `release.yml` (run 45370113656) : « The tag, of master and of VERSION.txt »,
  le `.deb` (Ubuntu 26.04 x86_64 GCC), le `.pkg` (macOS 26 arm64 AppleClang) et
  le `.exe` (Windows Server 2025, Visual C++ 2026 x64 `/MD`), puis la Release, à
  10 h 02 UTC. Les notes de la Release sont celles que GitHub engendre.
- La session prévient la session de Codac (codac-c2) : le job « Debian Bullseye
  arm64 » de codac-team/codac#475 peut se relancer sur ce `master`.
- La branche `master-into-dev-5.0.2`, à partir de `c4438d9` : ce fichier
  (l'en-tête, 1, 2.3 et 7.69) et `process.md` (l'en-tête et §12) ; #406, vers
  `dev`. La branche de #405 (`release-5.0.2`) est supprimée sur GitHub à sa
  fusion.

### 7.70 Le 27 novembre (la tâche VA : les registres)

- Directement sur `dev`, après la fusion de #413 (`f684b1a`) : `TODO.md`
  (l'en-tête, les tâches restantes, VA retirée, R12 et R17 retirés de l'annexe
  1, VF.6, VJ.1 et VJ.4), ce fichier (l'en-tête, 1, 2.3, 3.65, 4, 7.70 et 8.1),
  `process.md` (l'en-tête et §12) et l'issue #179 ; `TODO_AFTER.md` ne change
  pas. Les cinq écarts relevés le 26 novembre sont corrigés (3.65), avec trois
  phrases de ce fichier qui disaient qu'il ne restait aucune tâche ou dataient
  l'état du 20 novembre (l'en-tête, « Comment lire ce fichier » et le sommaire).
- La CI de `dev` à `f684b1a` attendait ses runners au moment des registres ;
  celle de `f89e6e1` (la fusion de #412) est annulée par le push de #413.
- Pas fait : la pull request de synthèse de VA (`doc/differences.md`, le
  `ChangeLog`, le PDF du manuel).

### 7.71 Le 28 novembre (VG et l'index du manuel : les registres)

- Directement sur `dev`, après la fusion de #415 (`76ccb63`) : `TODO.md`
  (l'en-tête, les tâches restantes, VG retirée, VF.7 et VF.8), ce fichier
  (l'en-tête, 1, 2.3, 3.61, 3.66, 4, 7.71 et 8.1), `process.md` (l'en-tête et
  §12) et l'issue #179 ; `TODO_AFTER.md` ne change pas. Les registres de #408 à
  #411 (VB) et de #416 et suivantes (VC) sont à leurs sessions.
- La CI de `4864869` (la fusion de #414) est annulée par le push de #415 ; celle
  de `89988a01`, le dernier commit de #414, et celle de `dev` attendaient leurs
  runners au moment des registres (le workflow Manual de `89988a01` au vert).
- Pas fait : la pull request de synthèse de VA, avec ce qu'elle prend de VG
  (`TODO.md`, « Les tâches restantes »).

### 7.72 Le 28 novembre (la tâche VB : les registres)

- Directement sur `dev`, après la fusion de #421 (`348cda4`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VB retirée, VK.7,
  R32, R34, R108 et R6 retirés de l'annexe 1), ce fichier (l'en-tête, 1, 2.3,
  3.67, 4, 7.72 et 8.1), `TODO_AFTER.md` (3.13), `process.md` (l'en-tête et §12)
  et les issues #179 et #178. Les registres de #416 à #421 (VC) sont à leur
  session.
- Les CI de `dev` à `ff35393`, `4a2c8fb`, `c9e8c19` et `a47a146` sont annulées
  chacune par la fusion suivante ; celle de `348cda4` attendait ses runners au
  moment des registres.
- Une phrase de la description de #410 est corrigée après la fusion : elle
  comptait quatre fichiers sur six comme ceux du constat, qui n'en a que trois
  (`.github/corelocks/x` et les deux `x/x.loTAGS*`).
- Pas fait : la pull request de synthèse de VB (`doc/differences.md`, le
  `ChangeLog`, le PDF du manuel), ni celle de VA.

### 7.73 Le 28 novembre (la tâche VC : les registres)

- Directement sur `dev`, après les registres de VB (`f235ce9`), depuis un clone
  du scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VC retirée, VF.9,
  R66, R67, R20, R68, R69 et R71 retirés de l'annexe 1), ce fichier (l'en-tête,
  1, 2.3, 3.68, 4, 7.73 et 8.1), `process.md` (l'en-tête et §12) et l'issue
  #179 ; `TODO_AFTER.md` ne change pas.
- La CI de `dev` à `348cda4` est au vert (cinq workflows, 60 jobs, à 21 h 38
  UTC) ; elle a lancé MinGW 14.2.0 x86, que la CI de #421 n'avait pas pu
  (2.3) : 48 tests sur 48. Celles des fusions de #416 à #420 sont annulées
  chacune par la suivante.
- En local, l'arbre de `dev` après ces fusions (GCC 15.2, CMake SSE2, `-Wall
  -Wextra -Wshadow=local -Werror`, exemples compris) : 75 tests sur 75, dont
  `intervalf` et `interval2f` « Skipped » par construction, et
  `hull_values.py --check` passe ; rien d'autre n'y a été relancé.
- Pas fait : les pull requests de synthèse de VA, de VB et de VC.

### 7.74 Le 28 novembre (les réponses après VC : les registres)

- Directement sur `dev` : la fusion de `master` (`339555a`, #407, seul `AUTHORS`
  change), puis les registres : `TODO.md` (l'en-tête, les synthèses, VF.9
  retirée), ce fichier (l'en-tête, 1, 2.3, 3.68, 3.69, 7.73,
  7.74), `process.md` (l'en-tête et §12) et l'issue #179.
- La CI de `339555a` attendait ses runners au moment des registres.
- Pas fait : la pull request de synthèse de VA, de VB et de VC.

### 7.75 Le 28 novembre (la synthèse de VA, VB et VC : les registres)

- Directement sur `dev`, après la fusion de #422 (`06216ba`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, la synthèse faite, VF.9), ce fichier
  (l'en-tête, 1, 2.3 dont l'erreur sur `misc` de #420, 3.69, 4, 7.75 et 8.1),
  `process.md` (l'en-tête et §12) et l'issue #179 ; la description de #420 est
  corrigée sur GitHub.
- La CI de `339555a` (la fusion de `master`) est annulée par la fusion de #422 ;
  celle de `06216ba` attendait ses runners au moment des registres, et #422 a
  été fusionnée avec 61 contrôles en attente.

### 7.76 Le 29 novembre (la tâche VD : les registres)

- Directement sur `dev`, après la fusion de #434 (`a290939`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VD retirée, VF.10 et
  VF.11, R52 à R59 retirés de l'annexe 1), ce fichier (l'en-tête, 1, 2.3, 3.70,
  4, 7.76 et 8.1), `process.md` (l'en-tête, §5, §10, §12 et §13) et l'issue
  #179 ; `TODO_AFTER.md` ne change pas. #435 et #436 (VE) n'y sont que citées :
  leurs registres sont à leur session.
- La CI de `06216ba` (la fusion de #422) est au vert, six workflows. Celle de
  `a290939` attendait ses runners au moment des registres ; celles des fusions
  d'avant sont annulées chacune par la suivante (sauf `manual.yml`, fini au vert
  à trois d'entre elles), et les neuf branches ne sont donc réunies, avec #435
  et #436, que dans cette CI.
- En local, l'arbre de `a290939` : `Makefile.in` est celui qu'écrit automake
  1.18.1, les deux fichiers nouveaux sont dans `EXTRA_DIST`,
  `test-coverage-summary.py`, `test_compare.py` et `test-performance-tools.py`
  passent, `shellcheck` ne dit rien des deux scripts changés ; aucun build n'y a
  été relancé.
- Pas fait : la pull request de synthèse de VD.

### 7.77 Le 29 novembre (les articles 1.7 et 1.8 de `TODO_AFTER.md` : les renvois)

- Le mainteneur retire les articles 1.7 (l'annonce à Frédéric Goualard, #389) et
  1.8 (la licence des cas d'IBEX et de Codac, #281) de `TODO_AFTER.md` par un
  commit direct sur `dev` (`e6b58d1`, « remove old tasks from TODO_AFTER.md »,
  fusionné par `a2bbf77` avec les registres de VD, `255e08c`). Leur texte se lit
  par `git show a290939:TODO_AFTER.md`.
- La session corrige, sur sa demande, ce qui y renvoyait : `TODO.md` (ce qui
  vient après la version), `TODO_AFTER.md` (l'en-tête et 2.6), ce fichier (1,
  dont #389, fermée le 23 novembre, que la liste des issues ouvertes donnait
  encore, 3.55, 3.57, 4 et 5) et `process.md` (§12), et met à jour les issues
  #178 et #179. Les listes des fichiers changés à une date (7.56 et d'autres)
  restent.
- La licence des cas d'IBEX et de Codac n'est pas décrite ici comme réglée :
  l'en-tête de `tests/test_ibex_codac.cpp` et la section « Licences » de
  `README.md` ne changent pas.

### 7.78 Le 29 novembre (la synthèse de VD : les registres)

- Directement sur `dev`, après la fusion de #437 (`b820c6e`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, la synthèse faite, VF.12), ce fichier
  (l'en-tête, 1, 2.3, 3.70, 4, 7.78 et 8.1), `process.md` (l'en-tête et §12) et
  l'issue #179 ; `TODO_AFTER.md` ne change pas.
- La CI de `a290939`, la première à réunir les neuf branches de VD, n'a pas
  d'échec, mais la fusion de #437 en annule une partie : Linux, conteneurs,
  Windows et le manuel sont au vert, 16 des 17 jobs des builds autotools et
  meson et 4 des 8 de macOS aussi ; les autres, dont les sanitizers de macOS 26
  arm64 (#429), sont annulés. Celle de `b820c6e` tournait au moment des
  registres.

### 7.79 Le 29 novembre (la tâche VE : les registres)

- Directement sur `dev`, après la fusion de #433 (`eb74b32`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VE retirée, R94, R95
  et R102 retirés de l'annexe 1), ce fichier (l'en-tête, 1, 2.3, 3.71, 4, 7.79
  et 8.1), `process.md` (l'en-tête et §12) et l'issue #179 ; `TODO_AFTER.md` ne
  change pas.
- La CI de `eb74b32` tournait au moment des registres ; celles des fusions de
  #431 et de #432 sont annulées chacune par la suivante, sauf `manual.yml`, au
  vert à `011d757`. La réunion des trois branches avec `dev` à `1bdc2b0` (#436)
  est validée en local : CMake en `-Wall -Wextra -Werror` (SSE2, FPU, Clang 18,
  préservé, AVX-512 sans préservation), autotools et meson, avec les 16
  exemples.
- Pas fait : la pull request de synthèse de VE, après #438 et #439.

### 7.80 Le 29 novembre (les suites de VE : les registres)

- Directement sur `dev`, après la fusion de #439 (`287dd9a`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VF.13), ce fichier
  (l'en-tête, 1, 2.3, dont la CI de #432, 3.71, 4, 7.80 et 8.1), `process.md`
  (l'en-tête et §12) et l'issue #179 ; `TODO_AFTER.md` ne change pas.
- La CI de `eb74b32`, la première à réunir VE.1, VE.2 et VE.3, est au vert (cinq
  workflows, 62 contrôles). Celle de `360ec47` est annulée par la fusion de
  #439 ; celle de `287dd9a`, la première à réunir #438 et #439, tournait au
  moment des registres. Son arbre est celui de la réunion des deux têtes, où
  autoconf régénère `configure` à l'identique.
- Pas fait : la pull request de synthèse de VE.

### 7.81 Le 29 novembre (la synthèse de VE : les registres)

- Directement sur `dev`, après la fusion de #442 (`82c3434`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, la synthèse faite, VF.14), ce fichier
  (l'en-tête, 1, 2.3, 3.71, 4, 7.81 et 8.1), `process.md` (l'en-tête et §12) et
  l'issue #179 ; `TODO_AFTER.md` ne change pas. #440, #441 et #443 n'y sont que
  citées : leur session en fait les registres.
- La CI de `287dd9a`, la première à réunir #438 et #439, est au vert (six
  workflows). Celles de la tête de #442 et de `82c3434` tournaient au moment des
  registres.

### 7.82 Le 29 novembre (VF.10, VF.11 et VF.12 : les registres)

- Directement sur `dev`, après la fusion de #443 (`4265451`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VF.10 à VF.12
  retirés, VF.15), ce fichier (l'en-tête, 1, 2.3, dont la CI de #437, 3.70,
  3.72, 4, 7.82 et 8.1), `process.md` (l'en-tête, §5 et §12) et l'issue #179 ;
  `TODO_AFTER.md` ne change pas. VF.13 et VF.14 gardent leur numéro.
- La CI de `4265451`, le premier commit à réunir les trois, tournait au moment
  des registres. Celles de `e70c467` et de `a3ff027` sont annulées en partie par
  les fusions qui suivent, sans échec.
- Pas fait : la pull request de synthèse de VF.10 à VF.12.

### 7.83 Le 29 novembre (les réponses après VF.10 à VF.12 : les registres)

- Directement sur `dev`, après les réponses du mainteneur (3.72) : `TODO.md`
  (VF.15 retiré, la synthèse avec toute la tâche VF), ce fichier (1, 2.3, 3.72,
  4 et 7.83), `process.md` (§5 et §12) et l'issue #179 ; `TODO_AFTER.md` ne
  change pas.
- La CI de `4265451` est au vert depuis (six workflows, 63 jobs). `numbers` y
  prend 71 s sous couverture et 27 à 125 s avec les sanitizers : macOS 15 x86_64
  GCC y passe de 80 à 125 s sans changement de code, hors de la plage de #443
  (29 à 91 s).

### 7.84 Le 30 novembre (VF.13, VF.14 et Chocolatey : les registres)

- Directement sur `dev`, après la fusion de #446 (`12a82ac`), depuis un clone du
  scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VF.13 et VF.14
  retirés, VF.16 à VF.18), ce fichier (l'en-tête, 1, 2.3, 3.71, 3.73, 4, 7.84 et
  8.1), `process.md` (l'en-tête, §10 et §12) et l'issue #179 ; `TODO_AFTER.md`
  ne change pas.
- La CI de `12a82ac`, le premier commit à réunir les trois, tournait au moment
  des registres. Celles de `6aae4bc` et de `f803ffe` sont annulées par les
  fusions qui suivent.
- Pas fait : la pull request de synthèse, avec toute la tâche VF.

### 7.85 Le 30 novembre (#447 : les registres)

- Directement sur `dev`, après la fusion de #447 (`75f38b16`) : `TODO.md`
  (l'en-tête), ce fichier (l'en-tête, 1, 2.3, 7.85 et 8.1), `process.md`
  (l'en-tête et §12) et l'issue #179 ; `TODO_AFTER.md` ne change pas.

### 7.86 Le 1er décembre (#450 : les registres)

- Directement sur `dev`, après la fusion de #450 (`7dc5789f`), depuis le clone
  de la session : `TODO.md` (l'en-tête et la synthèse), `TODO_AFTER.md` (2.6,
  #125), ce fichier (l'en-tête, 1, 2.3, 3.74, 7.86 et 8.1), `process.md`
  (l'en-tête et §12) et les issues #179 et #178.
- La CI du commit de fusion de #450 tournait au moment des registres ; ce commit
  ne change que des notes, en `paths-ignore` des workflows : il ne l'annule pas.
- Pas fait : la pull request de synthèse, avec toute la tâche VF.

### 7.87 Le 2 décembre (#448, VK.1 : les registres)

- Directement sur `dev`, après la fusion de #448 (`6e886a0b`), depuis un clone
  du scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VF.19 et VK), ce
  fichier (l'en-tête, 1, 2.3, 3.75, 4, 7.87 et 8.1), `process.md` (l'en-tête
  et §12) et l'issue #179 ; `TODO_AFTER.md` ne change pas.
- La CI du commit de fusion de #448 tournait au moment des registres ; ce
  commit ne change que des notes, en `paths-ignore` des workflows : il ne
  l'annule pas.
- `dev` est fusionnée dans #451 (`b48b0116`), dont `doc/tests.md` avait un
  conflit de texte avec #448 : les deux phrases sont gardées.
- Pas fait : la pull request de synthèse, avec toute la tâche VF.

### 7.88 Le 2 décembre (#449, #451 et #452 : les registres)

- Directement sur `dev`, après la fusion de #451 (`dae160ae`), depuis un clone
  du scratchpad : `TODO.md` (l'en-tête, les tâches restantes, VF.20, VK
  retirée, VM), `TODO_AFTER.md` (l'en-tête et 4.8), ce fichier (l'en-tête, 1,
  2.3, 3.75, 4, 7.88 et 8.1), `process.md` (l'en-tête et §12) et les issues
  #179 et #178.
- Les CI des commits de fusion de #449, #452 et #451 tournaient au moment des
  registres ; ce commit ne change que des notes : il n'annule pas la dernière.
- Pas fait : la pull request de synthèse, avec toute la tâche VF.

### 7.89 Le 2 décembre (la tâche VL retirée : les registres)

- Directement sur `dev`, après les registres de #449, #451 et #452
  (`c329cf86`), depuis un clone du scratchpad : `TODO.md` (l'en-tête, les
  tâches restantes, VL retirée), ce fichier (l'en-tête, 1, 3.76 et 7.89),
  `process.md` (§12) et l'issue #179 ; `TODO_AFTER.md` ne change pas.

### 7.90 Le 3 décembre (VJ et VM revues : les registres)

- Directement sur `dev`, après les registres de la tâche VL (`ab6ff7ba`),
  depuis un clone du scratchpad, sur la demande du mainteneur (« met à jour
  les registres »), après la revue de VJ et de VM du 2 décembre : `TODO.md`
  (l'en-tête : les pull requests ouvertes ; VJ : l'état de chaque point et la
  proposition de la session ; VM : les mesures et les choix revus), ce fichier
  (l'en-tête, 1 et 7.90), `process.md` (l'en-tête et §12) et l'issue #179 ;
  `TODO_AFTER.md` ne change pas.
- Aucune décision du mainteneur : VJ et VM restent à décider. Les programmes
  de mesure étaient dans le scratchpad de la session, hors du dépôt : ce que
  `TODO.md` en dit suffit à les refaire.

### 7.91 Le 3 décembre (la tâche VH en points : les registres)

- Directement sur `dev`, après les registres de VJ et de VM (`75abaac8`) :
  `TODO.md` (VH.1 à VH.23, le tableau des tâches, l'annexe 2), `TODO_AFTER.md`
  (l'en-tête, 5.17 et 5.21), ce fichier (l'en-tête, 1, 2.3, 3.60, 3.77 et 7.91),
  `process.md` (§12) et les issues #179 et #178.
- Ce commit ne change que des notes : il ne lance aucun workflow.

### 7.92 Le 3 décembre (#458 : les registres)

- Directement sur `dev`, après la fusion de #458 (`8f991fb6`), depuis un clone
  du scratchpad : `TODO.md` (l'en-tête, les pull requests ouvertes, VF.21 et
  VM), ce fichier (l'en-tête, 1, 2.3, 3.75, 7.92 et 8.1), `process.md`
  (l'en-tête et §12) et l'issue #179.
- La CI de `8f991fb6` tournait au moment des registres ; ce commit ne change
  que des notes : il ne lance aucun workflow.
- `dev` est fusionnée dans #453 et #454, rouges avec Clang 14 pour la même
  cause, pour que leur CI repasse.

### 7.93 Le 3 décembre (VJ.2, VJ.5 et VJ.7 clos, VM documentée : les registres)

- Directement sur `dev`, après les registres de #458 (`a9a3e711`), depuis un
  clone du scratchpad : `TODO.md` (l'en-tête, le tableau des tâches, VJ sans
  VJ.2, VJ.5 et VJ.7, VM décidée et ce qu'il reste à y écrire), ce fichier (1,
  3.78 et 7.93), `process.md` (§12) et l'issue #179 ; `TODO_AFTER.md` ne change
  pas.
- Ce commit ne change que des notes : il ne lance aucun workflow.

### 7.94 Le 3 décembre (#453 et #454 : les registres)

- Le mainteneur a fusionné #453 et #454 avant que la session y pousse la
  fusion de `dev` annoncée en 7.92 : ces deux fusions, faites dans un clone du
  scratchpad, ne sont pas poussées. Validé tout de même dans ce clone, sur
  ce que `dev` porte maintenant : GCC 15 SSE2 `-Wall -Wextra -Werror` (75),
  GCC 15 FPU (72), Clang 18 `-Wall -Wextra -Werror` (71) ; autotools
  `--with-tests --with-examples` : 34 tests réussis et 2 sautés, et 16
  exemples, `make distclean` rendant l'arbre tel qu'il était ; `autoreconf -fi
  -Wall` : 2 avertissements « user variable » avant #453, aucun après, et les
  `Makefile.in` qu'il produit sont ceux de #453 ; meson : 34 tests réussis et
  2 sautés ; le manuel avec #454 : 0 erreur, les mêmes 7 « Overfull » que
  `dev`.
- Directement sur `dev`, après la fusion de #454 (`e25e55b0`), les
  registres de VJ et de VM (`b0d41620`) et la fusion de #462 (`24063575`) :
  `TODO.md` (l'en-tête, les pull requests ouvertes), ce fichier (l'en-tête, 1,
  2.3, 3.75, 7.94 et 8.1), `process.md` (l'en-tête et §12) et l'issue #179.
- La CI de `e25e55b0` est annulée par la fusion de #462 (`24063575`), dont la
  CI tournait au moment des registres ; ce commit ne change que des notes : il
  ne lance aucun workflow.

### 7.95 Le 3 décembre (VM.2 décidé : les registres)

- Directement sur `dev`, après les registres de #453 et de #454 (`39838574`),
  depuis un clone du scratchpad : `TODO.md` (l'en-tête : #464 ouverte et VM.2 ;
  le tableau des tâches ; VM.1 faite par #464, ce que sa relecture a trouvé,
  et VM.2), ce fichier (1, 3.79 et 7.95), `process.md` (§12) et l'issue #179 ;
  `TODO_AFTER.md` ne change pas.
- Ce commit ne change que des notes : il ne lance aucun workflow.

### 7.96 Le 3 décembre (la version, VF.21 : les décisions)

- Directement sur `dev`, après les registres de VM.2 (`957e1d50`), depuis un
  clone du scratchpad : `TODO.md` (VF.21 décidé ; la version qui portera VK),
  ce fichier (1, 3.75, 7.96 et 8.1) et l'issue #179 ; `TODO_AFTER.md` et
  `process.md` ne changent pas.
- Ce commit ne change que des notes : il ne lance aucun workflow.

## 8. Le ménage fait

### 8.1 Branches, lignes de crédit, outillage

- [x] Branches fusionnées, jetables et abandonnée supprimées le 3 octobre, puis
  celles de C, K, L, J, de `make distclean`, de #77, #78, #79, #81, #83, #84,
  #85, #86, #87, #88, #89, #90, #91, #92, #93, #94, #95, #96, #97, #99, #100,
  #103, #105, #108, #109, #110, #111, #112, #113, #114, #115, #117, #118, #119,
  #120 et #121 après leur fusion, et la jetable de #116 (celle de #84, restée
  sur GitHub, le 6 octobre). Celles de #122 et #123, sur GitHub et en local,
  après leur fusion. Les worktrees d'une ancienne session (E et H) retirés le 6
  octobre. Celle de #139, sur GitHub et en local, le 18 octobre, après sa
  fusion. Celles de #140 (`todo-i-documentation`) et de #141 (`no-using-asm`) ne
  sont plus sur GitHub. Celle de #124 (`todo-zz-perf`), sur GitHub et en local,
  le 19 octobre. Celles de #144 (`todo-ab-pow-invalid`), de #145
  (`todo-ae-c-compiler-checks`), de #146 (`todo-ARM-perf`) et de #147
  (`todo-ad-parse-interval-null`), sur GitHub à la fusion, et celle de #144 en
  local, le 19 octobre. Celle de #148 (`todo-ai-msvc-sse2-avx512`), sur GitHub à
  la fusion et en local, le 20 octobre. Celle de #149 (`todo-ad-83-84-reader`),
  sur GitHub à la fusion et en local, le 20 octobre. Celle de #150
  (`todo-arm32-fpscr`), sur GitHub à la fusion et en local, le 20 octobre, avec
  celle de #146 (`todo-ARM-perf`) en local. Celle de #151
  (`todo-ab-cancel-invalid`), sur GitHub à la fusion et en local, le 20 octobre.
  Celle de #155 (`todo-al-process-md`), sur GitHub à la fusion, le 20 octobre,
  et en local, le 22. Celle de #153 (`todo-fpcr-gcc-hoisting`), fermée sans
  fusion, sur GitHub et en local, le 20 octobre. `todo-zz-notes`, contenue dans
  `configure-clean`, n'existe plus en local (vérifié le 20 octobre). Celle de
  #158 (`todo-ac-nth-root-subnormal`), sur GitHub à la fusion et en local, le 22
  octobre. Celles de #156 (`todo-ai-msvc-x86-csr`), de #157
  (`todo-ai-fpu-kernels`), de #160 (`todo-ai-111-115-ab-bench`), de #161
  (`todo-ai-112-cmake-options`), de #162 (`todo-an-pow2-sqr`), de #163
  (`todo-ai-110-gcc-windows-fma`) et de #164 (`todo-QB-text-doc`), sur GitHub (à
  la fusion, et constaté le 23 octobre pour celle de #156) ; celle de #157 reste
  extraite dans l'arbre `GAOL_V9/GAOL`, et celle de #164 (`todo-QB-text-doc`)
  supprimée en local le 23 octobre. Les branches d'expérience
  `exp-110-gcc-windows-fma`, `exp-110b-stack-alignment`, `exp-157-ab`,
  `exp-win32-fma-stack`, `exp-cygwin-diag` et `exp-cygwin-diag2` sont supprimées
  sur GitHub (les 23 et 24 octobre), ainsi que `todo-ai-msvc-avx512` (sans pull
  request, un ancêtre de `configure-clean`, le 24 octobre). Celles de #176
  (`todo-ai-cygwin-cpack-step`), de #180 (`todo-ap-text-nullptr`), de #181
  (`todo-ap-exception-file`), de #182 (`todo-ad-lexer-numbers`), de #183
  (`todo-ac-powrev-infinite`) et de #184 (`todo-ab-overflow-flag`), sur GitHub à
  la fusion et en local le 24 octobre, avec la branche jetable
  `debug-msvc-flags` du diagnostic de la CI de #184 ; celles de #186
  (`todo-ap-kernels-detail`), #187 (`todo-ap-neon-sqrt-mask`), #188
  (`todo-ap-neon-pown-packed`), #189 (`todo-ac-register-guard`) et #190
  (`todo-q-bisect-flush`), sur GitHub à la fusion et en local le 25 octobre ;
  celles de #191 (`todo-pg-avx512-div`), #192 (`todo-pg-msvc-arm64-neon`), #193
  (`todo-pg-sse2-win32-msvc`) et #194 (`todo-pg-universal-macos`), et la jetable
  de l'expérience #195 (`experiment-neon-scalar-div`), sur GitHub à la fusion et
  en local le 25 octobre ; celles de #196 (`todo-pd-texts`) et de #197
  (`todo-pd-pow-mutants`), sur GitHub à la fusion et en local le 25 octobre ;
  celle de #199 (`interval-sources-in-core`), sur GitHub à la fusion et en local
  le 26 octobre ; celles de #201 (`todo-ae-c-flags`), de #202
  (`todo-pe-tool-remarks`), de #203 (`todo-pe-review-fixes`), de #204
  (`todo-pe-probes`) et de #205 (`todo-pe-mingw32`), sur GitHub à la fusion et
  en local le 27 octobre ; celles de #212 (`cos-accurate-path-test`) et de #213
  (`todo-ph-pow-workarounds`), sur GitHub à la fusion et en local le 28
  octobre ; celle de #200 (`automatic-configuration`), sur GitHub
  à la fusion et en local le 26 octobre ; celles de #206
  (`todo-ai-x86-csr-rest`), de #207 (`todo-ai-asm-order-x86-64`), de #208
  (`todo-ai-stack-alignment-32`), de #209 (`todo-ai-msvc-x64-preserve`), de #210
  (`todo-ai-write-if-changed`), de #215 (`todo-ai-x86-csr-sse-mutants`) et de
  #216 (`perf-doc-rerun`), sur GitHub à la fusion et en local le 28 octobre,
  avec `todo-ai-fpu-kernels` (fusionnée depuis longtemps), `todo-ai-msvc-win-v1`
  (jamais poussée, remplacée par 28acce4 et b071b41) et la branche des registres
  `todo-ai-after-rosetta` : sur GitHub, il ne reste que `configure-clean`,
  `MATH-CORE` et `master`.
- [x] Les branches de #217 (`todo-pg-list-threshold`), #218
  (`todo-pg-set-rounding`), #219 (`todo-pg-neon-pown-compares`), #222
  (`todo-pg-nth-root-minus-two`), #223 (`todo-pg-asm-order-gcc`) et #225
  (`todo-pg-neon-div-kernel`), sur GitHub à la fusion et en local le 29 octobre
  ; les branches des pull requests jetables fermées (`experiment-pg8-neon-div`,
  `experiment-pg2-row`, `experiment-pg2-n2`) sont gardées.
- [x] Les branches de #220 (`todo-pg-div-by-double`), #224
  (`todo-pg-denorm-min-gcc`), #227 (`todo-pg-asm-order-denormal`), #228
  (`todo-pg-asm-order-ci`), #229 (`todo-pg-diffarith-grid`), #230
  (`todo-pg-rnd-slow-path`), #231 (`todo-pg-rounding-pow-rows`), #232
  (`todo-pg-align-functions`) et #234 (`todo-pg-sse-hull`), supprimées sur
  GitHub à la fusion ; celle de la pull request jetable #233
  (`experiment-pg-neon-mul`), sur GitHub et en local le 29 octobre.
- [x] Les branches de #235 (`todo-pg-neon-mul`), sur GitHub par le mainteneur et
  en local sur son accord, et les neuf autres branches locales de #220, #224,
  #227 à #232 et #234, supprimées le 29 octobre ; celle de #236 (`todo-pg-max`),
  sur GitHub à la fusion ; les branches de mesure `todo-pg-max-base` et
  `todo-pg-max-control` (le témoin de placement de cloud1), à supprimer une fois
  cette mise à jour poussée. Les branches des pull requests jetables fermées
  (`experiment-pg8-neon-div`, `experiment-pg2-row`, `experiment-pg2-n2`) sont
  gardées.
- [x] Les branches de #237 (`todo-pg-rows`), #238 (`todo-ci-pipe-in-row`), #239
  (`todo-pg-neon-maxmin`), #242 (`todo-pg-neon-inverse`), #245
  (`todo-pg-nan-lanes-test`), #248 (`todo-pg-neon-ctor2`), #249
  (`todo-pg-neon-mul-corners`), #250 (`todo-pg-neon-double-ops`), #262
  (`todo-pg-vcarm-code-seg`), #263 à #275 (`todo-pi-1-build-system` à
  `todo-pi-12-tests-docs-ci` et `todo-pi-outside-docs`) et #276
  (`todo-ci-macos-27`), supprimées sur GitHub par le mainteneur à la fusion, et
  en local le 31 octobre ; sur GitHub restent, à supprimer par lui,
  `todo-pg-relations-order` (#279) et `todo-pg-xle-exfirst` (#246), et gardées :
  les branches des pull requests jetables fermées (`experiment-pg8-neon-div`,
  `experiment-pg2-row`, `experiment-pg2-n2`, `experiment-pg-neon-maxmin-f3`,
  `-f4b`, `-f4b2` et `-f6`, `experiment-pg-neon-divtests`, `-divtests-tbl` et
  `experiment-pg-neon-double-ops-bits`, `experiment-pg-vcarm-map`,
  `experiment-pg-vcarm-seg` et les quatre `experiment-pg-vcseg-*`,
  `experiment-pg-xle-F1`, `-F2` et `-ltfirst`).
- [x] Le 31 octobre, à la demande du mainteneur (« nettoie ») : les copies
  locales des branches fusionnées (vingt-six) et celles des branches jetables
  qui restent sur GitHub à l'identique (vingt) ; les branches locales de la
  session pour la tâche PI, qui n'ont jamais été poussées (`orig-pi-*`, les
  originaux des douze thèmes, et `fix-pi-*`, leurs corrections : le texte
  fusionné est celui de leur rejeu, `todo-pi-*`) ; les vingt-cinq worktrees du
  dossier de travail de la session ; le conteneur Docker de l'étude de GCC 14
  (`xle14`) et ses images (`gaol-trixie-cross`, `xle-ubuntu24`, `debian:trixie`,
  `ubuntu:24.04`), les images `gaol-bookworm-cross`, `gaol-i386-build`,
  `debian:bookworm`, `i386/debian:trixie` et `rhysd/actionlint` étant gardées ;
  `todo-pg-max-base` et `todo-pg-max-control`, les branches de mesure du témoin
  de placement de `max`, locales et jamais poussées, supprimées une fois cette
  mise à jour poussée.
- [x] Le 11 novembre, à la demande du mainteneur (« fais le ménage dans les
  branches locales et sur origine ») : sur GitHub, les dix-neuf branches
  `experiment-pg*` des pull requests jetables fermées (gardées jusque-là, 31
  octobre), `todo-pg-xle-exfirst` (#246) et les fusionnées
  `todo-pg-relations-order` (#279), `todo-pt-verif` (#301) et
  `fix-cstdint-include` (#311) ; en local, `core-detail-header` et
  `core-split-domains`. Les commits restent sous `refs/pull/<n>/head` (la
  pointe de chaque branche est la tête d'une pull request fermée ou l'un de ses
  ancêtres) ; `MATH-CORE` est gardée (`process.md` : elle ne reçoit
  `configure-clean` qu'à v5.0.0). Le réglage « supprimer la branche à la
  fusion » est activé sur GitHub. Restent : `configure-clean`, `MATH-CORE`,
  `master` et `make-dist` (#309).
- [x] Le 11 novembre, après la fusion de #309 : `make-dist` est supprimée sur
  GitHub à la fusion (le réglage du même jour) et en local, comme
  `fix-cstdint-include` en local. `MATH-CORE` est supprimée sur GitHub le 11
  novembre à 22 h 01 UTC (compte `Jordan08`, après `be73e24`, qui la disait
  gardée) : sa pointe, `e80819a` (la fusion de #30), est un ancêtre de
  `configure-clean`, rien n'est perdu ; le chemin de la version (point Y :
  `configure-clean` dans `MATH-CORE`, puis dans `master`) passait par elle, à
  confirmer par le mainteneur. Restent sur GitHub `configure-clean` et
  `master`, et en local `configure-clean` et `master`.
- [x] Le 12 novembre, le mainteneur confirme (« supprime MATH-CORE et mets le
  chemin configure-clean -> master pour la version ») : la version va de
  `configure-clean` à `master` (3.32, point 34 de `TODO.md`, `process.md`) ;
  la branche locale `MATH-CORE` de GAOL_V8 est supprimée (sa pointe,
  `7ade167`, est un ancêtre de `configure-clean`), et #312 retire `MATH-CORE`
  des six workflows qui la nommaient et de la documentation.
- [x] Le 12 novembre, `ci-branches-timeout` (#312) est supprimée sur GitHub à
  la fusion et en local. Restent sur GitHub et en local (GAOL_V8 et GAOL_V9)
  `configure-clean` et `master`.
- [x] Lignes de crédit retirées des descriptions de #50, #51, #53 à #57 et #59,
  d'un commentaire de #59 et de cette issue. Il en reste dans les messages des
  commits a0d3871, 790ca12 et f1f4239 de #99, fusionnée sans squash. Retirées
  aussi, le 20 octobre (point 123), des descriptions de #15 à #24 et #60 à #63
  et des commentaires de #58 et #60 à #63 ; les commits restent (décidé le 19
  octobre). Le recensement de ce point ne compte pas un commit : la fusion
  `849384a` (23 octobre, `Merge remote-tracking branch 'origin/configure-clean'
  into todo-QB-text-doc`, qui résout un conflit de #164) a pour auteur
  `copilot-swe-agent[bot]`, le seul commit de `configure-clean` dont l'auteur
  n'est ni Jordan08 (ou Jordan, le nom des fusions de GitHub) ni un auteur de
  GAOL 4 ; laissé, comme les autres (noté le 8 novembre).
- [x] `TODO_mistral.md` trié et supprimé (anciens points 68 à 71).
- [x] Points du `TODO.md` regroupés et nommés par des lettres (4abc35b).
- [x] La procédure suivie pour chaque point écrite dans `process.md` (946ec6e) ;
  les rapports et l'outillage de la branche `todo-status` ramenés dans
  `todo-notes/` de `configure-clean` (16a2f60), et la branche `todo-status`
  supprimée ; puis les rapports relus, leurs dernières questions posées
  (décisions en commentaire), et les rapports retirés de l'arbre, ce qui en sert
  encore étant dans `todo-notes/synthese.md` (dcd3b11, 065191e), le 4 octobre.
- [x] Celle de #280 (`todo-y-restes-textes`), sur GitHub (supprimée par le
  mainteneur à la fusion) et en local, le 2 novembre.
- [x] Celles de #281 (`tests-ibex-codac`) et de #282 (`houserules-tools`), sur
  GitHub (supprimées par le mainteneur à la fusion) et en local, le 3 novembre.
- [x] Celles de #283 (`gaol-math-dir`) et de #284 (`ieee1788-operators`), sur
  GitHub (supprimées à la fusion) et en local, le 3 novembre.
- [x] Celles de #285 (`std-exceptions`) et de #286
  (`revert-285-std-exceptions`), en local pour la première le 4 novembre, et sur
  GitHub pour les deux, à la demande du mainteneur (3.15) ; le commit de la
  seconde reste dans `refs/pull/286/head`.
- [x] Le 4 novembre, à la demande du mainteneur (« nettoie /tmp ») : le dossier
  de travail de la session des exceptions (les builds, les clones de contrôle,
  les relevés : 1,9 Go libérés, la tmpfs de 16 Go passe de 6,7 à 4,8 Go) et
  dix-huit dossiers de sessions finies ; le dossier d'une autre session en cours
  (4,8 Go) est laissé.
- [x] Celle de #287 (`pown-rel`), sur GitHub (supprimée à la fusion) ; en local,
  la référence `pown-rel` de GAOL_V8 (`cb06c88`, d'avant le retrait des commits
  de `compoundm1`), et le clone de travail du scratchpad (4,6 Go), le 4
  novembre.
- [x] Celle de #288 (`compoundm1`), sur GitHub (supprimée à la fusion) ; en
  local, la branche de GAOL_V8, supprimée par la session de `compoundm1` le 4
  novembre (GAOL_V8 n'en a plus : vérifié le 5 novembre, `git branch --list`).
- [x] Celles de #289 (`synthese-283-288`), de #290 (`ieee1788-overlap`), de #291
  (`todo-pn-trie-fin`), de #293 (`todo-pn-d-times-x`) et de #292
  (`relation-loops`), sur GitHub (supprimées à la fusion, vérifié le 5 novembre
  par `git ls-remote --heads origin`) ; en local, le clone de travail de #289
  dans le scratchpad, supprimé le 5 novembre, et les branches `todo-pn-trie-fin`
  et `todo-pn-d-times-x` du clone de la session de la tâche PN, le même jour.
- [x] En local, pour #290 : la branche `ieee1788-overlap` de GAOL_V8, supprimée
  le 5 novembre (`git branch -d`, fusionnée), GAOL_V8 revenu sur
  `configure-clean` (`f4b2064`) sans autre agent dans l'arbre, et le scratchpad
  de la session vidé (il ne contenait plus que le clone de travail des
  registres, 21 Mo ; les 103 Mo mesurés plus tôt, copies de travail, journaux,
  ITF1788 et manuel, n'y étaient plus).
- [x] Celle de #294 (`manual-thesis-style`), sur GitHub (supprimée à la
  fusion, vérifié le 7 novembre par `git ls-remote --heads origin`) ; en local,
  la branche du clone de travail du manuel (`GAOL_manual/gaol`) et celle de
  GAOL_V9, supprimées le 7 novembre (`git branch -d`, fusionnée), GAOL_V9 étant
  déjà revenu sur `configure-clean` (`1e23540`) ; le clone de travail du manuel
  (`GAOL_manual/`, avec ses rapports de relecture et ses mesures) reste.
- [x] Celles de #295 (`manual-neon-pown-text`), de #296 (`manual-case-b-text`)
  et de #297 (`todo-ps-stale-texts`), sur GitHub (supprimées à la fusion,
  vérifié le 8 novembre par `git ls-remote --heads origin`) ; en local, la
  branche `todo-ps-stale-texts` du clone de travail de #297, supprimée le 8
  novembre (`git branch -d`, fusionnée), puis ce clone et ses builds du
  scratchpad (550 Mo).

- [x] Celles de #302 (`todo-pp-div-rel-n1-m`) et de #305 (`friend-cleanup`), sur
  GitHub (supprimées à la fusion, vérifié le 10 novembre par `git ls-remote
  --heads origin`) ; en local, la branche `friend-cleanup` de GAOL_V9, supprimée
  le 10 novembre (`git branch -d`, fusionnée), GAOL_V9 restant sur
  `configure-clean` avec la modification non commitée du mainteneur, puis le
  clone de travail du scratchpad et ses builds. `todo-pt-verif` (#301) est
  encore sur GitHub.

- [x] Celle de #306 (`core-detail-header`), sur GitHub (supprimée à la fusion,
  vérifié le 10 novembre par `git ls-remote --heads origin`) ; en local, la
  branche `core-detail-header` est encore la branche courante de GAOL_V9, dont
  l'arbre porte des modifications non commitées qui ne sont pas de cette session
  : elle se supprime par `git branch -d` quand l'arbre sera libre. Le clone de
  travail du scratchpad (registres) et les builds de la session y sont effacés.

- [x] Celles de #313 (`manual-macos-14-texts`) et de #314 (`synthese-279-312`),
  sur GitHub (supprimées à la fusion, vérifié le 12 novembre par l'API des
  branches : il ne reste que `configure-clean` et `master`) ; en local, le
  travail s'est fait dans des clones du scratchpad (`git clone --shared`), que
  la fin de la session efface. GAOL_V9 a une branche locale
  `manual-macos-14-texts` (`c339f23`, la tête de #313, fusionnée, son amont
  disparu) que la session n'a pas créée, et que le mainteneur a sans doute
  extraite pour relire la pull request : elle se supprime par `git branch -d`
  quand il le veut, la session n'y touche pas. GAOL_V8 n'en a pas.

- [x] Celle de #315 (`todo-pj-coverage`), sur GitHub (supprimée à la fusion) ;
  celle de #316 (`manual-pj-measures`), qui ne l'avait pas été, supprimée le 12
  novembre par la session après avoir vérifié qu'elle est contenue dans
  `configure-clean` ; celle de #317 (`manual-pj-followups`), supprimée à la
  fusion, et celle de l'expérience de CI (`experiment-pj-vs-fpu`, un seul
  fichier de workflow, jamais fusionnée), supprimée le 12 novembre à la demande
  du mainteneur (le run 43264694580 et ses journaux restent). Il ne reste que
  `configure-clean` et `master`. Les clones du scratchpad et leurs builds, comme
  la copie du dossier
  `work/clang21` de `doc/compare/code`, disparaissent avec la session.

- [x] Celle de #318 (`todo-pj7-synthese-leftovers`), sur GitHub (supprimée à la
  fusion, vérifié le 12 novembre par `git ls-remote --heads origin` : il ne
  reste que `configure-clean` et `master`) ; GAOL_V9 n'en a pas de copie
  locale. Le clone et le build du scratchpad de la session qui a écrit #318
  disparaissent avec elle.

- [x] Celles de #303 (`todo-pt2-registres`) et de #304
  (`todo-pt-fin-registres`) : absentes de GitHub (vérifié le 12 novembre par
  l'API, `git/matching-refs/heads/todo-pt`), et sans copie locale dans
  GAOL_V9.

- [x] Celles de #319 (`rewrite-todo-references`), de #321
  (`release-remove-notes`) et de #322 (`ci-push-dev`), sur GitHub (supprimées à
  leur fusion, le 13 novembre) et en local ; celle de #320
  (`release-without-notes`) le 12 novembre, sur GitHub et en local, à la demande
  du mainteneur, sa pointe restant sous `refs/pull/320/head`.

- [x] Celles de #323 à #334 (`todo-pu1-periodic-rel` à `todo-pu12-ci-armel`),
  sur GitHub (supprimées à leur fusion le 13 novembre : `git ls-remote --heads
  origin` ne montre que `configure-clean`, `dev` et `master`) et dans le clone
  de la session (`git branch -d`), avec `dev-registers-pu` (le commit `07dca51`,
  poussé sur `dev`) et `todo-pu9-magnitude-text-guard`, une branche sans commit
  à elle, laissée pour `todo-pu9-text-rounding-guard`.

- [x] Celle de #335 (`todo-pv-reader-expressions`), sur GitHub (supprimée à la
  fusion le 14 novembre : `git ls-remote --heads origin` ne la montre plus) et
  dans le clone de la session (`git branch -d`, après le passage sur `dev`).

- [x] Celle de #336 (`ci-grouped-jobs`), sur GitHub (supprimée à la fusion le 14
  novembre) ; les trois branches d'essai de CI, `experiment-ci-section4` (les
  shells des étapes composites, les fichiers appartenant à root, MSYS2 avec une
  seule installation), `experiment-ci-groups` (la migration, avant la pull
  request) et `experiment-ci-ipo` (la configuration IPO seule, sur plusieurs
  machines), sur GitHub, à la demande du mainteneur après la fusion (leurs runs
  et leurs journaux restent) ; dans GAOL_V8, les branches locales
  `ci-grouped-jobs`, `ci-base-ipo-sse2` (la base des vérifications : `dev` à
  `079687e` plus la ligne de matrice de l'IPO sur le chemin SSE2, `8e03dd44`),
  `ci-grouped-jobs-avant-rebase` (la tête d'avant le rebase, `d50f2d44`) et les
  trois d'essai ; GAOL_V8 est sur `dev`, sans suivi. `git ls-remote --heads
  origin` ne montre que `configure-clean`, `dev` et `master`.

- [x] Celles de #337 à #349 (`todo-pw1-auto-config-fma`,
  `todo-pw2-shared-only-check`, `todo-pw3-pipefail`,
  `todo-pw4-locale-installed`, `todo-pw5-flags-library-only`, `todo-pw6-audit`,
  `todo-pw7-test-timeouts`, `todo-pw8-clang-no-daz-ftz`,
  `todo-pw9-small-leftovers`, `todo-pw10-dead-comments`,
  `todo-pw11-paths-ignore`, `todo-pw12-lone-jobs-doc` et `todo-pw9b-macho-doc`),
  sur GitHub (supprimées à la fusion le 14 novembre, sauf `todo-pw3-pipefail`,
  supprimée à la main après le contrôle qu'elle est dans `dev`) et dans le clone
  de la session (`git branch -d`) ; `experiment-pw11-paths`, la branche jetable
  de l'essai de `paths-ignore`, sur GitHub et en local, après l'essai. `git
  ls-remote --heads origin` ne montre que `configure-clean`, `dev` et `master`.

- [x] Celle de #404 (`neon-gcc10-aarch64`), sur GitHub (supprimée à la fusion le
  24 novembre) et dans GAOL_V8 (`git branch -d`) ; celle de #401 à #403
  (`ccr-d1f3c85b-cy4e5l`) n'est plus sur GitHub (constaté le 24 novembre). `git
  ls-remote --heads origin` montre `dev`, `master` et `release-fma-packages`
  (#397). Les images Docker de l'enquête (`gaol-bullseye-cross`, avec GCC 10.2
  et 9.3 pour aarch64) sont supprimées.

- [x] Celles de #412 (`todo-va1-pow-rel-overflow`) et de #413
  (`todo-va2-exact-zero-sign`), sur GitHub (supprimées à la fusion le 27
  novembre) et dans GAOL_V9 (`git branch -d`), où la session a travaillé,
  GAOL_V8 étant à une autre session ; leurs copies de GAOL_V8 sont supprimées le
  26 novembre. `git ls-remote --heads origin` montre `dev`, `master` et les
  branches des pull requests ouvertes d'autres sessions ; `release-fma-packages`
  (#397) n'y est plus.

- [x] Celle de #397 (`release-fma-packages`), sur GitHub, le 26 novembre, sur la
  réponse du mainteneur (3.66) : son commit de plus, `5952951e`, n'avait que des
  lignes de registres. Celles de #414 (`manual-vg-ibex-credits`) et de #415
  (`manual-build-pdf-index`), supprimées sur GitHub à leur fusion, le 28
  novembre ; la session a travaillé dans des clones du scratchpad.

- [x] Celles de #408 à #411 (`todo-vb1-no-daz-ftz-x86`,
  `todo-vb2-build-type-case`, `todo-vb3-cpack-gitignore` et
  `todo-vb4-headers-global-scope`), sur GitHub (supprimées à la fusion le 28
  novembre) et dans GAOL_V8 (`git branch -d`, leurs pointes étant dans `dev`).
  L'image Docker des essais de #408 (`gaol-vb1-cross`, Debian forky, Clang 21 et
  GCC 16 pour aarch64) est supprimée.

- [x] Celles de #416 à #421 (`todo-vc1-nth-root-limit`,
  `todo-vc2-trig-exact-bounds`, `todo-vc3-soft-fma-comments`,
  `todo-vc4-compoundm1-subnormals`, `todo-vc5-test-peq` et
  `todo-vc6-empty-expression-printed`), sur GitHub (supprimées à la fusion le 28
  novembre) ; celles de GAOL_V8 n'y étaient déjà plus au moment des registres.
  Celle de #422 (`synthese-va-vb-vc`), sur GitHub (à la fusion, le même jour) et
  dans le clone du scratchpad (`git branch -d`).

- [x] Celles de #423 à #430 (`todo-vd1-linux-sde`, `todo-vd2-coverage-gcovr`,
  `todo-vd3-macos-llvm-libcxx`, `todo-vd4-cygwin-audit`,
  `todo-vd5-msys2-cache-key`, `todo-vd6-manual-paths`,
  `todo-vd7-dist-version-file` et `todo-vd8-release-md-core-math`) et de #434
  (`todo-vd-coverage-timeout`), sur GitHub (supprimées à la fusion le 29
  novembre) ; dans GAOL_V8 n'y restait que `todo-vd5-msys2-cache-key`, supprimée
  (`git branch -d`, sa pointe étant dans `dev`). Les branches jetables
  `experiment-vd` et `experiment-vd3` le sont aussi. Celle de #437
  (`synthese-vd`), sur GitHub (à la fusion, le même jour) et dans le clone du
  scratchpad (`git branch -d`).

- [x] Celles de #431 à #433 (`todo-ve1-example13-direction`,
  `todo-ve2-example03-factors` et `todo-ve3-example16-integers`), de #435
  (`todo-ve-ci-runs-examples`) et de #436 (`todo-ve-empty-powers-direction`),
  sur GitHub (supprimées à la fusion le 29 novembre) et dans GAOL_V9/GAOL (`git
  branch -d`, leurs pointes étant dans `dev`) ; de même celles de #438
  (`todo-ve-ci-examples-preserve`) et de #439 (`todo-ve-avx512-powers-range`),
  et celle de #442 (`synthese-ve`).

- [x] Celles de #440 (`todo-vf10-performance-cache-key`), de #441
  (`todo-vf12-audit-machines`) et de #443 (`todo-vf11-numbers-products`), sur
  GitHub (supprimées à la fusion le 29 novembre) et dans le clone du scratchpad
  (`git branch -d`, leurs pointes étant dans `dev`) ; GAOL_V8 est sur la
  première, laissée au mainteneur. Les branches jetables `experiment-vf10` et
  `experiment-vf11` sont supprimées aussi.

- [x] Celles de #444 (`todo-vf13-examples-count`), de #445
  (`todo-ci-chocolatey-retry`) et de #446 (`todo-vf14-avx512-inverse-bound`),
  sur GitHub (supprimées à la fusion le 30 novembre) et dans GAOL_V9/GAOL (`git
  branch -d`, leurs pointes étant dans `dev`).
- [x] Celle de #447 (`pow-integer-dispatch-simplify`), supprimée à la fusion
  le 30 novembre.
- [x] Celle de #450 (`ccr-4b804c08-dwd7tn`), supprimée à la fusion le 1er
  décembre ; la branche locale de la session reste, sa pointe étant dans `dev`.
- [x] Celle de #448 (`todo-vk1-rounded-code-in-library`), supprimée à la
  fusion le 2 décembre, et la branche locale `vk-comparisons-tests` de GAOL_V8
  (les corrections de la dernière relecture, entrées dans #448), sa pointe
  étant dans `dev`.
- [x] Celle de #449 (`todo-vk-no-consumer-options`), supprimée à la fusion le
  2 décembre, et la branche locale du même nom dans GAOL_V8, sa pointe étant
  dans `dev`.
- [x] Celles de #451 (`is-entire-quiet`) et de #452
  (`rounding-direction-i386-o0`), sur GitHub (supprimées à la fusion le 2
  décembre) et dans GAOL_V8, leurs pointes étant dans `dev`.
- [x] Celle de #458 (`is-entire-bits-clang`), supprimée à la fusion le 3
  décembre ; elle n'a été faite que dans un clone du scratchpad, sa pointe
  étant dans `dev`.
- [x] Celles de #453 (`automake-cxxflags-warnings`) et de #454
  (`doc-objects-of-5.0`), sur GitHub (supprimées à la fusion le 3 décembre) et
  dans GAOL_V8, leurs pointes étant dans `dev`. L'image Docker des essais de
  la tâche VK (`gaol-vk-a64`, arm64) est supprimée le 3 décembre (*décidé*).

### 8.2 Les branches inachevées

- [x] E, `todo-12-long-sums` : fini, et fusionné par #105
- [x] H, `todo-36-upward-rounding-effects` : l'arrondi vers le haut dans la
  documentation, fait autrement par #86 et #88 (la branche locale reste)

### 8.3 Ce que disait `TODO_mistral.md`

`TODO_mistral.md` (« Descriptif complet des tâches QA à QJ », écrit le 22
octobre par un autre modèle, tenu à jour jusqu'au 24 octobre) décrivait, tâche
par tâche (QA à QK), ce que `TODO.md` et #142 listaient : problème, correction,
fichiers, état, renvoi aux rangs. Il est supprimé le 24 octobre ; ses faits sont
dans les sections 2 à 6 ci-dessus, dans `TODO.md` et dans `TODO_AFTER.md`. Un
premier fichier du même nom avait déjà été trié et supprimé le 3 octobre (commit
1a21755) : voir 3.2.

Le détail de ses tâches faites : QA.4 (81) par #158 ; QB.1 à QB.6, QB.8, QB.9,
QB.11 à QB.13 par #164 ; QB.7 et QC.1 par #161 ; QB.10 le 20 octobre ; QC.2 clos
(Q3) ; QD.1 (106) par #157 ; QD.2 (110) par #163 ; QD.6 (111, 115) par #160 ;
QD.8 (108) par #156 ; QK.6 (133) par #172, #173 et #174 ; QI (branches et pull
requests ouvertes) : toutes fusionnées ou supprimées ; QJ (les questions des
pull requests) : section 6 et 3.5, 3.6.
