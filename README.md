
#  Smart Home for Elderly

##  Présentation du projet

Smart Home for Elderly est un projet IoT de maison intelligente conçu pour améliorer la sécurité, le confort et l'autonomie des personnes âgées vivant seules.

Le système utilise trois capteurs connectés à un microcontrôleur ESP32 pour surveiller l'environnement, détecter les mouvements et identifier les chutes potentielles.

##  Objectifs du projet

- Détecter les chutes potentielles des personnes âgées.
- Détecter les mouvements et l'inactivité prolongée.
- Surveiller la température et l'humidité de la maison.
- Déclencher automatiquement des alertes lumineuses et sonores.
- Permettre une surveillance à distance via Blynk IoT.

##  Matériel utilisé

| Composant | Rôle |
|---|---|
| ESP32 | Traitement des données et connexion Wi-Fi |
| MPU6050 | Détection des chutes potentielles |
| PIR HC-SR501 | Détection des mouvements |
| DHT22 | Mesure de la température et de l'humidité |
| LED verte | Indication d'une situation normale |
| LED rouge | Indication d'une situation anormale |
| Buzzer | Déclenchement d'une alerte sonore |
| Résistances 220 Ω | Protection des LED |

##  Technologies utilisées

- Arduino C++
- ESP32
- Wokwi Simulator
- Blynk IoT
- GitHub
- Wi-Fi

 Principe de fonctionnement

### 1. Capteur MPU6050 – Détection des chutes

Le MPU6050 mesure l'accélération sur les trois axes X, Y et Z.

Lorsque l'accélération atteint ou dépasse 2,5 g, le système détecte un choc pouvant correspondre à une chute et déclenche une alerte.

### 2. Capteur PIR – Détection de mouvement

Le capteur PIR détecte les mouvements de la personne dans une pièce.

Si aucun mouvement n'est détecté pendant 30 secondes dans la simulation du projet complet, le système déclenche une alerte d'inactivité.

### 3. Capteur DHT22 – Température et humidité

Le DHT22 mesure la température et l'humidité de l'air.

Les conditions normales définies dans le prototype sont :

- Température : entre 18 °C et 30 °C.
- Humidité : entre 30 % et 70 %.

Lorsque les valeurs dépassent ces seuils, le système déclenche une alerte.

##  Gestion des alertes

| Situation | LED verte | LED rouge | Buzzer |
|---|---|---|---|
| Situation normale | ON | OFF | OFF |
| Chute potentielle | OFF | ON | ON |
| Inactivité prolongée | OFF | ON | ON |
| Température anormale | OFF | ON | ON |
| Humidité anormale | OFF | ON | ON |

 Surveillance à distance avec Blynk

L'intégration de Blynk IoT permet de consulter les informations du système à distance depuis un smartphone ou un navigateur.

Elle permet notamment de visualiser :

- La température.
- L'humidité.
- L'état des mouvements.
- Les alertes de chute potentielle.
- L'état général du système.

Cette fonctionnalité nécessite une configuration Blynk valide.

 Branchement des composants

| Composant | Broche ESP32 |
|---|---|
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| PIR OUT | GPIO 27 |
| DHT22 DATA | GPIO 4 |
| LED verte | GPIO 18 |
| LED rouge | GPIO 19 |
| Buzzer | GPIO 23 |

 Fichiers du projet

- `sketch.ino` : code source Arduino C++.
- `diagram.json` : montage électronique Wokwi.
- `libraries.txt` : bibliothèques nécessaires.
- `README.md` : documentation du projet.
- Rapport du projet.
- Cahier des charges.
- Présentation PowerPoint.
- Démonstration vidéo.

 Installation et simulation

1. Ouvrir le simulateur Wokwi.
2. Créer un projet ESP32.
3. Importer le fichier `sketch.ino`.
4. Importer le fichier `diagram.json`.
5. Installer les bibliothèques nécessaires.
6. Configurer les identifiants Blynk si nécessaire.
7. Lancer la simulation.
8. Tester les trois capteurs et observer les alertes.

Bibliothèques nécessaires

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO
- DHT sensor library
- Blynk

 Lien de simulation Wokwi

https://wokwi.com/projects/482506497899304961

 Perspectives d'amélioration

- Améliorer la précision de la détection des chutes.
- Ajouter des notifications mobiles.
- Enregistrer l'historique des mesures.
- Développer une interface de supervision.
- Réaliser un prototype physique.
- Adapter les seuils aux besoins des utilisateurs.

 Conclusion

Smart Home for Elderly combine les technologies IoT et les capteurs intelligents pour contribuer à la sécurité et au confort des personnes âgées.

Grâce à l'ESP32 et aux trois capteurs, le système analyse les données et déclenche automatiquement des alertes lorsqu'une situation anormale est détectée.

Ce projet constitue un prototype pédagogique et ne remplace pas un dispositif médical ou de téléassistance certifié.
