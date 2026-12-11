# MS1

**Synthétiseur à tables d'onde, gratuit.** Plugin **VST3** pour Ableton Live et **application autonome**, pour Windows 64 bits. Par **ANKS Labs**.

[![Télécharger la dernière version](https://img.shields.io/badge/T%C3%A9l%C3%A9charger-derni%C3%A8re%20version-2ea44f?style=for-the-badge)](../../releases)

[Mode d'emploi](MODE_D_EMPLOI.md) · [Installer](#installer-en-3-étapes) · [Premiers pas](#premiers-pas-en-2-minutes) · [Ce qu'il y a dedans](#ce-quil-y-a-dedans) · [Historique](#historique-des-versions)

![MS1 : la page principale](docs/interface.png)

## Ce que c'est

MS1 est un synthétiseur à tables d'onde pensé pour l'électro, la techno et l'industriel : basses, textures, nappes, sons robotiques ou malsains.

- **Tout tient sur une seule page** : deux oscillateurs, mixeur, filtres, unison, distorsion et effets en haut ; la zone de modulation en bas.
- **On module en glissant** : tu prends une source (un LFO, une enveloppe, une macro…) et tu la déposes sur un potard. Le potard se met à bouger tout seul.
- **51 presets d'usine** pour démarrer, un séquenceur intégré et un clavier à l'écran.
- **Gratuit**, sans banque de sons à acheter. Dans Ableton, il apparaît sous *Plug-ins > VST3 > ANKS Labs*.

## Installer en 3 étapes

Clique sur **Télécharger** en haut de cette page pour accéder à l’historique des releases. Dans les *Assets* de la dernière version publiée (v1.2.0 au 11 décembre 2026), télécharge **`MS1-v1.2.0-Windows.zip`**. Ce ZIP est l’archive actuellement distribuée ; consulte son `LISEZ-MOI` pour son contenu exact. Les versions antérieures restent accessibles sur cette même page.

**Download:** Open the Releases page and download the Windows ZIP attached to the newest published version. Check the included README for installation details.

**Application autonome**
1. Extrais le ZIP téléchargé et lance l’exécutable autonome fourni, s’il est présent.
2. Au premier lancement : menu *Options > Audio/MIDI*, choisis ta sortie audio.
3. Ouvre l'onglet **SEQ** puis clique sur **PLAY** : le séquenceur joue, tu entends le preset. Le clavier à l'écran est déjà affiché.

**Plugin dans Ableton**
1. Télécharge le ZIP de la dernière release, clic droit, *Extraire tout*.
2. Copie le dossier `MS1.vst3` dans `C:\Program Files\Common Files\VST3`.
3. Dans Ableton : *Préférences > Plug-ins > Rescan*. MS1 est dans *Plug-ins > VST3 > ANKS Labs*.

## Premiers pas en 2 minutes

1. **Choisis un preset** : clique sur son nom en haut (menu rangé par catégories) ou utilise les flèches `<` `>`.
2. **Joue une note longue** (clavier MIDI, bouton CLAVIER pour le clavier à l'écran, ou séquenceur) et tourne **POSITION** sur l'oscillateur A : le timbre se déplace dans la table.
3. **Fais bouger un potard tout seul** : dans la zone MODULATEURS, glisse la pastille **LFO 1** sur **COUPURE**. Le potard reçoit un arc blanc : il est modulé. Clic droit dessus pour régler la quantité ou retirer le branchement.
4. **Pour aller plus loin**, lis le [mode d'emploi](MODE_D_EMPLOI.md) : il suit l'écran de haut en bas et explique les LFO et la modulation pas à pas.

## Ce qu'il y a dedans

| Zone | Contenu |
|---|---|
| **Oscillateurs** | Deux oscillateurs (A et B). Chaque table est une suite de 32 formes d'onde qui se fondent l'une dans l'autre. 41 tables en 11 familles (BASIQUE, SPECTRE, ORGUE, VOCAL, PEIGNE, FM, PLIS, SYNC, DIGITAL, RESO, INDUS), 16 tables dérivées d'AKWF, et 2 emplacements pour **tes propres fichiers**. 9 déformations (WARP). |
| **Mixeur** | FM (B module A), ring, AM, bruit (5 sortes), sub, chute de hauteur au début de la note. |
| **Filtres** | Filtre 1 : 12 types (passe-bas, passe-haut, passe-bande, notch, peigne, échelle, diode, versions « sales », cascade). Filtre 2 : passe-bas, passe-haut, passe-bande, notch ou **formants** (voyelles), en série ou en parallèle. |
| **Unison / voix** | Jusqu'à 7 voix empilées, 8 façons de les répartir (linéaire, octaves, quintes, accords…), mono et glissé. |
| **Insert / timbre** | 5 distorsions (soft, hard, fold, crush, asym) et un timbre qui évolue pendant la note. |
| **Modulation** | 18 sources : 4 LFO, une courbe **dessinée à la souris**, 3 enveloppes, 4 macros, vélocité, note, molette, aftertouch, hasard, séquenceur. 12 branchements au total, visibles en liste dans l'onglet **ROUTES**. |
| **Séquenceur** | 8 motifs de 1 à 4 mesures. Par pas : note, vélocité, durée, probabilité, glissé, et une voie de modulation. Enregistrement de ce que tu joues. |
| **Effets et sortie** | Chorus, delay (synchro au tempo, ping-pong), reverb, phaser. Compresseur, largeur stéréo, égaliseur de sortie, limiteur. |
| **Presets** | 51 presets d'usine : un « Init » vierge et 50 sons en 11 catégories (basses, leads, pads, techno, indus, plucks, arpèges, textures, drones, vocal, FX). |
| **Confort** | Trois tailles de fenêtre (P, M, G) et trois niveaux de qualité (ECO, NORMAL, HAUTE) pour ménager le processeur. |

### La modulation en images

**Les quatre LFO** : chacun a sa forme, sa vitesse (libre ou calée sur le tempo) et un petit écran qui montre la courbe avec un point qui la parcourt à la bonne vitesse.

![Onglet LFO](docs/lfo.png)

**Les 12 branchements d'un coup** : source, cible, quantité. L'onglet ROUTES affiche le compte (« ROUTES 5/12 »).

![Onglet ROUTES](docs/routes.png)

### Le séquenceur et le clavier

![Séquenceur et clavier](docs/sequenceur.png)

### Charger tes propres tables

Dans le menu des tables, **MES FICHIERS** te laisse charger un fichier audio (.wav, .aif ou .flac) comme table d'onde, ou le glisser directement sur un oscillateur depuis ton explorateur. Le cas courant : des formes d'onde de 2048 échantillons mises bout à bout (le format des tables de Serum). Les détails sont dans le [mode d'emploi](MODE_D_EMPLOI.md).

## À savoir

- Pour l'instant : **Windows 64 bits** uniquement (VST3 et application autonome). Pas de version Mac ni de format AU.
- MS1 est la version à **deux oscillateurs**. Sa suite, à trois oscillateurs, s'appelle **MS2**.

## Historique des versions

| Version | Ce qui change |
|---|---|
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
