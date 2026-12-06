# Reporté

Tout ce qui est reporté sur GAOL v5 au 3 décembre 2026 (v5.0.0 est publiée :
`TODO_DONE.md` 3.57, 3.60 et 3.61) : ce qui vient après la version v5.0.0, ce que le
mainteneur a reporté indéfiniment, ce qu'il a écarté en laissant une porte
ouverte, et ce qui attend du matériel. Ce fichier et l'issue #178 ont le même
contenu. Ce qui restait à faire avant la version était dans `TODO.md` (issue
#179, vide depuis la version), ce qui est fait et décidé dans `TODO_DONE.md`
(l'issue #177 n'est plus mise à jour). Ce que la relecture du 4 novembre a
relevé sans suite dans aucun registre est réparti, depuis le 8 novembre, entre
les trois registres (`TODO_DONE.md` 3.25 ; `TODO_fin.md`, qui le contenait, est
supprimé), et ce qui sortait d'ici, fait, est dans `TODO_DONE.md` (3.19).

Rien de ce fichier n'était à faire avant v5.0.0, et rien ne l'est sans
l'accord du mainteneur.
Après v5.0.0, le développement continue dans `dev` (*décidé le 12 novembre*,
`process.md` §13) : `master` ne reçoit que les versions de `dev`
(*décidé le 17 novembre* : `configure-clean` est supprimée). La
GitHub Release que `release.yml` fait à l'étiquette remplace le « pas de GitHub
Release, l'étiquette suffit » du 3 octobre (*décidé le 12 novembre au soir* :
`TODO_DONE.md` 3.36). Les points gardent leur lettre et leur ancien numéro
(voir `TODO_DONE.md`, « Comment lire ce fichier »).

## 1. Après la version

1. **113 (AJ)** [L] : se passer du changement du sens d'arrondi. *Reporté après
   la version le 22 octobre (Q7)* : l'étude peut changer ce que la bibliothèque
   promet (le sens d'arrondi du programme entre `gaol::init()` et
   `gaol::cleanup()`) et les noyaux, donc les temps de la tâche PJ (point 33) ;
   le comportement actuel, documenté, reste celui de v5.0.0. Question du
   mainteneur, le 18 octobre : avec les algorithmes de base d'aujourd'hui, le
   changement du sens d'arrondi est-il toujours nécessaire, les calculs ne
   seraient-ils pas valables sans lui, et dans quels opérateurs ou fonctions
   élémentaires l'est-il ? Ce qui suit vient de la lecture du code et de la
   documentation ; rien n'a été écrit ni mesuré.
   - **Étudier des noyaux qui laissent le sens d'arrondi au plus proche.** Les
     algorithmes actuels supposent l'arrondi vers le haut, et ne sont pas
     valables au plus proche : les noyaux SSE2 calculent `<-inf, sup>` par un
     seul arrondi vers le haut (`_mm_add_pd`, `_mm_mul_pd`, `_mm_div_pd` de
     `gaol/core/gaol_interval_sse_impl.h`), et `sup` pourrait alors passer sous
     la valeur exacte ; CORE-MATH lit le sens dans MXCSR, `f_up(x)` y est la
     borne supérieure et `previous_float(f_up(x))` l'inférieure
     (`gaol/math/gaol_double_op.h`). Ce qu'il faut, c'est un arrondi dirigé,
     non un changement de sens :
     - sur le chemin AVX-512 (`GAOL_PREFER_AVX512`), `+ - * / sqrt sqr` et les
       puissances entières n'en changent pas, l'arrondi étant dans l'instruction
       (`er_mul2`, `_mm_div_round_sd`, `pown_large_er`) ;
       `GAOL_PRESERVE_ROUNDING` y coûte 1,0 à 1,5 fois
       (`doc/compare/performance.md`) ;
     - sur le chemin SSE2 seul, le sens vers le haut est indispensable, et
       `GAOL_PRESERVE_ROUNDING` y coûte deux écritures de MXCSR par opération
       (`sqr` : 8,1 ns contre 2,1 avec AVX-512) ;
     - les fonctions élémentaires et `pow` le demandent partout, CORE-MATH ne
       prenant pas le sens en paramètre (voir le 112 en 3).
   - **Ce que donnerait le sens laissé au plus proche**, par des formules
     connues qui ne sont ici ni écrites ni testées :
     - `+` et `-` : TwoSum donne l'erreur exacte, hors dépassement, d'où les
       mêmes bornes que maintenant, bit à bit ;
     - `*` : l'erreur `fma(a, b, -p)` est exacte hors sous-dépassement, où il
       faut mettre à l'échelle ;
     - `/` et `sqrt` : le reste `fma(-q, b, a)` ou `fma(s, s, -x)` donne de quel
       côté est le résultat arrondi ;
     - les fonctions élémentaires : seules des bornes valables mais plus larges,
       `[previous_float(r), next_float(r)]`, 2 ulp au lieu de 1 (c'est le
       `namespace nearest` de `gaol/math/gaol_double_op.h`, qu'aucune opération
       n'emploie) ; le signe de l'erreur de CORE-MATH n'est pas exposé, et le
       modifier irait contre la règle de garder `3rd/math-core` proche de
       l'amont ;
     - `pown` : le dernier `fma(K, h, l)` est un arrondi vers le haut, à
       remplacer par `next_float`.
     - À l'inverse, `midpoint`, `chi` et l'écriture des intervalles passent déjà
       par `round_nearest()`.
   - **À mesurer** : le gain, qui est que les `double` du programme ne sont plus
     arrondis vers le haut de `gaol::init()` à `gaol::cleanup()` (le tableau de
     `doc/using.md`) et que `GAOL_PRESERVE_ROUNDING` devient inutile, mince avec
     AVX-512 et réel sur les machines sans (SSE2 seul, FPU) ; et le coût, ces
     noyaux faisant plus d'opérations que la sonde et l'addition vers le haut du
     build par défaut, donc probablement plus lents. Un prototype de `+ - * /
     sqrt` au plus proche avec FMA, comparé aux noyaux actuels en résultats (bit
     à bit, `tests/rounding_direction.cpp`) et en temps (`doc/compare`), suffit
     à décider ; les fonctions élémentaires restent le point dur.
   - **Sur arm64**, #146 a ramené `GAOL_PRESERVE_ROUNDING` de 39 à 27 ns par
     opération sur un M2 : la vérification du sens est un `mrs` (0,8 ns, sans
     indicateur levé), mais deux `msr` qui changent le sens restent (11 ns
     chacun, le plancher), et `x.midpoint()` (28 ns) en paie deux aussi. Passer
     sous 5 ns demande de ne pas écrire FPCR : les transformations exactes à
     base de FMA ci-dessus, ou un noyau qui calcule vers le plus proche ; à
     étudier avant de s'y engager, les bornes étant en jeu.
2. **70 (AK)** [M] : un site de documentation sur GitHub Pages, *décidé le 3
   octobre* : un site généré depuis `doc/*.md`, avec le PDF du manuel, publié
   par un workflow, sans la référence HTML de Doxygen (supprimée par le commit
   `29f280b`). Sorti du point I le 18 octobre, à la demande du mainteneur : le
   site vient après les textes de I, qu'il publie et qui sont fusionnés (#140).
   Sans dépendance, mais l'annonce étant privée, rien ne l'exige pour la
   version.
3. **28 (X)** [L] : des en-têtes optionnels au-dessus du cœur scalaire pour
   YalAA et VNODE-LP. *Décidé le 3 octobre* : des traits GAOL pour YalAA et un
   backend intervalle pour VNODE-LP, et non la promotion en `gaol/box.h`,
   `gaol/dual.h` et `gaol/affine.h` des `examples/box.h`, `examples/dual.h` et
   `examples/affine.h` (un type boîte, la différentiation directe, les formes
   affines, dont se servent les exemples 03 à 14 et qui ne sont pas installés).
   Le plan détaillé était dans `points_w4.py` (son plan du 28 reprend la
   promotion des en-têtes, que la décision du 3 octobre écarte : la décision
   l'emporte), retiré du dépôt par #387 : `git show
   5d07c3a2:todo-notes/orchestration/points_w4.py`. Après la version.
4. **Les exceptions d'IEEE 1788-2015** [M] (*demandé par le mainteneur le 5
   novembre* : « Cette modif doit être dans gaol_core et exportée dans gaol et
   gaol_ieee1788 »). Une opération de la norme rend toujours une valeur, et
   signale en plus une exception quand le cas l'exige, par un mécanisme que le
   langage ou l'implémentation définit et qui appelle un gestionnaire (12.1.3) ;
   ces exceptions sont distinctes des décorations (2.1), qu'elles ne supposent
   pas. GAOL v5 n'en signale aucune : 33 cas d'ITF1788 attendent
   `UndefinedOperation` ou `PossiblyUndefinedOperation`, dont seul le résultat
   est vérifié (`doc/compare/itf1788.md`). Celles des intervalles nus :
   - `UndefinedOperation`, quand un constructeur échoue (12.12.7, 13.4) :
     `numsToInterval(l, u)` pour l > u, un NaN, l = +∞ ou u = −∞ ;
     `textToInterval` d'un texte qui n'est pas un littéral, ou de `[l, u]` dont
     l est au-dessus de u ; `exactToInterval` d'une entrée invalide.
     `gaol_ieee1788` rend alors l'ensemble vide sans rien dire, et `gaol` lève
     `std::invalid_argument` pour un texte mal formé (#285) ;
   - `PossiblyUndefinedOperation`, quand le constructeur ne sait pas décider si
     l ≤ u (12.12.7, cas (b)) : les bornes calculées, pi, les nombres loin
     au-delà des doubles (5.1, et `TODO_DONE.md` 3.26) ;
   - `InvalidOperand` (14.3) : l'implémentation doit (« shall ») donner un moyen
     de demander ce signal quand un objet ne représente aucun intervalle, ce
     que sont les états bruts que l'interface ne produit pas (`[-0, NaN]`,
     5.6 et 5.7) ;
   - sans objet : `IntvlPartOfNaI` (12.12.11) et les signaux facultatifs de 8.1
     et de 11.3 supposent les décorations, et `IntvlOverflow` (7.5.2) n'arrive
     pas, tout type de cette version de la norme contenant la droite entière
     (12.5.1).

   Le mécanisme est dans `gaol_core` (`gaol/core/gaol_interval_core.h`),
   exporté par `using` dans `gaol` (`gaol/gaol_interval.h`) et dans
   `gaol_ieee1788` (`gaol/gaol_ieee1788.h`), comme les autres fonctions ; les
   constructeurs de `gaol_core` et le lecteur (`gaol_literal()`,
   `gaol/parser/gaol_interval_parser.ypp`) le déclenchent. *À décider* avant le
   code :
   - la forme : un indicateur collant, local au thread, qu'on lit et efface
     comme `fetestexcept()` et `feclearexcept()`, un gestionnaire que le
     programme installe, ou les deux ; pas un `throw` dans `gaol_ieee1788`, qui
     doit rendre l'ensemble vide (12.1.3) ; un indicateur marche aussi sans les
     exceptions C++ ; la forme est à documenter (questionnaire de 4.4, c.5) ;
   - `gaol` : garder `std::invalid_argument` (#285) en levant l'indicateur en
     plus, ou non ;
   - ce qui lève `UndefinedOperation` : les seuls constructeurs de la norme, ou
     aussi `interval(l, u)` de `gaol_core`, dont GAOL se sert lui-même (aucun
     appel interne ne doit lever l'indicateur) ;
   - `InvalidOperand` : un test de chaque opérande à l'entrée de chaque
     opération coûte sur le chemin rapide : une option de compilation,
     désactivée par défaut, ou un mode à l'exécution ;
   - le coût : `interval(l, r)` est dans `gaol_performance` ; `thread_local`
     sert déjà (`gaol/parser/gaol_expression.cpp`), mais son coût dépend de la
     plateforme (le TLS émulé de GCC pour MinGW-w64, à vérifier).

   Les tests : les 33 cas d'ITF1788 (`EXCEPTIONS` de
   `doc/compare/itf1788/itf1788.py`, qui vérifierait alors le signal) ; pour
   chaque constructeur, dans les deux espaces de noms, le signal levé quand il
   le faut et seulement alors, sur deux threads ; aucune autre opération ne lève
   `UndefinedOperation` ni `PossiblyUndefinedOperation`. À mettre à jour avec :
   `doc/compare/itf1788.md`, l'en-tête de `gaol/gaol_ieee1788.h`, l'exemple 15
   (`examples/15_text_and_ieee1788.cpp`), le manuel et le texte de
   `doc/differences.md` sur le cas (b) (`TODO_DONE.md` 3.26).
5. **PO, les réductions d'IEEE 1788-2015 (12.12.12)** [L] (*demandé par le
   mainteneur le 5 novembre* comme tâche PO de `TODO.md`, « ajoute sum, dot,
   sumSquare et sumAbs dans une tâche PO », puis reporté ici le même jour, « met
   la tâche PO dans TODO_AFTER.md »). 12.12.12 est dans les opérations requises
   (« shall », 12.12, p. 60, et 12.12.12, p. 65 : pour le format parent de
   chaque type d'intervalles conforme à IEEE 754, ce qu'est `interval`), au
   contraire des fonctions de pente (10.6.2) et des opérations exactes
   (12.13.5), seulement recommandées, qui restent en 2.3. GAOL v5 n'en a aucune
   (la liste « Not provided » à la fin de `gaol/gaol_ieee1788.h`, la section
   « What is not provided » du manuel), et les 15 cas de
   `libieeep1788_reduction.itl` du banc ITF1788 sont comptés non fournis
   (`doc/compare/itf1788.md`, `NOT_PROVIDED` de
   `doc/compare/itf1788/itf1788.py`) : v5.0.0 sort sans elles.

   Ce ne sont pas des opérations d'intervalles, mais celles de 9.4 d'IEEE
   754-2008 sur des vecteurs de nombres du format parent (des `double`),
   correctement arrondies :
   - le résultat exact, arrondi une seule fois dans le sens d'arrondi courant,
     sans débordement ni sous-dépassement intermédiaire ; un zéro exact est +0
     dans tous les sens, sauf vers −∞, où il est −0 ;
   - `sum` et `dot` rendent NaN si elles rencontrent un NaN (∞ × 0 compris pour
     `dot`) ou des infinis des deux signes ; `sumSquare` et `sumAbs` rendent +∞
     si elles rencontrent un infini, sinon NaN si elles rencontrent un NaN ;
   - le reste (débordement et sous-dépassement du résultat, indicateurs d'IEEE
     754, longueur nulle) suit 9.4 d'IEEE 754-2008, qui n'est pas dans l'arbre
     et reste à lire ; `Inexact` est levé sauf si le résultat est exact ;
   - la norme recommande de les fonder sur un accumulateur exact (12.13.5).

   *À décider* avant le code :
   - **l'interface** : les noms de la norme dans `gaol_ieee1788`, et les noms et
     la présence dans `gaol` ; les arguments (un pointeur et une longueur, comme
     9.4, ou des itérateurs ; GAOL est en C++11, sans `std::span`) ; le code
     dans `gaol_core`, exporté par les deux espaces de noms comme le reste (et
     comme les exceptions, en 1.4) ;
   - **le sens d'arrondi** : le sens courant est vers le haut entre
     `gaol::init()` et `gaol::cleanup()` dans le build par défaut, et celui du
     programme avec `GAOL_PRESERVE_ROUNDING` (`doc/using.md`) : lire le sens à
     l'appel, comme la norme le dit, et fournir ou non aussi les quatre sens
     fixes que le banc ITF1788 nomme (`sum_nearest`, `sum_up`, `sum_down`,
     `sum_zero`, et de même pour `dot`, `sum_abs` et `sum_sqr` ; ses 15 cas
     sont tous au plus proche) ;
   - **l'algorithme** : un accumulateur exact en entiers (environ 2 100 bits
     pour `sum` et `sumAbs`, 4 200 pour `dot` et `sumSquare`, plus les
     retenues), qui ne dépend ni du sens d'arrondi ni du `fma()` de la
     plateforme (ceux de msvcrt et de Cygwin sont mal arrondis, #127, #175), et
     que `gaol/math/gaol_u128.h` aide (`gaol_u128_mul64()`) ; ou des
     transformations exactes (le `two_sum()` de
     `gaol/core/gaol_interval_core.cpp`, des produits exacts par `fma`) avec un
     arrondi final correct dans les quatre sens, plus rapides mais plus
     difficiles à prouver près du débordement et des sous-normaux ;
   - **les indicateurs** : `Inexact` (12.12.12) et ce que 9.4 d'IEEE 754-2008
     dit d'`Overflow`, d'`Underflow` et d'`Invalid` (∞ − ∞, ∞ × 0) ; la règle
     de process.md §4.4 (aucun `FE_INVALID` sur un opérande vide) vise les
     intervalles, pas ces opérations sur des nombres.

   Les tests (process.md §5) : les 15 cas d'ITF1788, qui sortent alors de
   `NOT_PROVIDED`, et des vecteurs comparés à la somme exacte de
   `fractions.Fraction` de Python, arrondie dans les quatre sens : de fortes
   annulations, `[DBL_MAX, DBL_MAX, -DBL_MAX]` (qui ne doit pas déborder), des
   sous-normaux, des infinis des deux signes, des NaN, ∞ × 0, la longueur
   nulle, le signe des zéros dans chaque sens, et le sens d'arrondi du
   programme rendu tel quel. À mettre à jour avec : la liste « Not provided »
   de `gaol/gaol_ieee1788.h`, la section « What is not provided » du manuel,
   `doc/compare/itf1788.md` et l'article 2.3.
6. **Le ménage de la fin** : l'image Docker `i386/debian:trixie` de #111 reste
   sur la machine (`debian:trixie` et `ubuntu:24.04` ont été supprimées le 31
   octobre : `TODO_DONE.md`, 8.1) ; les registres `TODO.md`, `TODO_DONE.md` et
   `TODO_AFTER.md` sont à vider après la version (publiée), et
   leurs issues #177 à #179 à fermer ou à garder alors. `todo-notes/` (ramené de
   la branche `todo-status`, supprimée) est retiré du dépôt le 17 novembre par
   #387 : ses rapports restent au commit `16a2f60` et le reste, la synthèse
   comprise, au commit `5d07c3a2` (`git show 5d07c3a2:todo-notes/synthese.md`).

## 2. Reporté indéfiniment

1. **26 (W)** : des décorations (issue #67). GAOL n'a que des intervalles nus
   (clause 11 d'IEEE 1788-2015) : `sqrt` d'une boîte négative est vide et passe
   tous les tests d'inclusion, `interval(DBL_MAX*10)`, `x + INFINITY` et `x *
   NAN` sont vides sans rien dire, et `gaol_ieee1788::textToInterval` rend
   l'ensemble vide pour un texte mal formé, qu'on ne distingue pas de `[empty]`.
   Le choix (issue #67) : les décorations d'IEEE 1788 (plus complet, mais change
   l'interface et le coût) ; un simple indicateur local au thread, positionné
   quand un argument sort du domaine (c'est le découpage prévu dans
   `points_w4.py`, retiré par #387 : article 1.3) ; ou seulement documenter (les
   pièges de « Common errors », fait par #140). Reporté le 3 octobre, après la
   version. *Décidé le 22 octobre (Q5)* : rien pour l'instant, GAOL reste un
   intervalle nu et les pièges sont documentés (#140) ; reporté indéfiniment.
   L'issue #67 reste ouverte. Les exceptions de la norme, qui sont distinctes
   des décorations (12.1.3), sont en 1.4.
2. **106 (AI), le reste (c) et (d)** (*décidé le 28 octobre* : rien) : (c) les
   opérations avec un double (`x * 2.0`) n'ont pas les noyaux de #157 sur aucune
   cible (#124) : `x *= d`, `x /= d` et `x %= d` branchent encore sur le signe
   de `d` avec les intervalles FPU, SSE2 et NEON (#250 n'a changé que le test de
   `d` des intervalles NEON, et #191 et #220 que le `x / d` du chemin AVX-512) ;
   (d) l'effet de `__vectorcall` (les noyaux `add_bounds()` et les autres de
   Visual C++ et de clang-cl x64, #148) n'est pas séparé dans les temps de la
   CI ; #193 l'a étendu à x86 32 bits, où le banc A/B ne montre aucune
   différence au-delà de 5 % sur ses rapports FPU / SSE2, et le mainteneur l'y a
   gardé. À rapprocher de `doc/simd.md` (#154). Reporté, sans condition.
3. **Les opérations d'IEEE 1788-2015 que GAOL ne fournit pas** (*décidé le 4
   novembre*, #290 : « Aucune pour l'instant ») : les fonctions de pente de la
   Table 10.6 (`expSlope1`, `expSlope2`, `logSlope1`, `logSlope2`, `cosSlope2`,
   `sinSlope3`, `asinSlope3`, `atanSlope3`, `coshSlope2` et `sinhSlope3`) et
   les opérations exactes de 12.13.5, avec les décorations (l'article 1, le
   point 26). Les opérations de réduction `sum`, `dot`, `sumSquare` et `sumAbs`
   (12.12.12), que la norme requiert, en sortent le 5 novembre : c'est la tâche
   PO, demandée par le mainteneur et reportée après la version (1.5). La liste
   est à la fin de `gaol/gaol_ieee1788.h` et dans la section « What is not
   provided » du manuel, qui citent les réductions jusqu'à PO. Des 418 cas non
   fournis du banc ITF1788 (`doc/compare/itf1788.md`), 15 sont ceux des
   réductions (PO) et 403 ceux de huit fonctions qui ne sont pas dans la norme
   (`cot`, `acot`, `coth`, `acoth`, `csc`, `csch`, `sec` et `sech`). `overlap`
   (10.6.4) est fournie depuis #290. Reporté, sans condition : le mainteneur
   donne ces opérations une à une.
4. **`overlap` dans l'analyseur** (#290) : le lecteur de texte et les
   expressions (`textToInterval`, `gaol/parser/gaol_interval_parser.ypp`) ne
   connaissent pas `overlap`, qui rend un état et non un intervalle : le type de
   retour des expressions changerait. Pas fait, à traiter à part si cela sert
   (les questions ouvertes de #290). Reporté, sans condition.
5. **`product_of_bounds()` sans paramètre de gabarit** (#366) : dans
   `gaol/core/gaol_interval_sse_impl.h`, `product_of_bounds(x, y, mul)` est un
   gabarit sur le foncteur des produits ; depuis que #366 a retiré
   `finite_products` (sans appelant depuis `cf60ef6`, le 17 octobre), son seul
   appelant est `mul_special()`, avec `products_with_infinities()`. La rendre
   non générique (le foncteur dans la fonction) simplifierait la lecture, sans
   effet sur une borne. Pas fait (*décidé le 16 novembre*) : du code
   arithmétique sensible pour un gain de lisibilité ; à reprendre avec un autre
   changement de ce fichier, en vérifiant que le code objet ne change pas (la
   méthode de #377). Reporté, sans condition.

6. **Les signalements à d'autres projets (l'ancienne tâche PH)** [accord]
   (*demandé par le mainteneur le 17 novembre* : « Vide la tâche PH en mettant
   à jour les issues ou en faisant une relecture de chaque issue »,
   `TODO_DONE.md` 3.48). Rien n'est envoyé, et rien ne l'est sans l'accord du
   mainteneur, qui décide projet par projet. Chaque issue porte ses textes
   anglais prêts à coller, ses correctifs, ses répliques, ses vérifications
   (relues le 17 novembre) et ce que le mainteneur a à faire ; les textes de
   GAOL que ces vérifications rendent faux sont corrigés par #382 (fusionnée).
   Les états des projets visés sont ceux du 10 au 13 novembre : les refaire
   avant chaque envoi. Ordre conseillé : ce qui est prêt et qui a une valeur
   pour GAOL, puis
   ce qui demande une réplique à écrire, puis ce qui ne demande probablement
   rien.
   - #125 CORE-MATH : envoyer la série de 8 correctifs, par e-mail à
     core-math@inria.fr ou par merge request sur gitlab.inria.fr. Au 1er
     décembre, #450 importe la tête de `master` de l'amont, `4531625f` : avec
     la numérotation de `3rd/README.md`, les patches 2, 5, 7, 8, 9 et 10
     s'appliquent à elle, pas le 1 (`cos.c`, `cosh.c`, `sinh.c`, `sinpi.c` et
     `sincos.c`) ni le 6 (`asinpi.c`, `cbrt.c` et `rsqrt.c`, où l'amont a
     ajouté sa branche `__CYGWIN__`) : à refaire sur la tête du jour de
     l'envoi, avec les états des autres projets. Le 3 décembre, #457 (VI.2)
     relit les correctifs dans `3rd/README.md` : le 5 ne couvre pas le
     quatrième `switch (fegetround())`, celui de `qint_tod()`, que
     `457b0640` ajoute sur `4531625f`, et couvre maintenant le x86 32 bits
     avec SSE2 ; le 7 corrige aussi la conversion d'un entier de 64 bits par
     `fild` du x86 32 bits avec SSE2 ; la passe de clang-cl sous wine a bien
     été faite. Le 6 garde `__x86_64__` seul : à étendre comme le 5 en le
     refaisant (*décidé le 3 décembre*, commentaire du 3 décembre de #125 ;
     `TODO_DONE.md` 3.80). La copie de GAOL du 7
     (`3rd/math-core/src/binary64/pow/pow.c`, lignes 1228 à 1234) garde un
     commentaire qui ne nommait que GCC (une remarque de #457) : #470 le
     remplace par celui du correctif 7. L'item 7 de « What differs from
     upstream » de `3rd/README.md` ne parle encore que de GCC et d'ARM (« GCC
     calls `__aeabi_l2d` ») : c'est juste pour la copie de GAOL, que GCC
     compile dans la CI armhf (une remarque de #470).
   - #126 GCC : deux commentaires sur les bogues 91861 et 118541 de Bugzilla,
     un troisième, facultatif, sur le 52258 ; le texte du rapport pour GCC 12.2
     sur aarch64 est dans #374.
   - #127 mingw-w64 : un commentaire sur le bogue 848 de SourceForge, et le
     correctif de `round()` et de `roundf()` à la liste mingw-w64-public de
     lists.sourceforge.net (abonnement à la liste).
   - #129 ITF1788 : deux issues sur github.com/oheim/ITF1788 (dépôt inactif
     depuis 2018) ; la Table 10.7 d'`overlap` est à décider.
   - #130 Boost.Interval : une issue sur github.com/boostorg/interval ; la
     pull request, dont le test manque, est à décider.
   - #131 Microsoft : trois rapports sur la Developer Community (compte
     Microsoft), un quatrième facultatif.
   - #132 Apple : rien ; un Feedback facultatif (Feedback Assistant, Apple ID) ;
     issue fermée le 17 novembre.
   - #133 LLVM : rien ; une demande facultative (github.com/llvm/llvm-project) ;
     issue fermée le 17 novembre.
   - #134 gmpy2 : rien à l'amont ; un bogue Launchpad facultatif.
   - #135 musl et #137 libieeep1788 : rien ; issues fermées le 17 novembre.
   - #136 Tang et al. : une issue sur github.com/geometryprocessing/intervals
     (dépôt inactif depuis 2023).
   - #138 glibc : rien, ou `asin` seul (Bugzilla de sourceware) ; issue fermée
     le 17 novembre.
   - #175 newlib et Cygwin : un correctif et une remarque sur `fma()` à
     newlib@sourceware.org, un e-mail à cygwin@cygwin.com (`llistxattr()`, la
     cause du défaut du lien `README` de CPack) ; rien à CMake.
   - #389 (l'annonce à Frédéric Goualard, suite de #128) : fermée par le
     mainteneur le 23 novembre ; son article, 1.7, est retiré le 29 (`e6b58d1`).

   Décisions communes, à prendre d'abord : (1) *la mention d'un outil d'IA* :
   les textes ont été préparés par une session Claude et sont envoyés sous le
   nom du mainteneur ; LLVM demande de le signaler pour une issue dont une part
   substantielle est générée (une ligne `Assisted-by:` ou une phrase dans la
   description, sa politique d'outils d'IA), CORE-MATH accepte de tels
   correctifs et l'écrit dans ses commits (`7f098788`) ; aucune politique
   trouvée chez GCC, la glibc, musl, Boost, mingw-w64, newlib ni Cygwin ; les
   textes n'ont aucune mention : à voir projet par projet ; (2) *l'adresse
   d'auteur des correctifs* : celle du compte personnel du mainteneur, sans
   `Signed-off-by`, remplacée dans les issues par `<adresse-de-l-auteur>` : la
   mettre dans les lignes `From:` des fichiers `.patch` avant l'envoi ; (3) *les
   liens vers GAOL* des textes visent la branche `dev` (`configure-clean`,
   qu'ils visaient, est supprimée le 17 novembre) ; après la version,
   l'étiquette `v5.0.0` est un autre choix.

7. **La prochaine mesure des temps de `doc/compare`** (reportée par le
   mainteneur le 25 octobre ; les chiffres publiés sont ceux du 12 novembre,
   à `2b5e4f9`). Depuis #456 (VI.3, le 3 décembre), les scripts redonnent aux
   programmes de GAOL v5 les options de l'arithmétique d'intervalles,
   `-msse2 -msse3` et `-mfma`, que `gaol.pc` donnait avant #449 (VF.20 ; la
   cible `gaol_bench` de `make perf` aussi, dans les trois builds), et GAOL
   4.2.3 reçoit `-falign-functions=64`, mais pas `-fPIC` (*décidé le 3
   décembre*, `TODO_DONE.md` 3.80). À la prochaine mesure : supprimer
   `work/prefix/gaol-goualard`, que `setup.sh` garde sinon, construit sans
   `-falign-functions=64` ; changer la ligne de GAOL 4.2.3 du tableau de
   `doc/compare/performance.md`, qui décrit la mesure publiée (« but
   `-falign-functions=64` and `-fPIC` ») ; relancer les colonnes des autres
   bibliothèques de `doc/compare/special_cases.md`, que #456 garde (seules
   celles de GAOL sont refaites : VJ.3).

## 3. Écarté, à rouvrir si une condition change

1. **Le noyau mixte du produit des intervalles FPU** (#168, fermée sans fusion
   le 23 octobre). Un noyau qui garde le chemin à une branche quand les deux
   opérandes ont le même signe (deux produits) et le noyau à huit produits sinon
   : l'essai est un changement de `mul_finite()` dans
   `gaol/core/gaol_interval_fpu.cpp` (commit `f86ada7`, lisible dans #168). En
   local (i7-1185G7, médianes de 5 passes alternées) la ligne de 7 `*` gagne
   1,44 fois avec GCC 15.2 mais `x * y` de signes aléatoires, `mul8` et
   `mix_tree` perdent 11 à 24 %, et avec Clang 21 rien ne gagne. Le banc A/B de
   la CI (base / PR, médianes de 3 passages) : la ligne de 7 `*` gagne 1,96 fois
   (GCC x86-64), 1,70 (arm64 GCC), 1,46 (Visual C++ arm64), 1,67 (clang-cl
   arm64) et 1,43 (armhf), et `x * y` de signes aléatoires perd 5 à 19 % (0,89
   GCC x86-64, 0,93 Visual C++ arm64, 0,81 clang-cl arm64, 0,91 armhf), sauf
   arm64 GCC (1,30) ; rien avec Clang x86-64 (0,90 la ligne de 7 `*`) ni Visual
   C++ x86 (0,95). Le mainteneur l'a fermée sans fusion, ces tableaux lus. *À
   reprendre si les signes réguliers deviennent le cas qu'on veut servir.*
2. **112 (AI), les fonctions élémentaires avec `GAOL_PRESERVE_ROUNDING`** :
   elles paient deux écritures de MXCSR, jusqu'à 27 % de plus que sans (`exp`),
   parce que CORE-MATH calcule avec le sens matériel et qu'aucun arrondi
   embarqué n'y est possible. Un mode de CORE-MATH où le sens serait un
   paramètre les supprimerait, au prix de modifier `3rd/math-core`. *Refusé le
   22 octobre (Q15c)* : `3rd/math-core` reste proche de l'amont. À rouvrir
   seulement si cette règle change, ou avec l'étude 113 (en 1).
3. **Le quotient NEON par deux divisions scalaires** (#195, fermée sans fusion
   le 25 octobre). Un essai du `div_bounds()` de NEON avec deux divisions
   scalaires à la place de la division vectorielle, pour chercher pourquoi
   `x / y` de clang-cl est plus lent en NEON qu'avec le FPU (#192) : plus lent
   partout, de 5,36 à 6,17 ns avec clang-cl et de 5,40 à 6,30 avec Visual C++
   sur le Neoverse N2 des runners arm64 de GitHub, de 2,38 à 2,76 ns sur l'Apple
   M2 (les chiffres du N2 sont dans `doc/simd.md` et au chapitre 12 du manuel ;
   ceux du M2, que #294 n'a pas gardés, dans `TODO_DONE.md` 2.4). La branche est
   supprimée. Depuis, #225 (fusionnée le 29 octobre) a raccourci le reste du
   noyau : la perte de clang-cl est corrigée (`TODO_DONE.md`, section 5, PG.8),
   ce que `doc/simd.md` et le manuel disent depuis #294 (7 novembre : `x / y`
   3,96 ns avec Clang sur le N2). *À rouvrir* seulement si un processeur ARM 64
   bits divise nettement plus vite en scalaire.
4. **Des drapeaux propres à la tranche x86_64 d'un build universel de macOS**
   (#194). Cette tranche n'a pas le fusionné multiplie-addition (`-mfma` échoue
   pour la tranche arm64) : CORE-MATH y appelle le `fma()` de la bibliothèque de
   macOS et les puissances entières n'ont pas le noyau empaqueté. *Décidé le 25
   octobre* : le documenter seulement (`doc/building.md`, la ligne
   `CMAKE_OSX_ARCHITECTURES` et l'article des instructions de
   multiplication-addition fusionnées, l'ancienne option `GAOL_FMA`, qui n'en
   est plus une depuis #200), sans mesurer ce que cela coûte ni donner `-mfma` à
   cette seule tranche (drapeaux par architecture de Xcode, ou
   `-Xarch_x86_64`). *À rouvrir* si les builds universels deviennent courants
   ou si la perte, mesurée sur un Mac Intel, est grande. Le Rosetta de macOS 14
   n'avait pas AVX : une tranche compilée avec `-mfma` s'y arrêtait sur une
   instruction illégale. macOS 14 a quitté la CI (#276) ; le Rosetta de macOS
   15 et 26, où tournent les jobs universels, n'est pas vérifié sur ce point.
5. **mingw-w64 11 lié à `msvcrt.dll`, sans FMA, sur x86 32 bits** (#205) :
   **close par #393** (19 novembre) : GAOL ne l'appelle plus, il calcule `fma()`
   avec `gaol_fma()` sans l'instruction (le `fma()` x87 de la 11 compris), et les
   mingw-w64 d'avant 12 sont acceptés avec ou sans `-mfma` (`TODO_DONE.md` 2.3 et
   3.59). Ce qui suit est l'ancien état. Son
   `fma()` est le même code (`math/fma.c`, inchangé de la version 9 à la 13) que
   celui que `gaol_config.h` refuse depuis #205 pour la version 12 ou plus ; la
   11 reste acceptée sans FMA parce que le job « MinGW-w64 13.2.0 x86 Release,
   no FMA » de `windows.yml` (#172) la teste, avec la mesure : 125 résultats sur
   400 000 à un double près (`TODO_DONE.md`, section 3, réponse 6). C'est la
   question ouverte de #205, fusionnée sans réponse écrite. *À rouvrir* si le
   mainteneur veut la même règle pour la 11 : la condition de `gaol_config.h`
   vaut alors pour la 11 et plus, et le job « no FMA » est retiré.
6. **105 (AH), `-mbranches-within-32B-boundaries` pour les builds de GAOL**
   (*décidé le 28 octobre* : non adopté). L'erratum des sauts des processeurs
   Skylake à Comet Lake déplace une opération jusqu'à 1 ns selon le seul
   placement du code (#122, #191). Mesuré avec la session cloud1, un Xeon (un
   Cascade Lake, puis un autre Xeon, de la famille 6 modèle 207, la machine
   ayant changé) : l'option change `x <= y` d'un facteur 3 avec GCC, mais
   `-falign-functions=64` ne le fait pas, et les gains de Clang sur la ligne de
   15 additions viennent de n'importe quel déplacement du code, pas de
   l'erratum. #230 l'a montré de nouveau (`line of 15 +` de 13,5 à 23,3 ns avec
   Clang 21 pour un chemin rapide identique octet pour octet) ; le
   `-falign-functions=64` des fonctions de la bibliothèque est la pull request
   #232 (fusionnée le 29 octobre : `line of 15 +` de 22,4 à 13,2 ns avec Clang
   21, de 20,45 à 15,84 avec Clang 18 sur un Xeon, neutre avec GCC). *À
   rouvrir si* un programme cible des processeurs Skylake à Comet Lake et qu'une
   mesure de sa part montre un gain stable de l'option, au-delà des 5 % de
   dispersion.
7. **NEON : les tests de NaN et de zéro sur les bits dans `x / y` et `x %= y`**
   (#243 et #244, fermées sans fusion le 30 octobre). Deux variantes jetables,
   nées de l'étude de #242 : sur le M2 elles perdent (`x / y` +3 à +4 %, `x % y`
   +3 à +5 %, la ligne de 13 opérations +10 %) ; le diviseur à deux voies borne
   le Neoverse N2 (llvm-mca : 17,1 cycles par itération avant, 17,0 après), si
   bien qu'un gain d'instructions n'y change rien. Leurs branches
   `experiment-pg-neon-divtests` et `-divtests-tbl` sont supprimées (11
   novembre) : les commits sont sous `refs/pull/243/head` et `244/head`. *À
   rouvrir* seulement si un processeur ARM 64 bits divise assez vite pour que
   les tests d'une division comptent.
8. **NEON : `interval(d)` et `x op= d` par le test de `d` sur ses bits** (#251,
   fermée sans fusion, *refusée par le mainteneur le 30 octobre*). Une
   instruction entière et aucune comparaison à virgule flottante : `x / d` ×1,14
   avec Clang et ×1,05 avec GCC sur le N2 (contre ×1,06 et ×1,07 pour #250),
   0,736 sur le M2 (contre 0,846), mais deux drapeaux changent (l'invalidité
   d'un NaN signalant, l'opérande dénormalisé sous `FZ`) ; #250 garde ceux de la
   base. Sa branche `experiment-pg-neon-double-ops-bits` est supprimée (11
   novembre) : les commits sont sous `refs/pull/251/head`. *À rouvrir* si le
   mainteneur accepte que ces deux drapeaux changent.
9. **`div_rel()` en SSE2, le cas P1 M : une division vectorielle** (*décidé le
   12 novembre* : on laisse comme ça). Le cas P1 M (le `div_rel()` de
   `GAOL_USING_SSE2_INSTRUCTIONS`, `gaol/core/gaol_interval_relational.cpp`
   depuis #308) calcule deux `_mm_div_sd` de même numérateur, que l'on
   pourrait ramener à une division vectorielle comme #302 l'a fait pour N1 M,
   dont la mesure n'a montré aucun gain sur l'i7-1185G7
   (`TODO_DONE.md` 7.25). Non mesuré, non demandé. *À rouvrir* si une mesure
   montre un gain, ou si le banc a une ligne de ce cas.
10. **`CPACK_GENERATOR "TGZ;DEB"` sans `dpkg`** (PW.9, #345). Le point disait
    que CPack écrirait un `.deb` pour un mauvais processeur sur un Linux sans
    `dpkg` : non reproduit, `cpack -G DEB` de CMake 4.2 écrit
    `libgaol-dev_5.0.0_amd64.deb` avec un PATH sans `dpkg`. CMake 3.14, le plus
    ancien que le build prend, n'est pas essayé. *À rouvrir* si un `.deb` sort
    avec une architecture fausse.
11. **Les configurations sous Intel SDE ne contrôlent ni la locale à virgule ni
    les tests reconstruits** (PW.4, #340, *décidé le 14 novembre* : exceptions
    nommées dans `doc/continuous-integration.md`). `sde-tests.sh` lance les
    programmes un à un sous émulation, et les configurations voisines sans SDE,
    avec le même compilateur, contrôlent la locale et reconstruisent les tests.
    *À rouvrir* si un défaut de la locale ou de l'installation n'apparaît que
    sous SDE.
12. **`GAOL_PREFER_AVX512=ON` et les tables de `pow_rel` et de `reverse`**
    (restes de PW.6 et de PW.10, #342 et #346). L'audit des trois builds ne
    configure pas `GAOL_PREFER_AVX512=ON` sans `GAOL_PRESERVE_ROUNDING` : c'est
    une erreur là où aucun compilateur ne prend le chemin AVX-512.
    `tests/pow_rel_values.py` et `tests/reverse_values.py` ont échoué sans
    argument (`IndexError`) : leurs tables n'ont pas été comparées à leur
    générateur. *À reprendre* si l'on veut ces deux contrôles.
13. **`-mno-daz-ftz` avec les Clang de macOS** (remarqué en relisant #408,
    *décidé le 26 novembre* : « Ne rien faire », `TODO_DONE.md` 3.67). L'essai
    de CMake, sans `-Werror`, prend l'option avec AppleClang 17 et 21 et le
    clang 23 de Homebrew (logs du run 45373789666), alors que Clang 21 pour une
    cible macOS avertit qu'elle ne sert pas (`argument unused during
    compilation`) ; ce que donnent configure, qui essaie avec `-Werror`, et
    meson sur macOS n'est pas vérifié, et les trois builds peuvent y différer.
    Aucune borne n'en dépend. *À rouvrir* si une édition de liens de macOS avec
    `-Werror` s'y arrête.

## 4. En attente de matériel ou d'un environnement qui manque

1. **Les pistes de `doc/simd.md`** (#154, qui répond aux quatre étapes de
   l'issue #101, fermée) : le RISC-V scalaire à `rm` statique (il faut une
   carte), POWER et s390x (du matériel) ; et, des gains sans nouveau jeu
   d'instructions que la page liste, `sqrt` en SSE2 (scalaire hors du chemin
   AVX-512 : `sqrt_upward()`), `mid()`, et la réduction d'argument de `sin` et
   `cos` (le code de GAOL autour de CORE-MATH ; sa part, de 42 à 66 % du temps
   de `sin`, a été mesurée avant l'import du 27 octobre, qui a réécrit `sin` et
   `cos`, et se remesure avec la tâche PJ). La division du chemin AVX-512 (#191)
   et les puissances entières de NEON (#188, puis #219) sont faites
   (`TODO_DONE.md`, 3.19) ; `x / d` sur d'autres processeurs est en 4.6. Une
   voie AVX2, SVE, VSX ou RISC-V seulement après des mesures.
2. **ARM 32 bits sur du vrai matériel** (#150) : les mesures de #150 ne valent
   que pour les runners arm64 de GitHub, qui exécutent l'armhf en natif
   (Neoverse N2, « 32-bit EL0 Support » au démarrage, aucune entrée `qemu-arm`,
   ce que montre le job jetable du 20 octobre) ; le coût de `vmrs` et de `vmsr`
   sur un Cortex-A 32 bits, et le gain, ne sont pas connus. Non vérifiés :
   bionic (le `static_assert` de `gaol_fpu_fenv.h` sur les valeurs de
   `FE_UPWARD`, `FE_DOWNWARD` et `FE_TOWARDZERO` le dirait à la compilation, les
   sources n'en ont pas été lues) et GCC avant 12. Clang reste refusé sur ARM 32
   bits.
3. **Le maximum de `xsmaxcdp` sur un POWER9 réel** (#157) : son résultat pour
   deux zéros de signes opposés n'est lu que dans la source de QEMU
   (`VSX_MAX_MINC`) et dans un commentaire de GCC, ni dans l'ISA ni sur un
   processeur ; la phrase de `doc/using.md` (« premier opérande ») est celle de
   QEMU.
4. **Ce qui n'a pas été exécuté** (#157, #162) : les noyaux FPU sur de vrais
   processeurs ARM 32 bits, POWER, s390x et RISC-V (la CI les lance sous qemu
   pour POWER9, s390x, ppc64le et riscv64, dont les temps ne sont pas ceux d'un
   processeur) et leur vitesse ; pour #157, l'égalité bit à bit du produit des
   intervalles FPU et de celui des SSE2, qui n'a été comparée qu'à un modèle du
   noyau SSE2 ; les temps de #162, qui viennent d'un seul M2 partagé, et pas
   avec `GAOL_PRESERVE_ROUNDING`. Le vrai noyau SSE2 et le test de #162
   (`power_two_is_sqr()`) tournent dans chaque job x86 de la CI (GCC, Visual
   C++, clang-cl, MinGW-w64, le chemin AVX-512 sous Intel SDE) : ce qui en est
   fait est dans `TODO_DONE.md` (3.19).
5. **`FPCR.AH` (FEAT_AFP, Armv8.7) sur un vrai processeur** (#187, issue #198) :
   le bloc de `tests/rounding_direction.cpp` qui met `AH` et compare les
   opérations avec `AH` mis et effacé n'avait été exécuté que sous QEMU 10.0
   (`-cpu max`) : l'Apple M2 et QEMU 7.2 et 8.2 ne retiennent pas le bit. Le 25
   octobre, un runner arm64 de la CI (le job « Ubuntu 26.04 arm64 Clang » de
   #196, vert à la relance) l'a retenu, et le bloc y a trouvé 52 échecs sur 441
   paires de `x / y` (des bornes différentes avec `AH` mis, dont une borne
   inférieure NaN pour `x = [-inf, 0]` et `y = [-inf, -0]`) : le défaut n'est
   plus théorique pour `x / y`, et aucun `vmaxq_f64` ne l'explique, car
   `div_bounds()` n'en a pas. Cause non trouvée, décidé le 25 octobre de n'en
   faire qu'une issue (#198), sans tâche, *confirmé le 12 novembre* : on la
   laisse comme elle est. Revenu le 28 octobre sur un runner
   Windows arm64 (les jobs « MSYS2 CLANGARM64 Clang arm64 » de #215, run
   40672302929, image `windows-11-vs2026-arm64` 20261025.196.1) : les mêmes 52
   échecs sur 441 et les mêmes cinq cas, avec le Clang de MSYS2 ; ils sont
   repassés au vert à la relance, sur l'image 20261022.194.1, sans que le
   journal dise si `AH` y était retenu (commentaire de l'issue #198). *À
   reprendre* en faisant afficher au test le processeur du runner et si `AH` est
   retenu, puis en reproduisant sous QEMU 10 ou sur un processeur qui a FEAT_AFP
   (Neoverse V3 de Graviton 5, ou plus récent). Le défaut de `sqrt_bounds()` que
   #187 a écarté (un compilateur qui permute les opérandes de `vmaxq_f64`) reste
   théorique avec les compilateurs d'aujourd'hui.
6. **Le gain de `x / d` de #191 sur d'autres processeurs** : il n'est mesuré que
   sur un Tiger Lake (i7-1185G7) ; les deux `vdivsd {ru-sae}` peuvent perdre sur
   un Intel qui divise les registres en deux, et rien n'est mesuré sur AMD Zen 4
   et Zen 5 (unités pleine largeur) ni sur d'autres Intel. Les jobs SDE de la CI
   exécutent le chemin avec Visual C++ et clang-cl x64, sans le mesurer.
7. **Ce que #192 et #193 n'ont pas pu vérifier** : ARM64EC (la condition de
   `gaol/gaol_config.h` l'exclut) ; un MinGW-w64 avec GCC pour arm64 (la CI
   construit le Clang de MSYS2 CLANGARM64, pas GCC) ; les versions de Visual C++
   que la CI n'a pas (avant 19.44) ; l'exécution de Visual C++ pour x86 hors de
   la CI (Compiler Explorer échoue avec 0xC000007B) ; la tranche x86_64 d'un
   build universel de macOS, que la session MACarm2 (Apple M2, sans Rosetta)
   compile et lie sans l'exécuter, et que la CI exécute sous Rosetta sans la
   mesurer (depuis #205, sept jobs universels : CMake, autotools et meson sur
   macOS 15 et 26, et le générateur d'Xcode sur macOS 26).
8. **Un échec de CI sous Rosetta, non reproduit** (#189, #208) : le job « macOS
   14 x86_64 (Rosetta) » a échoué une fois sur `arithmetic`
   (`gaol_ieee1788::pow(x, [2]) is sqr(x & [0, +oo]), [0] for [0], the same
   bits`, avec x = [-0x1.0d8146092a4f3p+345, 0x1.d324166d86984p+204], « the
   caller's direction downward, flush modes 0 » : GAOL a rendu [0,
   0x1.aa365774f4ea3p+409] et le calcul de référence, `sqr(x & [0, +oo])`, le
   vide) et est passé à la relance, sans lien visible avec le diff de #189. Non
   reproduit en local ni dans les autres jobs de #186 à #190. Deux échecs plus
   anciens du même job n'étaient pas notés ici : celui d'un job Rosetta de
   `configure-clean` le 20 octobre (run 39487538926, sans message de test dans
   son journal), et celui du 22 octobre sur #162, `cancel_minus` dans
   `arithmetic`, dont les bornes affichées des deux côtés étaient identiques,
   passé à la relance (commentaire de #162). Un échec du même genre est revenu
   le 28 octobre sur #208 (`007c1f3`, run 40668659623, job 122750002962, « macOS
   26 universal (arm64 and x86_64), meson », tranche x86_64 sous Rosetta) :
   `ieee1788` a écrit « FAILED pown(x, n) beyond the long longs: x^(2^64 - 1) as
   x^(2^63 - 1), x^(2^64 - 2) as x^(2^63 - 2) ». Ce contrôle de
   `tests/ieee1788.cpp` relie quatre sous-vérifications par `&&` et n'affiche
   que le résultat de la première, conforme à l'attendu : on ne sait pas
   laquelle a échoué. Le job est repassé à la relance, sans changement de code,
   et #208 ne touche ni `pown` ni ce test. La session MACarm3 (Apple M2, macOS
   27.0.1) a fait tourner `ieee1788` 16000 fois sans un échec, sur
   `configure-clean` 2100eb5 avec un diagnostic qui affiche les quatre
   résultats : Release `-O3` (5000 passages), Debug (5000), Release `-O0` (3000)
   et Release `-O2` (3000), sous `arch -x86_64` et en arm64 natif, seul et avec
   quatre boucles en parallèle (charge de 4 à 5). Cette machine n'imite pas le
   runner de GitHub (autre macOS, autre Rosetta, exécuteur lent) : l'échec n'est
   ni expliqué ni écarté. *À reprendre si cela revient* : mettre ce diagnostic
   dans `tests/ieee1788.cpp` (calculer les quatre intervalles avant le `check`
   et les afficher tous les quatre dans son détail), pour que le journal dise
   laquelle des quatre sous-vérifications diffère, puis voir si Rosetta lit le
   sens d'arrondi ou les modes de MXCSR comme un processeur. Le job « macOS 14
   x86_64 (Rosetta) » n'existe plus (#276 l'a passé sur `macos-27`, sans
   exécuteur, et il est en commentaire dans `macos.yml`) ; Rosetta reste dans la
   CI (« macOS 26 x86_64 (Rosetta) » et la tranche x86_64 des jobs universels).
   Le premier échec (`pow(x, [2])`) est revenu le 15 novembre sur #358 (run
   43695097045, job « macOS 15 universal (arm64 and x86_64), autotools and
   meson », étape meson, tranche x86_64 sous Rosetta) : x = le point
   [0x1.1b57d9687ef1p+162], « the caller's direction downward, flush modes 64 »,
   GAOL rendant [0x1.399b58d286516p+324, 0x1.399b58d286517p+324] (juste) et la
   référence vide ; un contrôle sur 7 365 351, passé à la relance, sur une pull
   request qui ne change que deux documents. #373 (deux commits ; sa pull
   request, restée ouverte sans être marquée fusionnée, est fermée le 16
   novembre, mais son contenu est dans `dev` : `TODO_DONE.md` 2.4) ajoute à
   `tests/arithmetic.cpp` le diagnostic prévu : sur un échec,
   le texte dit ce que valaient `x & [0, +oo]` et son carré à l'origine,
   recalculés dans l'état d'alors, dans l'état d'après et avec l'arrondi au plus
   proche sans mode de vidage, l'état du processeur (direction, bits de vidage,
   `MXCSR`) avant et après, et ce que répondent les comparaisons
   d'`operator&=()` ; un échec forcé le montre, et rien n'a encore échoué avec
   lui. Le mainteneur a décidé (15 novembre) de ne rien ajouter au contrôle de
   `pown` de `tests/ieee1788.cpp` ni à `cancel_minus` tant que l'échec ne
   revient pas. *À reprendre si cela revient* : lire ce texte dans le journal du
   job, relancer le job échoué une fois et le noter ici.
   Un autre contrôle a échoué trois fois de même dans la CI de #449, le 2
   décembre, toujours sous Rosetta : `reverse`, « atan2_rel_y and atan2_rel_x:
   whether the angle of a sampled point is in c is always decided: 1 points
   undecided » (2 487 913 contrôles, 1 échec ; `angle_in()` de
   `tests/reverse.cpp` demande que l'atan2 d'un point tiré soit un double ou
   deux doubles voisins). À `10ebe7e6`, deux jobs au premier passage (macOS 15,
   meson universel, tranche x86_64 ; macOS 26, CMake x86_64) ; à `0798617f`, un
   au deuxième (macOS 26, meson universel, tranche x86_64, run 46908771638) ;
   chacun a passé à la relance, avec la même image de runner (20261123.0526) et
   le même Apple Clang 21. Les tirages ont une graine fixe : l'aléa vient de
   l'exécution. Depuis le 28 novembre, `reverse` a tourné environ 80 fois sous
   Rosetta pour #449 (3 échecs, tous le 2 décembre) et environ 280 fois pour
   #448, `dev` et les autres branches (aucun) ; la session MACarm5 (Apple M2,
   macOS 27.0.1) l'a fait tourner 40 fois à `0798617f` sous Rosetta, sans échec.
   Le mainteneur a décidé (2 décembre) de relancer seulement. *À reprendre si
   cela revient* : faire écrire au contrôle, sur un échec, le point non décidé
   (sa boîte, l'atan2 qu'il a vu et l'atan2 recalculé), ce qu'un diagnostic
   préparé ce jour-là faisait, sans être poussé.
   Revenu le 3 décembre, une quatrième fois : CI de #456 (tête `eba18487`, qui
   ne touche ni la bibliothèque ni ce test), run 47060019722, job 144092890289,
   « macOS 15 arm64 », tranche x86_64 de la configuration universelle, image
   20261130.0572.1, la tranche arm64 du même build ayant passé ; la relance a
   été annulée par le push suivant (la fusion de `dev` dans la branche). Sur
   la réponse du mainteneur (« Diagnostic, PR à part »), #465 (ouverte) fait
   écrire au contrôle, pour les quatre premiers points non décidés, la boîte,
   le point, l'atan2 vu, l'état du processeur lu juste après lui (le sens de
   `<cfenv>`, les bits de vidage, MXCSR, et deux sondes : 1 + 2^-60 arrondi
   vers le haut, 2^-1060 + 0 gardé) et l'atan2 recalculé. *À reprendre si
   cela revient* : lire ce message dans le journal du job.
   Revenu le 4 décembre à 00 h 21 UTC, une cinquième fois, la première sous
   macOS 26 : CI de #470 (tête `eda5731e`, qui ne touche ni la bibliothèque ni
   ce test), run 47190107637, job 144552938989, « macOS 26 universal, CMake
   and meson, and Rosetta », tranche x86_64 de la configuration universelle,
   image macos-26-arm64 20261130.0538.1, « 1 points undecided » ; sans le
   diagnostic, #465 n'étant pas fusionnée. La relance a passé (job
   144875680446). Le mainteneur garde la relance seule en attendant le
   diagnostic (*décidé le 4 décembre*, `TODO_DONE.md` 3.88).
   Revenu le 5 décembre à 18 h 07 UTC, une sixième fois, la première avec le
   diagnostic de #465 : CI de #477 (tête `b24c39d1`, la synthèse de VH, qui ne
   touche que le `ChangeLog`, `doc/differences.md` et le PDF du manuel), run
   47551080235, job 145770710150, « macOS 15 universal, autotools and meson »,
   étape autotools, programme lancé par `arch -x86_64`, image macos-15-arm64
   20261130.0572.1. Le message : c = [-0x1.921fb54442d18p+1] (un double), y =
   x = [-∞, 0], le point (x, y) = (-0x1.7f56904e65d84p+84,
   -0x1.a6d8aea1dc058p+31), l'atan2 vu [-0x1.921fb54442d19p+1,
   -0x1.921fb54442d18p+1], puis le sens vers le haut, les bits de vidage à 0,
   MXCSR 0x5fbf, les deux sondes justes, et l'atan2 recalculé le même. L'atan2
   vu est donc deux doubles voisins, ce qu'`angle_in()` accepte, dans un état
   du processeur normal : le -1 ne vient pas de l'atan2 de GAOL, mais de
   `next_double()` de `tests/gaol_tests.h` (`std::nextafter` sous
   `RoundingToNearest`), appelée après la lecture de l'état, ou de la
   comparaison de son résultat à la borne supérieure. La relance a passé (job
   145780998256). Rien n'est changé. *À décider* : faire écrire au diagnostic
   ce que `next_double()` rend pour la borne inférieure, ou reconnaître deux
   doubles voisins sans `std::nextafter` (par leurs bits), ou continuer de
   relancer seulement.
   Revenu le 5 décembre à 21 h 14 UTC, une septième fois, la deuxième avec le
   diagnostic : CI de #480 (tête `79d83711`, qui ne touche ni la bibliothèque ni
   ce test), run 47555884528, job 145786032630, « macOS 26 universal, CMake and
   meson, and Rosetta », étape « Tests of the x86_64 part (Rosetta) », image
   macos-26-arm64 20261130.0538.1. Le message : c = [-0x1.921fb54442d19p+0,
   -0x1.921fb54442d18p+0], y = [-0, 3], x = [-0, -0], le point (x, y) =
   (-0x0p+0, -0x0p+0), l'atan2 vu vide, puis le sens vers le haut, les bits de
   vidage à 0, MXCSR 0x5fbe, les deux sondes justes, et l'atan2 recalculé vide.
   L'atan2 de l'origine est bien vide (IEEE 1788-2015) ; mais `sample()` écarte
   l'origine avant d'appeler `angle_in()` (`if (p.first == 0.0 && p.second ==
   0.0) continue;`, `tests/reverse.cpp`, ligne 1172), et -0 == 0 est vrai. Les
   points voisins de l'origine viennent des `nextafter` autour de la droite de
   l'angle, sans tirage : ils sont là à chaque exécution, et ce test les a
   écartés à toutes les autres. Avec la sixième, le même constat : une
   comparaison de doubles du test (`==` ici ; là, celles d'`angle_in()` ou le
   `std::nextafter` de `next_double()`) a donné un résultat faux, une fois, sous
   Rosetta, dans un état du processeur normal et avec un atan2 de GAOL juste. La
   relance a passé (job 145834892620) ; le journal du job reste sur GitHub. *À
   décider*, avec la sixième : rendre ces comparaisons du test insensibles à
   l'émulateur (`std::fpclassify() == FP_ZERO` pour l'origine, les bits pour
   deux doubles voisins), ou continuer de relancer seulement (le choix que
   conseille la session de VK : GAOL n'est pas en cause).
9. **Un délai de test juste pour un exécuteur lent** (#215) :
   `automatic_configuration` (600 s) a dépassé son délai le 28 octobre dans le
   job « macOS 26 Xcode generator, universal (arm64 and x86_64) » de #215, sur
   un exécuteur environ 2,5 fois plus lent que d'habitude
   (`cpack_stale_configure` 254 s contre 99 s, `arithmetic` 10,8 s contre 5,4
   s) ; relancé, il a pris 256 s, comme sur un exécuteur ordinaire (259 s dans
   #208) : la marge n'est que d'un facteur 2,3. Rien n'est changé. *À reprendre
   si cela revient* : relever le délai de ce test (process.md, §10).
10. **106 (AI), le reste (b)** (*décidé le 28 octobre* : reporté) : mesurer les
    noyaux de #157 sur POWER, s390x et RISC-V (sur POWER8, s390x et RISC-V, GCC
    met des branches sur les comparaisons de produits : le noyau y est plus long
    que l'ancien code et y perd peut-être sans rien gagner) : il faut du
    matériel, les temps sous qemu ne sont pas ceux d'un processeur.
11. **`/GS` de Visual C++ sur le chemin rapide** (#230) : le cookie de sécurité
    de `/GS` pourrait faire le même tort que le canari de GCC, que #230 a
    écarté en mettant les écritures de registres hors ligne ;
    `GAOL_RND_OUT_OF_LINE` est vide pour Visual C++ (`gaol/gaol_fpu.h`, lignes
    138 à 144, « no measure showed this »), et #230 ne l'a pas étendu sans
    mesure. À mesurer, avec un Visual C++ qu'on peut désassembler (`dumpbin
    /disasm`) : `add_bounds()` de `cl` x64, avec et sans `/GS-`. *À reprendre*
    si le cookie y est sur le chemin rapide.
12. **Ce que #200 n'a pas vérifié** : les chemins que la configuration décide,
    sur une machine sans FMA ni AVX-512 (l'i7-1185G7 a les deux : la CI couvre
    le reste), et les cibles `make coverage` et `ninja gaol-coverage` sous macOS
    et sous Windows.
13. **Clang 19 et `-mno-daz-ftz`** (PW.8, #344). `gaol::gaol` donne l'option à
    un programme compilé par Clang 20 et plus (essayés : 20 et 21 ; 18 la
    refuse). L'option est entrée dans LLVM le 25 avril 2024 (PR #80475) : Clang
    19 l'a sans doute, mais il n'est pas sur la machine. *À reprendre* avec un
    Clang 19 : essayer `clang++-19 -mno-daz-ftz`, puis abaisser le seuil de
    l'expression exportée de `CMakeLists.txt` à 19.
14. **`timeout` de `make check` sous Windows et sur le macOS de la CI**
    (PW.7, #343). `configure` prend le premier `timeout` du `PATH` : un shell de
    Windows qui aurait le `timeout.exe` de Windows avant celui de coreutils le
    prendrait à tort (les shells de MSYS2 et de Cygwin des jobs ont `/usr/bin`
    en tête : non vérifié), et les jobs autotools de macOS installent coreutils
    pour avoir `gtimeout` (la CI de `ebf2efd` le dira). `numbers` a pris de 146
    à plus de 400 s sur le macOS Intel : si une limite de 300 s y échoue,
    relancer, puis relever `GAOL_TEST_TIMEOUT`. *À surveiller.*

15. **GCC 13.1 et 13.2 sur aarch64** (PX.3, #353). Avec `-frounding-math`, GCC
    12.2 écrit `denorm_min()` sur 16 octets dans une liste de doubles (issue
    #374) ; sur x86 le défaut va de GCC 12.1 à 12.3 et de 13.1 à 13.2, mais sur
    aarch64 seul GCC 12.2 est essayé (11.4, 13.3 et 14.2 sont justes), et les
    trois builds ne donnent `-fno-section-anchors` qu'à la série 12 (*décidé le
    16 novembre* : « Laisser à GCC 12 » ; `doc/using.md` et le manuel disent que
    13.1 et 13.2 n'y sont pas essayés). *À reprendre* si un GCC 13.1 ou 13.2
    pour aarch64 se présente : compiler le cas minimal de l'issue #374 (`-O2
    -frounding-math`) ; s'il se trompe, étendre la condition des trois builds à
    ces deux versions et les textes de `doc/using.md`, de `doc/three-builds.md`
    et du manuel.

16. **Le test `core_math` du job llvm-mingw arm64 sur certains runners**
    (#473). La sortie que #473 fait écrire a montré trois échecs les 3 et 4
    décembre (#473 à sa première tentative, `dev` à `0136c01b` deux fois, dans
    les régions westus2 et southcentralus ; d'autres jobs passent à westus2),
    et sans doute celui de #466 le 3 décembre (la même étape, la même durée).
    Ce sont toujours les quatre mêmes contrôles : la référence de `asinpi`,
    `tightest(gaol_cr_asinpi, x)`, vaut [x, x] pour quatre x sous-normaux,
    alors que GAOL rend bien x/π. Le `if (x == 0) return x;` de
    `asinpi_tiny()` (CORE-MATH) est vrai pour un x sous-normal quand le
    processeur vide les entrées sous-normales : reproduit sur x86 avec FTZ et
    DAZ dans MXCSR. FPCR.FZ, ou FPCR.FIZ des processeurs à FEAT_AFP, était donc
    à 1 pendant ces appels ; le test ne le met jamais sur ARM, et les jobs de
    MSVC, de clang-cl et de MSYS2 passent sur les mêmes runners. Non expliqué :
    qui le met (le `fesetround()` de mingw-w64 11 sur certains processeurs ?)
    et pourquoi seul `asinpi` le montre. *À décider* : faire écrire au test
    l'état du processeur (FPCR et le processeur) sur un échec de référence,
    comme #465 ; la relance suffit en attendant.
    Expliqué le 4 décembre (le relecteur de la pull request de diagnostic
    demandée ce jour-là ; vérifié dans les sources) : les fonctions de
    `<fenv.h>` de mingw-w64 pour arm64 prennent FPCR pour les drapeaux
    d'exception jusqu'à son commit `5c5973cf5f` du 11 mars 2025 (la version
    12 et avant, et llvm-mingw 20240606 à 20250305, qui se disent 13).
    `feraiseexcept(FE_INVALID)`, que CORE-MATH appelle pour asinpi de |x| > 1,
    y met FIZ (bit 0) sur un processeur à FEAT_AFP ; la référence de `asinpi`
    au sous-normal qui suit dans la liste est alors x. Les quatre x en échec
    sont exactement ces sous-normaux ; rsqrt y perdait 19 contrôles (4 866 au
    lieu de 4 885). GAOL efface FZ et FIZ lui-même (`gaol/gaol_fpu.h`), d'où
    ses bornes justes. Sur la réponse du mainteneur (« Corriger GAOL »,
    `TODO_DONE.md` 3.91), #476 écrit ces fonctions sur FPSR dans
    `gaol/math/gaol_core_math_port.h`, pour CORE-MATH ; son test, poussé seul,
    a échoué sur le vrai job (FPCR 0x400000 puis 0x400001 après `asinpi(2)`).
    Sur la réponse suivante (« Dans #476 », 3.92), le code propre de GAOL lit
    et écrit aussi FPSR directement sur arm64 avec GCC et Clang
    (`check_upward_rounding()`, la section masquée de `pow`). *Fait* : #476
    fusionnée le 4 décembre à 23 h 35 UTC (`4ff1478f`) ; #478 (fusionnée le 6
    décembre à 9 h 20 UTC, `b1053c47`) ajoute au job llvm-mingw arm64 la
    configuration 20250305 (mingw-w64 13 « alpha », d'avant la correction),
    que #476 reconnaît à ses valeurs `FE_*`. Remarqué en route (une question
    ouverte de #476) : avec `GAOL_PRESERVE_ROUNDING`,
    là où `round_upward_if_needed()` sonde le processeur (1 + (2^-1060 + 0)),
    `gaol::init()` laisse levés l'inexact et l'opérande dénormale (x86-64 sans
    FMA ou avec les intervalles FPU : MXCSR 0x1fa2 après lui ; IXC sur arm64
    avec les intervalles FPU), comme les opérations de ces builds
    (`doc/using.md`) ; `init()` pourrait garder les drapeaux avant
    `GAOL_RND_ENTER()` et les remettre après `GAOL_RND_LEAVE()`. *Écarté le 5
    décembre* (`TODO_DONE.md` 3.93, « Laisser tel quel ») : ni le code ni la
    documentation ne changent.

## 5. Une limite connue, documentée, sans décision de la lever

1. **`[l, u]` ne départage pas** pi et un autre nombre de même encadrement
   (`[pi, 3.14159265358979323846]`), un nombre loin au-delà des doubles (plus de
   10^311 ou moins de 10^-331 en décimal, environ 2^1026 et 2^-1081 dans les
   autres bases : `[1e400, 1e399]`, `[1e400, 1.8e308]`), ni des bornes calculées
   (`[1/3, 0.3333333333333333333333333333333]`) : le littéral est alors
   l'intervalle de la borne inférieure de l à la borne supérieure de u, un
   sur-ensemble du vide, sûr mais pas le plus serré (dit dans `gaol_parser.h`,
   le manuel, `doc/accuracy.md` et `doc/tests.md`). Pi demanderait un
   encadrement intégré à plus de chiffres ; les nombres loin au-delà, la
   comparaison de leurs exposants et de leurs premiers chiffres. Les autres cas
   (deux nombres entre les mêmes deux doubles) sont départagés exactement
   depuis #149. *Décidé le 8 novembre* (la tâche PM, `TODO_DONE.md` 3.26) : les
   bornes calculées ne sont pas comparées plus loin, le cas (b) de 12.12.7 est
   documenté seulement, et `PossiblyUndefinedOperation` reste à l'article 1.4.
2. **Trois inversions du banc A/B de `cl`** (#209) : `x / y` et `sqr(x)` sont
   plus lents avec #209 (+54 et +48 ns) et `x - y` plus rapide (−41 ns) dans les
   deux jobs de Visual C++ x64 à direction préservée, sans mécanisme : leurs
   noyaux n'emploient que `GAOL_RND_ENTER_SSE()`, que #209 ne touche pas, et le
   contrôle de #211 (la base contre la base plus une fonction que rien
   n'appelle) ne les reproduit pas, mais un décalage seul fait passer
   `x.midpoint()` de 68,9 à 26,8 ns et #210 déplace une ou deux opérations de
   base de 50 ns environ : la signature d'un effet de disposition du binaire sur
   ces exécuteurs, sans preuve (un `dumpbin /disasm` des noyaux la donnerait).
   Le mainteneur a fusionné #209 avec cette réserve, sans ce désassemblage dans
   la CI.
3. **Les pertes de `x <= y` par #279** (fusionnée le 31 octobre, *décidé le 31
   octobre* : « fusionne telle quelle »). Les quatre relations `x < y`, `x <=
   y`, `x > y` et `x >= y` testent d'abord les bornes (`GAOL_LIKELY`), puis les
   ensembles vides : un opérande vide prend le chemin long (×1,35 à ×1,57 en
   temps sur l'i7-1185G7 avec GCC 15.2 et Clang 21, ×1,5 sur le M2, jusqu'à ×2,4
   pour `x` vide avec `x < y` ou `x > y`, rapports 0,77 à 0,86 avec GCC et 0,63
   à 0,75 avec Clang sur le Xeon, +0,12 à +0,33 ns), les bornes égales de `x <=
   y` coûtent ×1,8 sur le M2 (1,50 à 2,69 ns), `x < y` et `x > y` perdent 10 et
   13 % sur 65 536 intervalles sur le M2, GCC perd 2 à 5 % sur les réponses
   fausses et le mélange du Xeon, et deux jobs x86 de la CI reculent de façon
   reproductible (Clang x86-64 avec les intervalles FPU ×0,85, clang-cl x64
   ×0,88), sans cause démontrée (le placement du code x86). Aucune ligne de
   `gaol_performance` n'a d'opérande vide ; on ne sait pas à quelle fréquence
   ils arrivent dans un programme. Les gains sont dans `TODO_DONE.md`, 2.3
   (#279). *À rouvrir* si un programme réel a surtout des opérandes vides ou des
   bornes égales sur ARM : le chemin des bornes égales de `x <= y` serait à
   raccourcir (non étudié).
4. **Les tests à plusieurs threads** (le commit `0048c79` du 23 septembre) : les
   tests de GAOL ne lancent aucun thread, et ceux qui le faisaient sont en
   commentaire (la lecture de chaînes par quatre threads à la fois,
   `tests/expressions.cpp` ; l'écriture d'intervalles par un second thread
   pendant `intervalToExact()`, `tests/ieee1788.cpp` ;
   `tests/CMakeLists.txt:300-306`), ce que dit `doc/tests.md`. `doc/using.md`
   (« Common errors », « Threads and the global settings ») dit que plusieurs
   threads écrivent des intervalles et lisent des chaînes sans risque
   (« checked with ThreadSanitizer ») : vérifié une fois, aucun test de `ctest`
   ni job de la CI ne le revérifie. *Décidé le 5 novembre* : inscrire la limite
   ici, sans changer le code, les tests ni `doc/using.md`.

Les articles 5 à 19 viennent de la relecture du 4 novembre (`TODO_DONE.md`
3.19), *décidé le 8 novembre* (3.24 et 3.25) : toutes les limites connues
qu'elle a relevées sont inscrites ici, en une fois, sans rien changer au code
(sauf une, fait tout de suite : `gaol_pown()` n'est plus amie d'`interval`,
3.24).

5. **`move_to_side()` reste quadratique en la précision** (#71) :
   `move_to_side()` (`gaol/core/gaol_interval_io.cpp` depuis #308) fait
   jusqu'à cinq appels à `compare_number_with_double()`, plus ceux
   d'`outward_text()` (quatre appels avant #335).
6. **`pow(y, -1)` sur un état brut** (#245). Il échouait déjà sur la base pour
   la voie stockée `[-0, NaN]` ; noté en fait dans `TODO_DONE.md` 2.3 (#245),
   sans test (`tests/other_functions.cpp` ne teste pas `pow`, qui passe par
   `gaol_pown()`, `gaol/gaol_interval.h`). États bruts, hors de l'interface.
7. **766 drapeaux d'invalidité avec GCC 12** (#248), tous avec un NaN
   signalant, les mêmes dans la bibliothèque de base : non étudiés ; l'outil
   `maxdiff_neon` n'est pas dans le dépôt. États bruts.
8. **Un code mort possible dans `get_rounding()`** (#218) : la branche
   générique, le repli SSE sans `<fenv.h>` (`gaol/gaol_fpu.h`, les
   `#if GAOL_RND_SSE_REGISTER` de `get_rounding()`, de `set_rounding()` et de
   `set_rounding_and_flush_modes()` sous `!GAOL_RND_X86_STATE`), où ne passe
   qu'un compilateur x86 autre que GCC, Clang et Visual C++ (les conditions de
   `GAOL_RND_X86_DIRECT` et de `GAOL_RND_X86_64_DIRECT`).
9. **meson ancien** (#95) : avant meson 0.63, GAOL en sous-projet prend la
   norme C++ du projet parent ; de meson 0.53 à 0.56 avec Visual C++,
   `enable-debug` ne donne pas `/Zi`. `doc/using.md` (lignes 205 à 225) et
   `doc/building.md` (ligne 204) n'en disent rien.
10. **Une clause d'`atanh()` sans test** (#92) : retirer `J.right() == -1.0`
    (`atanh_upward()`, `gaol/core/gaol_interval_internal.h` depuis #308) ne
    fait échouer aucun test ; la synthèse des rapports, retirée par #387
    (`git show 5d07c3a2:todo-notes/synthese.md`, lignes 1191 à 1196),
    proposait de la joindre à R.7, qui est fait.
11. **Les marques de GAOL 4 dans `gaol/float/`** : 12 `TODO` et `FIXME`
    (`gaol_interval2f_impl.h` 8, `gaol_intervalf_impl.h` 4) et
    `tests/interval2f.cpp` 1 ; les intervalles de floats sont désactivés
    (`GAOL_FLOAT_INTERVALS`) et dits inachevés (`doc/differences.md`, « The
    intervals of floats are compiled by a developer of GAOL only »).
12. **Le générateur Xcode avec GAOL inclus par `add_subdirectory`** dans un
    projet parent universel (#205) : non vérifié.
13. **Les sections à part de Visual C++ arm64** (#262) : « si l'un en montre, la
    même technique s'applique » aux autres noyaux
    (`gaol/core/gaol_interval_neon_impl.h`, le commentaire et les `#pragma
    code_seg` d'`add_bounds()` et de `sub_bounds()`). *À rouvrir* si un autre
    noyau montre le même bruit de placement.
14. **Le temps du banc A/B** (#166) : « on peut retirer des entrées (les trois
    clang-cl, par exemple) si le temps pèse »
    (`.github/workflows/performance.yml`, les entrées « Visual Studio 2026
    clang-cl x64 », « x86 » et « arm64 »). *À rouvrir* si le job devient trop
    long.
15. **LTO** : CORE-MATH est construit sans LTO par autotools (`-fno-lto`,
    `CORE_MATH_NO_LTO` de `configure.ac` et de `3rd/Makefile.am`), par CMake
    (`INTERPROCEDURAL_OPTIMIZATION OFF` de la cible `gaol_core_math`,
    `CMakeLists.txt`) et par meson (`b_lto=false`, `core_math_overrides` de
    `gaol/meson.build`, depuis le 20 septembre) ; l'audit des trois builds ne
    compare pas ce réglage (#201). Aucun job avec `-flto` : *décidé le 23 octobre*
    (`TODO_DONE.md` 3.6) ; puis, *décidé le 13 novembre* (PU.4, 3.39), un job
    GCC de `linux.yml` prend l'IPO de CMake
    (`-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, la direction préservée, #333),
    et un second le chemin SSE2 (#336), sans atteindre CORE-MATH.
16. **Les macros qui appellent les gabarits** (#210) : aucun test ne voit si
    elles le font, c'est une propriété de vitesse.
17. **`cos(x)` 6 ns plus lent** (#100), de 55,6 à 61,6 ns, sans enquête ; sans
    doute le placement du code, traité depuis par #232. La remesure de PJ.2
    (#316, le 12 novembre) donne 40,5 ns, après l'import de CORE-MATH du 27
    octobre (54,0 avant) : l'écart de #100 n'a pas été cherché de nouveau.
18. **Des noms de MinGW qui couvrent Cygwin** (#167) : `mingw_gcc`
    (`meson.build`, ligne 681) et `gaol_mingw_gcc` (`configure.ac`, ligne 640).
    Cosmétique.
19. **Le coût de `round_ties_to_even()` hors ligne** (#283) : la fonction est
    définie dans `gaol/core/gaol_interval_core.cpp` depuis #283, et le coût de
    l'appel n'est mesuré par aucun banc de `tests/performance.cpp`. Mineur.
    *À rouvrir* si un programme réel l'appelle dans une boucle chaude.
20. **Les chemins rapides de `gaol_fma_upward()` pour x86 32 bits** (#393) : les
    trois chemins rapides (l'erreur d'un produit, `c` loin au-dessus du produit, `c`
    de la taille du produit ou en dessous) ont besoin de `unsigned __int128`, que
    MSYS2 MINGW32 et les mingw-w64 32 bits n'ont pas : ils restent au chemin
    général, 21 ns par appel (`tan` d'un intervalle à environ 480 ns avec lui seul).
    Un chemin en deux moitiés de 64 bits est possible, avec ses tests. *À rouvrir*
    si une mesure sur un x86 32 bits sans FMA montre que le coût gêne ; la mesure du
    Xeon de la session Boulot6 (`TODO_DONE.md` 3.59) est celle de l'x86-64.
21. **Des paquets pour tout processeur, et l'exécution du `.pkg` sur macOS 15**
    (#397) : le `.deb` et le `.exe` de la Release sont construits avec les
    instructions FMA (`-mfma`, `/arch:AVX2`) et ne tournent que sur les processeurs
    qui les ont, et AVX2 : Intel Haswell et AMD Excavator, 2013-2015, et plus (le GCC
    du runner ubuntu-26.04 vise x86-64-v3, et `/arch:AVX2` prend AVX2 aussi) : un
    `.deb` et un `.exe` pour les autres processeurs seraient deux paquets de plus
    (`-DGAOL_FMA=OFF`, et `-march=x86-64` pour le `.deb`, sans quoi le GCC du runner
    garde l'AVX2 et le BMI ; `gaol_fma()` : `pow(x, 3)` 37,6 ns contre 10,7). Le
    manuel (`02_installation.tex`, lignes 1034 et 1173) et `doc/building.md`
    (lignes 224 et 377) disent que `-DGAOL_FMA=OFF` fait un paquet pour tout
    processeur : c'est faux avec un compilateur qui vise plus haut par défaut, à
    compléter avec ce `-march` (le PDF est à refaire alors) ; la section des
    paquets de `doc/building.md` le dit depuis #398 (lignes 349 et 350). Le
    `.pkg` est construit pour macOS 15 et plus (`-DCMAKE_OSX_DEPLOYMENT_TARGET=15.0`) sur
    macos-26, et ses objets sont en minos 15.0, mesuré sur un Mac M2 ; aucun Mac
    en macOS 15 ne l'a exécuté, ni `nm -u` lu. *À rouvrir* si un utilisateur d'un
    processeur sans FMA ou d'un macOS 15 le demande ou s'en plaint.

22. **Les llvm-mingw 20230504 à 20231017** (#478, Clang 16.0.3 à 17.0.3 ;
    l'ancien article 4.17, fermé tel quel le 6 décembre : `TODO_DONE.md` 3.95).
    Ils se disent mingw-w64 12 et définissent `_UCRT` : `GAOL_MINGW_OWN_MATH`
    y vaut 0. Mais leur `libmingwex` contient encore le `fma()` et le
    `round()` de mingw-w64 (`math/fma.c` et `math/round.c` dans la liste de
    `libmingwex` du `mingw-w64-crt/Makefile.am` de leur commit ; à partir de
    20231031, dans la bibliothèque de `msvcrt.dll` seulement). C'est la
    seconde limite que dit `gaol/gaol_config.h` (« a git snapshot of mingw-w64
    that calls itself 12 but predates the move of fma.c and round.c out of
    libmingwex »), avec ces versions-là. Aucun job ne les essaie, et rien ne
    l'a vérifié ; l'effet attendu sur arm64 est nul : le `fma()` de mingw-w64
    y est l'instruction `fmadd`, comme `__builtin_fma()` ; son `round()`
    dépend du sens d'arrondi, mais Clang 18 calcule `round()` par `frinta`
    sans appeler la bibliothèque (le même fichier), ce que Clang 16 et 17
    font sans doute aussi. Une troisième configuration, d'un mingw-w64
    corrigé, n'est pas ajoutée au job llvm-mingw arm64 : MSYS2 CLANGARM64
    (mingw-w64 14.0.0.r598) la fait déjà, contrôle de FPSR compris (l'autre
    question de #478). *À rouvrir* si un utilisateur d'une de ces versions
    s'en plaint.
