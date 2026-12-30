<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-10-04)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# Procédure pour traiter un point du TODO.md de GAOL v5

Ce fichier s'adresse à un agent IA qui reprend le travail sur GAOL v5. Il décrit
la procédure suivie, point après point, depuis fin septembre 2026 : ce qu'exige
le mainteneur, comment on valide, teste, commite, pousse, fait passer la CI et
propose une pull request, et comment on tient les registres à jour une fois la
pull request fusionnée. Lis-le en entier avant de toucher au dépôt.

Ce fichier décrit la procédure ; l'état du travail (ce qui est fait, ce qui est
en cours, ce qui reste) est au §12, et la façon de faire une version au §13.
Dernière mise à jour : 30 décembre 2026, au commit `cc8cfb87` de `dev`, après
la fusion de #515 (hors des points : `x = {}` et les affectations composées),
après la fusion de #505 dans `dev-deco` (`80da2df8`, la tâche W, 1/3 : les
exceptions), après `3d089d32` (la
fusion de #511, hors des points : deux défauts des textes), après `d8b9420d`
(la fusion de #512, hors des points : le processeur dans les conteneurs de
`release.yml`), après `aadb30b1` (la fusion de #509, hors des points : les
tests sous Intel SDE sans les tailles de
caches de la machine), après `db8a89cb` (la
fusion de #507, une part de la tâche W hors des points : `interval` copiable
trivialement), après `3693c9b2` (la fusion de #503, hors des points : le
retrait de `gaol/float/` et de `GAOL_USING_SSE3_INSTRUCTIONS`), après
`1d6eb4e9` (la fusion de #506, hors
des points : les durées des jobs macOS 15 x86_64 et `timeout` sous deux
noms), après `47d10f30` (la fusion de #504, hors des points : le namespace
`nearest` retiré), après
`f5fcc35b` (la fusion de #501, hors des points : la simplification de
`gaol/`), après `23fe7f7d` (la fusion de #500 : VN.2, la tâche VN est faite),
après `4f7ccbff` (la fusion de
#499 : VN.1), après `98cea339` (la fusion de #502, hors des points : `pipx`,
`gcc@15` et `coreutils` sur macOS 15 x86_64), après
`2e8b9209` (la fusion de #498, hors des points : les bibliothèques de la
Release), après `bfe2fe5a` (la
fusion de #497, hors des points : les sanitizers de macOS 15 x86_64 avec GCC
15), après `f6171faa` (la
fusion de #495 : la version 5.2.0, avec la synthèse de #488, #489 et #491 à
#494 ; #496 la porte dans `master`, `0bab22bb`), après `82002563` (la
fusion de #494, hors des points), après `f385c691` (la fusion de #493, hors des
points), après `43178590` (la fusion de #492, hors des
points), après `c50bfd35` (la fusion de #491, hors des
points, après celle de #490), après `6b501a43` (la
fusion de #488, après celles de #487, #489, #486 et #485, hors des points),
après `9ee8feb1` (la fusion de #483 : la version 5.1.0), après `111fef6c` (la
fusion de #482 : VF.24, la tâche VF est faite), après `4452fcb2` (la fusion de
#481 : la synthèse de VK, de VF et de VM), après `2e6c982a` (la
fusion de #480 : VF.16 et VF.17), après `b1053c47` (la fusion de #478, hors des
points), après `d6ab37ed` (la fusion de #479 : VF.1 à VF.5, VF.9, VF.18 et
VF.19), après `77008d18` (la fusion de #477 : la
synthèse de VH), après `4ff1478f` (la fusion de #476, hors
des points), après `13ee6028` (la fusion de #464 : VM.1, la
tâche VM est faite), après `53628688` (la fusion de #475, hors des points),
après `0136c01b` (la fusion de #472 : VJ.8
et VJ.9), après `56343246` (la fusion de #473, après
celles de #466 et de #465, hors des points), après
`9e9bde4f` (la fusion de #474 : VF.22), après `7f83f6b1` (la fusion de #471,
après celles de #467, #463, #461, #460 et #459 : la tâche VH est faite), après
`72ffa75e` (la fusion de #470 :
la synthèse
de VI), après `ae87a599` (la fusion de #468 :
VF.21), après `f2058399` (la fusion de #457, après celles
de #456 et de #455 : la tâche VI est faite), après `e25e55b0` (la fusion
de #454, après celle de #453, hors des points : les deux dernières
remarques faites pendant VK), après `8f991fb6` (la fusion de #458, hors des
points : `is_entire()` avec tous les compilateurs), après `dae160ae` (la fusion
de #451, après celle de #452, hors des points : deux remarques faites pendant
VK), après `d5670fdd` (la fusion de #449 : VK.2 à VK.10, la tâche VK est faite),
`6e886a0b` (la fusion de #448 : VK.1), `7dc5789f` (la fusion de #450,
hors des points :
CORE-MATH importé à l'amont `4531625f`), `75f38b16` (la fusion de #447, hors
des points : `gaol_pown_ll()` seule pour les
puissances entières), `12a82ac` (la fusion
de #446, après celles de #445 et de #444 : VF.13 et VF.14), après `4265451` (la
fusion de #443, après celles de #441 et de #440 : VF.10 à VF.12), `82c3434` (la
fusion de #442, la synthèse de VE), `287dd9a` (la fusion de #439, après celle de
#438 : les suites de la tâche VE), `eb74b32` (la
fusion de #433, après celles de #431 et de #432 : la tâche VE), `b820c6e` (la
fusion de #437, la synthèse de VD), `a290939` (la fusion de #434, hors des
points, après celles de #423 à #430 : la tâche VD),
`06216ba` (la fusion de #422, la synthèse de VA, de VB et de VC), `339555a` (la
fusion directe de `master`, avec #407), et `348cda4` (la fusion de #421, après
celles de #416 à #420 : la tâche VC), après `76ccb63` (la fusion de #415, après
celle de #414 : la tâche VG, close) et `a47a146` (la fusion de #411, après
celles de #408 à #410 : la tâche VB), et avant au commit `f684b1a` de `dev` (la
fusion de #413, après celle de #412 : la tâche VA), après la version 5.0.2
(#405, de
`dev` vers `master`, fusionnée à `c4438d9`, l'étiquette `v5.0.2` posée sur ce
commit et la Release publiée ; #406, fusionnée à `bc25407`, a fait entrer
`master` dans `dev`), et avant au commit
`eeb1f1c` de `dev` (la fusion de #404 : GCC 9.3 et 10.2 pour aarch64, et
Debian 11 arm64 dans la CI,
après celle de #403, les registres de 5.0.1, qui fait entrer `master` dans
`dev`), et avant au commit de fusion de #402 dans
`master` (`dc16487` : la version 5.0.1, avec le correctif de l'issue #400 ;
l'étiquette `v5.0.1` est posée sur ce commit), et avant au commit de fusion de
#399 dans `master` (les corrections de la relecture complète des 19 et 20
novembre ; l'étiquette `v5.0.0` est posée sur ce commit), et avant au commit
`e733f87` de
`master` (la fusion de #398 : les textes du `.deb` corrigés), et avant au commit
`f4b691d` de `master` (la fusion de #397 : le `.deb`
et le `.exe` avec FMA, le `.pkg` pour macOS 15 et plus), et avant au commit
`a3428f2` de
`master` (la fusion de #391 le 19 novembre à 16 h 11 UTC : les registres de la
version), et avant au commit `0173d0a` de `dev` (la
fusion de `master` dans `dev` par le mainteneur, sans changement de fichier ; la
couverture et le PDF du manuel sont refaits dans le commit de registres qui
suit), et avant au commit `a30f7dd` de `dev` (la fusion de #396, hors des points :
les sources du manuel pour #392 et #393), et avant au commit
`53db490` de `dev` (la fusion de #393, hors des points : `gaol_fma()`, le `fma()` calculé avec des
entiers pour les mingw-w64 avant 12 et Cygwin sans FMA, ses trois chemins
rapides et `gaol_fma()` exporté dans `gaol` et `gaol_ieee1788`, après la
fusion de #395, `c365e68`, hors des points : `performance.yml` pour les seules
pull requests vers `dev`, et les registres de #392, `137c990`), et avant au
commit `cb2474b` de `dev` (la
fusion de #392, hors des points : les mingw-w64 dont le `fma()` et le `round()`
sont ceux de leur bibliothèque sont acceptés avec `-mfma`, après les registres
de PJ écrits d'avance, `2166289`), et avant au commit `313ef2d` de `master` (la
fusion de #390 : `dev`, à `c38417e`, y entre), et avant au commit `fc8b9ac` de
`dev` (la fusion de #388, PJ.3 : le
tableau de couverture du manuel et son PDF, après les registres de #387,
`9665f49`), et avant au commit `8a308a7` de `dev` (la fusion
de #387, PJ.8 : les traces de `configure-clean` et le dossier `todo-notes/`,
après les commits directs du manuel et de la couverture, `c46a6a2` à `5d07c3a`,
et les registres de #386, `608af36`), et avant au commit `e30d8bd` de `dev` (la
fusion de #386, hors des points : les expressions sortent de `gaol` et de
`gaol_ieee1788`, après les registres de #385, `c7f79f3`), et avant au commit
`a6189a0` de `dev` (la fusion
de #385, hors des points : la suppression d'`expr_visitor`, après les registres
de `configure-clean`, `819e25d`), et avant au commit `67f7073` de `dev` (la
fusion de #383, la couverture et le PDF de la préparation de PJ, après celle de
#382,
la tâche PH, et les registres de la préparation, `74409aa`), et avant au commit
`9a2a88b` de `dev` (la fusion de #381, le `ChangeLog` de la tâche PZ, après
celle de #380, le manuel et le
PDF, et les registres de la tâche PX, `3d0616e`, après la fusion de #379,
`9e36147`, le reste de PX.3, après les registres de la tâche PY, `1307cf9`, et
la fusion de #378, `41fa78a`, la dernière pull request de la tâche PY, après les
registres de la tâche PX, `9e257be`, et ceux de PY.12, `7205e5c`, qui suivent la
fusion de #377, `a42d016`, la dernière des trois pull requests de PY.12, #375 à
#377, après la fusion de #353, `14f93d3`, la dernière des six pull requests de
la tâche PX, #351 à #355 et #372, et les registres de la tâche PY, `1bfca77`,
qui suivent la fusion de #368, `1efa1c4`, la dernière des quatorze pull requests
de la tâche PY, #356 à #368 et #370, après la fusion de #352, `1f901d9`, et les
registres de la tâche PW, `40c328a`, qui suivent la fusion de #349, `ebf2efd`,
la dernière des treize pull requests de la tâche PW, #337 à #349, après les
registres de #336, `8780a1c`, et la fusion de #336, `89cd896`, la CI regroupée,
après celle de #335, la tâche PV, `773d6a1`, et ses registres, `e3acf0a`, après
les registres de la tâche PU, `079687e`, et `998e61c`, la fusion de #334, la
dernière des douze pull requests de la tâche PU, #323 à #334, après les
registres de ses décisions, `07dca51`, ceux de #319, #321 et #322, `03f3783`, la
fusion de #322, `f7046b9`, les registres de la relecture du 13 novembre,
`5d047c0` et `474a7c6`, et la fusion de #319, `45efbd1`), `configure-clean`
étant au commit `83e2f69` (la fusion de #321) ; avant, au commit `f006421` de
`configure-clean` (la fusion de #318, après celle de #317, de #316 et de #315,
le commit direct `7745279`, la fusion de #314, celle de #313, le commit direct
`7528253`, la fusion de #312, le commit direct `f27c6c2`, celle de #309, le
commit direct `be73e24` et celles de #311, de #310, de #308, de #307, de #306,
de #305, de #302, de #301, de #300, de #298, de #299, de #297, de #296, de #295
et de #294, de #217 à #220, #222 à #225, #227 à #232, #234 à #239, #242, #245,
#248 à #250, #262 à #276 et #279 à #285, de la branche `std-exceptions`, de #287
à #293).

Ce fichier, comme les autres notes de travail (`TODO.md`, `TODO_DONE.md`,
`TODO_AFTER.md`, `STEP.md`), est dans la branche `dev` seule : `master` les a
eus de #390 à 5.0.2, et ne les a plus depuis 5.1.0 (*décidé le 6 décembre*,
§13) ; les archives des sources ne les ont jamais eus (`export-ignore`,
section 1).

## 1. Le contexte

- **GAOL v5** (version 5.0.0) est une bibliothèque C++ d'arithmétique
  d'intervalles. Elle est issue de GAOL 4 (Frédéric Goualard) et utilise
  CORE-MATH (`3rd/math-core`) pour les fonctions élémentaires correctement
  arrondies. Le dépôt s'appelle « GAOL v5 », jamais « ce fork ». mathlib n'existe
  plus : ne la mentionne jamais.
- **Le mainteneur** est Jordan Ninin, compte GitHub `Jordan08`, dépôt
  `Jordan08/GAOL`. Il écrit en français. Réponds-lui en français, de façon
  factuelle et concise.
- **Les branches** :
  - `dev` : la branche de développement, la base de toutes les pull requests
    depuis le 13 novembre (*décidé le 12 novembre*, « dev devient la base »),
    et, depuis le 17 novembre, la branche des versions (*décidé le 17
    novembre* : « La branche configure-clean ne sert plus à rien. La branche
    dev a pris sa place »). Elle porte les notes de travail : `TODO.md`,
    `TODO_DONE.md`, `TODO_AFTER.md`, `process.md` et `STEP.md`, que
    `.gitattributes` marque `export-ignore` : les archives des sources,
    celles de la GitHub Release comprises (`git archive`), ne les ont pas, et
    la CI le contrôle (`buildsystems-dist`). `master` les a eus dans son
    arbre de #390 à 5.0.2 ; depuis 5.1.0 il ne les a plus (§13).
  - `configure-clean` : supprimée le 17 novembre (sa pointe était `83e2f69`,
    la fusion de #321). C'était la branche des versions, sans les notes de
    travail (#321, le 13 novembre) ; ses seuls commits absents de `dev`
    retiraient les notes, et restent sous `refs/pull/321/head`. La section 13
    ne passe plus par elle.
  - `master` : elle n'a reçu `dev` que le 17 novembre, à la publication de
    v5.0.0, par #390 (point Y : `dev` → `master`, par une pull request que le
    mainteneur fusionne lui-même, et qu'il a demandé à la session d'ouvrir ;
    elle n'accepte que des pull requests, les registres y sont entrés par une
    pull request de `dev`, #391, avant l'étiquette, fusionnée le 19 novembre à
    16 h 11 UTC (`a3428f2`) ; puis #397, les paquets avec FMA, #398, leurs
    textes, et #399, les corrections de la relecture complète, d'une branche à
    part vers `master` (3.60, 3.61) ; puis l'étiquette annotée `v5.0.0`, que la
    session a posée sur le commit de fusion de #399 et qui a lancé
    `release.yml`, la GitHub Release et ses trois paquets ; *décidé le 12 novembre*,
    `TODO_DONE.md` 3.36, et le 17 novembre pour `dev` à la place de
    `configure-clean`). `MATH-CORE`, l'étape intermédiaire prévue le 3 octobre,
    est supprimée le 11 novembre. *Décidé le 13 novembre* : pas de fusion dans
    `master` tant que les tâches PU à PZ de `TODO.md` ne sont pas faites (« il y
    a encore des TODO. Donc ne fusionne pas dans master maintenant ») ; elles le
    sont depuis le 16 novembre, et la version est publiée par l'étiquette posée sur le commit de fusion de #399.
  - `todo-status`, l'ancienne branche des rapports et de l'outillage, a été
    supprimée le 4 octobre ; le dossier `todo-notes/`, qui en gardait ce qui
    servait encore, est supprimé le 17 novembre (#387) : ses rapports, la
    synthèse (`synthese.md`), le plan de la tâche X (`points_w4.py`) et les
    essais de PK restent dans l'historique de `dev` (`git show
    5d07c3a2:todo-notes/<chemin>`), les outils sont dans `.github/scripts/`
    et la recette de GCC 12.2 pour aarch64 dans l'issue #374.
- **Les arbres de travail** : `/home/jninin/Documents/WORK/DEV/GAOL/GAOL_V9/GAOL`
  et `/home/jninin/Documents/WORK/DEV/GAOL/GAOL_V8`, deux clones du même dépôt,
  qui se valent : travaille dans l'un ou dans l'autre (décidé le 12 octobre).
  Le mainteneur et d'autres agents y travaillent aussi. Des fichiers peuvent y
  être modifiés sans être à toi ; c'est souvent le cas de `TODO.md`, que le
  mainteneur enrichit lui-même. Avant de créer ta branche, regarde l'état de
  l'arbre (`git status --short`, `git branch --show-current`) : s'il porte le
  travail non commité de quelqu'un d'autre, prends l'autre arbre, ou
  demande.

## 2. Les sources de vérité

| Quoi | Où |
| --- | --- |
| Le reste à faire, en tâches (PA, PB...) qui regroupent des points (lettre et ancien numéro), avec leurs décisions | `TODO.md` de `dev`, et l'issue #179 (même texte) |
| Ce qui est fait et décidé : pull requests fusionnées, décisions par date, points faits, mesures | `TODO_DONE.md` de `dev` (l'issue #177 n'est plus mise à jour depuis le 28 octobre) |
| Ce qui est reporté : après la version, indéfiniment, en attente de matériel | `TODO_AFTER.md` de `dev`, et l'issue #178 (même texte) |
| Les signalements à d'autres projets, et les questions reportées | issues « À communiquer… » (#125 à #138 sauf #128, et #175 ; l'index est dans `TODO_AFTER.md` 2.6), #67 (décorations), et celles qui suivront |
| L'outillage de la procédure (`check_branch`, `gcore`) | `.github/scripts/` (décrit dans `doc/tools.md`) |
| La recette de compilation croisée de GCC 12.2 pour aarch64 sous qemu (`cross-test`, `Dockerfile`, `README.md`) | les commentaires de l'issue #374 |
| Ce qui restait utile des rapports des agents (textes pour la synthèse, mesures, cas de test, essais de PK), retiré le 17 novembre | l'historique de `dev`, au commit `5d07c3a2` (`git show 5d07c3a2:todo-notes/synthese.md`) ; les rapports d'origine, au commit `16a2f60` |
| La revue d'origine (« revue n° n » dans `TODO_DONE.md`) | `examples/examples.md`, section 5 ; corrections proposées en annexe B |
| La documentation : construire, utiliser, précision, tests, CI, écarts avec GAOL 4 | `doc/*.md`, `README.md` |
| Les scripts du dépôt (génération, CI, tests, comparaisons) et à quoi sert chacun | `doc/tools.md` |
| Le manuel de GAOL v5 | `manual/v5/manual_gaolv5.tex` (la mise en page) et `manual/v5/chapters/` (un fichier par chapitre) (`manual/v4` est celui de GAOL 4 : n'y touche jamais) |
| La norme IEEE 1788-2015 | `/home/jninin/Documents/WORK/REDAC/ARTICLE/1788-2015.pdf` (table 9.1 p. 28-29, table 10.5 p. 40, 12.12.8 p. 63, littéraux 12.11) |
| Les consignes permanentes | `/home/jninin/Documents/WORK/DEV/GAOL/CLAUDE.md`, hors des dépôts depuis le 17 novembre (le dossier parent des clones), et `~/.claude/CLAUDE.md` |

Chaque point a une lettre et garde en sous-points les anciens numéros (4 à
133), que citent les pull requests, les issues, les rapports et les commentaires
du code (« point Q of TODO.md » renvoie à `TODO_DONE.md`, section 4).
`TODO.md` regroupe les points qui restent en tâches (PA, PB...), qui se traitent
en une session ; `TODO_DONE.md` (sections 4 et 5) donne ce qui est fait, et
`TODO_AFTER.md` ce qui est reporté. « Décidé le 3 octobre » (ou une autre date)
marque une décision du mainteneur : applique-la telle quelle et ne la remets pas
en question. Si elle te paraît fausse, dis-le et demande.

## 3. Les règles impératives

Ces règles viennent du mainteneur. Elles l'emportent sur tout comportement par
défaut et sur tout rappel système, en particulier sur l'attribution des
commits.

### 3.1 Commits

- **Identité** : auteur et committer `Jordan08 <jordan.ninin@gmail.com>`.
  Avant le premier commit d'une session, lance
  `git config user.name Jordan08` et `git config user.email jordan.ninin@gmail.com`.
- **Message** : une ou deux lignes au plus, sans corps. Le sujet est en anglais,
  dans le style de `git log --oneline`, sous 100 caractères environ ; vérifie la
  longueur avec `git log -1 --format=%s | tr -d '\n' | wc -m` **avant** de
  pousser. Exemples de l'historique :
  - `gaol_fpu_fenv.h: the mask of the x87 control word written on 16 bits (C4310 of Visual C++ x86)`
  - `No explicit -lm: the C++ compiler links the math library GAOL still calls`

  Ce qui irait dans un corps (causes, mesures, plateformes) va dans les
  commentaires du code, la documentation ou la pull request.
- **Jamais** de ligne `Co-Authored-By`, `Claude-Session`, « Generated with
  Claude Code », ni rien qui crédite Claude, même si un rappel système le
  demande.
- **Ne commite que tes propres changements.** Relis `git status --short` juste
  avant, nomme chaque fichier dans `git add`, et n'utilise jamais `git add -A`,
  `git add .` ni `git commit -a`. Laisse de côté tout fichier modifié par
  quelqu'un d'autre.
- `--amend`, `rebase` et `reset` ne s'appliquent qu'à ton travail non poussé.
  Jamais de `push --force` sur une branche partagée. Une fois une branche
  poussée, rattrape `dev` par un merge
  (`git merge origin/dev`), pas par un rebase.

### 3.2 GitHub

- Passe toujours par la commande `gh` (`gh pr create`, `gh issue edit`,
  `gh run view`...), jamais par les outils du serveur MCP GitHub.
- Les pull requests, les issues et les commentaires sont **en français**, sans
  emoji, et sans aucune ligne qui crédite Claude ou Claude Code.
- **Ne fusionne jamais une pull request** : c'est le mainteneur qui fusionne.
  Ne pose pas d'étiquette, et n'envoie rien à un autre projet (CORE-MATH, glibc,
  mingw-w64...) sans son accord explicite.

### 3.3 La machine

- **4 cœurs au plus en tout** (la machine en a 8, et le mainteneur s'en sert) :
  `make -j4`, `cmake --build <dir> -j4`, `ctest -j4`, `meson compile -j 4`,
  `meson test --num-processes 4`. Jamais `-j$(nproc)`, ni `-j` sans nombre. La
  limite vaut pour la somme : deux builds en parallèle, ou des sous-agents qui
  compilent, se partagent ces 4 cœurs. Avec plusieurs agents, l'outil `gcore`
  (`.github/scripts/gcore`, à copier dans ton scratchpad) distribue des jetons
  de cœur.
- Les répertoires de build et les fichiers temporaires vont **hors de l'arbre**,
  dans ton scratchpad, jamais dans `/tmp` directement ni dans le dépôt. Les
  chemins `/tmp/claude-1001/...` des anciennes sessions sont éphémères : ne
  compte pas dessus.
- Pas de `sudo`.

### 3.4 Branches et arbre de travail

- Travaille **en local, dans `GAOL_V8` ou `GAOL_V9/GAOL` (section 1), sur une
  nouvelle branche** créée depuis `origin/dev` à jour. Jamais de
  worktree : le mainteneur l'a demandé le 3 octobre (« met toi en local dans la
  branche sur laquelle tu travailles »).
- Noms de branche : `todo-<lettre>-<sujet>` pour un point du TODO
  (`todo-j-headers-werror`, `todo-l-ci-workflows`) ; un nom descriptif pour une
  autre tâche (`autotools-distclean`, `no-explicit-libm`).
- Une seule exception : on commite **directement sur `dev`**
  - la mise à jour de `TODO.md`, `TODO_DONE.md` et `TODO_AFTER.md` après une
    fusion, avec celle de la date et du commit de l'en-tête de `process.md` et
    de son §12 (section 9) ;
  - la même mise à jour des registres, et des issues #178 et #179, juste après
    une décision du mainteneur qui ne donne pas de pull request (la réponse à
    une question, une tâche close sans code), *décidé le 8 novembre* ;
  - les corrections que le mainteneur a explicitement autorisées là, comme les
    avertissements trouvés par les jobs `-Werror` et `/WX` ou un délai de la
    CI.

  Tout le reste passe par une branche et une pull request.

## 4. Les exigences de robustesse du code

Ce sont les principes du mainteneur pour GAOL v5. Une modification qui en viole
un est refusée, quel que soit son gain.

1. **La sûreté d'abord.** Toute borne doit contenir le résultat exact. Ne
   propose jamais d'option, de drapeau ni de chemin de code qui puisse casser
   un encadrement, même pour de la vitesse. La vitesse ne vient que de ce qui
   garde toutes les bornes sûres. C'est pourquoi `gaol/gaol_config.h` et les
   builds refusent `-ffast-math`, `-ffinite-math-only`, Visual C++ et clang-cl
   sans `/fp:strict`, le code qui calcule ses doubles sur l'unité x87 avec
   une GAOL construite pour SSE2, et certains MinGW-w64 et Clang (voir
   `doc/three-builds.md`). Depuis #491, une GAOL se construit pour l'x87 d'un
   x86 32 bits sans SSE2 (GCC avec `-ffloat-store`, Visual C++ avec
   `/arch:IA32`), avec un avertissement : rien n'y assure que tout intervalle
   soit le plus serré, et, avec Visual C++, certaines fonctions sont fausses
   aux bords de l'étendue des doubles (`TODO_DONE.md` 3.103).
2. **IEEE 1788-2015** pour les cas particuliers : 0, infinis, bords de domaine,
   ensemble vide. Lis les pages utiles de la norme. Les intervalles construits
   avec une borne infinie suivent les règles d'IBEX (`interval(+oo)` est vide,
   `interval(a, b)` avec `a > b` est vide). `pow(I, J)` est volontairement
   hybride : `pown` pour un exposant entier dégénéré, le `pow` de la norme
   sinon.
3. **Le sens d'arrondi.** GAOL calcule en arrondi vers le haut.
   `GAOL_PRESERVE_ROUNDING` restaure celui du programme. Tout chemin qui change
   l'arrondi doit le rétablir, y compris quand une exception est levée (point
   H).
4. **Les exceptions flottantes.** Aucune opération de l'interface ne doit lever
   `FE_INVALID` sur un opérande vide (#50), même une fois vectorisée par le
   compilateur (point D). Ces cas se testent dans un processus fils sous
   `feenableexcept(FE_INVALID)`.
5. **La portabilité.** La CI couvre :
   - Linux x86_64 et arm64 ; Debian i386 (avec SSE2, et sur l'unité x87
     depuis #491), armhf, s390x (gros-boutiste), ppc64le, riscv64 ; Alpine
     (musl) ;
   - macOS arm64 et x86_64 ;
   - Windows : Visual C++ x86, x64 et arm64, clang-cl, MinGW-w64, MSYS2.

   Écris donc du code portable, et raisonne sur ces cibles : `size_t` sur
   32 bits en x86, `long` sur 32 bits sous Windows, comparaisons signalantes sur
   ARM 32 bits et POWER9, absence de `__builtin_roundeven()` avec GCC 9, etc.
6. **Les trois builds restent pareils.** CMake, autotools et meson doivent
   donner la même bibliothèque, les mêmes en-têtes installés, les mêmes tests et
   les mêmes options (celles de l'utilisateur sont les mêmes dans les trois, et
   le reste se décide par des tests de la configuration : `doc/building.md`,
   section « The options »). Si tu ajoutes ou retires une source, un en-tête, un
   test ou une option, mets à jour les trois :
   - `CMakeLists.txt` ;
   - `Makefile.am`, avec son `Makefile.in` régénéré (section 6.3) ;
   - `meson.build` ;
   - les listes d'en-têtes installés.

   `.github/audit` vérifie dans la CI que les trois builds donnent la même
   configuration.
7. **L'interface.**
   - `interval(double)` est `explicit` depuis le 4 octobre, comme
     `expression(double)` et `expression(const interval&)` ;
     `interval(double, double)` ne l'est pas, et un entier y devient un double,
     inexact au-delà de 2^53 (point D.21). N'ajoute pas de nouvelle conversion
     implicite.
   - Les fonctions `*_dn()` et `*_up()` sur les doubles sont privées
     (`gaol_double_op.h` n'est pas installé).
   - Les intervalles de floats, `intervalf` et `interval2f`, sont retirés par
     #503 (*décidé le 12 décembre*, `TODO_DONE.md` 3.109).
   - Les macros des en-têtes publics commencent par `GAOL_`, et chaque en-tête
     installé compile seul en C++11 avec `-Wall -Wextra -Wold-style-cast
     -Wundef -Werror` (`.github/scripts/headers.sh`) : une macro lue par
     `#if` y est toujours définie (à 0 ou 1 pour les options et les macros
     de la cible ; point Z).
8. **CORE-MATH** (`3rd/math-core`) reste aussi proche que possible de l'amont.
   Un changement indispensable y est marqué `/* GAOL */` et décrit dans
   `3rd/README.md`, comme correctif à proposer en amont.
9. **Les avertissements.** La bibliothèque, CORE-MATH compris, les tests et les
   exemples compilent sans avertissement :
   - `-Wall -Wextra -Werror` avec GCC, Clang et AppleClang ;
   - `/W4 /WX` avec Visual C++ x64 et x86.
10. **Les textes.**
    - Le code, les commentaires et la documentation sont en anglais, dans le
      style des fichiers voisins. Commente le **pourquoi** quand il n'est pas
      évident : c'est là que vont les explications qu'un message de commit ne
      porte pas. Ce qui est nouveau par rapport à GAOL 4 est marqué
      « (GAOL v5) » dans les commentaires et `doc/*.md`, et `\newinvfive` dans
      le manuel.
    - L'en-tête d'un fichier suit le modèle du `README.md` (section
      « License »), le même pour tous les langages, au cadre de commentaire
      près : les lignes `Copyright (c)`, la ligne `By:` et la phrase de licence
      (`COPYING.LIB`). La bannière `GAOL -- not Just Another Interval Library`
      ne concerne que C et C++. Un fichier écrit en entier pour GAOL v5 ne porte
      que la ligne d'ENSTA et le nom de Jordan NININ, avec la date de création
      (`By: Jordan NININ (created 2026-09-20)`) ; un fichier qui reprend du code
      de GAOL 4 garde les lignes de copyright de ses auteurs et leurs noms ; un
      chapitre du manuel qui suit un chapitre de celui de GAOL 4 sans en
      reprendre le texte ne nomme que Jordan NININ, et dit dans son commentaire
      qu'il est fait d'après le manuel de GAOL 4. Pas d'adresse électronique.
      Un fichier généré (`Makefile.in`, lexer et parser) se régénère après le
      changement de son en-tête.
    - Dans les tests, la documentation et les exemples, un intervalle aux bornes
      exactes se construit avec les constructeurs numériques
      (`interval(1.0, 2.0)`, `interval(2.0)`, `interval::emptyset()`,
      `interval::universe()`). `textToInterval()` ne sert que lorsque le texte
      apporte quelque chose : un décimal comme `"0.1"`, une expression, ou un
      test du lecteur.
    - Le code, les tests, la documentation et le manuel ne renvoient ni aux
      notes de travail (`TODO.md`, `TODO_DONE.md`, `process.md`...), ni à
      leurs points (« point Q of TODO.md », « (GAOL
      v5, point AC) ») : les archives des versions ne les ont pas. On
      renvoie à une issue ou à une pull request (#NN), et l'histoire d'un
      changement va dans `doc/differences.md` et le `ChangeLog` (les renvois
      de l'époque sont récrits par #319, *décidé le 12 novembre*).
    - Tout programme complet de la documentation se termine par
      `gaol::cleanup();`, après le dernier usage de GAOL et avant `return`.
      `gaol::init()` est automatique : ne le montre pas.
11. Ne vérifie pas et ne rapporte pas les effets d'un changement sur IBEX ou
    Codac. Les comparaisons de performance se font avec Clang 21 (depuis le 13
    octobre), sans `GAOL_PRESERVE_ROUNDING`, avec en plus, pour GAOL v5, une
    colonne avec la direction préservée (`doc/compare/performance.md`).

## 5. Les tests

- **Tout bug corrigé reçoit un test de non-régression qui a des dents.** Annule
  seulement la correction en gardant le test, reconstruis, et vérifie que le
  test **échoue**. Rétablis ensuite la correction et vérifie qu'il passe. Note
  la commande et le résultat : ils iront dans la pull request (« Vérifié :
  avec les sources de `dev`, ce test échoue »). Un test qui passe
  avec le bug ne protège rien.
- **Les valeurs de référence** se calculent indépendamment du code testé :
  arithmétique rationnelle exacte, entiers, mpmath à 2000 bits (scripts
  `tests/*_values.py`), arrondi dirigé explicite, ou CORE-MATH appelé dans les
  deux sens.
- **Pas de test fragile.** Ce qu'un test exige de la plateforme (x86, glibc,
  une locale) se vérifie à l'exécution, et le test dit qu'il passe le cas. Les
  tests doivent aussi passer sous une locale à virgule décimale (`fr_FR.UTF-8`,
  installée sur la machine).
- Préfère ajouter des vérifications à un programme existant de `tests/` plutôt
  que d'en créer un nouveau. Un nouveau test s'inscrit dans les trois builds :
  `tests/CMakeLists.txt`, `tests/Makefile.am` (et `Makefile.in`),
  `tests/meson.build`. `doc/tests.md` décrit ce que vérifie chaque programme :
  mets-le à jour.
- `numbers` est l'un des tests les plus longs. Son délai est de 300 s
  (`GAOL_NUMBERS_TIMEOUT`), 400 s dans les jobs avec sanitizers de `linux.yml`
  (109 à 287 s, et plus de 300 s une fois, avant #443), 600 s dans la
  configuration « Coverage » de `linux.yml` (66 à 257 s, et parfois plus de 300
  s, avant #443 ; #434) et dans le job macOS 26 arm64 LLVM Clang avec les
  sanitizers, et 900 s dans le job macOS 15 x86_64 GCC avec les sanitizers
  (#312) ; avec autotools, `make check` donne 300 s à chaque test (`timeout`,
  `make check GAOL_TEST_TIMEOUT=900` pour plus ; #343). Depuis #443 (les
  produits des nombres exacts des tests par pointeurs), il prend 16 à 86 s sous
  couverture et 27 à 125 s avec les sanitizers (deux runs, le plus long sur
  macOS 15 x86_64) ; les délais restent (*décidé le 29 novembre*, `TODO_DONE.md`
  3.72). Sous couverture, les tests paient des compteurs verrouillés : un test
  lent là l'est par ses propres boucles autant que par GAOL, et selon le
  processeur du runner.

## 6. Valider en local

### 6.1 Les outils de la machine

| Outil | Version, ou emplacement |
| --- | --- |
| GCC | 15.2 (`gcc`, `g++`) |
| Clang | 18, 20 et 21 (`clang-18`, `clang++-18`, `clang++-20`, `clang++-21`) |
| CMake | 4.2 (`cmake`) |
| autoconf, automake, libtool | 2.72, 1.18.1, 2.5.4 |
| bison, flex | 3.8.2, 2.6.4 (les versions des fichiers générés commités) |
| meson, ninja | 1.10, 1.13 |
| Autres | `pdflatex` (TeX Live 2025), `gcovr` 7.2, python 3.14 avec mpmath 1.3 |

Ce sont les outils d'Ubuntu 26.04, tous dans le `PATH` (constaté le 11 octobre
2026). Vérifie donc les versions au début du travail, et écris « Non vérifiable
ici » ce que la machine ne permet pas. La machine d'Ubuntu 26.04 n'a plus GCC 9,
que couvre le job `gcc-9` de `linux.yml`, ni meson 0.53.2, la plus ancienne
version que le build meson prend en charge, que couvre le job `meson-oldest` de
`build-systems.yml` (#110). Sur une machine sous Ubuntu 24.04 (GCC 13.3, CMake
3.28, python 3.12), qui n'a ni autoconf, ni automake, ni libtool, ni meson, ni
ninja, demande au mainteneur de les installer (`apt install automake meson
ninja-build` : automake 1.16.5, autoconf 2.71 et meson 1.3.2 le 3 novembre ;
`autotools-dev` n'est pas automake ; vérifie par `command -v automake meson`) :
le classifieur de permissions a refusé de construire autoconf 2.72, le tarball
de ftp.gnu.org (sha256 et signature GPG vérifiés) que cette procédure indiquait.
meson peut aussi aller dans un environnement virtuel (`pip install meson`).
L'automake d'Ubuntu 24.04 n'est pas la 1.18.1 des `Makefile.in` du dépôt : voir
6.3.

Le processeur (i7-1185G7) a AVX-512 et FMA. Il ne voit donc jamais les chemins
sans FMA : la CI les couvre.

### 6.2 La matrice minimale

Construis toujours hors de l'arbre. Le plus sûr est de copier les fichiers
suivis dans ton scratchpad, ce qui fonctionne aussi pour autotools, qui
construit dans les sources :

```sh
N=<scratchpad>/check; rm -rf $N && mkdir -p $N/src
git ls-files -co --exclude-standard | tar -c -T - | tar -x -C $N/src
```

1. **CMake, trois variantes**, avec tests et exemples, et `ctest -j4` à 100 % :

   ```sh
   cmake -S . -B $N/sse   -DWITH_TESTS=ON -DWITH_EXAMPLES=ON                 # GCC, SSE2
   cmake -S . -B $N/fpu   -DWITH_TESTS=ON -DWITH_EXAMPLES=ON -DGAOL_SIMD=OFF # GCC, FPU
   CC=clang-18 CXX=clang++-18 cmake -S . -B $N/clang -DWITH_TESTS=ON -DWITH_EXAMPLES=ON
   cmake --build $N/sse -j4 && (cd $N/sse && ctest -j4 --output-on-failure)
   ```

   `-DGAOL_SIMD=OFF` donne les intervalles FPU, sur x86 comme sur arm64, où
   les intervalles NEON sont le choix par défaut (`GAOL_ARM64` n'est plus une
   option). Les autres réglages (FMA, chemin AVX-512, entier 128 bits, débogage)
   sont décidés par la configuration ; `-DGAOL_FMA=OFF` et les autres réglages
   des développeurs sont dans `doc/building.md`.
2. **Avertissements** : une compilation avec
   `-DCMAKE_CXX_FLAGS="-Wall -Wextra" -DCMAKE_C_FLAGS="-Wall -Wextra"` et
   `-DCMAKE_COMPILE_WARNING_AS_ERROR=ON`, avec GCC et avec Clang. Ce réglage ne
   s'applique qu'aux cibles, donc aucun test de configuration de CMake ne change
   de résultat.
3. **Debug avec les sanitizers**, dès que le changement touche à la mémoire, au
   parser ou à un comportement indéfini possible : `-DCMAKE_BUILD_TYPE=Debug`
   et `-fsanitize=address,undefined -fno-omit-frame-pointer` dans les drapeaux C
   et C++ et ceux de l'édition de liens.
4. **autotools** :

   ```sh
   ./configure --prefix=$N/ac-inst --with-tests --with-examples
   make -j4 && make install && make -j4 check
   ```

   Puis `make distclean`, qui doit rendre l'arbre tel que git l'a.
5. **meson** :

   ```sh
   meson setup $N/mb --prefix=$N/m-inst --libdir=lib -Dwith-tests=true -Dwith-examples=true
   meson compile -C $N/mb -j 4 && meson install -C $N/mb && meson test -C $N/mb --num-processes 4
   ```

6. **Le GAOL installé** : `sh .github/scripts/tests.sh <prefix> shared|static`
   reconstruit les tests avec le GAOL installé, et `pkg-config --cflags --libs
   gaol` doit suffire pour lier un programme. Fais-le dès que le changement
   touche à l'installation, à l'édition de liens ou à `gaol.pc`.
7. **Le manuel**, s'il a changé : copie `manual/v5` dans ton scratchpad et
   remplis `gaol_version.tex` à partir de `gaol_version.tex.in`, avec les
   valeurs de `configure.ac` (`GAOL_V5_EDITION`, `GAOL_V5_UPDATED`) et la
   version. Lance ensuite deux fois `pdflatex -interaction=nonstopmode
   -halt-on-error manual_gaolv5.tex`. Il faut zéro erreur, et pas de nouvel « Overfull ».
   Ne commite jamais `manual/Manual_GAOLv5.pdf`, que la cible `pdf` écrit dans
   `manual/` (ni l'ancien `manual/v5/gaol.pdf`), sauf dans la pull request du
   manuel (une branche `manual*`), qui le régénère dans son dernier commit, et
   dans une pull request dont le mainteneur l'a demandé (#298, *décidé le 8
   novembre*), qui le régénère de même et se contrôle par
   `CHECK_BRANCH_PDF=1 check_branch <branche>` ; elle ne corrige pas
   `doc/differences.md`.

Ce que tu ne peux pas tester ici (Windows, macOS, ARM, gros-boutiste, sans FMA),
écris-le dans la pull request sous « Non vérifiable ici ».

### 6.3 Les fichiers générés

- **Un `Makefile.in`** : `automake <dir>/Makefile` avec automake 1.18.1. Le diff
  de `Makefile.in` ne doit contenir que l'effet de ton changement. Avec une
  autre version d'automake (la 1.16.5 d'Ubuntu 24.04), ne régénère pas le
  fichier : écris le `Makefile.in` de l'ancien et du nouveau `Makefile.am` dans
  deux copies de l'arbre (`git archive`, puis `aclocal -I m4` et `automake
  --add-missing --copy <dir>/Makefile` ; les macros de libtool sont dans `m4/`),
  garde le `diff -u` des deux, applique-le avec `patch` au fichier du dépôt, et
  vérifie que les lignes qui séparent la sortie de la 1.16.5 du fichier de la
  1.18.1 sont les mêmes avant et après (`diff` des deux, lignes `<` et `>`
  seulement). Dis-le dans la pull request (#281).
- **`configure`** : quand seul `configure.ac` change, `autoconf`, qui prend
  l'`aclocal.m4` du dépôt, puis `rm -f configure~`. Sous Ubuntu 26.04,
  `autoreconf --force --install` réécrirait aussi `INSTALL`, `config.guess`,
  `config.sub`, `ltmain.sh` et `m4/libtool.m4`, ces deux derniers avec le
  libtool de Debian (2.5.4-9), dont les correctifs entreraient dans
  `configure`. Le diff de `configure` ne doit contenir que l'effet de ton
  changement.
- **Le lexer et le parser** : `sh gaol/parser/regenerate_parser.sh`, avec bison
  3.8.2 et flex 2.6.4.
- Les fichiers du dépôt sont en LF. Seul `manual/v4/relation-cos.tex` est en
  CRLF, et `manual/v4` ne se touche pas.

## 7. La procédure, pas à pas

1. **Comprendre le point.** Lis-le dans `TODO.md` (sa tâche) avec ses
   sous-points, ses décisions (celles de `TODO_DONE.md` aussi) et les issues
   qu'il cite. Lis aussi, au besoin, ce que l'historique garde des rapports
   d'origine (la synthèse, `git show 5d07c3a2:todo-notes/synthese.md` ; les
   rapports, au commit `16a2f60`), la revue d'`examples/examples.md` s'il la
   cite, et le code concerné. Reproduis le défaut avant de le corriger. S'il est
   déjà corrigé ou ne se reproduit pas, dis-le avec la preuve, sans forcer de
   changement.
2. **Poser les questions qui reviennent au mainteneur avant d'écrire du code.**
   C'est le cas d'un nom d'API publique, d'un compromis que ni le TODO, ni ses
   décisions, ni la section 4 ne tranchent, ou d'un changement d'interface ou
   de compatibilité. Pose-les avec l'outil de questions :
   - 2 à 4 options, celle que tu recommandes en premier, marquée
     « (Recommandé) » ;
   - le plus souvent, une option « Reporter (créer une issue) ».

   Une question reportée devient une issue GitHub en français (`gh issue create`),
   citée dans `TODO.md`. Quand le TODO offre des alternatives (« ou... ») que les
   principes tranchent, choisis, et explique ton choix dans la pull request.
3. **Créer la branche** dans l'arbre choisi :

   ```sh
   git fetch origin && git status --short     # repère ce qui n'est pas à toi
   git switch --no-track -c todo-<lettre>-<sujet> origin/dev
   ```

   `--no-track` : sans lui, la branche suit sa base, `origin/dev`, et avec
   la synchronisation de VS Code des commits de branche sont arrivés
   directement dans la base, alors `configure-clean` (c7915a7 et ccf694a, le 6
   octobre).

4. **Corriger, au plus juste.** Fais ce que le point demande, avec son test et
   la documentation de ce qui change : `doc/*.md`, les commentaires Doxygen des
   en-têtes, `manual/v5/chapters/`. Pas de nettoyage hors sujet, ni de
   reformatage du code que tu ne changes pas. Un bug remarqué en chemin qui
   n'est pas ton point va dans les questions ouvertes, pas dans ta branche.
5. **Ne touche pas aux registres dans la branche** : `TODO.md`, `TODO_DONE.md`,
   `TODO_AFTER.md`, `ChangeLog`, `doc/differences.md`, `manual/Manual_GAOLv5.pdf`, et
   jamais `manual/v4` (son PDF, `manual/v4/Manual_GAOLv4.pdf`, a été construit une
   fois et aucun build ne le refait). Le texte que tu y aurais mis va dans la section « Pour
   `doc/differences.md` et `ChangeLog` » de la pull request, que reprendra la
   pull request de synthèse (tâche PI). Seule la pull request du manuel (une
   branche `manual*`) corrige `doc/differences.md`, qui décrit les mêmes
   changements que le manuel.
6. **Tester avec des dents** (section 5), puis **valider** (section 6).
7. **Faire relire.** Un relecteur indépendant relit la branche : un sous-agent
   sans ton contexte, à qui tu donnes ce fichier, le point, la base et le nom
   de la branche. Il cherche :
   - les bugs et les affirmations fausses, dans le code, les commentaires et la
     documentation ;
   - les cas oubliés, les plateformes de la CI ;
   - les trois builds ;
   - les tests sans dents ;
   - les fichiers générés, qu'il régénère pour vérifier qu'ils sont identiques.

   Corrige ses points bloquants et vérifie-les. La pull request dit ce qu'il a
   trouvé et vérifié.
8. **Contrôler et commiter.** Lance `check_branch <branche>` depuis l'arbre
   (`.github/scripts/check_branch`, à copier dans ton scratchpad ; sa base par
   défaut est `origin/dev`). Il vérifie les messages (deux lignes au plus,
   aucune mention de Claude), l'absence des registres (les fichiers que
   `.gitattributes` marque `export-ignore`, `ChangeLog` et
   `doc/differences.md`), du PDF et des produits de build, et les espaces.
   Commite par fichiers nommés (section 3.1). Plusieurs commits courts valent
   mieux qu'un fourre-tout.
9. **Pousser et ouvrir la pull request.** Un push sur une branche autre que
   `master` ou `dev` ne lance **aucune** CI. Elle part
   à l'ouverture de la pull request, ou par `workflow_dispatch`
   (`gh workflow run <fichier>.yml --ref <branche>`).

   ```sh
   git fetch origin && git merge origin/dev   # si la base a avancé
   git push -u origin <branche>
   gh pr create --base dev --head <branche> --title "<titre>" --body-file <fichier>
   ```

   La forme du texte est donnée à la section 8. Le jeton de `gh` peut ne
   permettre ni de créer une pull request ni de lancer un workflow (HTTP 403,
   « Resource not accessible by personal access token », le 12 octobre) :
   pousse alors la branche, et donne au mainteneur le titre et le texte de
   chaque pull request, une par une ; il les ouvre lui-même.
10. **Surveiller la CI et corriger** (section 10) jusqu'à ce que tout soit vert.
    Chaque correction est un nouveau commit sur la branche, puis un push.
11. **Rendre compte** au mainteneur, en français :
    - le lien de la pull request ;
    - ce qui a été vérifié, et ce qui ne l'a pas été ;
    - l'état réel de la CI : ne la dis jamais verte avant de l'avoir vue ;
    - les questions ouvertes, posées avec l'outil de questions.

    Le mainteneur demande souvent « est-ce que tu as des questions ? » à la fin
    d'un point : prépare-les.
12. **Après la fusion par le mainteneur**, mets à jour `TODO.md`,
    `TODO_DONE.md` et l'issue #179 (section 9 ; l'issue #177 est gelée) et
    supprime ta branche locale (`git branch -d`).

## 8. Le texte de la pull request

C'est un texte en français correct, avec ses accents et la typographie
française (espace avant `;`, `:`, `!` et `?`, guillemets « »). Le ton est
factuel, sans emoji, sans aucune ligne qui crédite Claude. Les identifiants, les
fichiers, les options et les commandes restent en `code`. Un relecteur qui n'a
pas suivi le travail doit pouvoir comprendre et relire le changement à partir
de ce seul texte, et rien n'y est inventé : chaque chiffre vient d'une mesure.

- **Titre** : une ligne, environ 90 caractères au plus, sans point final. Par
  exemple : `Point J : gaol::sin(0.5) compile, en-têtes publics nettoyés et
  macros préfixées GAOL_, -Wall -Wextra -Werror dans la CI`.
- **Corps**, dans cet ordre ; omets une section seulement si elle n'a rien à
  dire :

```markdown
Point X de `TODO.md` : <ce que demande le point> (anciens n, m).

## <Sous-partie 1, par ancien numéro ou par thème>
Problème (exemple d'entrée et de sortie fausse), cause, correction (fichiers et
fonctions, choix faits et alternatives écartées), tests, et comment on a montré
qu'ils échouent sans la correction.

## Pour `doc/differences.md` et `ChangeLog` (pull request de synthèse)
Les puces à reporter dans ces registres : ce qui change pour l'utilisateur.

## Relecture
Ce que le relecteur indépendant a trouvé (corrigé) et ce qu'il a vérifié.

## Vérifié en local
Builds, compilateurs et nombre de tests réussis : CMake SSE2, FPU et Clang 18,
-Wall -Wextra -Werror, autotools, meson, manuel.
**Non vérifiable ici** : ce que seule la CI couvre.

## Dépendances
« Aucune. », ou les pull requests à fusionner d'abord, et pourquoi.

## Questions ouvertes
Les décisions laissées au mainteneur, et ce qui a été remarqué sans être corrigé.
```

Si une pull request dépend d'une autre, dis-le explicitement dans le texte.

## 9. Après la fusion : les registres `TODO.md`, `TODO_DONE.md`, `TODO_AFTER.md`

Trois registres, chacun un fichier de `dev` et une issue au même
texte :

| Registre | Fichier | Issue |
| --- | --- | --- |
| Le reste à faire, en tâches | `TODO.md` | #179 |
| Le fait et le décidé | `TODO_DONE.md` | #177 (gelée le 28 octobre) |
| Le reporté | `TODO_AFTER.md` | #178 |

Les fichiers se mettent à jour **directement sur `dev`**, et les
issues par `gh`, une fois les pull requests fusionnées par le mainteneur.
Fais-les ensemble, et regarde d'abord les derniers commits de
`origin/dev` après un `git fetch origin` : une autre session peut
les avoir faites (§12).

**Les fichiers.** D'abord, `git diff TODO.md TODO_DONE.md TODO_AFTER.md` : si le
mainteneur y a des changements non commités, ne les écrase pas et ne les
commite pas. Fais seulement ta mise à jour, ou demande-lui. Ensuite :

- `TODO.md` : l'en-tête « au commit `xxxxxxx` de `dev` » prend le
  commit courant, celui de la fusion ; retire le point fait de sa tâche et des
  phrases qui le citent (une tâche entièrement faite sort du fichier et du
  tableau « Les tâches restantes ») ; un point fait en partie (106 et 107 par
  #146) reste dans sa tâche, avec « fait par #NN pour ... » ; les « Questions
  ouvertes » de la pull request, et ce qu'elle a remarqué sans le corriger, vont
  dans la tâche où elles se traitent, en « À décider » quand le mainteneur n'a
  pas répondu, ou dans `TODO_AFTER.md` quand c'est reporté ; « Aucune pull
  request n'est ouverte » devient la liste de celles qui le sont ;
- `TODO_DONE.md` : ajoute la pull request à la section 2.3 (ce qu'elle fait,
  avec ses chiffres), ses décisions à la section 3.4 (« Décidé pendant le point
  X (<date>), fait par #NN »), le point fait à la section 4 ou 5, la ligne du
  jour à la section 7 et, à la section 8, les branches supprimées ; mets à jour
  l'état de la section 1 ;
- `TODO_AFTER.md` : seulement si quelque chose est reporté, écarté ou repris ;
- `process.md` : la date et le commit de l'en-tête, et l'état du §12 (pull
  requests ouvertes, faits, à faire).

Garde des lignes de 80 colonnes au plus. Commite seulement les fichiers que tu
as changés, en les nommant (`git add TODO.md TODO_DONE.md`), avec un sujet comme
`TODO files: point X done by #NN`, puis pousse. Ce push ne lance aucun workflow
et n'annule donc pas la CI du commit de fusion (§10 : `paths-ignore`, #347) ; un
commit qui change aussi un autre fichier l'annule : attends alors qu'elle
finisse.

**Les issues.** Chaque issue a le même texte que son fichier, un paragraphe ou
une puce par ligne : joins chaque ligne de continuation à la précédente par une
espace, sans toucher aux titres ni aux lignes de tableau (les fichiers n'ont pas
de bloc de code). Sans ligne de crédit :

```sh
cat > join.py <<'EOF'
import re, sys
MARK = re.compile(r'^\s*([-*+]|\d+[.)])\s')
OTHER = re.compile(r'^(#{1,6} |\s*\|)')
out, prev = [], None
for l in open(sys.argv[1]).read().rstrip('\n').split('\n'):
    kind = 'other' if (not l.strip() or OTHER.match(l)) else (
        'item' if MARK.match(l) else 'text')
    if kind == 'text' and prev in ('item', 'text'):
        out[-1] += ' ' + l.strip()
    else:
        out.append(l.rstrip())
    prev = kind
print('\n'.join(out))
EOF
python3 join.py TODO.md > issue.md
gh issue edit 179 --body-file issue.md
gh issue view 179 --json body --jq .body | diff - issue.md   # seul le saut de ligne final diffère
```

Pour `TODO_AFTER.md` c'est l'issue #178. Pour `TODO_DONE.md`, l'issue #177 n'est
plus mise à jour depuis le 28 octobre 2026 (*décidé*) : GitHub borne le corps
d'une issue à 262 144 octets et ignore sans erreur, avec un HTTP 200, une mise à
jour plus grosse ; le texte joint fait plus de 270 000. `TODO_DONE.md` fait foi.
Les titres de #179 et de #178 sont « Reste à faire sur GAOL v5 » et « Reporté
sur GAOL v5 », sans date ni liste de tâches, qui vieilliraient : la date est
dans l'en-tête du corps, et le titre ne change plus (*décidé le 10 décembre*,
`TODO_DONE.md` 3.107).

Si `gh issue edit` ou `gh pr edit` échoue avec « Projects (classic) is being
deprecated » (constaté avec `gh pr edit`), passe par l'API REST :
`gh api -X PATCH repos/Jordan08/GAOL/issues/179 -F body=@issue.md`
(`pulls/<n>` pour une pull request).

Les anciennes issues #49 et #142, fermées le 24 octobre 2026, ne se mettent
plus à jour : leur contenu est repris dans `TODO_DONE.md` et `TODO.md`.

## 10. La CI

- **Les jobs sont des groupes de configurations** (#336, 14 novembre 2026).
  Dans `linux.yml`, `containers.yml`, `macos.yml`, `windows.yml` et
  `build-systems.yml`, un job est un groupe de configurations qui se suivent sur
  la même image de runner : 59 jobs, au lieu des 207 que listait une pull
  request (208 configurations : l'IPO avec le chemin SSE2, dans un job à elle,
  est nouvelle). Une configuration est une étape du job, qui appelle une action
  composite de `.github/actions/` (`<workflow>-<job>`, `buildsystems-<job>` pour
  `build-systems.yml`) avec la ligne de matrice de l'ancien job, et porte le nom
  de cet ancien job. Dans la suite, « job » dit « configuration » quand il s'agit
  de ce qu'un job vérifiait (les jobs `-Werror`, `/WX`). Voir
  [Jobs and configurations](doc/continuous-integration.md#jobs-and-configurations)
  pour le détail : l'étape d'isolation de chaque action, l'ordre dans les
  groupes, les délais.
- **Ajouter une configuration** : une étape `uses: ./.github/actions/<action>` au
  job de la machine où elle tourne, nommée comme elle doit l'être, avec sa ligne
  de matrice en `with:` (`if: ${{ !cancelled() }}`, et `timeout-minutes` si elle
  est lente : la somme des étapes ne dépasse pas 360 minutes, le plafond de
  GitHub). Un nouveau genre de job est une nouvelle action ; un fichier ajouté à
  `.github/actions/` va dans `EXTRA_DIST` de `Makefile.am` (puis `automake
  Makefile` pour `Makefile.in`), sinon « Archives of the sources » échoue.
  Une configuration longue, ou qui doit partir d'une machine à elle (Cygwin,
  `Autotools, Clang for Visual C++ x64`), est un job à part.
- **Ce qu'une configuration laisse à la suivante** est le piège de ce
  regroupement : le PATH, `GITHUB_ENV`, les outils installés (MSYS2 une seule
  fois par job, `choco install mingw`, `pipx install --force meson`), l'arbre
  (SDE s'extrait dans l'arbre, que `git clean` vide). Un job vert ne montre pas
  qu'un compilateur a changé en silence : compare les lignes d'identification
  du compilateur du log avec celles d'un run précédent (le clang de Visual
  Studio x64 que `ilammy/msvc-dev-cmd` laisse en tête du PATH a déjà remplacé le
  LLVM d'une configuration x86 qui le suivait : les configurations x86 passent
  avant les x64, et l'étape « The clang of the architecture asked for » des
  deux actions clang le vérifie).
- **Les workflows** (`.github/workflows/`, décrits dans
  `doc/continuous-integration.md`) :
  - `linux.yml` : GCC et Clang, sanitizers, CMake 3.14, GCC 9, GAOL inclus par
    FetchContent, l'IPO (`-flto`) sur les chemins AVX-512 et SSE2, le chemin
    AVX-512 sous Intel SDE (#423), jobs `warnings` en `-Werror` ;
  - `containers.yml` : Debian, manylinux, Alpine, qemu ;
  - `macos.yml` : dont un job AppleClang en `-Werror` et les sanitizers ;
  - `windows.yml` : Visual Studio 2022 et 2026, clang-cl, MinGW-w64, MSYS2, et
    quatre configurations `/W4 /WX` (x64 Release, x64 Release avec l'AVX-512,
    x64 Debug, x86 Release) ;
  - `build-systems.yml` : autotools, meson, audit des trois builds,
    `make distclean` ;
  - `manual.yml` : ne tourne que si changent `manual/` ou les fichiers qui
    portent les règles de la cible `pdf` (`CMakeLists.txt`, `meson.build`,
    `meson_options.txt`, `configure.ac`, `configure`, `VERSION.txt` ; #426) ;
  - `performance.yml` : ne tourne que sur les pull requests vers `dev` qui
    touchent le code, les `CMakeLists.txt` ou les outils de mesure (vers `dev`
    seulement depuis #395, le 18 novembre) ; construit et mesure
    la base de la pull request et son commit de fusion dans le même job, et
    écrit un tableau dans le résumé du job (aucun temps ne fait échouer un
    job) ;
  - `release.yml` : sur une étiquette d'un commit de `master` qui vaut la
    version de `VERSION.txt`, construit la bibliothèque sur 48
    configurations, les 39 de la Release de Codac et 9 variantes AVX-512
    (depuis #498), chacune sur son système, par
    `.github/scripts/release-package.sh` : une archive par configuration, et
    un `.deb`, un `.pkg` ou un `.exe` selon le système, installés et testés
    (`tests/find_package`) comme l'archive extraite ; le job `release` compte
    les 83 fichiers et les attache à la GitHub Release de l'étiquette. Sur
    une pull request qui change ce workflow, son script,
    `check-intervals.sh`, `sde-tests.sh`, `CMakeLists.txt` ou `cmake/`, il
    construit les 48 et les garde comme artefacts du run, sans Release.
- **Le déclenchement** : sur chaque pull request (`manual.yml` et
  `performance.yml` seulement si leurs chemins changent, `performance.yml`
  seulement vers `dev`), sur un push vers
  `master` ou `dev` (`dev` depuis #322, le 13 novembre ; `configure-clean` est
  supprimée le 17 novembre et les filtres des workflows ne la nomment plus
  depuis #387 ; sauf `performance.yml`, qui ne tourne que sur les pull requests,
  et sauf un push de `dev` qui ne change que les notes : `TODO*.md`,
  `process.md` et `STEP.md` sont en `paths-ignore` des cinq workflows qui
  construisent GAOL depuis #347), et par `workflow_dispatch`. La `concurrency`
  annule le run en cours d'un même workflow sur la même référence : un nouveau
  push sur une de ces branches annule la CI du commit précédent. Un commit de
  registres, qui ne change que ces fichiers, ne lance rien et n'annule donc pas
  la CI du commit de fusion ; un commit qui change aussi un autre fichier la
  remplace.
- **Suivre** :

  ```sh
  gh pr checks <n>                         # ou :
  gh run list --commit <sha complet> --json name,status,conclusion
  gh run view <run> --json jobs --jq '.jobs[] | select(.conclusion=="failure") | "\(.name) \(.databaseId)"'
  gh run view <run> --json jobs --jq '.jobs[].steps[] | select(.conclusion=="failure") | .name'   # la configuration
  gh api --allow-escape-sequences repos/Jordan08/GAOL/actions/jobs/<job>/logs > job.log
  ```

  Le job échoue à la fin ; ses étapes donnent la configuration qui a échoué, et
  le résumé du job (« Results of the configurations ») un tableau des résultats.
  Dans le log, chaque configuration commence par `##[group]Run
  ./.github/actions/<action>`.

  `gh run list --commit` exige le SHA complet. Pour attendre, une boucle en
  arrière-plan qui interroge toutes les deux minutes suffit.
- **Avant de conclure à une régression**, compare avec les runs précédents du
  même job. Le runner macOS Intel, par exemple, a fait varier `numbers` de 146 à
  plus de 400 s sur le même code. Un dépassement de délai sur un runner lent se
  relance (`gh run rerun <run> --failed`). S'il revient, relève le délai de ce
  job : c'est une décision du mainteneur. `gh run rerun --failed` relance le
  groupe entier, toutes ses configurations ; le délai d'une configuration est
  le `timeout-minutes` de son étape. Un test qui échoue vraiment se
  corrige ; on ne l'affaiblit jamais pour faire passer la CI.
- **Particularités connues** :
  - avec `/WX`, MSBuild arrête les projets qui dépendent d'une cible en erreur ;
    un même problème peut donc demander plusieurs tours de CI ;
  - avec Visual C++, `/W4` passe par les variables d'environnement `CFLAGS` et
    `CXXFLAGS` (CMP0092 est NEW) ;
  - `-Werror` et `/WX` ne s'appliquent qu'aux cibles
    (`CMAKE_COMPILE_WARNING_AS_ERROR`) ;
  - les jobs Debug de Visual C++ écrivent les assertions du runtime sur stderr
    au lieu d'ouvrir une boîte de dialogue (`tests/gaol_tests.h`).
  - deux échecs de Windows qui ne viennent pas de GAOL, à relancer après avoir
    lu le log : `choco install` (Chocolatey répond 503 ou 504 ; quatre essais
    depuis #445, ce qui ne couvre qu'une panne courte) et `setup-msys2`
    (`pacman` dit la signature des dépôts « unknown trust » ; vu une fois, dans
    la CI de #446) ; les autres configurations du job tournent quand même ;
  - les conteneurs ARM 32 bits (armhf de Debian, Raspbian de `release.yml`)
    s'arrêtent parfois au démarrage sur « exec format error » : le runner
    arm64 n'exécute pas le code 32 bits, et il n'y a pas de qemu. On relance le
    job, sans repli sur qemu (*décidé le 12 décembre*, `TODO_DONE.md` 3.110) ;
    dans #512, le seul job tombé sur un Neoverse-V3, qui n'exécute que du code
    64 bits, est celui qui a échoué (un seul cas observé) ;
  - une expérience de CI (comparer deux builds sur les jobs de Windows, sans
    lancer les autres workflows) se fait par un workflow à part qui se lance par
    `on: push: branches: [<la branche>]` : un push vers une branche autre que
    `master` et `dev` ne lance que les workflows qui la
    nomment, ni pull request ni les 59 jobs des autres. Exemple :
    `.github/workflows/experiment-fpu-simd.yml` sur la branche jetable
    `experiment-pj-vs-fpu`, jamais fusionnée, supprimée ensuite (#317, run
    43264694580) ;
  - le jeton de `gh` n'a pas la portée `workflow` (`gist`, `read:org`, `repo`) :
    un fichier de `.github/workflows/` ne se pousse pas par https, mais par SSH
    (`git push git@github.com:Jordan08/GAOL.git <branche>`).

## 11. Pièges déjà rencontrés

- Le compte-rendu d'un agent, ou une note, ne prouve rien : vérifie dans le code,
  le diff ou les logs avant d'affirmer quelque chose au mainteneur.
- La sortie de `TODO.md` dans la conversation ne suffit pas pour éditer :
  relis-le juste avant, car le mainteneur le modifie souvent.
- Un sujet de commit trop long ne se corrige plus une fois poussé sur
  `dev` ou `master` (on ne force pas ces branches) : mesure-le avant.
- `make distclean` doit rendre l'arbre tel que git l'a, y compris sans laisser
  de répertoire `.deps` vide. La CI le vérifie.
- `pkg-config --libs gaol` ne donne pas `-lm` : g++ et clang++ lient eux-mêmes
  la bibliothèque mathématique, que GAOL appelle encore (`<fenv.h>`, `sqrt`,
  `floor`, `fma` sans FMA matériel...). Ne rajoute pas `-lm`.
- Les en-têtes internes (`gaol_interval_parser.h`, `gaol_init_cleanup.h`,
  `gaol_expression.h`, `gaol_expr_eval.h`, `gaol_eval_stack.h`...) ne sont pas
  installés, et `gaol` et `gaol_ieee1788` ne nomment plus les expressions (#386) :
  un programme lit une chaîne avec `textToInterval()`. Les tests qui incluent
  ces en-têtes (`expressions`, `misc`, `debugging`, `ieee1788`) se construisent
  dans l'arbre, et `tests.sh` ne construit pas `expressions`.
- Les constantes `double` de `gaol_port.h` ne font plus partie de l'interface.
  Il reste `detail::pi_dn`, `pi_up`, `half_pi_dn` et `half_pi_up` ; le code
  utilisateur emploie `interval::pi()`, `interval::half_pi()` et
  `interval::two_pi()`.
- Des branches locales et des stashs du mainteneur existent :
  - ne supprime une branche que si elle est entièrement contenue dans
    `origin/dev`
    (`git branch -d` le vérifie) ;
  - ne touche pas à une branche non fusionnée sans son accord (par exemple
    `fix-path-core-math`, qui est la seule copie de son travail) ;
  - ne lance pas `git stash` sur ses fichiers.
- Le compilateur fusionne les comparaisons de doubles de part et d'autre d'un
  changement de mode (`GAOL_RND_ENTER()` et `GAOL_RND_LEAVE()` avec
  `GAOL_PRESERVE_ROUNDING`, flush-to-zero ou denormals-are-zero du programme qui
  reviennent) : un `asm volatile` ne les ordonne pas avec les opérations sur les
  registres, et une comparaison refaite après `LEAVE` peut reprendre la valeur
  calculée dans la fenêtre (`[c, r]` de deux sous-normaux sortait vide avec GCC
  15 dans `bisect(ratio)`). Compare par les bits (`gaol_detail::bound_less()`,
  `bound_key()`...) ou fais tout, la construction du résultat comprise, avant
  `LEAVE`.
- GCC 12.2 sur aarch64 (le job Debian 12 arm64) lit de mauvaises valeurs dans
  une boucle sur un tableau local de structures (`-O2` et `-O3` ; `-O0` et `-O1`
  donnent les bonnes) : écris un appel de fonction par cas. C'est le même défaut
  que celui de `tests/numbers.cpp`, qui dépasse son délai de 300 s quand le code
  autour des appels change. Le 8 novembre (#299), 29 lignes de plus dans
  `stream_settings()` ont fait échouer 18 vérifications de la lecture des lignes
  vides, puis, une fois ce test réécrit (un appel par cas, avec ou sans
  `std::vector`), le programme est resté dans `decimal_output()` : n'ajoute rien
  à `numbers.cpp` sans l'essayer avec cette compilation croisée, et mets un
  test nouveau dans un autre programme quand tu peux.
- Sans matériel ARM : une compilation croisée avec GCC 12.2 dans une image
  Docker locale (`debian:bookworm`, `g++-aarch64-linux-gnu`, `qemu-user`, au
  plus 4 cœurs avec `--cpus`), les tests lancés par `qemu-aarch64 -L
  /usr/aarch64-linux-gnu`. QEMU 7.2 (Debian 12) et 8.2 (Ubuntu 24.04) ne
  retiennent pas `FPCR.AH` ; QEMU 10.0 (Debian 13), avec `-cpu max`, le retient.
  Les binaires de Debian 12 tournent sous le QEMU de Debian 13. Les images
  créées pour un essai se suppriment ensuite (`docker rmi`) : aucune n'est
  gardée d'une session à l'autre. Celles des sessions précédentes
  (`gaol-bookworm-cross`, `gaol-i386-build`) n'existent plus (le 7 décembre, la
  machine n'a que `rhysd/actionlint`) : refais l'image dont tu as besoin, celle
  de la compilation croisée par le `Dockerfile` de `cross-test`. Le script
  `cross-test` (avec son `Dockerfile` et son `README.md`, retirés du dépôt le
  17 novembre par #387 : ils sont dans les commentaires de l'issue #374) fait
  cette compilation et lance un programme de `tests/` (8 novembre 2026, #299).
- Pour montrer qu'un test échoue sans la correction, ne remets que les fichiers
  de la correction, par leur nom (`git checkout origin/dev --
  gaol/f.cpp`), jamais `git checkout origin/dev -- .`, qui efface
  aussi les modifications non commitées du test ; garde la correction en patch
  pour la rétablir.
- Pour montrer les dents d'un changement de la CI (un job, une étape d'une
  action), pousse-le, avec la mutation ou sans la correction, sur une branche
  jetable dont le workflow ne garde que le job testé, à l'identique, et
  lance-le par `gh workflow run <fichier>.yml --ref <branche>` ; une seconde
  branche jetable, sans mutation, montre qu'il passe. Les autres runners
  restent libres. Supprime ensuite les branches jetables (`git push origin
  --delete <branche>`). Ainsi fait pour #478 (*décidé le 5 décembre*,
  `TODO_DONE.md` 3.93).
- Un changement de signature d'un en-tête installé touche beaucoup de lignes :
  cherche les usages internes avec le compilateur (marque la fonction
  `[[deprecated]]` provisoirement et compile avec chaque configuration : SSE2,
  SSE2 avec AVX-512, NEON en compilation croisée), non par `grep`, et recommence
  après chaque fusion de `dev`.
- Le test d'allocations de `tests/expressions.cpp` remplace `operator new` et
  `operator delete` du programme. Quand la bibliothèque C++ est dans une DLL
  (Windows : libstdc++ de MSYS2 et de MinGW-w64, libc++ de CLANG64), il ne voit
  pas les allocations qu'elle fait pour un `std::string`, dont le destructeur en
  ligne appelle pourtant le `operator delete` du programme : un `std::string` de
  plus de 15 caractères (22 avec libc++) dans le code de la lecture fait
  échouer « a reading frees all it allocated » (quatre jobs de #149). Un
  `std::vector` est sans danger.
- Une écriture du registre de contrôle par `asm volatile` (avec « memory » dans
  les clobbers) est ordonnée avec les accès à la mémoire et avec les autres
  `asm`, non avec les opérations sur des valeurs en registres (bogue 34678 de
  GCC) : une fonction en ligne qui lit ses bornes avant `GAOL_RND_ENTER()`
  calcule dans le sens du programme (#150). La règle est dans le commentaire
  de `gaol/gaol_fpu.h` : lire les bornes après la vérification, et passer un
  `double` pris par valeur par `rnd_reread()`. Un test doit appeler la
  fonction sur un intervalle construit dans la même fonction, non sur un
  intervalle relu en mémoire, qui cache le défaut.
- Un script qui édite un long fichier avec `s.index("# un commentaire")` peut
  tomber sur une occurrence plus haute et dupliquer des centaines de lignes :
  `meson.build` est passé de 775 à 1097 lignes dans #192, et la copie, que
  meson exécutait en dernier, aurait laissé clang-cl et MinGW-w64 en FPU sans
  qu'aucun job de la CI le voie. Contrôle `wc -l` et `git diff --stat` après
  toute édition par script.
- Visual C++ (`cl`) pour ARM64 (#192) : `/volatile:iso` y est le réglage par
  défaut, et un `volatile` n'y est pas ordonné avec le reste, d'où
  `_ReadWriteBarrier()` avant et après `_WriteStatusReg()`
  (`gaol/gaol_fpu_fenv.h`) ; `float64x2_t`, `uint64x2_t` et `int64x2_t` y sont
  un seul type, `__n128` (non revérifié ici). Et `/O2
  /fp:strict` réécrit `(-.5)*l + .5*r` en `.5*r - .5*l` : `mid()` passe les
  moitiés négatives par `rnd_keep()`, dans toutes les sortes d'intervalles.
- Sur le runner macOS, `arch -x86_64 ctest` échoue quand le `ctest` (Homebrew)
  n'est que pour arm64 : lance les programmes de test un à un (#194). Et sous
  `bash -e`, un `! grep ...` au milieu d'une étape ne la fait pas échouer (seule
  la dernière commande donne son statut) : écris un `if` explicite.
- `.github/scripts/performance-ab.sh` ne se lance pas sous `taskset` : il
  épingle aussi les compilations de CMake (un build de 4 minutes sur un cœur).
  Lance-le seul, sans autre charge, et prends le meilleur de neuf passes dans
  `perf-before-N.md` et `perf-after-N.md`, ou la médiane de
  `compare-performance.py`.
- Deux jours de mesure ne se comparent pas : le même code a donné de 15 à 30 %
  de plus sur `gaol_performance` entre le 17 octobre et le 12 novembre. Compare
  avec un A/B de `performance-ab.sh` dans une même séance (`--before-src` et
  `--after-src`, deux `git archive` des deux commits), qui construit et mesure
  les deux en alternance (`TODO_DONE.md` 3.34).
- Pour arrêter un job de fond que tu as lancé, `pkill -f` est refusé par la
  politique de la session : `kill -TERM -- -<groupe de processus>` (le groupe se
  lit par `ps -o pgid`) l'arrête, sans toucher aux autres processus.
- Un dossier `doc/compare/code/work/clang21` se copie dans le scratchpad pour
  mesurer hors de l'arbre : écris le chemin de la copie dans `work/filib-dir`,
  supprime `gaol-build` et `gaol-preserve-build`, puis `FORCE_GAOL=1 ./setup.sh`
  reconstruit les deux GAOL au commit mesuré (les autres bibliothèques restent
  celles de la copie).
- `check_branch` refuse un sujet de commit qui contient `.claude` (il cherche
  `claude`). Un sujet de plus de 100 caractères, non poussé, se refait par `git
  cherry-pick` sur le parent, sans `rebase -i`, en vérifiant que `git rev-parse
  HEAD^{tree}` ne change pas. Si l'arbre GAOL_V9 change de branche sans toi (il
  est passé sur `master` le 17 novembre), fais les registres dans un clone du
  scratchpad, dont tu pousses `origin` vers GitHub par SSH, sans le toucher.

## 12. Où en est le travail (30 décembre 2026)

Les tâches de `TODO.md` (l'issue #179) ont été, depuis la version, celles de
la relecture des 19 et 20 novembre (VA à VF, VH et VI sont faites, VG close),
les restes de l'issue #400 (VJ, faite le 6 décembre), la tâche VK, ajoutée le
26 novembre et faite le 2 décembre, et la tâche VM, ajoutée le 1er décembre et
faite le 4 (VL, ajoutée avec VK, est retirée le 2 décembre) ; il reste la
tâche VN, ajoutée le 6 décembre (`TODO_DONE.md` 3.98) ; ce qui est fait et
décidé (pull requests
fusionnées, décisions, mesures) est dans `TODO_DONE.md` (l'issue #177 n'est
plus mise à jour) ; ce qui
est reporté est dans `TODO_AFTER.md` et l'issue #178. L'état qui suit est daté :
les commandes ci-dessous, les trois fichiers et les issues font foi. Avant de
commencer un point, regarde les pull requests ouvertes et les branches
distantes : une autre session peut déjà le traiter (le 19 octobre, la même
mise à jour de `TODO.md` a été faite deux fois).

```sh
gh api 'repos/Jordan08/GAOL/pulls?state=open' --jq '.[] | "#\(.number) \(.head.ref) \(.title)"'
git ls-remote --heads origin
```

- **Faits** : tout ce que dit `TODO_DONE.md` (sections 4 et 5), jusqu'à #176,
  #180 à #184 et #186 à #190 (les tâches PA, PB et PC), #196 et #197 (la tâche
  PD), et #191 à #194 (de la tâche PG : la division du chemin AVX-512, puis NEON
  avec tous les compilateurs de l'arm64, SSE2 avec tous ceux de l'x86, le FPU en
  dernier recours) ; #199 et #200 (hors des tâches : les sources des intervalles
  dans `gaol/core/`, puis les options des trois builds : les mêmes options pour
  l'utilisateur, tout le reste décidé par la configuration), #201 (les mêmes
  drapeaux C pour CORE-MATH, comparés par l'audit), #202 (les remarques
  d'actionlint et de shellcheck), #203 (relecture des commits d'après #163),
  #204 (les sondes liées, le C des drapeaux de FMA avec CMake) et #205 (les jobs
  qui manquent, MSYS2 MINGW32 sans FMA refusé : la tâche PE est faite) ; le
  CORE-MATH vendu mis à jour de l'amont `6b84457` à `0b2ae6d1` le 27 octobre,
  directement sur `configure-clean` (`cb731c0` et `2927cfe`, voir `TODO_DONE.md`
  7.6) ; #212 (le test de `cos` sur son chemin précis) et #213 (les
  contournements de `cr_pow` que l'amont rend inutiles, sauf la puissance
  minuscule de |y| ≥ 2^1013), fusionnées le 28 octobre, comme #206 à #210 et
  #215 (la tâche PF : le reste du 108, le 109, écrire seulement si ça change,
  l'alignement de la pile 32 bits, le contrôle de l'assembleur de x86-64) et
  #216 (hors des points : le tableau des lignes longues sur ARM 64 bits, à la
  fin de `doc/compare/performance.md`, mesuré sur un Mac M2) ; puis #217 à #220,
  #222 à #225, #227 à #232 et #234 à #236 (de la tâche PG : le seuil de la liste
  du banc A/B, `set_rounding()` sans écrire pour rien, le noyau de `pown` de
  NEON, la ligne `x / d`, `nth_root(x, -2)` et `sqrt()` (la constante
  `denorm_min()` avec GCC), le tri du contrôle de l'assembleur avec GCC, son
  garde `DENORMAL` et son job de CI, le quotient NEON, la grille de `diffarith`,
  les masques d'exceptions de `pow_rel()`, et les écarts de GCC avec Clang : les
  écritures de registres hors ligne, l'alignement des fonctions sur 64 octets,
  `x | y` et `x &= y` de SSE2, `x * y` de NEON, `max(x, y)` et `min(x, y)` de
  SSE2 et de NEON), fusionnées du 28 au 29 octobre, puis, du 30 au 31 octobre,
  #237 et #238 (les lignes `x % y` et `x.inverse()` du banc, le `|` d'un nom de
  ligne), #239, #242, #245, #248, #249 et #250 (de la tâche PG : les autres
  noyaux NEON, `max` et `min`, `inverse()` et son test des NaN, `interval(l,
  r)`, `x * y` et `x op= d`), #262 (le placement de Visual C++ arm64), #279 (`x
  <= y`, l'ordre des tests ; la tâche PG est faite) et, de la tâche PI, #263 à
  #274 (la synthèse de `doc/differences.md` et du `ChangeLog` en douze thèmes)
  et #275 (les phrases fausses hors de ces deux documents), avec #276 (macOS 27
  à la place de macOS 14) et #280 (leurs restes : la tâche PI est faite), puis,
  le 3 novembre, #281 (hors des points : les cas des tests d'IBEX et de Codac
  contre les résultats exacts, `tests/test_ibex_codac.cpp`, 3 905 vérifications)
  et #282 (`HOUSE_RULES.md` renvoie à `process.md` §6.1), avec #283 (les
  en-têtes de CORE-MATH dans `gaol/math/`) et #284 (les opérateurs de
  `gaol_ieee1788`), décrits dans `TODO_DONE.md` (2.3 et 3.14), puis, le 4
  novembre, #285 (hors des points, la tâche PL : GAOL lance
  `std::invalid_argument` et `std::domain_error` à la place de `gaol_exception`
  et de ses trois classes) et ses suites, fusionnées sans pull request
  (`gaol_ERROR` refuse à la compilation ce qui ne dérive pas de
  `std::exception`, `examples/examples.md`, `doc/compare`, `coverage/`),
  décrites dans `TODO_DONE.md` (2.3 et 3.15), puis #287 (hors des points :
  `pownRev` pour p ≤ 0 par `nth_root_rel(J, p, I)` de `gaol_core`), fusionnée le
  même jour à 19 h 12 UTC, décrite dans `TODO_DONE.md` (2.3 et 3.16), puis #288
  (hors des points : `compoundm1` de la norme IEEE 1788-2015), fusionnée à 19 h
  19 UTC, décrite dans `TODO_DONE.md` (2.3 et 3.18) ; puis la tâche PK, close
  sans code (un `FE_INVALID` de Clang avec les intervalles FPU, que les drapeaux
  de GAOL suppriment : `TODO_DONE.md` 3.17) ; puis, le 5 novembre, #289 (la
  synthèse de #283 à #288, avec le PDF du manuel), #290 (`overlap` de la norme),
  #291 (la tâche PN : `TODO_fin.md`, réparti et supprimé le 8 novembre, et
  `STEP.md`) et #293 (`d * x` calculé comme `x * d`), décrites dans
  `TODO_DONE.md` (2.3, 3.21 et 3.25), puis #292 (les boucles de relations de la
  tâche PK dans `rounding_direction`, 3.17), puis, le 7 novembre, #294 (hors des
  points : le manuel de GAOL v5 réécrit dans le style de la thèse du mainteneur,
  385 pages, avec son PDF `manual/Manual_GAOLv5.pdf`, quelques corrections du
  code qu'il a trouvées et des pages de `doc/` ; 2.3 et 3.23), puis, le 8
  novembre, le retrait de l'amitié de `gaol_pown()`, directement sur
  `configure-clean` (`634e3e1`, 3.24) ; la tâche PM, close sans code le même
  jour (le cas (b) de 12.12.7, les littéraux aux bornes calculées : on le
  documente seulement, par #296, fusionnée à 17 h 29 UTC, `7bc3d05`, 3.26) ;
  puis #295 (hors des points : le texte de `doc/simd.md` et du manuel sur les
  puissances entières de NEON, PS.2) à 17 h 21 UTC (`5bd52a6`) et #297 (la tâche
  PS : huit textes faux ou périmés, et deux boucles de plus dans `core_math`) à
  19 h 38 UTC (`5392bbc`), décrites dans `TODO_DONE.md` (2.3 et 3.27) ; puis la
  tâche PQ : #299 à 20 h 31 UTC (`36b4f93` : le test de `<a, a>` avec
  `hexfloat`, dans `tests/ieee1788.cpp`) et #298 à 20 h 44 UTC (`0f469e7` :
  `interval::midrad` devient `centered_form`, `centeredForm` pour
  `gaol_ieee1788`, le PDF du manuel refait), décrites dans `TODO_DONE.md` (2.3
  et 3.26) ; puis #300 à 21 h 38 UTC (`ac9f130`, hors des points : la recette de
  compilation croisée GCC 12.2 pour aarch64, `todo-notes/gcc12-aarch64/`,
  retirée par #387 : issue #374 ; 2.3)
  ; puis #301 (la tâche PT : `doc/accuracy.md`, deux exemples et le chapitre 11
  du manuel) à 23 h 09 UTC (`7053c74`), #303 et #304 (les registres de PT,
  `TODO.md` seul), #302 (la tâche PP : le cas N1 M de `div_rel()` en SSE2 en une
  division vectorielle, avec son test contre les quotients exacts) le 9 novembre
  à 22 h 03 UTC (`9acea90`, 2.3, 3.28 et 7.25) et #305 (hors des points : six
  `friend` de `interval` retirés) le 10 novembre à 8 h 52 UTC (`39ce501`, 2.3,
  3.28 et 7.26) et #306 (hors des points : `gaol_interval_core.h` allégé, ses
  aides dans `gaol_interval_detail.h`, `x + y`, `x - y`, `x * y` et `x / y` dans
  les fragments, deux jobs de CI) à 17 h 55 UTC (`99229cc`, 2.3, 3.29 et 7.27),
  #307 (hors des points : les en-têtes de tous les fichiers sur un même modèle)
  à 21 h 04 UTC (`6ef18d7`, 2.3), puis, le 11 novembre, #308 (hors des points :
  `gaol_interval_core.cpp` découpé par domaine, avec l'en-tête interne
  `gaol_interval_internal.h` et les noyaux partagés de `*_kernels.h`) à 21 h 05
  UTC (`13582c3`, 2.3, 3.30 et 7.28), #310 (du mainteneur : `.gitignore`, et un
  `<stdint>` qui n'existe pas) à 21 h 08 UTC (`d8c2699`), #311 (hors des points
  : `<cstdint>`) à 21 h 36 UTC (`d326846`) et #309 (hors des points : `make
  dist` dans les trois builds, la même archive `gaol-<version>.tar.gz`, et le
  workflow Release des paquets) à 22 h 16 UTC (`dcce690`, 2.3, 3.31 et 7.28),
  puis, le 12 novembre, #312 (hors des points : `MATH-CORE` retirée de la CI,
  `numbers` à 600 et à 900 s dans deux jobs de macOS avec les sanitizers,
  `compile_commands.json` hors de l'archive de CMake) à 7 h 53 UTC (`269c12e`,
  2.3, 3.32 et 7.29), fusionnée par la session sur la demande explicite du
  mainteneur, puis #313 (hors des points : les textes qui citent macOS 14, un
  commentaire de `CMakeLists.txt`) à 12 h 31 UTC (`7949b41`, 2.3 et 3.33) et
  #314 (hors des points : les textes de #279 à #312 dans `doc/differences.md` et
  le `ChangeLog`, trois passages du manuel avec son PDF) à 12 h 42 UTC
  (`2b5e4f9`, 2.3 et 7.30), puis #315 (la tâche PJ.1 : le rapport de couverture,
  95,1 % des lignes de `gaol/`) à 15 h 20 UTC (`df680fe`) et #316 (la tâche PJ.2
  : les temps remesurés, le manuel et son PDF) à 15 h 30 UTC (`1afb90a`, 2.3,
  3.34 et 7.31), puis #317 (la suite de #316 : le tableau de Visual C++ et de
  clang-cl, `x.midpoint()`) à 17 h 31 UTC (`9cd5113`), puis #318 (la tâche PJ.7
  : les restes de la synthèse, quatre entrées de CI au `ChangeLog`) à 19 h 56
  UTC (`f006421`, 2.3, 3.35 et 7.32), par le mainteneur, avant la fin de leur CI
  ; puis, le même soir, les décisions de PJ.3 (la fusion dans `master` par le
  mainteneur, l'étiquette annotée et la Release), écrites en un commit direct
  avant la pull request vers `master` (3.36 et 7.33), avec les entrées de #301,
  #303 et #304 dans `TODO_DONE.md` (2.3) ; puis, le 13 novembre, la relecture
  complète, dont les constats sont les tâches PU à PZ (`TODO_DONE.md` 3.37 et
  7.34), #319 (les renvois aux registres récrits, la même archive des sources
  sur `dev` et sur `configure-clean`) à 10 h 17 UTC (`45efbd1`) et #322 (la CI
  sur un push vers `dev`) à 10 h 53 UTC (`f7046b9`), fusionnées dans `dev`, et
  #321 (les notes retirées de `configure-clean`) à 10 h 52 UTC (`83e2f69`), par
  le mainteneur (`TODO_DONE.md` 2.3, 3.38 et 7.35) ; #320, remplacée par #319 et
  #321, est fermée sans fusion (2.4) ; puis, le soir, les douze pull requests de
  la tâche PU, #323 à #334, fusionnées dans `dev` par le mainteneur de 16 h 43 à
  22 h 09 UTC (`998e61c`, `TODO_DONE.md` 2.3, 3.39, 4 et 7.37) ; puis, le 14
  novembre, #335, la tâche PV (le lecteur et les expressions, six points en une
  seule pull request sur la demande du mainteneur), à 14 h 53 UTC (`773d6a1`,
  `TODO_DONE.md` 2.3, 3.40, 4 et 7.38), puis #336 (hors des points : les jobs de
  la CI regroupés, 207 en 59, et la correction de `x += d` avec `-flto`) à 18 h
  28 UTC (`89cd896`, `TODO_DONE.md` 2.3, 3.41 et 7.39), puis, le soir, les
  treize pull requests de la tâche PW, #337 à #349, de 21 h 01 à 22 h 18 UTC
  (`ebf2efd`, `TODO_DONE.md` 2.3, 3.42, 4 et 7.40), puis, le 15 novembre, #356 à
  #368 et #370, les quatorze pull requests de la tâche PY, de 13 h 31 à 21 h 58
  UTC (`1efa1c4`, `TODO_DONE.md` 2.3, 2.4, 3.43, 4 et 7.41), #369 étant fermée
  sans fusion, puis, le 16 novembre, #375 à #377, le reste de PY.12, de 7 h 19 à
  7 h 23 UTC (`a42d016`, `TODO_DONE.md` 2.3, 3.44, 4 et 7.42), puis #378, les
  boucles de `tests/`, à 17 h 45 UTC (`41fa78a`, 2.3, 3.44 et 7.44), puis, les
  15 et 16 novembre, #351 à #355 et #372, les six pull requests de la tâche PX,
  de 13 h 27 UTC le 15 à 7 h 16 UTC le 16 (`14f93d3`, `TODO_DONE.md` 2.3, 3.45,
  4 et 7.43), puis #379 (le reste de PX.3 : les bornes qui sont des doubles dans
  les `TEST_HULL` et les 57 `TEST_EQ` qui restaient) à 20 h 39 UTC (`9e36147`,
  2.3, 3.46, 4 et 7.45), puis #380 (la tâche PZ : le manuel,
  `doc/differences.md` et le PDF, 393 pages) à 22 h 07 UTC et #381 (le
  `ChangeLog` de PZ.5) à 22 h 09 UTC, par le mainteneur, avant la fin de leur CI
  (`9a2a88b`, `TODO_DONE.md` 2.3, 3.47, 4 et 7.46), puis, le 17 novembre, #382
  (la tâche PH : trois commentaires de GAOL, `3rd/README.md`, `doc/compare/`) à
  8 h 31 UTC et #383 (PJ : la couverture, le manuel et son PDF) à 8 h 48 UTC
  (`67f7073`, 2.3, 3.49, 4 et 7.49), puis #385 (hors des points : la suppression
  d'`expr_visitor`) à 10 h 00 UTC (`a6189a0`, 2.3, 3.51 et 7.51), puis #386
  (hors des points : les expressions sortent de `gaol` et de `gaol_ieee1788`) à
  12 h 12 UTC (`e30d8bd`, 2.3, 3.52 et 7.52), puis, avec les commits directs du
  manuel et de la couverture (7.53), #387 (PJ.8 : les traces de
  `configure-clean`, `todo-notes/` supprimé) à 20 h 25 UTC (`8a308a7`, 2.3, 3.53
  et 7.54), puis #388 (PJ.3 : le tableau de couverture du manuel et son PDF) à
  21 h 21 UTC (`fc8b9ac`, 2.3, 3.54 et 7.55), puis #390 (PJ.3 : `dev` dans
  `master`) à 22 h 20 UTC (`313ef2d`, 2.3, 3.56 et 7.57), puis, le 18 novembre,
  #391 (PJ.3 : les registres de la version, de `dev` dans `master` ; fusionnée
  le 19 novembre à 16 h 11 UTC, `a3428f2`, 2.3, 3.57 et 7.58), puis #392 (hors des points : les mingw-w64 dont le `fma()` et le `round()`
  sont ceux de leur bibliothèque, acceptés avec `-mfma`) à 11 h 56 UTC
  (`cb2474b`, 2.3, 3.58 et 7.59), puis #395 (hors des points : `performance.yml`
  pour les seules pull requests vers `dev`) à 14 h 48 UTC (`c365e68`, 2.3),
  puis, le 19 novembre, #393 (hors des points :
  `gaol_fma()`, le `fma()` calculé avec des entiers, et `gaol_fma()` exporté) à
  9 h 58 UTC (`53db490`, 2.3, 3.59 et 7.60), et #396 (hors des points : les
  sources du manuel pour ces deux pull requests) à 11 h 25 UTC (`a30f7dd`, 2.3,
  3.59 et 7.61, la couverture : 7.62), et #397 (hors des points : les paquets de la
  Release avec FMA) à 20 h 22 UTC (`f4b691d`, 2.3, 3.60 et 7.63), et #398 (hors
  des points : les textes du `.deb` de la Release) à 22 h 10 UTC (`e733f87`,
  2.3, 3.60 et 7.64), puis, le 20 novembre, #399 (hors des points : les
  corrections de la relecture complète ; 2.3, 3.61 et 7.65), puis, le 23
  novembre, #401 (l'issue #400 : `gaol::pow` enveloppe de `pown` et de `pow`) et
  #402 (la version 5.0.1, vers `master`, l'étiquette `v5.0.1` ; 3.62), et, le 24
  novembre, #403 (les registres de 5.0.1, `master` dans `dev`, 7.66) à 7 h 46
  UTC et #404 (hors des points : GCC 9.3 et 10.2 pour aarch64, Debian 11 arm64
  dans la CI ; 2.3, 3.63 et 7.67) à 7 h 48 UTC (`eeb1f1c`), puis, le 27
  novembre, #412 et #413 (la tâche VA ; 2.3, 3.65 et 7.70) à 6 h 45 et 7 h 08
  UTC (`f684b1a`), puis, le 28 novembre, #414 (la tâche VG, close : les crédits
  du CMake d'IBEX restent) et #415 (hors des points : l'index du manuel) à 20 h
  31 et 20 h 32 UTC (`76ccb63` ; 2.3, 3.66 et 7.71), après #408 à #411 (la tâche
  VB ; 2.3, 3.67 et 7.72) de 20 h 21 à 20 h 26 UTC (`a47a146`), et avant #416 à
  #421 (la tâche VC ; 2.3, 3.68 et 7.73) de 20 h 33 à 20 h 40 UTC (`348cda4`),
  puis leur synthèse par #422 à 22 h 12 UTC (`06216ba` ; 2.3, 3.69 et 7.75),
  puis, le 29 novembre, #423 à #430 (la tâche VD ; 2.3, 3.70 et 7.76) et #434
  (hors des points) de 13 h 06 à 13 h 53 UTC (`a290939`), puis leur synthèse par
  #437 à 15 h 28 UTC (`b820c6e` ; 2.3, 3.70 et 7.78), et #431 à #433 (la tâche
  VE ; 2.3, 3.71 et 7.79) de 15 h 31 à 15 h 33 UTC (`eb74b32`), après #435 et
  #436 (leurs suites) à 13 h 03 et à 13 h 50 UTC, et avant #438 et #439 (de
  même ; 7.80) à 18 h 25 UTC (`287dd9a`), puis leur synthèse par #442 à 19 h 44
  UTC (`82c3434` ; 2.3, 3.71 et 7.81), et #440, #441 et #443 (VF.10, VF.12 et
  VF.11 ; 2.3, 3.72 et 7.82) de 21 h 46 à 22 h 12 UTC (`4265451`), puis, le 30
  novembre, #444, #445 (hors des points) et #446 (VF.13 et VF.14 ; 2.3, 3.73 et
  7.84) de 8 h 32 à 8 h 46 UTC (`12a82ac`), puis #447 (hors des points :
  `gaol_pown_ll()` seule pour les puissances entières ; 2.3 et 7.85,
  `75f38b16`) et, le 1er décembre, #450 (hors des points : CORE-MATH importé à
  l'amont `4531625f` ; 2.3, 3.74 et 7.86) à 11 h 42 UTC (`7dc5789f`), puis, le
  2 décembre, #448 et #449 (la tâche VK ; 2.3, 3.75, 7.87 et 7.88) à 21 h 17 et
  21 h 42 UTC (`6e886a0b` et `d5670fdd`), puis #452 et #451 (hors des points :
  deux remarques faites pendant VK ; 2.3, 3.75 et 7.88) à 21 h 46 et 21 h 47 UTC
  (`dae160ae`), puis, le 3 décembre, #458 (hors des points : `is_entire()`
  avec tous les compilateurs ; 2.3, 3.75 et 7.92) à 16 h 36 UTC
  (`8f991fb6`), et #453 et #454 (hors des points : deux remarques faites
  pendant VK ; 2.3, 3.75 et 7.94) à 16 h 42 et 16 h 43 UTC (`e25e55b0`), et
  #455 à #457 (la tâche VI, avec VF.20 et VJ.3 ; 2.3, 3.80 et 7.97) à 18 h 04,
  18 h 07 et 18 h 08 UTC (`f2058399`), et #468 (VF.21 ; 2.3, 3.81 et 7.98)
  à 19 h 34 UTC (`ae87a599`), et #470 (la synthèse de VI ; 2.3, 3.80 et
  7.105) à 19 h 55 UTC (`72ffa75e`), puis, le 4 décembre, #459 à #461,
  #463, #467 et #471 (la tâche VH, après #462 le 3 à 16 h 45 UTC ; 2.3, 3.77,
  3.85 et 7.109) de 14 h 38 à 14 h 45 UTC (`7f83f6b1`), #474 (VF.22 ;
  2.3, 3.89 et 7.106) à 14 h 46 UTC (`9e9bde4f`), et #465, #466 et #473
  (hors des points ; 2.3 et 7.107) à 14 h 47, 14 h 47 et 14 h 48 UTC
  (`56343246`), et #472 (VJ.8 et VJ.9 ; 2.3, 3.86 et 7.108) à 14 h 49 UTC
  (`0136c01b`), et #475 (hors des points ; 2.3 et 7.111) à 18 h 18 UTC
  (`53628688`), et #464 (VM.1, la tâche VM ; 2.3, 3.83, 3.84, 3.86 et 7.113) à
  21 h 41 UTC (`13ee6028`), et #476 (hors des points ; 2.3, 3.91, 3.92 et 7.112)
  à 23 h 35 UTC (`4ff1478f`), fusionnée par la session sur l'autorisation du
  mainteneur, puis, le 5 décembre, #477 (la synthèse de VH ; 2.3 et 7.114) à
  18 h 31 UTC (`77008d18`), et, le 6 décembre, #479 (VF.1 à VF.5, VF.9, VF.18
  et VF.19 ; 2.3, 3.94 et 7.116) à 1 h 51 UTC (`d6ab37ed`), #478 (hors des
  points ; 2.3, 3.93 et 7.115) à 9 h 20 UTC (`b1053c47`), #480 (VF.16 et VF.17 ;
  2.3, 3.94 et 7.116) à 9 h 23 UTC (`2e6c982a`) et #481 (la synthèse de VK, de
  VF et de VM, avec VJ.4 et VJ.6 ; 2.3, 3.94 et 7.116) à 9 h 32 UTC
  (`4452fcb2`), et #482 (VF.24 ; 2.3, 3.96 et 7.118) à 10 h 37 UTC
  (`111fef6c`), puis, le 8 décembre, #485 (hors des points : le passage de
  simplification ; 2.3, 3.100 et 7.127) à 10 h 29 UTC (`c43004d5`), et #486,
  #489, #487 et #488 (hors des points : le README, les tests des intervalles
  de floats, un appel par cas, l'adresse des signalements ; 2.3, 3.100 à
  3.102 et 7.127) de 22 h 13 à 22 h 15 UTC (`6b501a43`), puis, le 9 décembre,
  #490 (hors des points : le délai d'`automatic_configuration`, 1 100 s ; 2.3,
  3.104 et 7.129) à 8 h 14 UTC (`2f6078ef`), et #491 (hors des points : l'unité
  x87 d'un x86 32 bits sans SSE2 ; 2.3, 3.103 et 7.128) à 10 h 39 UTC
  (`c50bfd35`), et #492 (hors des points : les refus disent quoi utiliser à
  la place ; 2.3, 3.105 et 7.131) à 13 h 31 UTC (`43178590`), et #493 (hors
  des points : CORE-MATH sans `-fexcess-precision=standard` ; 2.3, 3.103 et
  7.132) à 20 h 03 UTC (`f385c691`), et #494 (hors des points :
  `-frounding-math`, ou `/fp:strict`, redonné au code qui utilise GAOL sans
  `GAOL_PRESERVE_ROUNDING` ; 2.3, 3.106 et 7.133) à 20 h 18 UTC
  (`82002563`), et #495 et #496 (la version 5.2.0, avec la synthèse de #488,
  #489 et #491 à #494, vers `dev` et vers `master` ; 2.3, 3.107 et 7.135) à
  22 h 08 UTC (`f6171faa` et `0bab22bb`), puis, le 10 décembre, #497 (hors
  des points : les sanitizers de macOS 15 x86_64 avec GCC 15 ; 2.3, 3.107 et
  7.140) à 21 h 17 UTC (`bfe2fe5a`), puis, le 12 décembre, #498 (hors des
  points : les bibliothèques de la Release ; 2.3, 3.110 et 7.146) à 13 h 33
  UTC (`2e8b9209`), et #502 (hors des points : `pipx`, `gcc@15` et
  `coreutils` sur macOS 15 x86_64 ; 2.3, 3.111 et 7.147) à 13 h 34 UTC
  (`98cea339`), et #499 (VN.1 ; 2.3, 3.108 et 7.148) à 13 h 54 UTC
  (`4f7ccbff`), et #500 (VN.2 ; 2.3, 3.108 et 7.148) à 18 h 21 UTC
  (`23fe7f7d`), et #501 (hors des points : la simplification de `gaol/` ;
  2.3, 3.108 et 7.150) à 18 h 26 UTC (`f5fcc35b`), et #504 (hors des points :
  le namespace `nearest` ; 2.3, 3.109 et 7.150) à 18 h 27 UTC (`47d10f30`),
  puis, le 13 décembre, #506 (hors des points : les deux questions restées
  ouvertes de #502 ; 2.3, 3.111 et 7.151) à 7 h 44 UTC (`1d6eb4e9`), puis,
  le 14 décembre, #503 (hors des points : le retrait des intervalles de
  floats et de `GAOL_USING_SSE3_INSTRUCTIONS` ; 2.3, 3.109, 3.112 et 7.152) à
  15 h 25 UTC (`3693c9b2`), puis, le 22 décembre, #507 (une part de la tâche
  W : `interval` copiable trivialement ; 2.3, 3.113 et 7.153) à 21 h 57 UTC
  (`db8a89cb`), puis, le 26 décembre, #509 (hors des points : les tests sous
  Intel SDE sans les tailles de caches de la machine ; 2.3, 3.114 et 7.154) à
  12 h 43 UTC (`aadb30b1`), puis, le 27 décembre, #512 (hors des points : le
  processeur dans les jobs en conteneur de `release.yml`) à 9 h 07 UTC
  (`d8b9420d`) et #511 (hors des points : deux défauts des textes ; 2.3, 3.115
  et 7.155) à 9 h 08 UTC (`3d089d32`) ;
  l'audit du 13 octobre a vérifié
  dans `configure-clean` ce qu'annonçaient alors les points A, C à H et J à V.
- **En cours** : la tâche W, vers `dev-deco`. #505 (1/3 : les exceptions d'IEEE
  1788-2015) est fusionnée le 27 décembre, les registres faits le 28
  (`TODO_DONE.md` 2.3, 3.117 et 7.156). Ouvertes, à fusionner dans cet ordre :
  #508 (2/3 : le type et les opérations), #510 (3/3 : les littéraux décorés),
  puis #513 (les intervalles totaux, ι) sur #510 et #516 (leurs fonctions
  inverses) sur #513, la CI des quatre verte le 30 décembre. #515 (`x = {}` et
  les affectations composées, hors des points) est fusionnée dans `dev` le 29
  (`TODO_DONE.md` 2.3 et 7.157) ; `dev` n'est pas encore reporté dans
  `dev-deco` (`TODO.md`). #514 (le constructeur
  à partir d'un registre signale), vers `dev-deco`, est ouverte aussi. #509
  (hors des points :
  SDE sans les tailles de caches de la machine) est fusionnée le 26 décembre,
  les registres faits (7.154), comme #511 et #512 le 27 (7.155) ; `dev`, avec
  eux, est reporté dans `dev-deco` et dans les trois branches ;
  #507,
  la part de la tâche W que le mainteneur a voulue à part (*décidé le 20
  décembre*, `TODO_DONE.md` 3.113), est fusionnée le 22 décembre ; restent sa
  part de la synthèse et
  trois questions à décider, dont le soname (`TODO.md`). #503 (le
  retrait de `gaol/float/`, une suite de #501, *décidée le 12 décembre*), qui
  retire aussi `GAOL_USING_SSE3_INSTRUCTIONS` et `-msse3` et refait la
  couverture, la part NEON par MACarm5 (*décidé le 12 décembre*,
  `TODO_DONE.md` 3.112), est fusionnée le 14 décembre, les registres faits
  (`TODO_DONE.md` 2.3 et 7.152) ; reste sa part de la synthèse (`TODO.md`).
  #506 (hors
  des points : les durées des jobs macOS 15 x86_64 sans `coreutils`, et
  `timeout` que Homebrew installe sous deux noms, les deux questions restées
  ouvertes de #502 ; *décidé le 12 décembre*, `TODO_DONE.md` 3.111) est
  fusionnée le 13 décembre, les registres faits (`TODO_DONE.md` 2.3 et
  7.151). #499 (VN.1, le diagnostic de `reverse`
  sous Rosetta) et #500 (VN.2, les textes de `-DGAOL_FMA=OFF`, avec le PDF)
  sont fusionnées le 12 décembre, les registres faits (`TODO_DONE.md` 2.3 et
  7.148) : la tâche VN est faite. #501 (la simplification de `gaol/`,
  l'assembleur identique sur x86-64 et aarch64) et #504 (le namespace
  `nearest` retiré) sont fusionnées le 12 décembre, les registres faits
  (`TODO_DONE.md` 2.3 et 7.150) ; cinq questions de #501 sont à décider
  (`TODO.md`). #498 (hors des points : les bibliothèques
  de la Release, sur les 39 configurations de celle de Codac et 9 variantes AVX-512) est
  fusionnée le 12 décembre, les registres faits (`TODO_DONE.md` 2.3, 3.110
  et 7.146), deux de ses questions tranchées (les variantes restent, un job
  armhf arrêté par « exec format error » se relance), trois à décider
  (`TODO.md`) ; #502 (hors des points : sur macOS 15 x86_64, `pipx` et
  `gcc@15` tels que l'image les a, et plus de `coreutils`, dont les
  exécuteurs Intel n'ont pas pu télécharger les sources ; *décidé les 11 et
  12 décembre*, `TODO_DONE.md` 3.111) est fusionnée juste après, les
  registres faits (`TODO_DONE.md` 2.3 et 7.147), ses deux questions restées
  ouvertes corrigées par #506 (fusionnée le 13 décembre). #497 (hors des
  points : la
  configuration « macOS 15 x86_64 GCC Debug ASan+UBSan » prend `gcc@15`, que
  l'image a déjà, Homebrew 7 ne faisant plus de bouteilles pour macOS sur
  Intel ; *décidé le 10 décembre*, `TODO_DONE.md` 3.107) est fusionnée le 10
  décembre, les registres faits (`TODO_DONE.md` 2.3 et 7.140), sa question
  ouverte tranchée (rien ne change aux autres jobs Intel). La version 5.2.0
  (5.1.1 avant le 9 décembre au soir), avec la synthèse de #488, #489 et #491 à #494,
  est fusionnée le 9 décembre à 22 h 08 UTC, sur la demande du mainteneur, par
  #495 (`version-5.2.0` → `dev`, `f6171faa`) et #496 (`release-5.2.0` →
  `master`, sans les notes, `0bab22bb`), les registres faits (`TODO_DONE.md`
  2.3, 3.107 et 7.135, §13). La CI de `master` verte (le job macOS 15 x86_64
  relancé une fois), la session a posé l'étiquette `v5.2.0` sur `0bab22bb` le
  10 décembre, et `release.yml` a publié la Release « GAOL 5.2.0 » avec ses
  trois paquets, puis ses notes, le résumé en anglais accepté par le
  mainteneur (`TODO_DONE.md` 3.107 et 7.137). La version est faite. #494 est
  fusionnée le 9
  décembre, les registres faits (`TODO_DONE.md` 2.3, 3.106 et 7.133) : sans
  `GAOL_PRESERVE_ROUNDING`, le code qui utilise GAOL reçoit de nouveau
  `-frounding-math` (`/fp:strict` avec Visual C++ et clang-cl). #493 est
  fusionnée le 9 décembre, les registres faits (`TODO_DONE.md` 2.3, 3.103 et
  7.132) : `-fexcess-precision=standard` n'est plus donné nulle part. #492 est
  fusionnée le 9 décembre, rebasée sur
  `dev` avant, sur la demande du mainteneur, contre le §3.1 (`TODO_DONE.md`
  3.105), les registres faits (2.3, 3.105 et 7.131) ; #490 et #491 sont
  fusionnées le 9 décembre, les registres faits (`TODO_DONE.md` 2.3, 3.103,
  3.104, 7.128 et 7.129) ; #485 à #489 le 8 décembre, les registres faits
  (`TODO_DONE.md` 2.3, 3.100 à 3.102 et 7.127). Avant, #479 et #480 (VF.1 à
  VF.5, VF.9 et VF.16 à
  VF.19) et #481 (la synthèse de VK, de VF et de VM, avec VJ.4 et VJ.6) sont
  fusionnées le 6
  décembre (`d6ab37ed`, `2e6c982a` et `4452fcb2`), les registres faits
  (`TODO_DONE.md` 2.3 et 3.94) : la tâche VJ est faite ; VF.24, le dernier
  point de VF, est fait par #482 (`111fef6c` ; 3.96) : la tâche VF est faite.
  La tâche VH est faite (`TODO_DONE.md` 3.77 et 3.85) : ses 29
  constats sont dans l'annexe 2 de `TODO.md`, retirée le 6 décembre (`git show
  bc203c00:TODO.md` ; 3.97) ; les 25 qui tenaient encore, et
  deux vus en passant, VH.1 à VH.23, sont faits par #459 à #463, #467 et #471,
  fusionnées le 3 et le 4 décembre (`7f83f6b1`), les registres faits
  (`TODO_DONE.md` 2.3) ; sa synthèse, seule, est faite par #477
  (`77008d18`), sa remarque étant VF.24, faite par #482. #455 à #457 (la
  tâche VI, avec
  VF.20 et VJ.3) sont fusionnées (`19daa45a`, `032fd390` et `f2058399`), les
  registres faits (`TODO_DONE.md` 2.3 et 3.80), et leur synthèse par #470
  (`72ffa75e`) ; #465, #466 et #473 (hors des points, sur les réponses du
  mainteneur : le contrôle d'`atan2_rel` de `reverse` écrit ses points non
  décidés ; la borne du multiple de log(2) des boules de `compoundm1` ; le
  job llvm-mingw arm64 écrit la sortie du test `core_math` quand il échoue)
  sont fusionnées (`56343246`), les registres faits (`TODO_DONE.md` 2.3) ;
  #475 (quatre autres sorties cachées de la CI, et `setvbuf` dans le test
  `core_math` : 3.88) aussi (`53628688`), et #476 (les drapeaux dans FPSR
  avec un mingw-w64 d'avant mars 2025 sur arm64, la cause des échecs du job
  llvm-mingw : 3.91 et 3.92 ; `4ff1478f`), et #478 (une configuration
  llvm-mingw 20250305 dans ce job : 3.92 et 3.93 ; `b1053c47`), sa synthèse
  prise par #481 et sa question sur les llvm-mingw 20230504 à 20231017 fermée
  telle quelle (`TODO_AFTER.md` 5.22 ; 3.95). #458
  (`is_entire()` avec tous les compilateurs : la CI de `dev` était rouge avec
  Clang 14 depuis la fusion de #451, par #449 et #451 ensemble), puis #453 et
  #454 (deux remarques faites pendant VK : les avertissements d'automake, les
  objets de 5.0.x sous Windows) sont fusionnées (`8f991fb6`, `697b63a3` et
  `e25e55b0`), les registres faits (`TODO_DONE.md` 2.3 et 3.75). #448 et #449
  (la tâche VK) et #451 et #452 sont fusionnées (`6e886a0b`, `d5670fdd` et
  `dae160ae`), les registres faits (`TODO_DONE.md` 2.3 et 3.75), la synthèse de
  VK faite par #481. #450 (hors des points : CORE-MATH
  importé à l'amont `4531625f`) est fusionnée
  (`7dc5789f`), les registres faits (`TODO_DONE.md` 2.3 et 3.74), sa synthèse
  faite par #481. #447 (hors des
  points : `gaol_pown_ll()` seule pour les puissances entières) est fusionnée
  (`75f38b16`), les registres faits (`TODO_DONE.md` 2.3). #444 à #446
  (VF.13, VF.14 et les essais de Chocolatey) sont fusionnées, les registres
  faits (`TODO_DONE.md` 3.73), comme #440, #441 et #443 (VF.10, VF.12 et VF.11 ;
  3.72), leur synthèse faite par #481 (*décidé le 29 novembre*).
  #431 à #433 (la tâche VE) et leurs suites, #435, #436, #438
  et #439, sont fusionnées, et leur synthèse par #442 (`82c3434`), les registres
  faits (`TODO_DONE.md` 3.71). #423 à #430 (la tâche VD)
  et #434 sont fusionnées, et leur synthèse par #437 (`b820c6e`), les registres
  faits (`TODO_DONE.md` 3.70). #412 et #413 (la tâche VA), #408 à #411 (la tâche
  VB), #416 à #421 (la
  tâche VC), #414 (VG) et #415 sont fusionnées, et leur synthèse
  (`doc/differences.md`, le `ChangeLog`, le PDF du manuel) par #422 (`06216ba`),
  les registres faits, chaque session faisant ceux de ses pull requests (*décidé
  le 26 novembre*, `TODO_DONE.md` 3.65) ; `master` est dans `dev` avec #407
  (`339555a`, 3.69).
  Avant, au 24 novembre, aucune pull request n'était ouverte : #406 (`master`
  dans `dev` après 5.0.2) est fusionnée à `bc25407`, alors le commit de `dev` ;
  #405 (la version 5.0.2) est fusionnée à `c4438d9`, l'étiquette `v5.0.2` posée
  et la Release publiée (`TODO_DONE.md` 1 et 7.69) ; #401 à #404 sont
  fusionnées, leurs registres faits. Avant, au 20
  novembre, #391 est fusionnée (`a3428f2`), #397
  (`f4b691d`, 20 h 22 UTC : le `.deb` et le `.exe` avec FMA, le `.pkg` pour macOS
  15 et plus), #398 (`e733f87`, 22 h 10 UTC : leurs textes) et #399 aussi (les
  corrections de la relecture complète, de `release-review-fixes` vers
  `master` ; l'étiquette `v5.0.0` est posée sur son commit de fusion :
  `TODO_DONE.md` 2.3, 3.60, 3.61 et 7.63 à 7.65) ; aucune pull request n'est
  ouverte : #393 (hors des
  points : `gaol_fma()`, le `fma()` calculé avec des entiers ;
  `mingw-soft-fma`) est fusionnée, ses registres faits
  (`TODO_DONE.md` 2.3, 3.59 et 7.60), de même que #396 (les sources du manuel ;
  `manual-fma-393`, 2.3 et 7.61) ; #373 (le
  diagnostic d'un échec sous Rosetta ; `todo-rosetta-diagnostic-pow2`)
  est fermée sans fusion, son contenu étant dans `dev` (`TODO_DONE.md` 2.4), et
  #351 à #355 et #372 (la tâche PX) sont fusionnées, leurs registres faits, ceux
  de #350 (une suite de PW.6 ; `todo-pw6b-audit-mingw32`) ne l'étant pas ; #295
  (PS.2 ; `manual-neon-pown-text`), #296 (le cas (b) ; `manual-case-b-text`),
  #297 (la tâche PS ; `todo-ps-stale-texts`), #299 (PQ.2 ;
  `todo-pq-hexfloat-point`), #298 (PQ.1 ; `todo-pq-centered-form`), #300 (la
  recette de compilation croisée de `todo-notes/gcc12-aarch64/` ;
  `todo-notes-gcc12-aarch64`), #302 (la tâche PP ; `todo-pp-div-rel-n1-m`), #305
  (les `friend` ; `friend-cleanup`), #306 (`gaol_interval_core.h` allégé ;
  `core-detail-header`), #307 (les en-têtes ; `uniform-file-headers`), #308 (le
  découpage ; `core-split-domains`), #310 (du mainteneur, depuis
  `core-split-domains`), #311 (`fix-cstdint-include`) et #309 (`make dist` et
  Release ; `make-dist`), #312 (la CI sans `MATH-CORE` ; `ci-branches-timeout`),
  #313 (macOS 14 hors de la CI ; `manual-macos-14-texts`), #314 (la synthèse de
  #279 à #312 ; `synthese-279-312`), #315 (PJ.1, la couverture ;
  `todo-pj-coverage`), #316 (PJ.2, les mesures ; `manual-pj-measures`), #317 (la
  suite de #316 ; `manual-pj-followups`) et #318 (PJ.7, les restes de la
  synthèse ; `todo-pj7-synthese-leftovers`), #319 (`rewrite-todo-references`),
  #322 (`ci-push-dev`), #321 (`release-remove-notes`), #323 à #334 (la tâche PU
  ; `todo-pu1-periodic-rel` à `todo-pu12-ci-armel`), #335 (la tâche PV ;
  `todo-pv-reader-expressions`), #336 (la CI regroupée ; `ci-grouped-jobs`) et
  #337 à #349 (la tâche PW ; `todo-pw1-auto-config-fma` à
  `todo-pw12-lone-jobs-doc` et `todo-pw9b-macho-doc`) et #356 à #368 et #370 (la
  tâche PY ; `todo-py1-avx512-measured` à `todo-py12b-numbers-format` et
  `todo-py11b-internal-usings`, #369 étant fermée sans fusion) et #375 à #378
  (PY.12 ; `todo-py12c-useless-casts-lib`, `todo-py12d-useless-casts-tests` et
  `todo-py12e-float-loops`, `todo-py12f-tests-float-loops`) et #351 à #355 et
  #372 (la tâche PX ; `todo-px1-u128-schoolbook` à `todo-px5-reference-comments`
  et `todo-px6-ieee-basic-example`) et #379 (le reste de PX.3 ;
  `todo-px3b-test-eq-rest`) et #380 et #381 (la tâche PZ ;
  `manual-pz-review-fixes` et `synthese-pu-py`) et #382 (`todo-ph-gaol-texts`)
  et #383 (`manual-pj-coverage`) et #385 (`remove-expr-visitor`) et #386
  (`internal-expressions`) et #387 (`todo-pj8-configure-clean-traces`) et #388
  (`manual-pj3-coverage`), #390 (`dev` dans `master`), #391 (les registres de
  la version, de `dev` dans `master`), #392 (`mingw-round`) et #395
  (`performance-dev-only`) sont fusionnées,
  leurs registres faits ; `dev` est au commit `56201f1`, les registres de la
  couverture refaite (`TODO_DONE.md` 7.62), après `0173d0a`, la fusion de
  `master` dans `dev` (le 19 novembre à 11 h 57 UTC, avant #391 : elle
  n'apporte que `313ef2d`, et `dev` n'a ni #391, ni #397, ni #398, ni #399, qu'une
  fusion de `master` lui donnera), `fd1194f` (7.61), `a30f7dd`, la fusion de
  #396, `8d04887`, `3df7f08` et `f72b7d3` (7.60), `53db490`, la fusion de #393,
  `c365e68`, la fusion de #395, `137c990` (7.59),
  `cb2474b`, la fusion de #392, `2166289` (7.58), `5b4cb29` (7.57),
  `313ef2d`, la fusion de #390 dans `master`, `c38417e` (7.56), `fc8b9ac`, la
  fusion de #388, `9665f49` (7.54), `8a308a7`, la fusion de #387, `5d07c3a`,
  `c46a6a2` (7.53), `608af36` (7.52), `e30d8bd`, la fusion de #386, `c7f79f3`
  (7.51), `a6189a0`, la fusion de #385, `819e25d` (7.50), `5dff483`, `67f7073`,
  la fusion de #383, `269c895`, la fusion de #382, `74409aa`, les registres de
  la préparation de PJ (7.48), `2d3b47d`, ceux de PH (7.47), `9a2a88b`, la
  fusion de #381, `5c746d7`, la fusion de #380, `3d0616e`, les registres de PX
  (7.45), `9e36147`, la fusion de #379, `1307cf9`, les registres de PY (7.44),
  `41fa78a`, la fusion de #378, `9e257be`, les registres de PX (7.43),
  `7205e5c`, les registres de PY.12 (7.42), `a42d016`, la fusion de #377,
  `1bfca77`, les registres de PY (7.41), `1efa1c4`, la fusion de #368,
  `40c328a`, les registres de PW (7.40), `ebf2efd`, la fusion de #349,
  `8780a1c`, les registres de #336 (7.39), `89cd896`, la fusion de #336,
  `e3acf0a`, les registres de PV (7.38), `773d6a1`, la fusion de #335,
  `079687e`, les registres de PU (7.37), `998e61c`, la fusion de #334,
  `07dca51`, les registres des décisions de PU (7.36), `03f3783`, ceux de #319,
  #321 et #322 (7.35), et `f7046b9`, la fusion de #322, et `configure-clean` à
  `83e2f69`, la fusion de #321, toutes deux après `9d59e0c`, les registres des
  décisions de PJ.3 (7.33), après `0ae1840`, ceux de #318, et `f006421` (la
  fusion de #318, après celle de #317, `9cd5113`, de #316, `1afb90a`, et de
  #315, `df680fe`, le commit direct `7745279`, la fusion de #314, `2b5e4f9`,
  après celle de #313, `7949b41`, le commit direct `7528253`, la fusion de #312,
  `269c12e`, le commit direct `f27c6c2` et la fusion de #309, `dcce690`, après
  le commit direct `be73e24`, les fusions de
  #311, `d326846`, de #310, `d8c2699`, de #308, `13582c3`, de #307, `6ef18d7`,
  et de #306, `99229cc`, après celles de #305, `39ce501`, de #302, `9acea90`, de
  #301, `7053c74`, de #300, `ac9f130`, de #298, `0f469e7`, de #299, `36b4f93`,
  de #297, `5392bbc`, de #296, `7bc3d05`, et de #295, `5bd52a6`, et le commit
  direct `634e3e1`, après la fusion de #294, `1e23540`, après celle de #292,
  `130acea`, et celles de #293, #291, #290 et #289, les registres de #288,
  `6ed4441`, et la fusion de #288, `61a432b`). Ses branches sur GitHub sont
  `dev` et `master` (`configure-clean` est supprimée le 17 novembre ;
  `MATH-CORE` y est supprimée le 11
  novembre à 22 h 01 UTC, sa pointe `e80819a` dans `configure-clean`, ce que le
  mainteneur confirme le 12 novembre : `TODO_DONE.md` 8.1), avec les branches
  des pull requests ouvertes ; celles des pull requests jetables fermées
  (`experiment-pg*`, `todo-pg-xle-exfirst`) et de #279
  (`todo-pg-relations-order`), de #301 (`todo-pt-verif`) et de #311
  (`fix-cstdint-include`) sont supprimées depuis le 11 novembre (`TODO_DONE.md`
  8.1), comme celle de #307 (`uniform-file-headers`), et celles de #303
  (`todo-pt2-registres`) et de #304 (`todo-pt-fin-registres`) sont absentes
  (vérifié le 12 novembre) ; celles de #289 (`synthese-283-288`), de #290
  (`ieee1788-overlap`), de #291 (`todo-pn-trie-fin`), de #293
  (`todo-pn-d-times-x`), de #292 (`relation-loops`), de #294
  (`manual-thesis-style`), de #295 (`manual-neon-pown-text`), de #296
  (`manual-case-b-text`), de #297 (`todo-ps-stale-texts`), de #302
  (`todo-pp-div-rel-n1-m`), de #305 (`friend-cleanup`), de #306
  (`core-detail-header`), de #308 et #310 (`core-split-domains`), de #309
  (`make-dist`), de #312 (`ci-branches-timeout`), de #313
  (`manual-macos-14-texts`), de #314 (`synthese-279-312`), de #315
  (`todo-pj-coverage`) et de #316 (`manual-pj-measures`, supprimée le 12
  novembre par la session), de #317 (`manual-pj-followups`) et de #318
  (`todo-pj7-synthese-leftovers`) sont supprimées à leur fusion, comme
  `experiment-pj-vs-fpu`, l'expérience de CI jamais fusionnée, comme celles de
  #287 (`pown-rel`) et de #288 (`compoundm1`), et `std-exceptions` et
  `revert-285-std-exceptions` depuis le 4 novembre ; celles de #319, #321 et
  #322 sont supprimées à leur fusion, le 13 novembre, comme celles de #323 à
  #334, et, le 14, celles de #335, de #336 (`ci-grouped-jobs`) et de #337 à #349
  (`todo-pw3-pipefail` supprimée à la main), et celle de #320
  (`release-without-notes`) le 12 novembre, à la demande du mainteneur, avec, le
  14 novembre après la fusion de #336, les trois branches d'essai de CI
  (`experiment-ci-section4`, `experiment-ci-groups` et `experiment-ci-ipo` :
  `TODO_DONE.md` 8.1). Les branches de #356 à #370 (`todo-py*`) sont gardées :
  le mainteneur n'y touche pas (15 novembre, `TODO_DONE.md` 3.43). L'issue #198
  (`x / y` des intervalles NEON avec `FPCR.AH`) est ouverte, sans tâche dans
  `TODO.md` ; #185 est fermée, le masquage des exceptions de `pow` est gardé.
  L'issue #177 (`TODO_DONE.md`) n'est plus mise à jour (*décidé le 28 octobre*)
  : GitHub borne le corps d'une issue à 262 144 octets et le texte joint en fait
  plus de 270 000 (voir `TODO_DONE.md` 7.8).
- **La version 5.1.0** est proposée le 6 décembre, sur la demande du
  mainteneur, par #483 (`version-5.1.0` → `dev`) et #484 (`release-5.1.0` →
  `master`, la même branche sans les notes de travail), qu'il a fusionnées le
  7 décembre (`9ee8feb1` et `29490de2`). La session a posé l'étiquette
  annotée `v5.1.0` sur `29490de2`, la CI de `master` verte, et `release.yml` a
  publié la Release « GAOL 5.1.0 » avec ses trois paquets ; ses notes sont un
  résumé en anglais tiré du `ChangeLog`, posé sur l'accord du mainteneur,
  au-dessus de la liste que GitHub engendre (*décidé le 7 décembre*,
  `TODO_DONE.md` 3.99, §13). La version est faite.
- **À faire** : la tâche VN de `TODO.md`, ajoutée le 6 décembre sur les
  réponses du mainteneur aux questions de `TODO_AFTER.md`, nettoyé ce jour-là
  (`TODO_DONE.md` 3.98), est faite : le diagnostic de `reverse` sous Rosetta
  (VN.1, #499) et les textes de `-DGAOL_FMA=OFF` (VN.2, #500) sont fusionnés
  le 12 décembre, la Table 10.7
  dans les textes d'ITF1788 (VN.3) est faite le 11 décembre, et le test de la
  pull request de Boost.Interval (VN.4) abandonné (*décidé le 11 décembre* :
  aucun test factice, aucun correctif ni test pour le bogue d'une autre
  bibliothèque, `TODO_DONE.md` 3.108) ; la simplification de `gaol/` (*décidé
  le 8 décembre*, `TODO_DONE.md` 3.100), après les registres de #485 à #489,
  est faite par #501, fusionnée le 12 décembre, cinq de ses questions à
  décider (`TODO.md`) ; ni elle ni VN ne commençaient sans son mot, après #497 et ses registres
  (*décidé le 10 décembre*, `TODO_DONE.md` 3.107), et le mot est venu le 10
  décembre au soir (« traite une par une les tâches qu'il reste dans le
  fichier TODO.md », 3.108) ;
  rien ne change aux installations de Homebrew des deux jobs macOS 15 x86_64
  de `build-systems.yml` (la question ouverte de #497), et les jobs Intel
  restent sur macos-15-intel (*décidé le 10 décembre*) ; les textes qui disent
  les bornes les plus serrées partout restent sans réserve pour l'x87 (*décidé
  le 10 décembre*, `TODO_DONE.md` 3.107) ;
  une nouvelle tâche
  ne vient que du mainteneur.
  VJ et VM
  sont revues le 2 décembre, après VK (`TODO_DONE.md` 7.90) ; le 3, le
  mainteneur clôt VJ.2, VJ.5 et VJ.7 sans code et décide de seulement
  documenter VM (3.78), puis, le soir, de rendre `-fno-fast-math` à
  `gaol::gaol`, aux deux `gaol.pc` et à `gaol_dep` (3.83) : #464 est refaite
  pour cela (fusionnée le 4 décembre : la tâche VM est faite), et VM.2, le refus
  des deux options de Clang par un en-tête à part
  (#469, 3.79 et 3.82), est abandonné, #469 fermée et sa branche supprimée ;
  pour VJ, une branche pour VJ.8 et VJ.9 (#472, fusionnée le 4 décembre ;
  `pown` sur un `[+∞]` de registre est laissé tel quel et documenté : 3.86),
  et VJ.4, VJ.6 et la synthèse de VM avec celle de VK et de VF (3.84 ; faites
  par #481, fusionnée le 6 décembre). Les
  constats
  de la relecture du
  13 novembre sont faits (PU à PZ), PH est
  faite par #382 (les textes de GAOL que les signalements rendent faux ; les
  signalements eux-mêmes sont dans leurs issues et `TODO_AFTER.md` 2.6, avec
  l'accord du mainteneur), et la version (PJ) est publiée : la fusion de `dev`
  dans `master` par #390 (section 13), les registres par #391, les paquets avec
  FMA par #397 et leurs textes par #398, les corrections de la relecture
  complète des 19 et 20 novembre par #399, puis l'étiquette annotée `v5.0.0`,
  que la session a posée sur le commit de fusion de #399 quand toute la CI était
  verte, et qui a lancé la Release de `release.yml` (*décidé le 12 novembre* :
  `TODO_DONE.md` 3.36 ; le message de l'étiquette, le 17 novembre : 3.55 ; 3.56
  et 3.57). La couverture (97,6 % des 8 077 lignes, `TODO_DONE.md` 7.62) et le
  PDF du manuel (395 pages, 7.61) sont refaits le 19 novembre, au code de la
  version ; les temps de PJ.2 ne sont pas remesurés (*décidé le 17 novembre*).
  Après la version, les registres sont gardés : l'article 1.6 de
  `TODO_AFTER.md` (le ménage de la fin, les vider) est retiré le 6 décembre
  (*décidé* : `TODO_DONE.md` 3.98) ; l'annonce à Frédéric Goualard (l'issue
  #389, fermée le 23 novembre) et la licence des cas d'IBEX et de Codac, que la
  version n'a pas attendue (*décidé le 17 novembre* : 3.55), n'y sont plus (1.7
  et 1.8, retirés par le mainteneur le 29 novembre : `TODO_DONE.md` 7.77).
  Ce qui est reporté (le 113, le site, les traits pour YalAA et VNODE-LP, les
  décorations, ce qui attend du matériel) est dans `TODO_AFTER.md`. Les
  dépendances entre points sont écrites dans chaque tâche. Le mainteneur donne
  les tâches ou les points un par un (« traite la tâche PF », « traite le point
  129 ») : ne commence pas le suivant sans lui.

## 13. Une version : `dev` → `master`

`dev` est la branche des versions (*décidé le 17 novembre* : `configure-clean`,
qui retirait les notes, est supprimée). La première, v5.0.0, est publiée après
les tâches PU à PZ et la relecture complète des 19 et 20 novembre (*décidé le 13 novembre*).

**Depuis 5.1.0, `master` n'a plus les notes de travail** (`TODO.md`,
`TODO_AFTER.md`, `TODO_DONE.md`, `process.md`, `STEP.md`), que `dev` garde
(*décidé le 6 décembre*, `TODO_DONE.md` 3.99). Une version passe par deux pull
requests aux mêmes commits :

- `version-<version>` → `dev` : les commits de la version (`VERSION.txt`,
  `configure` régénéré, l'édition du manuel s'il y a lieu, le `ChangeLog`, les
  textes, le PDF du manuel en dernier) ;
- `release-<version>` → `master` : la même branche, plus un dernier commit qui
  supprime les cinq notes (`git rm TODO.md TODO_AFTER.md TODO_DONE.md
  process.md STEP.md`). `master` les ayant déjà supprimées, la suppression des
  deux côtés fusionne sans conflit, même si `dev` les a changées depuis.

Le mainteneur fusionne les deux, dans n'importe quel ordre. **Ne fusionne
jamais `master` dans `dev`**, et n'ouvre aucune pull request de `master` vers
`dev` (comme #406 après 5.0.2, #403 après 5.0.1) : la fusion supprimerait les
notes de `dev`, sans conflit si `dev` ne les a pas changées depuis la base
commune. `dev` reçoit la version par la première pull request ; les registres
de la version se font sur `dev` seul, après les fusions (§9). Pour 5.2.0 :
#495 (vers `dev`) et #496 (vers `master`), ouvertes et fusionnées le 9
décembre (`f6171faa` et `0bab22bb`), avec la synthèse de #488, #489 et #491 à
#494 en tête de la branche, l'étiquette `v5.2.0` posée le 10 sur `0bab22bb`.
Pour 5.1.0 :
#483 (vers `dev`) et #484 (vers `master`), ouvertes le 6 décembre et
fusionnées le 7 (`9ee8feb1` et `29490de2`), l'étiquette `v5.1.0` posée le 7
sur `29490de2`. Après la
fusion vers `master`, la session pose l'étiquette annotée sur son commit de
fusion dès que la CI de `master` est verte, et suit `release.yml`, qui crée la
Release avec les notes que GitHub engendre (les titres des pull requests, en
français) ; elle les remplace ensuite (`gh release edit --notes-file`) par un
résumé en anglais de ce qui change pour l'utilisateur, tiré de l'entrée du
`ChangeLog`, suivi de cette liste, le texte montré au mainteneur avant
(*décidé le 7 décembre* pour 5.1.0, `TODO_DONE.md` 3.99). Depuis #498, la
Release compte 83 fichiers, que le job `release` attend tous : un job arrêté
par une panne du runner (« exec format error » d'un conteneur Raspbian, un
503 de Chocolatey) se relance (`gh run rerun --failed`) avant que la Release
soit jugée (*décidé le 12 décembre*, `TODO_DONE.md` 3.110). Les points
qui suivent, écrits pour 5.0.0 à 5.0.2, valent avec cette règle : là où ils
disent qu'une pull request vers `master` porte les registres ou que `dev`
reçoit `master` ensuite, c'est l'ancienne façon.

1. **Quand.** Le mainteneur le dit. Les tâches de `TODO.md` qui précèdent la
   version sont faites, et la CI de `dev` est verte.
2. **L'essai de la fusion**, sans rien pousser :

   ```sh
   git fetch origin
   git merge-tree --write-tree origin/master origin/dev   # sans conflit :
   l'arbre
   git rev-parse origin/dev^{tree}                         # le même
   ```

   Essai du 17 novembre à `fc8b9ac` : sans conflit, et l'arbre est celui de
   `dev` (`54ed853`) ; `master` a quatre commits de plus : les deux de
   `.claude/CLAUDE.md`, que `dev` avait aussi, leur retrait et la fusion de la
   pull request #384 (9 h 42 UTC), qui les a retirés de `master`. Depuis
   5.1.0, l'essai se fait avec la branche de la version :
   `git merge-tree --write-tree origin/master release-<version>` doit donner,
   sans conflit, l'arbre de `release-<version>` (essai du 6 décembre :
   `acdc402f`).
3. **La vérification.** La CI de `dev` est verte. Les trois archives (`cmake
   --build <build> --target dist`, `make dist`, `meson dist --formats gztar`)
   donnent exactement les fichiers de `git archive HEAD`, que `.gitattributes`
   prive des notes : `buildsystems-dist` le contrôle à chaque push et à chaque
   pull request. La couverture, les mesures de PJ.2 et le PDF du manuel se
   refont si le code ou les textes ont changé (`TODO_DONE.md` 3.54 ; pour
   v5.0.0, 7.61 et 7.62).
4. **La pull request.** Le mainteneur fusionne lui-même celle de `dev` vers
   `master` (*décidé le 12 novembre*), une vraie fusion ; le 17 novembre il a
   demandé à la session de l'ouvrir (#390). Puis la session pose l'étiquette,
   sur son mot, quand toute la CI est verte, les jobs sans runner relancés
   (*décidé le 17 novembre*). `master` n'accepte que des pull requests : les
   registres qui suivent la fusion y entrent par une pull request de `dev`,
   avant l'étiquette, que le mainteneur fusionne aussi (#391) ; pendant qu'elle
   est ouverte, aucun push sur `dev` sans son accord (il relance la CI de la
   pull request), et une pull request fusionnée dans `dev` pendant ce temps
   entre aussi dans `master` et dans l'étiquette (#392 et #395, le 18 novembre :
   `TODO_DONE.md` 3.58 et 2.3 ; #393 et #396, le 19 : 3.59 et 7.61). Une pull request
   vers `master` doit porter, avec les registres, le manuel (les sources et le
   PDF) et le reste de ce que le code change (*demande du mainteneur, 19
   novembre*) : elle se vérifie avant de la dire prête. Un changement qui doit entrer après la fusion de `dev` et avant l'étiquette passe par une pull request de plus, d'une branche à part vers `master` : pour v5.0.0, #397 (les paquets avec FMA, *décidé le 19 novembre* : `TODO_DONE.md` 3.60), puis #398 (leurs textes, que #397 avait fusionnée avant leur correction) et #399 (les corrections de la relecture complète que le mainteneur a demandée avant l'étiquette, `TODO_DONE.md` 3.61), dont le commit de fusion porte l'étiquette ; `dev` reçoit ensuite `master`. Pour v5.0.0, il a demandé que ces registres disent la
   version
   publiée avant même l'étiquette (*décidé le 18 novembre* : `TODO_DONE.md`
   3.57), pour que `master` n'ait rien à rattraper après elle. Les notes sont
   alors dans l'arbre de `master`, non dans ses archives.
5. **Après la version**, le développement continue dans `dev`, que `master`
   rattrape à chaque version, par une branche `release-<version>` qui supprime
   les notes (ci-dessus).

6. **Pour v5.0.1** (23 novembre, l'issue #400 : `TODO_DONE.md` 3.62). Un
   correctif de `dev` (#401), puis la version : `VERSION.txt` et les chaînes de
   `configure` qui portent la version, à la main quand l'autoconf de la machine
   n'est pas celui du fichier (2.71 contre 2.72 : la différence ne porte alors
   que la version), dans une pull request de `dev` vers `master` (#402), que le
   mainteneur a demandé à la session de fusionner (« fusionne »), puis
   d'étiqueter : une exception à §3.2, valable pour cette demande. Dans la
   session : `gh pr create` échoue (GraphQL, HTTP 403) ; la pull request s'ouvre
   par `gh api repos/Jordan08/GAOL/pulls -f title=... -f head=... -f base=...
   -F body=@fichier`, et la fusion par `gh api -X PUT
   repos/Jordan08/GAOL/pulls/402/merge -f merge_method=merge`. Les
   relances de la CI sont celles du §10 : la configuration « Coverage » de
   `linux.yml` (le délai de 300 s de `numbers`, de 66 s à plus de 300 s sur le
   même code ; 600 s depuis #434), puis trois jobs macOS arm64 sans runner («
   The job was not acquired by Runner of type hosted »), `gh api -X POST
   repos/Jordan08/GAOL/actions/runs/<id>/rerun-failed-jobs` ; de même pour le
   `.pkg` de `release.yml`. **Le conteneur de la session ne peut pas pousser
   l'étiquette** : son proxy refuse l'écriture des références hors de sa branche
   (HTTP 403 pour `git push origin v5.0.1`, et « Write access to this GitHub API
   path is not permitted » pour l'API `git/tags`). La session crée l'étiquette
   annotée en local, donne au mainteneur les commandes (`git tag -a v5.0.1
   <commit> -m "GAOL 5.0.1: ..."`, `git push origin v5.0.1`) et regarde
   `release.yml` une fois l'étiquette poussée. Les notes de la Release sont
   celles que GitHub engendre à partir des titres des pull requests, en français
   : le mainteneur les a écrites à la main pour v5.0.0, en anglais. Les
   registres suivent dans une pull request de `master` vers `dev`.

7. **Pour v5.0.2** (24 novembre, #404 : `TODO_DONE.md` 3.64). Une pull request
   de `dev` vers `master` (#405), sur la demande du mainteneur, qui porte, comme
   le veut le 4, la version (`VERSION.txt`, et `configure` régénéré par
   `autoconf` 2.72 : seules les chaînes de la version changent), l'entrée du
   `ChangeLog` et de `doc/differences.md`, le PDF du manuel refait (la cible
   `pdf` de CMake, `-DWITH_DOC=ON`) et les registres ; la couverture n'est pas
   refaite (sa réponse). Le mainteneur fusionne, puis la session pose
   l'étiquette annotée sur le commit de fusion, la CI de `master` au vert
   (`TODO_DONE.md` 3.64).
