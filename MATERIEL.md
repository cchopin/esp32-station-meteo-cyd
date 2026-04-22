# Matériel, liste de courses

Budget total estimé : **environ 25 euros** pour l'électronique.

## Composants principaux

| Nom | Description | Recherche | Prix |
|-----|-------------|-----------|------|
| [ESP32-2432S028R (CYD)](https://www.aliexpress.com/w/wholesale-ESP32-2432S028R.html) | ESP32 avec écran TFT ILI9341 2.8" 320x240 couleur intégré, tactile résistif, slot microSD, WiFi / Bluetooth. Tout est câblé d'origine, aucune soudure requise. | `ESP32-2432S028R` ou `ESP32 LVGL board` | environ 12 euros |
| [DHT22](https://www.aliexpress.com/w/wholesale-dht22.html) | Capteur température (-40 à +80 °C) et humidité relative (0 à 100 %). Plus précis que le DHT11. Interface 1-Wire, alimentation 3.3 V. | `DHT22 sensor module` | environ 3 euros |
| [BMP280](https://www.aliexpress.com/w/wholesale-bmp280.html) | Capteur pression atmosphérique (300 à 1100 hPa) et température. Interface I2C, alimentation 3.3 V. La tendance de pression permet d'estimer l'évolution météo locale. | `BMP280 I2C module` | environ 2 euros |
| [Résistances 10k ohms](https://www.aliexpress.com/w/wholesale-resistor-kit.html) | Requise en pull-up sur le fil DATA du DHT22 entre DATA et VCC. Sans elle, les lectures sont instables. | `resistor kit assortment` | environ 1 euro |
| [Fils Dupont mâle-mâle](https://www.aliexpress.com/w/wholesale-dupont-wire.html) | Pour brancher les capteurs sur le connecteur GPIO du CYD. Prendre un lot de 40 minimum. | `dupont wire male male 40pcs` | environ 3 euros |
| [Câble USB-C data](https://www.aliexpress.com/w/wholesale-usb-c-cable.html) | Pour programmer le CYD depuis Arduino IDE et l'alimenter ensuite. Vérifier que c'est un câble data et non charge uniquement. | `USB-C data cable 1m` | environ 4 euros |

**Total composants : environ 25 euros.**

## Boîtier

| Nom | Description | Recherche |
|-----|-------------|-----------|
| [STL ESP32 Retro Weather Station, Cults3D](https://cults3d.com/fr/modele-3d/gadget/esp32-retro-weather-station) | Boîtier cube rétro conçu pour écran 2.8" TFT, à adapter légèrement aux dimensions du CYD (50x86 mm). Imprimer en PLA ou PETG, remplissage 20 %, épaisseur paroi 2 mm. | `esp32 retro weather station cults3d` |
