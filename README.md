# Station météo CYD

Projet station météo rétro pixel art avec un ESP32 Cheap Yellow Display (CYD), capteurs locaux DHT22 et BMP280, et données météo en temps réel via OpenWeatherMap.

Objectif : un objet de bureau autonome avec un affichage pixel art dans un boîtier imprimé.

## Ce que ça fait

- Affiche une **station météo** sur un écran TFT 320x240 couleur
- **Capteurs locaux** : température, humidité (DHT22), pression atmosphérique (BMP280)
- **Données extérieures** via l'API OpenWeatherMap : température, ressenti, vent, conditions
- **Tendance de pression** calculée localement (hausse, stable, baisse)
- Esthétique **pixel art rétro**, icônes dessinées en 16x16

## Architecture

- **ESP32-2432S028R (CYD)** : ESP32 avec écran TFT ILI9341 tactile intégré, WiFi, slot microSD
- **DHT22** sur GPIO27 pour la température et l'humidité locales
- **BMP280** sur I2C (GPIO21 SDA, GPIO22 SCL) pour la pression
- **Wi-Fi** pour appeler l'API OpenWeatherMap toutes les 10 minutes

## Prérequis

- Arduino IDE 2.x avec support ESP32
- Un compte gratuit sur [openweathermap.org](https://openweathermap.org) pour la clé API
- Les librairies listées ci-dessous

## Librairies Arduino

À installer via **Sketch > Include Library > Manage Libraries** :

- **TFT_eSPI** par Bodmer (pilote de l'écran ILI9341)
- **DHT sensor library** par Adafruit
- **Adafruit BMP280 Library** par Adafruit
- **Adafruit Unified Sensor** par Adafruit (dépendance)
- **ArduinoJson** par Benoit Blanchon

## Configuration TFT_eSPI pour le CYD

Après installation, éditer le fichier `User_Setup.h` dans le dossier de la librairie :

```cpp
// Decommenter uniquement cette ligne :
#define ILI9341_2_DRIVER

// Pins du CYD :
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1
#define TFT_BL   21  // backlight, certains CYD utilisent GPIO 27

#define TOUCH_CS 33
```

Si l'écran reste noir après le premier flash, essayer `#define TFT_BL 27` à la place de 21.

## Clé API OpenWeatherMap

1. Créer un compte gratuit sur [openweathermap.org](https://openweathermap.org)
2. Aller dans My API Keys
3. Copier la clé (chaîne de 32 caractères)
4. L'API gratuite permet 60 appels par minute et 1 000 000 appels par mois, largement suffisant
5. Renseigner la clé dans le code dans la variable `OWM_API_KEY`

Endpoint utilisé : `api.openweathermap.org/data/2.5/weather?q={ville}&appid={cle}&units=metric&lang=fr`

## Démarrage rapide

1. Acheter les composants ([MATERIEL.md](MATERIEL.md))
2. Câbler DHT22 et BMP280 sur le connecteur GPIO du CYD ([MONTAGE.md](MONTAGE.md))
3. Installer les librairies, configurer `User_Setup.h`
4. Obtenir une clé API OpenWeatherMap
5. Ouvrir [`code/station_meteo.ino`](code/station_meteo.ino), renseigner SSID, mot de passe, clé API et ville
6. Flasher et profiter de la vue météo

## Évolutions possibles

- **NTP** : ajouter l'heure réseau avec la librairie `ESP32Time` ou `NTPClient` pour afficher l'heure en haut de l'écran
- **Icônes complètes** : ajouter les icônes pluie, nuage, neige, orage dans le même format pixel art 16x16
- **Historique sur microSD** : loguer température, humidité et pression toutes les 15 minutes au format CSV
- **Graphe de tendance** : afficher un mini graphe des 4 dernières heures en bas d'écran
- **Écran tactile** : utiliser le tactile du CYD pour naviguer entre différentes vues
- **Batterie LiPo** : ajouter un module TP4056 + 18650 pour rendre le projet autonome
- **Capteur pluie YL-83** : détecter la pluie en temps réel en complément d'OpenWeatherMap

## Ressources

- [GitHub, witnessmenow, ESP32 Cheap Yellow Display](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display)
- [Random Nerd Tutorials, getting started CYD](https://randomnerdtutorials.com/cheap-yellow-display-esp32-2432s028r/)
- [Random Nerd Tutorials, CYD Weather Station LVGL](https://randomnerdtutorials.com/esp32-cyd-lvgl-weather-station/)
- [OpenWeatherMap API docs](https://openweathermap.org/current)
- [TFT_eSPI, Bodmer](https://github.com/Bodmer/TFT_eSPI)
- [Cults3D, STL boîtier rétro](https://cults3d.com/fr/modele-3d/gadget/esp32-retro-weather-station)

## Licence

Code sous licence MIT, voir [LICENSE](LICENSE).
