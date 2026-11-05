# Véhicule Suiveur Autonome — Model-Based Design

Conception, implémentation et validation d'un système **Leader-Follower** (platooning) avec
**MATLAB/Simulink**, **Stateflow** et **Embedded Coder**, du modèle théorique jusqu'à
l'exécution sur **Arduino Mega 2560** (MIL / SIL / PIL).

> Projet de Fin d'Études — 4ᵉ année Ingénierie, Systèmes Embarqués et Intelligence Artificielle
> **ENSA Fès** — Année universitaire 2024-2025

| Auteur | Encadrant |
| --- | --- |
| EL OUALI Mohamed | M. MANSOURI Anass |

**Mots-clés :** Model-Based Design · Simulink/Stateflow · Modèle Bicycle · Convoiement autonome ·
MIL/SIL/PIL · Arduino Mega 2560

---

## Table des matières

- [Aperçu](#aperçu)
- [Fonctionnalités](#fonctionnalités)
- [Architecture Model-Based Design](#architecture-model-based-design)
- [Modélisation et commande](#modélisation-et-commande)
- [Gestion des modes (Stateflow)](#gestion-des-modes-stateflow)
- [Scénarios de validation](#scénarios-de-validation)
- [Résultats MIL / SIL / PIL](#résultats-mil--sil--pil)
- [Structure du dépôt](#structure-du-dépôt)
- [Prérequis](#prérequis)
- [Démarrage rapide](#démarrage-rapide)
- [Génération de code et cible Arduino](#génération-de-code-et-cible-arduino)
- [Rapport technique](#rapport-technique)
- [Limites et perspectives](#limites-et-perspectives)
- [Références](#références)

---

## Aperçu

Le système organise deux véhicules en convoi : un **leader** (L) suit une trajectoire de
référence, tandis qu'un **follower** (F) doit simultanément :

- maintenir une **distance longitudinale de sécurité** vis-à-vis du leader ;
- rester **aligné latéralement** sur sa trajectoire (erreur transversale et erreur de cap) ;
- basculer automatiquement dans un **mode sûr (Emergency)** en cas d'anomalie.

Le projet applique le flux **Model-Based Design** complet : spécification SysML, modèle
Simulink de référence (MIL), génération de code embarqué, validation logicielle (SIL) puis
validation sur processeur réel (PIL) sur une carte Arduino Mega 2560.

<p align="center">
  <img src="SYSML/FollowerVehicleSystem/FollowerVehicleSystem_BDD.PNG" alt="Block Definition Diagram" width="720">
</p>

---

## Fonctionnalités

- Modèle cinématique **Bicycle** pour les deux véhicules (leader et follower).
- Buffer FIFO de mémorisation de trajectoire + **projection orthogonale** pour le calcul de
  l'erreur latérale.
- Loi de distance **CTG** (*Constant Time Gap*) : `D_target = D_ref + h · vL`.
- **Contrôleur longitudinal PID** et **contrôleur latéral proportionnel** avec anticipation.
- **Machine à états hiérarchique Stateflow** : `INIT → STANDBY → NOMINAL → EMERGENCY`.
- **Injection de défauts** : bruit de mesure, gel du capteur de lacet (*stuck-at*).
- **Dashboard 2D temps réel** (trajectoire XY, distance curviligne, lacet) et **simulation 3D**
  (Automated Driving Toolbox).
- Chaîne de validation **MIL / SIL / PIL** avec code C généré pour Arduino Mega 2560.
- Modélisation **SysML** complète (exigences, BDD, IBD, machine à états, cas d'utilisation).

---

## Architecture Model-Based Design

```
Spécification SysML
        │
        ▼
   Modèle Simulink  ──────────────►  MIL  (Model-In-the-Loop)
        │
        ▼
 Génération de code C (Embedded Coder)
        │
        ├──────────────────────────►  SIL  (Software-In-the-Loop, hôte PC)
        │
        └──────────────────────────►  PIL  (Processor-In-the-Loop, Arduino Mega 2560)
```

Le **Plant** (véhicules) et le **Contrôleur** sont séparés, ce qui permet de remplacer
indifféremment le modèle de contrôle par le code généré (SIL/PIL) sans modifier
l'environnement de simulation.

<p align="center">
  <img src="SYSML/FollowerVehicleSystem/FollowerVehiculeSystem_IBD.PNG" alt="Internal Block Diagram" width="720">
</p>

---

## Modélisation et commande

### Modèle Bicycle cinématique

Le véhicule est réduit à deux roues équivalentes (avant/arrière). Les équations d'état dans le
repère inertiel sont :

```
dx/dt = v · cos(θ)
dy/dt = v · sin(θ)
dθ/dt = (v / L) · tan(ψ)
```

avec `(x, y)` la position du centre du véhicule, `θ` le cap (lacet), `v` la vitesse
longitudinale, `ψ` l'angle de braquage des roues avant et `L` l'empattement.

Hypothèses : non-glissement latéral, dynamique de pneu linéaire, centre de gravité au sol.
Le modèle est **discrétisé** (Euler explicite) avec un pas `Ts = 0.01 s`.

### Calcul des erreurs (`compute_errors`)

- **Buffer FIFO** (`trajBuffer`, 600 points) : mémorise la trajectoire passée du leader.
- **Erreur latérale** `eY` : projection orthogonale du follower sur le segment de trajectoire
  le plus proche, puis composante dans le repère local du follower.
- **Erreur de cap avec anticipation** :

```
eθ = atan2(sin(θ_target − θ_F), cos(θ_target − θ_F)) − Ky · eY
```

avec `Ky = 0.5`, afin d'amortir les oscillations autour de la trajectoire.

### Lois de contrôle

| Boucle | Type | Commande | Gains |
| --- | --- | --- | --- |
| Longitudinale | PID | Vitesse du follower pour annuler `eD = D_mesure − D_target` | `Kp = 20`, `Ki = 0.01`, `Kd = 0.5` |
| Latérale | Proportionnelle | Angle de braquage `ψ_F = Kp · eθ` | `Kp = 6` |

Paramètres de consigne : `D_ref = 5 m`, horizon temporel `h = 0.2 s`, tolérance distance
`± 0.5 m`.

---

## Gestion des modes (Stateflow)

<p align="center">
  <img src="SYSML/FollowerVehicleSystem/FollowerVehiculeSystem_SM.PNG" alt="State Machine Diagram" width="720">
</p>

| Mode | ID | Condition d'entrée | Action |
| --- | --- | --- | --- |
| `INIT` | 0 | Démarrage | Initialisation (`vF = 0`, `ψF = 0`) |
| `STANDBY` | 1 | Init terminée, leader à l'arrêt | Attente du signal `start` (`vF = 0`) |
| `NOMINAL` | 2 | Leader en mouvement et conditions OK | Activation des contrôleurs |
| `EMERGENCY` | 3 | Violation d'un critère de sécurité | Arrêt sûr (`vF = 0`, `ψF = 0`) |

**Déclenchement de l'EMERGENCY** (logique OU) :

- `D_mesure > 1.5 · D_ref` (perte de contact avec le leader) ;
- dérive de cap > 1.5 × cap de référence ;
- `|eY| > 2.5 m` (risque de sortie de voie).

Une transition `reset == 1` ramène le système en `INIT` depuis n'importe quel état.

---

## Scénarios de validation

| # | Scénario | Commande | Comportement observé |
| --- | --- | --- | --- |
| 1 | Suivi nominal | — | Le follower épouse la trajectoire ; écart de distance résiduel 0.2–0.3 m (< 0.5 m) |
| 2 | Changement de consigne de distance | `enable_change_consigne` | Correction rapide, légère oscillation transitoire |
| 3 | Bruit de mesure | `enable_perturbation` | Divergence sous bruit sévère → passage en `EMERGENCY` |
| 4 | Gel du capteur de lacet (`stuck-at` à t = 5 s) | `break_yaw_sensor` | Dérive de cap puis basculement en `EMERGENCY` |

---

## Résultats MIL / SIL / PIL

| Phase | Environnement | Écart commande longitudinale | Écart commande latérale | Verdict |
| --- | --- | --- | --- | --- |
| **MIL** | Modèle Simulink vs code généré | Nul | Nul | Validé |
| **SIL** | Code généré exécuté sur PC | ≈ ±5 × 10⁻⁵ | ≈ 0.1 – 0.2 | Validé |
| **PIL** | Code généré sur Arduino Mega 2560 | ≈ ±5 × 10⁻⁵ | ≈ 0.1 – 0.2 | Validé |

Les écarts observés sont attribués aux arrondis numériques et à la représentation `single`
(`real32_T`) utilisée pour la cible embarquée. Ils restent dans les tolérances fonctionnelles
et confirment la fidélité du générateur de code.

---

## Structure du dépôt

```
Leader_Follower_Model_Simulink/
├── Main/
│   └── Following_Leading_Vehicule.slx        # Modèle principal (dashboard 2D/3D)
├── MIL/
│   └── MIL_Following_Leading_Vehicule.slx    # Banc de validation MIL
├── SIL/
│   ├── SIL_Following_Leading_Vehicule.slx    # Banc de validation SIL
│   ├── SIL_Viz_Following_Leading_Vehicule.slx
│   └── Controller_ert_rtw/                   # Code C généré pour la cible
├── PIL/
│   ├── PIL_Following_Leading_Vehicule.slx    # Banc de validation PIL
│   ├── PIL_Viz_Following_Leading_Vehicule.slx
│   ├── PIL.slx
│   └── Controller_ert_rtw/                   # Code C généré + interface PIL
├── Controller_ert_rtw/                       # Dernière génération de code (ERT/AVR)
├── SYSML/
│   └── FollowerVehicleSystem/                # Modèle SysML (Papyrus) + diagrammes PNG
├── older versions/                           # Versions intermédiaires des modèles
├── rapport_vehicule_suiveur_MBD.pdf          # Rapport technique complet (27 pages)
└── .gitignore
```

> Les dossiers `slprj/`, les objets compilés (`*.o`, `*.obj`, `*.exe`, `*.elf`, `*.mex*`), les
> binaires (`*.hex`, `*.eep`) et les fichiers de cache (`*.slxc`, `*.autosave`) sont exclus du
> dépôt : ils sont régénérables à partir des modèles.

---

## Prérequis

- **MATLAB/Simulink R2024a** (ou version compatible)
- **Stateflow**
- **Simulink Coder** + **Embedded Coder**
- **MATLAB Support Package for Arduino Hardware**
- **Automated Driving Toolbox** (visualisation 3D)
- **Arduino Mega 2560** + câble USB (pour la phase PIL)
- **Papyrus / Eclipse** (optionnel, pour ouvrir le modèle SysML)

---

## Démarrage rapide

1. Ouvrir MATLAB et se placer dans le dossier du projet.
2. Ajouter les dossiers au path :
   ```matlab
   addpath(genpath(pwd));
   ```
3. **Simulation nominale** : ouvrir `Main/Following_Leading_Vehicule.slx` et lancer
   `Simulation > Run`. Le dashboard 2D et la scène 3D s'affichent.
4. **Validation MIL** : ouvrir `MIL/MIL_Following_Leading_Vehicule.slx` et comparer les
   commandes du modèle à celles du code généré.
5. **Validation SIL** : ouvrir `SIL/SIL_Following_Leading_Vehicule.slx` et exécuter la
   simulation (le code généré tourne sur l'hôte).
6. **Validation PIL** : connecter l'Arduino Mega 2560, ouvrir
   `PIL/PIL_Following_Leading_Vehicule.slx`, configurer le port COM puis lancer la simulation
   (le code s'exécute sur la carte).

Les scénarios de défaut se pilotent depuis le **Scenario Manager** via les signaux
`enable_change_consigne`, `enable_perturbation` et `break_yaw_sensor`.

---

## Génération de code et cible Arduino

Le code C est généré depuis le modèle `Controller` avec :

- **Target** : `ert.tlc` (Embedded Coder) ;
- **Hardware** : `Atmel → AVR` (Arduino Mega 2560) ;
- **Types** : `single` / `real32_T` pour la cible embarquée.

Les sources générées sont disponibles dans `Controller_ert_rtw/` (`Controller.c`,
`Controller.h`, `Controller_data.c`, `ert_main.c`, etc.) et dans les dossiers
`SIL/Controller_ert_rtw` et `PIL/Controller_ert_rtw`.

---

## Rapport technique

Le rapport complet (`rapport_vehicule_suiveur_MBD.pdf`) détaille :

- le contexte et le cahier des charges (exigences fonctionnelles, performance, sûreté) ;
- la conception SysML (exigences, BDD, IBD, machine à états) ;
- l'architecture et la réalisation (modèle Bicycle, contrôleur, Stateflow) ;
- les résultats des scénarios et la comparaison MIL/SIL/PIL ;
- la visualisation 2D/3D et l'extension HIL envisagée (IMU MPU6050).

---

## Limites et perspectives

- **Robustesse au bruit** : le système diverge sous un bruit de mesure sévère et bascule en
  `EMERGENCY`. Un filtrage (Kalman, passe-bas) ou une commande robuste (MPC, modes glissants)
  améliorerait la tolérance.
- **Détection de défaut** : le gel du capteur de lacet n'est détecté qu'indirectement via les
  critères d'urgence. Une surveillance explicite (redondance, modèle de référence) serait
  bénéfique.
- **Extension HIL** : remplacer le leader simulé par un véhicule miniature instrumenté d'une
  **IMU MPU6050** pour injecter des trajectoires réelles.
- **Convoi multi-véhicules** : intégrer des communications **V2V** pour un platooning à N
  véhicules.
- **Commande avancée** : remplacer les PID par des régulateurs MPC ou par modes glissants.

---

## Références

- Rajamani, R. (2012). *Vehicle Dynamics and Control* (2nd ed.). Springer.
- Paden, B. et al. (2016). *A Survey of Motion Planning and Control Techniques for Self-Driving
  Urban Vehicles*. IEEE Transactions on Intelligent Vehicles.
- Ploeg, J., Serrarens, A. F. A., & Heijenk, G. J. (2011). *Connect & Drive: Design and
  Evaluation of Cooperative Adaptive Cruise Control*. Journal of Modern Transportation.
- Coulter, R. C. (1992). *Implementation of the Pure Pursuit Path Tracking Algorithm*. CMU.
- Pacejka, H. B. (2012). *Tire and Vehicle Dynamics* (3rd ed.). Butterworth-Heinemann.
- MathWorks. *Simulink, Stateflow, Embedded Coder and Simulink Coder documentation* (2024).

---

*Projet académique — ENSA Fès, 2024-2025.*
