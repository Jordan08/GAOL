# À faire

Ce qui reste à faire sur GAOL v5 au commit `111fef6c` de `dev` (la fusion de
#482 le 6 décembre 2026 à 10 h 37 UTC, VF.24) : aucune tâche. Les tâches de ce
fichier, de PA à VM, sont toutes faites, closes ou retirées (`TODO_DONE.md`),
sauf PO, reportée dans `TODO_AFTER.md` (1.5). Ce qui en était dit, fait, est
retiré de ce fichier le 6 décembre, sur la demande du mainteneur (`TODO_DONE.md`
3.97) ; l'ancien texte se lit par `git show bc203c00:TODO.md`, avec ses deux
annexes : la relecture complète des 19 et 20 novembre, sur l'arbre `e733f87`
(l'annexe 1, ses constats en entier, vide depuis #479 ; tous sont dans `git show
cf27dff:TODO.md`) et ce que chacun de ses 17 relecteurs a lu (l'annexe 2).

Ce fichier et l'issue #179 ont le même contenu. Ce qui est fait et décidé est
dans `TODO_DONE.md` (l'issue #177 n'est plus mise à jour), ce qui est reporté
dans `TODO_AFTER.md` (issue #178), dont le ménage de la fin, avec ces registres
à vider (1.6), et les signalements à d'autres projets, dans leurs issues (#125
à #138 sauf #128, et #175 : 2.6).

## Pour la prochaine version

- La version qui portera VK est 5.1.0, le soname `libgaol.so.5` gardé malgré la
  rupture de #448 (*décidé le 3 décembre*, `TODO_DONE.md` 3.75).
- La version qui portera VA.2, un changement du texte écrit (5.0.x ou 5.1.0), se
  décide à la version (*décidé le 26 novembre*, `TODO_DONE.md` 3.65), et
  l'intitulé « After GAOL 5.0.2 » de l'entrée du `ChangeLog` est à remplacer à
  ce moment-là.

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
