# MS1 — Mode d'emploi

*MS1 par ANKS Labs, version 0.5.x. Tout tient sur une seule page. Ce document suit l'écran de haut en bas, puis détaille la modulation, les LFO et les dessins. Le numéro 0.x veut dire « en recherche » : MS1 se juge à l'oreille et continue d'évoluer.*

---

## 1. En deux minutes

1. Ouvre MS1 (application autonome ou plugin dans Ableton).
2. Clique sur le nom du preset en haut (ou sur `<` `>`) pour choisir un son. Les presets sont rangés par catégorie.
3. Joue : clavier MIDI, ou bouton **CLAVIER** en haut pour afficher les touches à l'écran (souris, ou touches d'ordinateur `A Z E R T…` / `Q S D F G…`).
4. Tourne un potard : tout est en direct. Le son change tout de suite.
5. Pour faire bouger un réglage tout seul : **glisse une pastille de la zone MODULATEURS sur un potard** (voir §9).

---

## 2. L'écran d'un coup d'œil

```
┌────────────────────────────────────────────────────────────────────────────┐
│ MS1  [<] [ nom du preset ] [>]  CLAVIER   VOLUME ———   P M G   QUALITÉ     │  EN-TÊTE
├────────────────┬────────────────┬──────────────────────────────────────────┤
│ OSCILLATEUR A  │ OSCILLATEUR B  │ SOURCES : bruit, sub, corde, reso        │  RANGÉE 1
│                │                │ FM / RING / AM et HAUTEUR / DÉPART       │
├────────────────┴────────────────┴───────────────┬──────────────────────────┤
│ SOUSTRACTIF : 4 modules (filtres et EQ)         │ UNISON / VOIX / TIMBRE   │  RANGÉE 2
│ rangés dans l'ordre que tu veux + courbe        │ / VIE                    │
├─────────────────────────────────────────────────┼──────────────────────────┤
│ MODULATEURS : pastilles + onglets               │ EFFETS : DISTO · RACK ·  │  RANGÉE 3
│ ENVELOPPES · LFO · JEU · SEQ · ROUTES · DESSIN  │ CHORUS · DELAY · REVERB  │
│                                                 │ · PHASER                 │
│                                                 │ MASTER : COMPRESSEUR ·   │
│                                                 │ LIMITEUR · EQ FINAL      │
└─────────────────────────────────────────────────┴──────────────────────────┘
```

Le son circule ainsi : **Oscillateurs A + B + sources (bruit, sub…) → Soustractif (les 4 modules, dans l'ordre choisi) → Distorsion (par voix) → Enveloppe de volume → Effets (chorus, phaser, delay, reverb) → égaliseur final → rack de 4 effets → compresseur → largeur → volume → anti-écrêtage → limiteur**.

---

## 3. En-tête

| Élément | Rôle |
|---|---|
| `<` `>` et nom du preset | Preset précédent / suivant. Clic sur le nom : menu par catégories. |
| **CLAVIER** | Affiche ou cache le clavier à l'écran (affiché d'office dans l'application autonome). |
| **VOLUME** | Volume général. |
| **P / M / G** | Taille de la fenêtre : petite, moyenne, grande (mémorisée). On peut aussi tirer le coin de la fenêtre. |
| **QUALITÉ** | ECO (léger pour le processeur), NORMAL, HAUTE (plus propre sur les aigus, la FM et la distorsion, plus gourmand). |

---

## 4. Oscillateurs A et B

Chaque oscillateur lit une **table d'onde** : une série de 32 formes d'onde qui se fondent l'une dans l'autre.

- **Bouton de table** (grand bouton avec le nom) : choisis la table. Menu par familles (BASIQUE, SPECTRE, ORGUE, VOCAL, PEIGNE, FM, PLIS, SYNC, DIGITAL, RESO, INDUS), plus les tables AKWF, plus **MES FICHIERS** pour tes propres .wav (voir plus bas).
- **Menu WARP** (à droite du bouton) : déformation de l'onde. OFF, BEND+, BEND−, SYNC, MIRROR, ASYM, FLIP, QUANT, PWM, WOBBLE.
- **Dessin** : la forme d'onde en cours, avec la position choisie en surbrillance.
- **POSITION** : où l'on se trouve dans la table (de la 1re à la 32e forme). C'est le potard qui fait « bouger le timbre ».
- **WARP** : quantité de déformation du menu WARP.
- **OCTAVE**, **ACCORD** (en centièmes de demi-ton, ±100) : hauteur.
- **NIVEAU** : volume de l'oscillateur. **B est à zéro au départ** : monte NIVEAU pour l'entendre.

### Charger tes propres tables (MES FICHIERS)

Deux emplacements, **FICHIER 1** et **FICHIER 2**, reçoivent tes propres fichiers audio.

**Deux façons de charger**
1. Clique sur le bouton de table de OSC A ou OSC B › **MES FICHIERS** › « Charger un fichier… dans l'emplacement 1 (ou 2) ». Choisis ton fichier : la table se sélectionne toute seule sur cet oscillateur.
2. Ou **glisse le fichier depuis ton explorateur sur OSC A** (il va dans FICHIER 1) **ou sur OSC B** (FICHIER 2).

Ensuite, le nom de ton fichier apparaît sur le bouton de table et dans le menu MES FICHIERS (« FICHIER 1 : mon_fichier »). Un emplacement vide est grisé dans la liste.

**Quels fichiers**
- Formats : .wav, .aif, .aiff, .flac. Les fichiers stéréo sont mélangés en mono.
- Le cas courant : un fichier fait de **formes d'onde de 2048 échantillons mises bout à bout** (le format des tables de Serum). POSITION parcourt alors ces formes. MS1 cherche d'abord 2048 échantillons par forme, puis 1024, 4096, 512, 8192 et 256. Au-delà de 64 formes, MS1 en garde 64 réparties sur la longueur.
- Un fichier court (jusqu'à 16 384 échantillons) qui ne tombe pas sur ces longueurs est lu comme **une seule forme d'onde** (un seul cycle).
- Un fichier plus long qui n'est pas un multiple de ces tailles est refusé, avec un message qui l'explique. Maximum : 4 millions d'échantillons.

Le **chemin du fichier est mémorisé** avec le preset ou le projet Ableton : si tu déplaces ou supprimes le fichier, MS1 garde ce qui est déjà chargé mais ne pourra plus le recharger à l'ouverture suivante.

---

## 5. Les deux panneaux de sources (à droite des oscillateurs)

**Panneau du haut : SOURCES — BRUIT / SUB / CORDE / RESO**
- **Menu** : type de bruit (BLANC, ROSE, SALE, IMPULSIONS, GRAIN).
- **BRUIT** (niveau), **TON** (brillance), **DECAY** (durée) : bruit ajouté au son.
- **SUB** : une octave sous le son, pour le poids.
- **CORDE** + **DUREE**, **RESO** + **DUREE** : ajoutent une résonance qui prolonge le son après l'attaque (niveau et durée).

**Panneau du bas : FM / RING / AM et HAUTEUR / DEPART**
- **Menus** : mode FM (TABLE : le modulateur utilise la table de B ; SINUS : une sinusoïde) et mode de phase de départ (ALEATOIRE : chaque note est un peu différente ; FIXE : toujours pareil ; LIBRE).
- **FM** : B fait vibrer la phase de A (modulation de fréquence). **RATIO** règle le rapport de hauteur entre les deux, **ENV FM** fait dépendre la FM de l'enveloppe MOD.
- **RING** : multiplication A × B (sons métalliques). **AM** : modulation d'amplitude de A par B.
- **ENV PITCH** + **DUREE** : la hauteur démarre plus haut (ou plus bas) puis retombe vite. Pour les kicks et les « pew ».
- **PHASE** : phase de départ.

---

## 6. Soustractif : filtres et égaliseurs

C'est la chaîne qui sculpte le son après les oscillateurs. Elle est faite de **quatre modules** :

| Module | Ce que c'est |
|---|---|
| **FILTRE 1** | Toujours actif. 15 types (voir plus bas). |
| **FILTRE 2** | OFF, LP 12, HP, BP, NOTCH ou FORMANTS (voyelles). En **SERIE** (il filtre ce qui sort du module d'avant) ou **PARALLELE** (il filtre l'entrée du module d'avant, puis les deux sorties se mélangent avec MIX 2). |
| **MODULE 3** et **MODULE 4** | Éteints au départ. Choisis un type : EQ 3 BANDES, COUPE-BANDE, PASSE-HAUT 12 ou 24, PASSE-BAS 12 ou 24, MS-20, SEM, OTA, NOTCH AIGU. |

**Les quatre modules sont rangés dans l'ordre que tu veux.** Quatre pastilles s'affichent en haut du panneau, dans l'ordre où le son les traverse (de gauche à droite). Clique sur une pastille pour la choisir : ses réglages s'affichent dessous. Les flèches **`<`** et **`>`** la déplacent dans la chaîne. Au départ, l'ordre est celui des anciennes versions (FILTRE 1, FILTRE 2, MODULE 3, MODULE 4), donc tes anciens presets sonnent pareil.

À droite, une **courbe** montre à peu près la réponse de toute la chaîne (ordre et mode parallèle compris). La distorsion et le DRIVE s'ajoutent en plus et ne sont pas dans la courbe.

### FILTRE 1 : les types
LP 12, LP 24 (passe-bas), HP (passe-haut), BP (passe-bande), NOTCH, COMB (peigne), ECHELLE, DIODE, SALE LP / BP / HP, CASCADE, et trois nouveaux : **MS-20** (agressif), **SEM** (qui passe en douceur de passe-bas à coupe-bande puis passe-haut) et **OTA** (passe-bas qui grogne quand la résonance monte).
- **COUPURE** : fréquence du filtre. **RESO** : résonance. **DRIVE** : saturation à l'entrée de la chaîne, avant tous les modules.
- **FORME** : sert seulement pour **SEM** (de passe-bas à passe-haut) et **MS-20** (le potard devient **PH ENTREE**, un passe-haut placé avant le filtre).
- **ENV** : de combien l'enveloppe FILTRE ouvre ou ferme le filtre (négatif = inverse). **CLAVIER** : le filtre suit la note jouée.

### FILTRE 2, MODULE 3, MODULE 4
- Chaque module a son **menu d'enveloppe** : **ENV FILTRE** ou **ENV MOD**. Le potard **ENV** donne la quantité (négatif = inverse). **CLAVIER** : le module suit la note.
- Les étiquettes des potards changent avec le type choisi (par exemple FREQ MIL., LARGEUR, GRAVE, MILIEU, AIGU pour l'EQ 3 BANDES). Une ligne d'aide sous le panneau explique le type choisi.
- **EQ 3 BANDES** : GRAVE et AIGU (plateaux) et MILIEU à la fréquence FREQ ; LARGEUR = finesse du milieu. Au centre, une bande ne change rien ; vers la droite elle monte, vers la gauche elle baisse (15 dB).
- **COUPE-BANDE** : enlève une zone autour de FREQ ; LARGEUR règle l'étroitesse.
- **PASSE-HAUT / PASSE-BAS** à 12 ou 24 dB par octave ; RESO ajoute un pic à la coupure.
- **MS-20**, **SEM**, **OTA** : les mêmes caractères que pour le filtre 1.
- **NOTCH AIGU** : un creux très étroit vers 12 kHz (le trou que l'on entend sur certaines machines).

Chaque enveloppe dit ce qu'elle pilote : regarde sous les enveloppes dans l'onglet ENVELOPPES (§11).

---

## 7. Unison / Voix / Timbre / Vie

- **Menu de mode** : comment les voix d'unison sont réparties (LINEAIRE, EXPO, SUPER, OCTAVES, QUINTES, MINEUR, MAJEUR, CLUSTER).
- **VOIX** : nombre de voix empilées par note (1 à 7). **DESACCORD** : écart entre elles. **STEREO** : étalement gauche/droite. **BLEND** : niveau des voix latérales par rapport à la voix centrale.
- **MONO** : une seule note à la fois. **GLIDE** : glissé de hauteur entre deux notes.

---
- **TIMBRE** : quantité d'un timbre qui évolue pendant la note : le son démarre brillant puis s'assombrit. **DUREE** : temps que ça prend. **FIN** : la brillance où il se stabilise, en octaves au-dessus de la note jouée.
- **VIE** : le petit hasard qui rend chaque note un peu différente (légers écarts d'accord, de filtre, de niveau, comme sur une vraie machine). **100 % = comme avant** ; 0 % = tout est parfaitement identique d'une note à l'autre ; jusqu'à 200 % pour une machine capricieuse.
- **VIE +** (VIE ÉTENDUE) : étend ce hasard à d'autres endroits : coupure du filtre 2, hauteur de l'oscillateur B, résonance du filtre 1 et durée des enveloppes. À zéro, rien ne change.

---

## 8. La distorsion (dans le panneau EFFETS, onglet DISTO)

Elle agit **sur chaque voix**, juste après la chaîne soustractive.
- **Menu de type** : SOFT et ASYM (chaleur), HARD (sec), FOLD (repli d'onde), CRUSH (bits), **CHEBYSHEV** (ajoute surtout les harmoniques 3 et 5) et **DOUX>DUR** (de la saturation douce à l'écrêtage franc quand la QUANTITE monte).
- **QUANTITE** : force de la distorsion. **MIX** : dosage avec le son d'origine.

---

## 9. Modulation : faire bouger les potards tout seuls

C'est le cœur de MS1. Le principe : une **source** (un LFO, une enveloppe, un dessin, une macro…) pousse un potard de haut en bas, tout le temps. Il y a **deux façons** de brancher :

1. **En glissant** une pastille sur un potard (ce paragraphe) : le branchement va dans la liste des **12 branchements libres** (onglet ROUTES).
2. **Par les cartes** des LFO et des dessins (§10 et §11) : chaque carte a **3 cibles** toutes prêtes, à choisir dans un menu, avec leur quantité. Ces branchements-là s'ajoutent aux 12 branchements libres.

### Comment faire en glissant

1. Dans la zone MODULATEURS, repère les **pastilles** colorées (LFO 1, ENV MOD, DESSIN 1, MACRO 1…).
2. **Glisse une pastille sur un potard** et lâche. Le potard reçoit un **arc blanc** : il est modulé, à **+50 %** au départ.
3. **Clic droit sur le potard** : le menu montre les sources branchées. Choisis une source pour fixer sa quantité (−100 % à +100 %, un négatif inverse l'effet) ou **Retirer**. « Ajouter une source » permet d'en brancher une autre sans glisser.
4. Relâcher la même pastille sur le même potard remet sa quantité à +50 %.
5. Pour **voir et régler tous les branchements libres d'un coup**, ouvre l'onglet **ROUTES** (§11).

À savoir :
- On peut brancher **plusieurs sources sur un même potard**. Leurs effets s'additionnent.
- Il y a **12 branchements libres au maximum**. L'onglet affiche le compte (« ROUTES 5/12 »). Quand c'est plein, un nouveau glissé ne branche rien et un message rouge s'affiche en haut de la zone MODULATEURS : retire-en un (bouton **x** de l'onglet ROUTES, ou clic droit › Retirer). Les cartes, elles, ne comptent pas dans ces 12.
- L'arc blanc indique seulement « ce potard est modulé » et dans quel sens. Son dessin est indicatif : avec un LFO, le potard bouge des deux côtés de sa position.
- La modulation s'ajoute au réglage du potard. Le potard reste le « centre » autour duquel ça bouge.

### Les potards qui acceptent un glissé

| Zone | Potards |
|---|---|
| Oscillateurs | POSITION A, WARP A, NIVEAU A, POSITION B, WARP B, NIVEAU B |
| Sources du son | BRUIT, FM, RING |
| Soustractif | COUPURE, RESO, DRIVE, FORME, ENV (filtre 1) ; COUPURE 2, RESO 2, VOYELLE ; FREQ et RESO du MODULE 3 et du MODULE 4 ; le premier réglage A (GRAVE, FORME…) des modules 3 et 4 |
| Unison / Distorsion | DESACCORD, QUANTITE (distorsion) |
| Modulateurs | QTE MOD (onglet ENVELOPPES), VITESSE du LFO 1 et du LFO 2, **INTENSITE des 4 LFO et des 4 dessins** |

Les autres réglages (hauteur, volume, effets…) ne reçoivent pas de glissé. Pour la **hauteur** (vibrato) et le **volume** (trémolo), passe par l'onglet **ROUTES** ou par les cartes : la cible peut être n'importe quel réglage de la liste (42 cibles).

### Les sources (les pastilles)

| Pastille | Ce que c'est | Bouge… |
|---|---|---|
| **LFO 1, 2, 3, 4** | Quatre oscillateurs lents (§10) | des deux côtés (−1 à +1) |
| **ENV MOD** | Enveloppe de l'onglet ENVELOPPES (MOD) | de 0 à 1 à chaque note |
| **ENV FILTRE** | Enveloppe FILTRE | de 0 à 1 à chaque note |
| **ENV PITCH** | La chute de hauteur des sources du son | de 0 à 1, très rapide |
| **DESSIN 1, 2, 3, 4** | Quatre courbes en escalier que tu dessines (onglet DESSIN, §11) | des deux côtés (−1 à +1) |
| **ALEA** | Une valeur au hasard tirée à chaque nouvelle note | des deux côtés, fixe pendant la note |
| **MACRO 1 à 4** | Quatre potards à tourner à la main (onglet JEU) | de 0 à 1 |
| **VELOCITE** | La force avec laquelle tu appuies | de 0 à 1 |
| **NOTE** | La hauteur de la note jouée | do du milieu (note MIDI 60, C3 dans Ableton) = 0 ; ±3 octaves = ±1 |
| **MOLETTE** | Molette de modulation du clavier MIDI | de 0 à 1 |
| **AFTERTOUCH** | Pression sur la touche, si ton clavier la gère | de 0 à 1 |
| **SEQ** | La voie **MOD** du séquenceur | de 0 à 1 |

### Ce que fait « 100 % » selon la cible

Une source à pleine course (100 %) déplace la cible de :

| Cible | Effet à 100 % |
|---|---|
| POSITION A / B, WARP, NIVEAU, FM, RING, BRUIT, QUANTITE, DRIVE, VOYELLE, FORME, INTENSITE d'un LFO ou d'un dessin | toute la course du potard |
| COUPURE, COUPURE 2, COUPURE des modules 3 et 4 | ±5 octaves |
| RESO | ±4 sur l'échelle de résonance |
| DESACCORD | ±50 centièmes de demi-ton |
| VITESSE d'un LFO | ×8 (ou ÷8 si négatif) |
| PITCH HAUTEUR | ±12 demi-tons (3 % = ±0,36 demi-ton) |
| AMP VOLUME | ±100 % du volume (50 % = le volume oscille entre ½ et 1,5 fois) |

Un LFO à 50 % fait donc bouger la coupure de ±2,5 octaves autour du réglage du potard.

---

## 10. Les LFO en détail

Un LFO (oscillateur basse fréquence) est un mouvement qui se répète : monter, descendre, monter, descendre. Seul, il ne fait aucun bruit. Il faut le **brancher** sur un potard (§9) ou lui donner une **cible dans sa carte** pour qu'il serve.

MS1 en a **quatre**. Ils se règlent dans l'onglet **LFO** de la zone MODULATEURS : **une carte par LFO**, titrée LFO 1, LFO 2, LFO 3, LFO 4.

![Onglet LFO](docs/lfo.png)

### Une carte, de haut en bas

| Réglage | Rôle |
|---|---|
| **Menu de la forme** | Sinus, Triangle, Saw, Carré, Saw bas, Hasard pas, Hasard lisse |
| **Menu de synchro** | LIBRE, ou une durée musicale (4 MES, 2 MES, 1 MES, 1/2, 1/4, 1/8, 1/16, 1/32) |
| **Menu de zone** | **VIT x1** (de 0,05 à 20 cycles par seconde), **VIT x10** (jusqu'à 200) ou **VIT x50** (jusqu'à 1 000 : le LFO devient presque un son, il fait grogner le timbre). Ne sert qu'en LIBRE. |
| **Écran** | La forme choisie, sur deux cycles (quatre pour les formes « Hasard »). Un **point blanc** la parcourt à la vitesse réglée, et la courbe montre aussi la **hauteur réelle** (intensité). En haut à droite : la vitesse en Hz, ou la durée de synchro. |
| **VITESSE** | Vitesse en hertz. **Grisé et marqué SYNCHRO dès que la synchro n'est plus sur LIBRE.** |
| **INTENSITE** | La **force de tout le LFO** : 100 % = pleine force, 0 % = le LFO ne fait plus rien, quelles que soient ses cibles. Ce potard accepte lui-même un glissé : un dessin ou un autre LFO peut faire monter et descendre la force d'un LFO. |
| **MONTEE** (0 à 6 secondes) | À chaque note, **ce LFO** démarre à zéro et monte progressivement à pleine force. À zéro : pas de montée. |
| **DOSAGE** | Menu : **SANS DOSAGE**, **DOSE : MOLETTE**, **DOSE : VELOCITE** ou **DOSE : AFTERTOUCH**. Avec un dosage, la force du LFO suit la molette, la force de ton jeu ou la pression de la touche. Le curseur à côté règle de combien (0 % = le dosage ne change rien ; 100 % = sans molette, plus de LFO). |
| **3 CIBLES** | Trois lignes. Chacune a un **menu de cible** (la liste de 42 réglages) et un **curseur de quantité** de −100 % à +100 %. Le chiffre s'affiche sur le curseur. |

Le dessin est un **aperçu** : les formes « Hasard » y montrent des valeurs d'exemple, et le point ne suit pas une note en particulier (chaque note démarre son propre LFO).

**Réglage d'origine** : la 1re cible du LFO 1 est **OSC A POSITION à 20 %** (c'est l'ancien potard INTENSITE du bloc commun, repris tel quel pour que les anciens presets sonnent pareil). Tu veux un LFO 1 « neutre » ? Mets cette quantité à zéro. Les autres cibles sont vides au départ.

### Les formes

| Forme | Mouvement |
|---|---|
| **Sinus** | Va-et-vient doux. Part du milieu en montant. |
| **Triangle** | Va-et-vient régulier, en pointes. Part du bas en montant. |
| **Saw** | Monte doucement, retombe d'un coup. |
| **Saw bas** | Descend doucement, remonte d'un coup. |
| **Carré** | Saute entre haut et bas. Part en haut. |
| **Hasard pas** | Une nouvelle valeur au hasard à chaque cycle, tenue jusqu'au suivant (escalier). |
| **Hasard lisse** | Comme Hasard pas, mais la valeur glisse doucement vers la suivante. |

### LIBRE ou synchro

- **LIBRE** : la vitesse est celle du potard VITESSE (multipliée par la zone). **Chaque nouvelle note démarre son LFO à un endroit différent** du cycle : le son reste vivant, deux notes ne bougent jamais pareil.
- **Une durée musicale** (1/4, 1/8…) : un cycle dure exactement cette valeur, au **tempo** de ton morceau. Dans Ableton, c'est le tempo du projet. En application autonome, c'est le curseur **TEMPO** de l'onglet SEQ. **Chaque note repart au début du cycle** : le mouvement est le même à chaque note. VITESSE et zone sont alors sans effet.

Chaque note joue ses propres LFO : jouer un accord, c'est avoir autant de LFO que de notes.

### Moduler la vitesse ou la force d'un LFO

Les potards **VITESSE de LFO 1 et LFO 2** acceptent un glissé (§9). Exemple : LFO 2 lent sur la VITESSE de LFO 1, et le premier accélère puis ralentit en boucle. (La VITESSE de LFO 3 et 4 n'est pas modulable.) La modulation agit aussi en synchro.
Les **INTENSITE** des 4 LFO et des 4 dessins sont modulables, même par les cartes (cibles « LFO 1 INTENSITE », « DESSIN 2 INTENSITE », etc.).

### Recettes

**Wobble de basse (techno, indus)**
1. Onglet LFO, carte 1 : forme **Triangle**, synchro **1/8**.
2. Dans les 3 cibles : mets **FILTRE  CUTOFF** (la coupure du filtre 1) en cible 2 à +50 % ou plus. Mets la cible 1 (OSC A POSITION) à zéro si tu ne veux pas que le timbre bouge.
3. Monte un peu **RESO**. Le filtre « parle » au rythme du morceau.

**Pas de hasard calés sur le tempo**
1. Carte 4 : forme **Hasard pas**, synchro **1/16**.
2. Cible 1 : **FILTRE  CUTOFF** à +30 %. La coupure saute à une valeur différente à chaque double-croche.

**Respiration lente du timbre**
1. Carte 3 : forme **Sinus**, synchro **LIBRE**, **VITESSE** très bas (autour de 0,1 Hz).
2. Cible 1 : **OSC B  POSITION** (et monte NIVEAU de B).

**Grognement (modulation très rapide)**
1. Carte 2 : forme **Sinus**, zone **VIT x50**, **VITESSE** vers le haut.
2. Cible : **FILTRE  CUTOFF** ou **OSC A  POSITION**, quantité modeste. Le LFO devient presque un son : il salit et fait grogner le timbre.

**Mouvement qui s'installe**
1. Mets **MONTEE** à 2 secondes sur la carte voulue. Le LFO démarre à zéro puis prend de la force.

**Vibrato qui dépend de la molette**
1. Carte 2 : forme **Sinus**, synchro **LIBRE**, **VITESSE** vers 5 à 6 Hz.
2. Cible 1 : **PITCH HAUTEUR**, quantité autour de **3 %** (à 100 %, la hauteur bouge de ±12 demi-tons : on reste dans les petites valeurs).
3. Dosage : **DOSE : MOLETTE**, curseur à 100 % : pas de molette, pas de vibrato.

**Trémolo**
1. Même principe, avec la cible **AMP VOLUME** et une quantité de 20 à 40 %.

**Même mouvement à chaque note**
1. Choisis une synchro (1/4, 1/8…) au lieu de LIBRE : la phase de départ ne change plus d'une note à l'autre.

---

## 11. Les autres onglets de MODULATEURS

### ENVELOPPES
Trois enveloppes, chacune avec le dessin de sa courbe et quatre potards A D S R (attaque, décroissance, niveau tenu, relâchement) :
- **ENV VOLUME** : le volume dans le temps.
- **ENV FILTRE** : sert de source ENV FILTRE ; son dosage se fait avec **ENV** dans chaque module du SOUSTRACTIF (FILTRE 1, FILTRE 2, MODULE 3 et 4).
- **ENV MOD** : sert de source ENV MOD ; **QTE MOD** l'envoie sur POSITION de A. Chaque module du soustractif peut aussi la choisir.

![Onglet ENVELOPPES](docs/enveloppes.png)

**Sous ENV FILTRE et ENV MOD, une ligne « pilote : »** liste tout ce que l'enveloppe commande en ce moment (par exemple « FILTRE 1 coupure +60 % », « MODULE 3 coupure +30 % », ou une route). Si rien n'est branché, tu lis « rien pour l'instant ». Plus besoin de deviner quel filtre elle fait bouger.

### JEU
- **MACRO 1 à 4** : des potards libres. Glisse une pastille MACRO sur plusieurs potards, puis tourne la macro : tous bougent ensemble.
- **VEL VOL** : combien la vélocité change le volume. **VEL FILTRE** : combien elle ouvre le filtre.
- **NIV CLAVIER** : le niveau monte ou descend selon la note (±6 dB par octave).
- **BEND** : portée de la molette de hauteur, en demi-tons (1 à 24).

### ROUTES (les 12 branchements libres)
L'onglet affiche les **12 branchements libres**, en deux colonnes de six lignes. Le nom de l'onglet donne le compte : « ROUTES 5/12 ». Chaque ligne a :
- **SOURCE** : une des pastilles (menu).
- **CIBLE** : un réglage du moteur (menu de 42 cibles). On y trouve tous les potards qui acceptent le glissé, et aussi **PITCH HAUTEUR**, **AMP VOLUME**, **ENV DECAY VOLUME**, **ENV DECAY FILTRE**, **PITCH QTE ENV PITCH**, **FILTRE 2 RESO**, **FORME** du filtre 1 et des modules 3 et 4, et les **INTENSITE** des LFO et des dessins. Les noms sont rangés par module : la coupure du filtre 1 s'appelle **FILTRE  CUTOFF** et sa résonance **FILTRE  RESO**.
- **QUANTITE** : de −100 % à +100 %. Glisse le curseur, ou **clique sur le nombre et tape la valeur** (ex. 3 pour 3 %).
- **x** : supprime la ligne.

Les branchements faits par glissé apparaissent ici, et inversement. Quand tu choisis une source et une cible sur une ligne vide, la quantité se met toute seule à 50 % pour que ça s'entende.

![Onglet ROUTES](docs/routes.png)

### DESSIN (quatre courbes que tu dessines)
Ce sont **quatre LFO dont tu dessines toi-même la forme**. Leurs pastilles sont **DESSIN 1, 2, 3, 4**. En haut de l'onglet, des boutons **DESSIN 1 à 4** choisissent celui que tu édites.

![Onglet DESSIN](docs/dessin.png)

- **Cadre** : dessine à la souris. Chaque colonne est une marche ; le haut du cadre = +1, le milieu = 0, le bas = −1. Tire la souris pour tracer en continu. **Clic droit = remet la marche à zéro.**
- Les boutons **RAMPE, SINUS, ALEA, ESCALIER, PLAT** remplissent d'un coup la courbe de départ (ALEA tire de nouvelles valeurs à chaque clic). Retouche-la ensuite à la souris.
- **PAS** : nombre de marches utilisées, de 2 à 32.
- **LISSAGE** : 0 = escalier net, 1 = rampe continue entre les marches.
- **Menu de synchro** et **VITESSE** : comme pour les LFO (§10). VITESSE est grisé quand la synchro est active.
- **INTENSITE** : la force du dessin (modulable, comme pour les LFO).
- **DOSAGE** et **3 CIBLES** : comme sur la carte d'un LFO. Un dessin n'a pas de MONTEE ni de zone de vitesse.
- Le cadre indique la durée d'un cycle et celle d'un pas (« 1 CYCLE = 1.000 s (16 pas de 62.5 ms) »). Une ligne violette le parcourt (ralentie au-delà de 8 Hz pour rester lisible).
- Les dessins 2, 3 et 4 démarrent avec des courbes d'exemple (une vague, un escalier, une alternance) mais **n'ont aucune cible** au départ : tant que tu ne les branches pas, ils ne changent rien au son. Un dessin que rien n'utilise n'est pas calculé (pas de poids pour le processeur).

### SEQ (séquenceur)
- **PLAY** : lance le séquenceur. **REC** : enregistre ce que tu joues.
- **TEMPO** (curseur, 40 à 240) : utilisé en application autonome ; dans Ableton, le tempo du projet prend la main.
- **PAS** : durée d'un pas (1/8, 1/16, 1/32). **LONGUEUR** : 1 à 4 mesures. **DUREE NOTE** : longueur des notes.
- **MOTIF 1 à 8** : huit motifs au choix.
- Boutons de voie **NOTE, VELO, DUREE, PROBA, GLISSE, MOD** : choisissent ce que la grille du bas édite.
- **Grille** : la rangée du haut allume ou éteint chaque pas. En dessous, tire vers le haut ou le bas pour régler la valeur du pas dans la voie choisie. **M1 à M4** changent de mesure affichée.
- Voies : NOTE = hauteur, VELO = force, DUREE = longueur du pas, PROBA = chance (en %) que le pas joue, GLISSE = glissé vers le pas suivant, **MOD = valeur envoyée à la source SEQ** (0 à 100 %), que tu peux brancher sur n'importe quel potard.
- **ALEA** remplit la voie au hasard. **VIDER** l'efface. `<` `>` décalent tout. **COPIE / COLLE** recopient un motif.

![Séquenceur et clavier](docs/sequenceur.png)

---

## 12. Effets et sortie

### EFFETS (panneau du bas, à droite)

Six onglets :

| Onglet | Réglages |
|---|---|
| **DISTO** | La distorsion par voix (§8). |
| **RACK** | **4 emplacements d'effets en série**, placés après l'égaliseur final et avant le compresseur. Les boutons **1 à 4** choisissent l'emplacement. Pour chacun : un menu de type, un bouton **ACTIF**, **MIX** et quatre potards **A à D** dont le **nom et la valeur affichée changent avec le type** (ex. « BITS », « FREQ »). |
| **CHORUS** | MIX, VITESSE, PROFOND., DELAI, FEEDBACK |
| **DELAY** | MIX, TEMPS, FEEDBACK, AIGU, GRAVE ; menu de synchro (LIBRE, 1/4, 1/8, 1/8 PT, 1/16, 1/16 T, 1/2) ; mode STEREO ou PING-PONG |
| **REVERB** | MIX, TAILLE, AMORTI, PRE-DELAY, AIGU, GRAVE |
| **PHASER** | MIX, VITESSE, PROFOND., FEEDBACK, CENTRE |

Les effets du **RACK** (20 au choix) : BITCRUSH, RING MOD, DECALEUR FREQ, RESONATEUR, FORMANTS, GATE RYTHMIQUE, STUTTER, SHIMMER, BANDE MAGNETIQUE, LO-FI, ROTARY, PAN / TREMOLO, WAVESHAPER, AUTO-WAH, LIMITEUR, COMPRESSEUR, GLUE, MAXIMIZER, EXCITER, IMAGER.

### MASTER (la sortie)

Trois onglets :

| Onglet | Réglages |
|---|---|
| **COMPRESSEUR** | SEUIL, RATIO, ATTAQUE, RELEASE, MAKEUP, MIX (0 = compresseur absent). |
| **LIMITEUR LARGEUR** | **PLAFOND** : niveau maximum de sortie. **RELEASE** : vitesse de remontée du limiteur. **ANTI-ECR.** : coupe doucement les pointes avant le limiteur (0 = inactif). **LARGEUR** : largeur stéréo (100 % = normal). |
| **EQ FINAL** | Un égaliseur à **8 bandes avec sa courbe**. Clic sur un point : le choisir. Glisser : changer sa fréquence et son gain. **Double-clic** : allumer ou éteindre la bande. **Molette** : changer la largeur (Q). Les boutons 1 à 8 choisissent une bande, avec ses réglages **FREQ, GAIN, Q**, son **type** (COUPE-BAS, SHELF GRAVE, CLOCHE, SHELF AIGU, COUPE-HAUT) et **ACTIF**. **SORTIE EQ** : gain de sortie de l'égaliseur (±12 dB). |

---

## 13. Limites actuelles de cette interface

Pour ne pas te faire chercher ce qui n'est pas encore là :

- **Hauteur et volume** : pas de glissé possible dessus, on les branche par l'onglet **ROUTES** ou par une carte.
- **Courbe de la modulation** : le moteur sait faire des courbes (douce, en escalier…) mais ni le clic droit ni l'onglet ROUTES ne les proposent.
- **VITESSE de LFO 3 et 4** : non modulable.
- **12 branchements libres au maximum** (plus les 3 cibles de chaque carte).
- Les effets du **RACK** et l'**égaliseur final** à 8 bandes sont nouveaux dans l'écran : ils sont réglables, mais tout n'a pas encore été écouté en profondeur. C'est à toi de juger à l'oreille.
