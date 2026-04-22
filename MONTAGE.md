# Montage et câblage

Le CYD expose ses GPIO sur un connecteur latéral. Broches disponibles : GPIO 21, 22, 27, 35 et TX / RX.

## DHT22

- VCC vers 3.3 V du CYD
- GND vers GND du CYD
- DATA vers GPIO 27
- Résistance 10k ohms entre DATA et VCC (pull-up)

## BMP280

Interface I2C :

- VCC vers 3.3 V du CYD
- GND vers GND du CYD
- SDA vers GPIO 21
- SCL vers GPIO 22

## Schéma logique

```
CYD GPIO connector
+-----------+
| 3.3V  ----+---- VCC DHT22 + VCC BMP280
| GND   ----+---- GND DHT22 + GND BMP280
| GPIO21 ---+---- SDA BMP280 (I2C)
| GPIO22 ---+---- SCL BMP280 (I2C)
| GPIO27 ---+---- DATA DHT22
+-----------+
```

## Attention aux pins réservés

Le CYD utilise le bus SPI pour son écran : HSPI sur GPIO 12, 13, 14 et 15. Ne pas utiliser ces pins pour les capteurs.

Le tactile utilise également des pins (TOUCH_CS = GPIO33). La backlight peut être sur GPIO21 ou GPIO27 selon la version du CYD. Si la backlight est sur GPIO21, basculer la pull-up du DHT22 vers un autre pin disponible et laisser GPIO27 pour DHT22.

## Vérification

1. Alimenter le CYD par USB-C
2. Flasher [`code/station_meteo.ino`](code/station_meteo.ino) avec SSID, mot de passe WiFi et clé API renseignés
3. L'écran doit afficher **Connexion...** au démarrage
4. Après quelques secondes, l'interface météo apparaît

Si le BMP280 ne répond pas à l'adresse 0x76, le code tente automatiquement 0x77 (certains modules utilisent cette adresse alternative).
