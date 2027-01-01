# Reporté

Tout ce qui est reporté sur GAOL v5 au 28 décembre 2026 (la dernière version
publiée est 5.2.0 : `TODO_DONE.md` 3.107) : ce qui vient après la version, ce
que le mainteneur a reporté indéfiniment, ce qu'il a écarté en laissant une
porte ouverte, ce qui attend du matériel, et les limites connues. Ce fichier et
l'issue #178 ont le même contenu. Ce qui reste à faire est dans `TODO.md`
(issue #179), ce qui est fait et décidé
dans `TODO_DONE.md` (l'issue #177 n'est plus mise à jour). Ce fichier est
nettoyé le 6 décembre (`TODO_DONE.md` 3.98) : ce qui était fait ou sans objet
en est retiré.

Rien de ce fichier ne se fait sans l'accord du mainteneur. Le développement
continue dans `dev` (*décidé le 12 novembre*, `process.md` §13) : `master` ne
reçoit que les versions de `dev` (*décidé le 17 novembre*), et chaque version a
sa GitHub Release, que `release.yml` fait à l'étiquette (*décidé le 12 novembre
au soir* : `TODO_DONE.md` 3.36). Les points gardent leur lettre et leur ancien
numéro (voir `TODO_DONE.md`, « Comment lire ce fichier »). Un article retiré du
milieu d'une section y laisse une ligne, pour que les numéros que citent les
autres registres restent justes.

## 1. Après la version

1. **113 (AJ)** [L] : se passer du changement du sens d'arrondi. *Reporté après
   la version le 22 octobre (Q7)* : l'étude peut changer ce que la bibliothèque
   promet (le sens d'arrondi du programme entre `gaol::init()` et
   `gaol::cleanup()`) et les noyaux, donc les temps publiés
   (`doc/compare/performance.md`) ; le comportement actuel, documenté, reste
   celui des versions 5.0.x. Question du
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
       `[previous_float(r), next_float(r)]`, 2 ulp au lieu de 1 (c'était le
       `namespace nearest` de `gaol/math/gaol_double_op.h`, qu'aucune
       opération n'employait, retiré par #504 le 12 décembre) ; le signe de l'erreur de CORE-MATH n'est pas exposé, et le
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
   `29f280b`). Sans dépendance : les textes qu'il publierait sont fusionnés
   (#140).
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
   `gaol/parser/gaol_interval_parser.ypp`) le déclenchent. *Décidé le 6
   décembre* (`TODO_DONE.md` 3.98), sur ses réponses à quatre questions :
   - la forme : **un gestionnaire que le programme installe**, appelé à chaque
     signal ; sans gestionnaire, rien n'est appelé. Pas un `throw` dans
     `gaol_ieee1788`, qui rend l'ensemble vide (12.1.3). Les autres choix
     étaient un indicateur collant, local au thread, qu'on lit et efface comme
     `fetestexcept()` et `feclearexcept()` (le choix conseillé), ou les deux ;
   - `gaol` **garde `std::invalid_argument`** (#285) et signale aussi, pour
     que les deux espaces de noms signalent la même chose ;
   - `UndefinedOperation` et `PossiblyUndefinedOperation` sont signalées par
     les constructeurs de la norme et le lecteur, **et aussi par `interval(l,
     u)` de `gaol_core`** : les appels internes de GAOL passent par une
     variante muette (aucun ne doit signaler), et le coût sur `interval(l, r)`,
     qui est dans `gaol_performance`, se mesure ;
   - `InvalidOperand` : **un mode à l'exécution**, que le programme active,
     lu à chaque opération (une lecture et un saut prévisible de plus partout,
     même éteint ; le coût se mesure). Les autres choix étaient une option des
     trois builds, éteinte par défaut (le choix conseillé), ou ne pas le
     fournir.

   À préciser au lancement : un gestionnaire par thread ou pour tout le
   programme, sa signature, et où vit le mode d'`InvalidOperand` (local au
   thread ou global ; `thread_local` sert déjà dans
   `gaol/parser/gaol_expression.cpp`, mais son coût dépend de la plateforme :
   le TLS émulé de GCC pour MinGW-w64, à vérifier). La forme est à documenter
   (questionnaire de 4.4, c.5).

   Les tests : les 33 cas d'ITF1788 (`EXCEPTIONS` de
   `doc/compare/itf1788/itf1788.py`, qui vérifierait alors le signal) ; pour
   chaque constructeur, dans les deux espaces de noms, le signal levé quand il
   le faut et seulement alors, sur deux threads ; aucune autre opération ne lève
   `UndefinedOperation` ni `PossiblyUndefinedOperation`. À mettre à jour avec :
   `doc/compare/itf1788.md`, l'en-tête de `gaol/gaol_ieee1788.h`, l'exemple 15
   (`examples/15_text_and_ieee1788.cpp`), le manuel et le texte de
   `doc/differences.md` sur le cas (b) (`TODO_DONE.md` 3.26).

   *Fait par #505*, fusionnée dans `dev-deco` le 27 décembre 2026
   (`TODO_DONE.md` 2.3 et 3.117) ; `dev` n'a pas encore ce code : cet article
   sort d'ici quand il l'a.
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
   `doc/compare/itf1788/itf1788.py`) : les versions 5.0.x sortent sans elles.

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

   *Décidé le 6 décembre* (`TODO_DONE.md` 3.98), sur ses réponses à quatre
   questions :
   - **l'interface** : un pointeur et une longueur dans la bibliothèque, comme
     9.4 (`sum(const double* x, std::size_t n)`, `dot(x, y, n)`, et de même
     pour les deux autres ; GAOL est en C++11, sans `std::span`), **et une
     surcharge en ligne pour `std::vector<double>`** qui l'appelle ; les noms
     de la norme dans `gaol_ieee1788` ; le code dans `gaol_core`, exporté par
     les deux espaces de noms comme le reste (et comme les exceptions, en
     1.4). Les noms de `gaol` sont à préciser au lancement (`sum`, `dot`,
     `sum_square` et `sum_abs` proposés). Les autres choix étaient le pointeur
     et la longueur seuls (le choix conseillé), ou des gabarits sur des
     itérateurs ;
   - **le sens d'arrondi** : le sens courant, lu à l'appel, comme la norme le
     dit (vers le haut entre `gaol::init()` et `gaol::cleanup()` dans le build
     par défaut, celui du programme avec `GAOL_PRESERVE_ROUNDING` :
     `doc/using.md`), **et les quatre sens fixes** que le banc ITF1788 nomme
     (`sum_nearest`, `sum_up`, `sum_down`, `sum_zero`, et de même pour `dot`,
     `sum_abs` et `sum_sqr` ; ses 15 cas sont tous au plus proche) ;
   - **l'algorithme** : **des transformations exactes** (le `two_sum()` de
     `gaol/core/gaol_interval_core.cpp`, des produits exacts par `fma`) avec un
     arrondi final correct dans les quatre sens ; plus rapides qu'un
     accumulateur exact, mais leur justesse près du débordement et des
     sous-normaux est à prouver et à tester, et elles demandent un `fma()`
     juste (ceux de msvcrt et de Cygwin sont mal arrondis, #127, #175 :
     `gaol_fma()` là). Les autres choix étaient un accumulateur exact en
     entiers (environ 2 100 bits pour `sum` et `sumAbs`, 4 200 pour `dot` et
     `sumSquare`, que la norme recommande en 12.13.5 : le choix conseillé), ou
     un hybride ;
   - **les indicateurs** : ceux de 9.4 d'IEEE 754-2008, levés exactement :
     `Inexact` (12.12.12), `Overflow`, `Underflow` et `Invalid` (∞ − ∞, ∞ × 0)
     par `feraiseexcept()` d'après le résultat exact, et rien d'autre : les
     drapeaux du calcul interne ne fuient pas, ceux que le programme avait
     restent ; testés dans un processus fils sous `feenableexcept()`. La règle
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
   - #129 ITF1788 : trois issues sur github.com/oheim/ITF1788 (dépôt inactif
     depuis 2018). *Décidé le 6 décembre* : un paragraphe sur l'ambiguïté de
     la Table 10.7 d'`overlap` (10.6.4 : les spécifications de `meets` et de
     `metBy` vraies aussi pour un point sur la borne supérieure de l'autre
     intervalle, que la phrase et la colonne des bornes excluent) s'ajoute à
     leurs textes. Les autres choix étaient ne rien envoyer (le choix
     conseillé), ou un texte pour les responsables de la norme. Écrit le 11
     décembre : c'est le troisième texte de #129 (VN.3, `TODO_DONE.md`
     3.108).
   - #130 Boost.Interval : une issue sur github.com/boostorg/interval, puis la
     pull request du correctif. *Décidé le 6 décembre* : écrire d'abord le
     test que le README de Boost demande (Boost.Test, licence BSL, les
     fonctions de `rounded_transc_opp` contre MPFR), mis prêt dans #130 avec la
     pull request avant l'envoi (VN.4). Les autres choix étaient l'issue seule
     d'abord, la pull request seulement si Boost la demande (le choix
     conseillé), ou rien à Boost. *Décidé le 11 décembre* : ni ce test ni la
     pull request (« ne jamais faire de test factice, ni corriger des bug dans
     d'autre librairie », `TODO_DONE.md` 3.108) ; reste l'issue. *Décidé le
     12 décembre* (3.109) : le correctif y reste décrit, sans offre de pull
     request, et le texte de la pull request est retiré de #130.
   - #131 Microsoft : trois rapports sur la Developer Community (compte
     Microsoft), un quatrième facultatif.
   - #134 gmpy2 : rien à l'amont ; un bogue Launchpad facultatif.
   - #136 Tang et al. : une issue sur github.com/geometryprocessing/intervals
     (dépôt inactif depuis 2023).
   - #175 newlib et Cygwin : un correctif et une remarque sur `fma()` à
     newlib@sourceware.org, un e-mail à cygwin@cygwin.com (`llistxattr()`, la
     cause du défaut du lien `README` de CPack) ; rien à CMake.
   - #517 les auteurs de l'article sur ι (Filiol, Bollengier, Jaulin, Le
     Lann) : un texte à leur envoyer par courriel ou de vive voix, leur page
     n'ayant pas de suivi d'anomalies. Écrit le 29 décembre.
   - Rien à envoyer, issues fermées le 17 novembre : #132 Apple (un Feedback
     facultatif), #133 LLVM (une demande facultative), #135 musl, #137
     libieeep1788 et #138 glibc (`asin` seul, facultatif, sur le Bugzilla de
     sourceware).

   Décisions communes : (1) *la mention d'un outil d'IA* : les textes ont été
   préparés par des sessions Claude et sont envoyés sous le nom du
   mainteneur ; LLVM demande de le signaler pour une issue dont une part
   substantielle est générée (une ligne `Assisted-by:` ou une phrase dans la
   description, sa politique d'outils d'IA), CORE-MATH accepte de tels
   correctifs et l'écrit dans ses commits (`7f098788`) ; aucune politique
   trouvée chez GCC, la glibc, musl, Boost, mingw-w64, newlib ni Cygwin (le 17
   novembre) ; les textes n'ont aucune mention. *Décidé le 6 décembre* :
   « laisser comme ça », à voir projet par projet au moment de l'envoi ; (2)
   *l'adresse d'auteur des correctifs* : celle du compte personnel du
   mainteneur, sans `Signed-off-by`, remplacée dans les issues par
   `<adresse-de-l-auteur>` : la mettre dans les lignes `From:` des fichiers
   `.patch` avant l'envoi ; (3) *les liens vers GAOL* : *décidé le 6
   décembre*, l'étiquette de la dernière version publiée (`v5.0.2`
   aujourd'hui) ; les textes visent encore la branche `dev`
   (`configure-clean`, qu'ils visaient, est supprimée le 17 novembre) : leurs
   liens sont à récrire sur l'étiquette avant chaque envoi, en vérifiant que
   les lignes citées y disent la même chose (ce que `dev` a changé depuis
   l'étiquette, #476 par exemple, n'y est pas).

7. **La prochaine mesure des temps de `doc/compare`** (reportée par le
   mainteneur le 25 octobre ; les chiffres publiés sont ceux du 12 novembre,
   à `2b5e4f9`). Depuis #456 (VI.3, le 3 décembre), les scripts redonnent aux
   programmes de GAOL v5 les options de l'arithmétique d'intervalles,
   `-msse2 -msse3` et `-mfma`, que `gaol.pc` donnait avant #449 (VF.20 ; la
   cible `gaol_bench` de `make perf` aussi, dans les trois builds, sans
   `-msse3` depuis #503, le 14 décembre), et GAOL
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
   : l'essai est un changement de `mul_finite()`, alors dans
   `gaol/core/gaol_interval_fpu.cpp`, aujourd'hui dans
   `gaol/core/gaol_interval_fpu_impl.h` (commit `f86ada7`, lisible dans #168).
   En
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
   instruction illégale. macOS 14 a quitté la CI (#276). Celui de macOS 26
   exécute les instructions FMA : la configuration « macOS 26 x86_64
   (Rosetta) », un build x86_64 seul, prend `-mfma` (son essai
   `GAOL_MACHINE_RUNS_FMA` réussit sous Rosetta) et passe ses tests (run
   47639464467 de `dev` à `111fef6c`, le 6 décembre) ; celui de macOS 15 n'est
   pas vérifié.
5. *Retiré le 6 décembre* : mingw-w64 11 lié à `msvcrt.dll`, sans FMA, sur x86
   32 bits (#205), close par #393 le 19 novembre (`TODO_DONE.md` 2.3, 3.59 et
   3.98).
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
12. **`GAOL_PREFER_AVX512=ON` dans l'audit des trois builds** (reste de PW.6,
    #342). L'audit ne configure pas `GAOL_PREFER_AVX512=ON` sans
    `GAOL_PRESERVE_ROUNDING` : c'est une erreur là où aucun compilateur ne
    prend le chemin AVX-512. *À reprendre* si l'on veut ce contrôle. Le reste
    de PW.10 (#346) est fait le 6 décembre : `tests/pow_rel_values.py` et
    `tests/reverse_values.py` n'échouaient (`IndexError`) que faute de leur
    argument, le fichier de cas que leur en-tête nomme ; avec lui
    (`doc/compare/itf1788/work/ITF1788/itl/pow_rev.itl` d'ITF1788, et
    `test_mpfr_bin_ieee754_flavor_rev_func.cpp` de libieeep1788 `1f10b89`,
    que `doc/compare` télécharge), ils écrivent `tests/pow_rel_values.h` et
    `tests/reverse_values.h` octet pour octet, à `8738d261`.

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
8. **Des échecs de CI sous Rosetta, non reproduits** (#189, #208, #358, #449,
   #465, #487, #490, #507 et #516). Un contrôle échoue une fois, dans la tranche
   x86_64 d'un job de macOS exécutée sous Rosetta, et passe à la relance, sans
   changement de code ni lien avec le diff de la pull request ; jamais en arm64
   natif, ni sur un Apple M2 (la session MACarm3 a fait tourner `ieee1788`
   16 000 fois, en Release `-O3`, `-O2` et `-O0` et en Debug, sous
   `arch -x86_64` et en natif, seul et en quatre boucles parallèles ; MACarm5,
   `reverse` 40 fois sous Rosetta ; macOS 27.0.1, qui n'imite pas le runner de
   GitHub). Les tirages des tests ont une graine fixe : l'aléa vient de
   l'exécution. Rosetta reste dans la CI (« macOS 26 x86_64 (Rosetta) » et la
   tranche x86_64 des sept builds universels) ; le job « macOS 14 x86_64
   (Rosetta) », où les premiers échecs sont arrivés, n'existe plus (#276 l'a
   passé sur `macos-27`, sans exécuteur, et #336 l'a retiré de `macos.yml`).
   - **`arithmetic`**, `gaol_ieee1788::pow(x, [2]) is sqr(x & [0, +oo]), [0]
     for [0], the same bits` : pendant #189 (x = [-0x1.0d8146092a4f3p+345,
     0x1.d324166d86984p+204], « the caller's direction downward, flush modes
     0 », GAOL rendant [0, 0x1.aa365774f4ea3p+409] et la référence le vide),
     puis le 15 novembre sur #358 (run 43695097045, « macOS 15 universal (arm64
     and x86_64), autotools and meson », étape meson : x = le point
     [0x1.1b57d9687ef1p+162], « flush modes 64 », GAOL rendant
     [0x1.399b58d286516p+324, 0x1.399b58d286517p+324], juste, et la référence
     le vide ; un contrôle sur 7 365 351, sur une pull request qui ne change
     que deux documents). Avant, sans message de test : un job Rosetta de
     `configure-clean` le 20 octobre (run 39487538926) ; le 22 octobre sur
     #162, `cancel_minus`, les bornes affichées des deux côtés identiques. #373
     (fermée sans fusion, son contenu dans `dev` : `TODO_DONE.md` 2.4) fait
     écrire à `tests/arithmetic.cpp`, sur un échec, `x & [0, +oo]` et son carré
     recalculés dans l'état d'alors, dans l'état d'après et au plus proche sans
     mode de vidage, l'état du processeur (direction, bits de vidage, `MXCSR`)
     avant et après, et les réponses des comparaisons d'`operator&=()` ; rien
     n'a échoué avec lui jusqu'au 9 décembre (ci-dessous). *Décidé le
     15 novembre* : rien de plus à `cancel_minus` ni au contrôle de `pown` tant
     que l'échec ne revient pas. *À reprendre si cela revient* : lire ce texte
     dans le journal, relancer une fois et le noter ici. Revenu le 9 décembre à
     0 h 38 UTC, le premier avec ce diagnostic, dans la CI de #490, qui ne
     change qu'un délai de test (`bb0f699e`, run 48182231589, job 147887970306,
     « macOS 26, Xcode without architectures, universal autotools, -Werror »,
     configuration « macOS 26 universal (arm64 and x86_64), autotools », étape
     « Tests of the x86_64 part (Rosetta) », image
     macos-26-arm64 20261130.0538.1 ; relance passée, job 147943225446) : x =
     [-0x1.70637a57a5d16p-734, 0x1.ab251f8cad384p+553], « the caller's direction
     to nearest, flush modes 0 », GAOL rendant [0x0p+0, inf], juste, et la
     référence le vide, parce que `x & [0, +oo]` était sorti vide. Recalculé
     dans l'état d'alors, dans celui d'après et au plus proche sans mode de
     vidage, il vaut chaque fois [0x0p+0, 0x1.ab251f8cad384p+553], et son carré
     [0x0p+0, inf] ; l'état du processeur est le même avant et après (le sens
     vers le haut, les bits de vidage à 0, MXCSR 0x5fbf) ; les comparaisons
     d'`operator&=()`, refaites, répondent juste (`isunordered(-left, -0)` 0,
     `-0 >= -left` 0, `+oo >= right` 1). Un contrôle sur 7 295 417.
     L'intersection elle-même a donc donné une fois un résultat faux sous
     Rosetta, dans un état du processeur normal, comme les comparaisons de
     `non_arithmetic` et de `reverse` ci-dessous.
   - **`arithmetic`**, une autre vérification : « FAILED pow(x, 2) is sqr(x):
     pow([0x1.0000000000001p+0, 0x1.0000000000001p+0], 2) =
     [0x1.0000000000002p+0, 0x1.0000000000003p+0], sqr =
     [0x1.0000000000002p+0, 0x1.0000000000003p+0] » (400 contrôles, 1 échec :
     les deux intervalles écrits sont les mêmes, et `!r.is_empty() && r.left()
     == s.left() && r.right() == s.right()` a répondu faux), le 20 décembre à
     21 h 47 UTC, CI de #507 (`b6f83693`, run 50679671061, job 156382133088,
     « macOS 26, Xcode universal and arm64 », configuration « macOS 26 Xcode
     generator, universal (arm64 and x86_64) », étape « Tests of the x86_64
     part (Rosetta) », image macos-26-arm64 20261215.0569.1) ; #507 rend
     `interval` copiable trivialement et ne touche ni `pow` ni `sqr`. Pas
     relancé avant la fusion : la relance est le même job dans la CI de `dev`
     sur `db8a89cb`, la fusion de #507, passé le 23 décembre au quatrième essai
     (run 51180435886, job 158187987592, même image ; les trois premiers
     essais n'avaient trouvé aucun exécuteur, « not acquired »). Une
     comparaison de doubles fausse, comme `non_arithmetic` ci-dessous. *À
     reprendre si cela revient* : lire le message dans le journal du job,
     relancer une fois et le noter ici.
   - **`ieee1788`**, « FAILED pown(x, n) beyond the long longs: x^(2^64 - 1) as
     x^(2^63 - 1), x^(2^64 - 2) as x^(2^63 - 2) », le 28 octobre sur #208
     (`007c1f3`, run 40668659623, job 122750002962, « macOS 26 universal (arm64
     and x86_64), meson ») ; #208 ne touche ni `pown` ni ce test. Le contrôle
     relie quatre sous-vérifications par `&&` et n'affiche que la première,
     juste : on ne sait pas laquelle a échoué. *À reprendre si cela revient* :
     calculer les quatre intervalles avant le `check` et les afficher tous les
     quatre (le diagnostic que MACarm3 a essayé sur `configure-clean`
     `2100eb5`), puis voir si Rosetta lit le sens d'arrondi ou MXCSR comme un
     processeur.
   - **`arithmetic_operators`**, « test_division: line 108,
     TEST_SEQ(interval(-4,-3)/2, interval(-2,-1.5)) » (43 contrôles, 1 échec :
     les deux intervalles écrits sont les mêmes, [-0x1p+1, -0x1.8p+0], et la
     comparaison a répondu faux), le 31 décembre à 23 h 24 UTC, CI de #516
     (`aac37d4e`, run 53025682306, job 164189506229, « macOS 26, Xcode
     universal and arm64 », configuration Xcode universelle, étape « Tests of
     the x86_64 part (Rosetta) », image macos-26-arm64 20261215.0569.1 ;
     relance passée, job 164325082476). Le commit d'avant (`5aff6dc5`, job
     164149246306, même image), qui n'en diffère que par deux lignes de
     `tests/iota_reverse.cpp`, y passait. Une comparaison de doubles fausse,
     comme ci-dessous.
   - **`non_arithmetic`**, « test_pow_int: line 62,
     TEST_SEQ(pow(interval(-3,2),-3), interval::universe()): [-inf, inf] and
     [-inf, inf] » (52 contrôles, 1 échec : les deux intervalles écrits sont
     les mêmes, et `set_eq()` a répondu faux), le 8 décembre à 10 h 21 UTC,
     CI de #487 (`556eefc1`, run 48030303082, job 147353299189, « macOS 26
     universal, CMake and meson, and Rosetta », image macos-26-arm64
     20261130.0538.1 ; relance passée, job 147385853157) ; #487 ne touche ni
     `pow` ni ce test. Une comparaison de doubles fausse, comme les deux
     derniers échecs de `reverse` ci-dessous. *À reprendre si cela revient* :
     lire le message dans le journal du job, relancer une fois et le noter ici.
   - **`reverse`**, « atan2_rel_y and atan2_rel_x: whether the angle of a
     sampled point is in c is always decided: 1 points undecided » (2 487 913
     contrôles, 1 échec ; `angle_in()` de `tests/reverse.cpp` demande que
     l'atan2 d'un point soit un double ou deux doubles voisins), sept fois du
     2 au 5 décembre :
     - **1 à 3**, le 2 décembre, CI de #449 : à `10ebe7e6`, deux jobs au premier
        passage (macOS 15, meson universel ; macOS 26, CMake x86_64), et à
        `0798617f` un au deuxième (macOS 26, meson universel, run
        46908771638), image 20261123.0526, Apple Clang 21 ; depuis le 28
        novembre, `reverse` avait tourné environ 80 fois sous Rosetta pour #449
        et 280 fois pour #448, `dev` et les autres branches, sans autre échec.
        *Décidé le 2 décembre* : relancer seulement ;
     - **4**, le 3 décembre, CI de #456 (`eba18487`, run 47060019722, job
        144092890289, « macOS 15 arm64 », tranche x86_64 de la configuration
        universelle, image 20261130.0572.1, la tranche arm64 passant) ; sur la
        réponse du mainteneur (« Diagnostic, PR à part »), #465, fusionnée le 4
        décembre, fait écrire au contrôle, pour les quatre premiers points non
        décidés, la boîte, le point, l'atan2 vu, l'état du processeur lu juste
        après lui (le sens de `<cfenv>`, les bits de vidage, MXCSR, et deux
        sondes : 1 + 2^-60 arrondi vers le haut, 2^-1060 + 0 gardé) et l'atan2
        recalculé ;
     - **5**, le 4 décembre à 00 h 21 UTC, la première sous macOS 26, sans le
        diagnostic : CI de #470 (`eda5731e`, run 47190107637, job
        144552938989, « macOS 26 universal, CMake and meson, and Rosetta »,
        image macos-26-arm64 20261130.0538.1 ; relance passée, job
        144875680446). *Décidé le 4 décembre* (`TODO_DONE.md` 3.88) : la
        relance seule en attendant le diagnostic ;
     - **6**, le 5 décembre à 18 h 07 UTC, la première avec le diagnostic : CI
        de #477 (`b24c39d1`, run 47551080235, job 145770710150, « macOS 15
        universal, autotools and meson », étape autotools, `arch -x86_64`,
        image macos-15-arm64 20261130.0572.1 ; relance passée, job
        145780998256). c = [-0x1.921fb54442d18p+1], y = x = [-∞, 0], le point
        (x, y) = (-0x1.7f56904e65d84p+84, -0x1.a6d8aea1dc058p+31), l'atan2 vu
        [-0x1.921fb54442d19p+1, -0x1.921fb54442d18p+1], le sens vers le haut,
        les bits de vidage à 0, MXCSR 0x5fbf, les sondes justes, l'atan2
        recalculé le même : deux doubles voisins, qu'`angle_in()` accepte. Le
        -1 vient de `next_double()` de `tests/gaol_tests.h` (`std::nextafter`
        sous `RoundingToNearest`), appelée après la lecture de l'état, ou de la
        comparaison de son résultat à la borne supérieure ;
     - **7**, le 5 décembre à 21 h 14 UTC : CI de #480 (`79d83711`, run
        47555884528, job 145786032630, « macOS 26 universal, CMake and meson,
        and Rosetta », étape « Tests of the x86_64 part (Rosetta) », image
        macos-26-arm64 20261130.0538.1 ; relance passée, job 145834892620). c =
        [-0x1.921fb54442d19p+0, -0x1.921fb54442d18p+0], y = [-0, 3], x = [-0,
        -0], le point (-0, -0), l'atan2 vu vide, le sens vers le haut, les bits
        de vidage à 0, MXCSR 0x5fbe, les sondes justes, l'atan2 recalculé vide.
        L'atan2 de l'origine est bien vide (IEEE 1788-2015), mais `sample()`
        écarte l'origine avant `angle_in()` (`if (p.first == 0.0 && p.second
        == 0.0)`, ligne 1172 de `tests/reverse.cpp`), et -0 == 0 est vrai ; ce
        point, qui vient des `nextafter` autour de la droite de l'angle, sans
        tirage, est là à chaque exécution et a été écarté à toutes les autres.

     Les deux derniers disent la même chose : une comparaison de doubles du test
     (`==` ici ; là, celles d'`angle_in()` ou le `std::nextafter` de
     `next_double()`) a donné un résultat faux, une fois, sous Rosetta, dans un
     état du processeur normal et avec un atan2 de GAOL juste. *Décidé le 6
     décembre* (`TODO_DONE.md` 3.98) : un diagnostic de plus (VN.1, fait par
     #499, fusionnée le 12 décembre) :
     sur un échec, le contrôle écrit aussi ce que `next_double()` rend pour la
     borne inférieure de l'atan2 vu, et le résultat de chaque comparaison
     d'`angle_in()` et du test de l'origine de `sample()`, refaites, pour savoir
     quelle instruction Rosetta exécute mal ; on relance en attendant. Les
     autres choix étaient de comparer par les bits (`std::fpclassify()` pour
     l'origine, les motifs de deux doubles voisins : le choix conseillé), de
     relancer seulement, ou une issue. *À reprendre si cela revient* : lire le
     message dans le journal du job, relancer une fois et le noter ici.
9. *Retiré le 9 décembre* : le délai d'`automatic_configuration`, dépassé le
   28 octobre (#215) et le 8 décembre (#489) sur des exécuteurs lents de macOS,
   passe de 600 à 1 100 s par #490, sur le choix du mainteneur (`TODO_DONE.md`
   3.104).
10. **106 (AI), le reste (b)** (*décidé le 28 octobre* : reporté) : mesurer les
    noyaux de #157 sur POWER, s390x et RISC-V (sur POWER8, s390x et RISC-V, GCC
    met des branches sur les comparaisons de produits : le noyau y est plus long
    que l'ancien code et y perd peut-être sans rien gagner) : il faut du
    matériel, les temps sous qemu ne sont pas ceux d'un processeur.
11. **`/GS` de Visual C++ sur le chemin rapide** (#230) : le cookie de sécurité
    de `/GS` pourrait faire le même tort que le canari de GCC, que #230 a
    écarté en mettant les écritures de registres hors ligne ;
    `GAOL_RND_OUT_OF_LINE` est vide pour Visual C++ (`gaol/gaol_fpu.h`, lignes
    124 à 139, « no measure showed this »), et #230 ne l'a pas étendu sans
    mesure. À mesurer, avec un Visual C++ qu'on peut désassembler (`dumpbin
    /disasm`) : `add_bounds()` de `cl` x64, avec et sans `/GS-`. *À reprendre*
    si le cookie y est sur le chemin rapide.
12. **Ce que #200 n'a pas vérifié** : les chemins que la configuration décide,
    sur une machine sans FMA ni AVX-512 (l'i7-1185G7 a les deux : la CI couvre
    le reste), et les cibles `make coverage` et `ninja gaol-coverage` sous macOS
    et sous Windows.
13. *Retiré le 6 décembre* : Clang 19 et `-mno-daz-ftz` (PW.8, #344), sans
    objet depuis #449 (VK), `gaol::gaol` ne donnant plus cette option
    (`TODO_DONE.md` 3.98).
14. **`timeout` de `make check` sous Windows** (PW.7, #343). `configure` prend
    le premier `timeout` du `PATH` (`AC_CHECK_PROGS`, `timeout` avant
    `gtimeout`) : un shell de Windows qui aurait le `timeout.exe` de Windows
    avant celui de coreutils le prendrait à tort (les shells de MSYS2 et de
    Cygwin des jobs ont `/usr/bin` en tête : non vérifié). Les jobs autotools
    de macOS arm64 installent coreutils, dont `configure` trouve `timeout`
    (Homebrew l'installe sans préfixe, et aussi en `gtimeout` ;
    `buildsystems-autotools` et `macos-universal-autotools`, `brew install
    coreutils`). Celui de macOS x86_64 ne l'installe plus depuis #502
    (Homebrew 7 n'a plus de bouteille pour Intel, et les exécuteurs n'ont pas
    pu télécharger ses sources chez GNU, `TODO_DONE.md` 3.111) : `make check`
    y tourne sans limite par test, et `numbers`, qui y a pris de 146 à plus
    de 400 s, n'a plus de limite de 300 s à y dépasser. Si la limite échoue
    ailleurs, relancer, puis relever `GAOL_TEST_TIMEOUT`. *À surveiller.*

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
   `tests/CMakeLists.txt:431-437`), ce que dit `doc/tests.md`. `doc/using.md`
   (« Common errors », « Threads and the global settings ») dit que plusieurs
   threads écrivent des intervalles et lisent des chaînes sans risque
   (« checked with ThreadSanitizer ») : vérifié une fois, aucun test de `ctest`
   ni job de la CI ne le revérifie. *Décidé le 5 novembre* : inscrire la limite
   ici, sans changer le code, les tests ni `doc/using.md`.
   `tests/exceptions.cpp` de #505, dans `dev-deco`, lance des threads (les
   signaux de deux threads) : cette limite est à revoir quand ce code est dans
   `dev`.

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
   sans test (aucun test ne donne un état brut à `pow`, qui passe par
   `gaol_pown_ll()`, `gaol/gaol_interval.h`). États bruts, hors de l'interface.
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
   `enable-debug` ne donne pas `/Zi`. `doc/using.md` (le sous-projet de meson,
   lignes 275 à 296) et `doc/building.md` (`-Dgaol:enable-debug=true`, ligne
   245) n'en disent rien.
10. **Une clause d'`atanh()` sans test** (#92) : retirer `J.right() == -1.0`
    (`atanh_upward()`, `gaol/core/gaol_interval_internal.h` depuis #308) ne
    fait échouer aucun test ; la synthèse des rapports, retirée par #387
    (`git show 5d07c3a2:todo-notes/synthese.md`, lignes 1191 à 1196),
    proposait de la joindre à R.7, qui est fait.
11. *Retiré le 20 décembre* : les 13 marques de GAOL 4 (`TODO` et `FIXME`) de
    `gaol/float/` et de `tests/interval2f.cpp`, parties avec les intervalles
    de floats, que #503 retire le 14 décembre (`TODO_DONE.md` 2.3 et 3.109).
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
    compare pas ce réglage (#201). Aucun job avec `-flto` : *décidé le 23
    octobre* (`TODO_DONE.md` 3.6) ; puis, *décidé le 13 novembre* (PU.4,
    3.39), un job GCC de `linux.yml` prend l'IPO de CMake
    (`-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, la direction préservée, #333),
    et un second le chemin SSE2 (#336), sans atteindre CORE-MATH.
16. **Les macros qui appellent les gabarits** (#210) : aucun test ne voit si
    elles le font, c'est une propriété de vitesse.
17. **`cos(x)` 6 ns plus lent** (#100), de 55,6 à 61,6 ns, sans enquête ; sans
    doute le placement du code, traité depuis par #232. La remesure de PJ.2
    (#316, le 12 novembre) donne 40,5 ns, après l'import de CORE-MATH du 27
    octobre (54,0 avant) : l'écart de #100 n'a pas été cherché de nouveau.
18. **Des noms de MinGW qui couvrent Cygwin** (#167) : `mingw_gcc`
    (`meson.build`, ligne 780) et `gaol_mingw_gcc` (`configure.ac`, ligne 694).
    Cosmétique.
19. **Le coût de `round_ties_to_even()` hors ligne** (#283) : la fonction est
    définie dans `gaol/core/gaol_interval_core.cpp` depuis #283, et le coût de
    l'appel n'est mesuré par aucun banc de `tests/performance.cpp`. Mineur.
    *À rouvrir* si un programme réel l'appelle dans une boucle chaude.
20. **Les chemins rapides de `gaol_fma_upward()` pour x86 32 bits** (#393) : les
    trois chemins rapides (l'erreur d'un produit, `c` loin au-dessus du produit,
    `c` de la taille du produit ou en dessous) ont besoin de `unsigned
    __int128`, que MSYS2 MINGW32 et les mingw-w64 32 bits n'ont pas : ils
    restent au chemin général, 21 ns par appel (`tan` d'un intervalle à environ
    480 ns avec lui seul). Un chemin en deux moitiés de 64 bits est possible,
    avec ses tests. *À rouvrir* si une mesure sur un x86 32 bits sans FMA montre
    que le coût gêne ; la mesure du Xeon de la session Boulot6 (`TODO_DONE.md`
    3.59) est celle de l'x86-64.
21. **Des paquets pour tout processeur, et l'exécution du `.pkg` sur macOS 15**
    (#397) : le `.deb` et le `.exe` de la Release sont construits avec les
    instructions FMA (`-mfma`, `/arch:AVX2`) et ne tournent que sur les
    processeurs qui les ont, et AVX2 : Intel Haswell et AMD Excavator,
    2013-2015, et plus (le GCC du runner ubuntu-26.04 vise x86-64-v3, et
    `/arch:AVX2` prend AVX2 aussi) : un `.deb` et un `.exe` pour les autres
    processeurs seraient deux paquets de plus (`-DGAOL_FMA=OFF`, et
    `-march=x86-64` pour le `.deb`, sans quoi le GCC du runner garde l'AVX2 et
    le BMI ; `gaol_fma()` : `pow(x, 3)` 37,6 ns contre 10,7). Le `.pkg` est
    construit pour macOS 15 et plus (`-DCMAKE_OSX_DEPLOYMENT_TARGET=15.0`) sur
    macos-26, et ses objets sont en minos 15.0, mesuré sur un Mac M2 ; aucun Mac
    en macOS 15 ne l'a exécuté, ni `nm -u` lu. *À rouvrir* si un utilisateur
    d'un processeur sans FMA ou d'un macOS 15 le demande ou s'en plaint. Les
    textes : la section des paquets de `doc/building.md` (lignes 368 et 369,
    depuis #398) dit qu'un paquet pour tout processeur demande aussi
    `-march=x86-64` là où le compilateur vise plus haut par défaut ; le tableau
    des réglages de `doc/building.md` (lignes 241 et 244 : « a library for any
    processor of the architecture »), sa phrase de la ligne 396 et le manuel
    (`02_installation.tex`, lignes 238, 1093, 1107 et 1232) disent
    `-DGAOL_FMA=OFF` seul, ce qui était faux avec un tel compilateur. *Décidé
    le 6 décembre* (`TODO_DONE.md` 3.98) : les corriger dans une pull request
    `manual*`, qui refait le PDF (VN.2) ; fait par #500, fusionnée le 12
    décembre.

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
