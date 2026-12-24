# MS1

**Synthétiseur à tables d'onde, gratuit.** Plugin **VST3** pour Ableton Live et **application autonome**, pour Windows 64 bits. Par **ANKS Labs**.

[![Télécharger la dernière version](https://img.shields.io/badge/T%C3%A9l%C3%A9charger-derni%C3%A8re%20version-2ea44f?style=for-the-badge)](../../releases)

[Mode d'emploi](MODE_D_EMPLOI.md) · [Installer](#installer-en-3-étapes) · [Premiers pas](#premiers-pas-en-2-minutes) · [Ce qu'il y a dedans](#ce-quil-y-a-dedans) · [Historique](#historique-des-versions)

![MS1 : la page principale](docs/interface.png)

## Ce que c'est

MS1 est un synthétiseur à tables d'onde pensé pour l'électro, la techno et l'industriel : basses, textures, nappes, sons robotiques ou malsains.

- **Tout tient sur une seule page** : oscillateurs et sources du son en haut, la chaîne de filtres et d'égaliseurs au milieu, les modulateurs, les effets et la sortie en bas.
- **On module en glissant** : tu prends une source (un LFO, une enveloppe, un dessin, une macro…) et tu la déposes sur un potard. Le potard se met à bouger tout seul. Chaque LFO et chaque dessin a aussi sa propre carte avec trois cibles déjà prêtes.
- **51 presets d'usine** pour démarrer, un séquenceur intégré et un clavier à l'écran.
- **Gratuit**, sans banque de sons à acheter. Dans Ableton, il apparaît sous *Plug-ins > VST3 > ANKS Labs*.

## Installer en 3 étapes

Clique sur **Télécharger** en haut de cette page : tu arrives sur la page des versions (*Releases*). Prends la plus récente (celle qui porte le plus grand numéro) et, dans ses *Assets*, télécharge :

- **`MS1-Standalone-vX.Y.Z.exe`** : l'application autonome. Tu la lances, rien à installer.
- **`MS1-vX.Y.Z-Windows.zip`** : le plugin VST3 pour Ableton, avec un `LISEZ-MOI` et le mode d'emploi dedans.

(Remplace `X.Y.Z` par le numéro de la version, par exemple `0.5.0`.)

**Application autonome**
1. Lance `MS1-Standalone-vX.Y.Z.exe` (ou, dans le ZIP, `MS1-Standalone.exe`).
2. Au premier lancement : menu *Options > Audio/MIDI*, choisis ta sortie audio.
3. Ouvre l'onglet **SEQ** puis clique sur **PLAY** : le séquenceur joue, tu entends le preset. Le clavier à l'écran est déjà affiché.

**Plugin dans Ableton**
1. Télécharge le ZIP de la dernière release, clic droit, *Extraire tout*.
2. Copie le dossier `MS1.vst3` dans `C:\Program Files\Common Files\VST3`.
3. Dans Ableton : *Préférences > Plug-ins > Rescan*. MS1 est dans *Plug-ins > VST3 > ANKS Labs*.

## Premiers pas en 2 minutes

1. **Choisis un preset** : clique sur son nom en haut (menu rangé par catégories) ou utilise les flèches `<` `>`.
2. **Joue une note longue** (clavier MIDI, bouton CLAVIER pour le clavier à l'écran, ou séquenceur) et tourne **POSITION** sur l'oscillateur A : le timbre se déplace dans la table.
3. **Fais bouger un potard tout seul** : dans la zone MODULATEURS, glisse la pastille **LFO 1** sur **COUPURE**. Le potard reçoit un arc blanc : il est modulé. Clic droit dessus pour régler la quantité ou retirer le branchement. (Autre façon : onglet **LFO**, dans la carte du LFO 1, choisis une cible.)
4. **Pour aller plus loin**, lis le [mode d'emploi](MODE_D_EMPLOI.md) : il suit l'écran de haut en bas et explique les LFO et la modulation pas à pas.

## Ce qu'il y a dedans

| Zone | Contenu |
|---|---|
| **Oscillateurs** | Deux oscillateurs (A et B). Chaque table est une suite de 32 formes d'onde qui se fondent l'une dans l'autre. 41 tables en 11 familles (BASIQUE, SPECTRE, ORGUE, VOCAL, PEIGNE, FM, PLIS, SYNC, DIGITAL, RESO, INDUS), 16 tables dérivées d'AKWF, et 2 emplacements pour **tes propres fichiers**. 9 déformations (WARP). |
| **Sources du son** | Deux panneaux à côté des oscillateurs : bruit (5 sortes), sub, corde, résonance ; puis FM (B module A), ring, AM, chute de hauteur au début de la note et phase de départ. |
| **Soustractif : filtres et égaliseurs** | **Quatre modules que tu peux ranger dans l'ordre que tu veux** (flèches `<` `>`) : FILTRE 1 (15 types), FILTRE 2 (en série ou en parallèle, formants), MODULE 3 et MODULE 4 (égaliseur 3 bandes, coupe-bande, passe-haut et passe-bas 12/24, MS-20, SEM, OTA, notch aigu). Une courbe montre la réponse de toute la chaîne. Chaque module choisit quelle enveloppe le pilote (ENV FILTRE ou ENV MOD). |
| **Unison / voix / timbre / vie** | Jusqu'à 7 voix empilées, 8 façons de les répartir, mono et glissé, timbre qui évolue pendant la note, et **VIE** : le petit hasard qui rend chaque note un peu différente (de 0 à 200 %). |
| **Modulation** | 21 pastilles : 4 LFO, **4 dessins**, 3 enveloppes, 4 macros, vélocité, note, molette, aftertouch, hasard, séquenceur. Chaque LFO et chaque dessin a **sa carte** (intensité, montée, dosage, 3 cibles). Plus 12 branchements libres dans l'onglet **ROUTES**. |
| **Séquenceur** | 8 motifs de 1 à 4 mesures. Par pas : note, vélocité, durée, probabilité, glissé, et une voie de modulation. Enregistrement de ce que tu joues. |
| **Effets** | Distorsion par voix (7 types), **rack de 4 emplacements** (21 effets au choix), chorus, delay (synchro au tempo, ping-pong), reverb, phaser. |
| **Sortie (master)** | Compresseur complet, limiteur (plafond, release), anti-écrêtage doux, largeur stéréo, **égaliseur final à 8 bandes avec courbe** que tu tires à la souris. |
| **Presets** | 51 presets d'usine : un « Init » vierge et 50 sons en 11 catégories (basses, leads, pads, techno, indus, plucks, arpèges, textures, drones, vocal, FX). |
| **Confort** | Trois tailles de fenêtre (P, M, G) et trois niveaux de qualité (ECO, NORMAL, HAUTE) pour ménager le processeur. |

### La modulation en images

**Les quatre LFO** : chacun a sa carte avec sa forme, sa vitesse (libre ou calée sur le tempo), une zone de vitesse (x1, x10, x50 pour aller jusqu'aux sons), son intensité, sa montée, un dosage (molette, vélocité ou aftertouch) et **trois cibles** à choisir. Le petit écran montre la courbe, à la vitesse et à la hauteur réglées.

![Onglet LFO](docs/lfo.png)

**Quatre dessins** : tu dessines toi-même une courbe, jusqu'à quatre fois. Chaque dessin a sa vitesse, son lissage, son nombre de marches, son intensité et ses trois cibles.

![Onglet DESSIN](docs/dessin.png)

**Les enveloppes** : sous chaque enveloppe, une ligne dit ce qu'elle pilote (quel filtre, quel module, quelle route).

![Onglet ENVELOPPES](docs/enveloppes.png)

**Les 12 branchements libres d'un coup** : source, cible, quantité. L'onglet ROUTES affiche le compte (« ROUTES 5/12 »).

![Onglet ROUTES](docs/routes.png)

### Le séquenceur et le clavier

![Séquenceur et clavier](docs/sequenceur.png)

### Charger tes propres tables

Dans le menu des tables, **MES FICHIERS** te laisse charger un fichier audio (.wav, .aif ou .flac) comme table d'onde, ou le glisser directement sur un oscillateur depuis ton explorateur. Le cas courant : des formes d'onde de 2048 échantillons mises bout à bout (le format des tables de Serum). Les détails sont dans le [mode d'emploi](MODE_D_EMPLOI.md).

## À savoir

- Pour l'instant : **Windows 64 bits** uniquement (VST3 et application autonome). Pas de version Mac ni de format AU.
- MS1 est la version à **deux oscillateurs**. Sa suite, à trois oscillateurs, s'appelle **MS2**.
- Les numéros **0.x** veulent dire « en recherche » : MS1 évolue encore et se juge à l'oreille. Un numéro **1.x** viendra quand la version sera déclarée stable.

## Historique des versions

| Version | Ce qui change |
|---|---|
| **0.5.0** | **Gros chantier sur le son et l'écran.** Chaîne de 4 modules filtres/égaliseurs rangeables dans l'ordre voulu, 3 nouveaux filtres (MS-20, SEM, OTA) et 10 types de module ; LFO refaits (cartes avec 3 cibles, dosage, zone de vitesse, montée par LFO) ; 4 dessins au lieu d'un ; enveloppes qui disent ce qu'elles pilotent ; rack de 4 effets (20 effets au choix) et distorsion à 7 types ; master complet (compresseur, limiteur, anti-écrêtage, égaliseur final à 8 bandes) ; réglage **VIE**. Les anciens presets sonnent comme avant. |
| **0.4.1** | Onglet **DESSIN** (dessine toi-même la courbe d'un LFO) et **MES FICHIERS** (tes propres tables d'onde). |
| **0.4.0** | Modulation plus claire : onglet **LFO** retravaillé, onglet **ROUTES** (les 12 branchements en liste), mode d'emploi complet. |
| **0.3.0** | Environ 40 % de processeur en moins pour le même son (jusqu'à la moitié dans les cas lourds), démarrage 4 fois plus rapide. |

## Crédits

- Réalisé par **ANKS Labs**, distribué librement et gratuitement.
- Construit avec [JUCE](https://juce.com).
- Les 16 tables « AKWF » sont dérivées des *Adventure Kid Waveforms* (licence CC0).

## Attribution / Paternité

**Aniki Shad / ANKS Labs — MS1.** Si vous réutilisez les contributions originales d'ANKS Labs lorsque la licence le permet, merci de citer leur auteur et [le projet source](https://github.com/olivershadd-star/MS1). Respectez les licences et crédits des tiers. Cette mention ne change pas la licence du dépôt.

If you reuse original ANKS Labs contributions where permitted, please credit **Aniki Shad / ANKS Labs** and link to the original project. Preserve third-party notices and applicable licences. This notice does not grant additional rights or change the project's licence.
