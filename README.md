# Smart Agriculture PFA

## 🌱 Présentation
Smart Agriculture PFA est un projet IoT visant à automatiser et surveiller une exploitation agricole en temps réel. Le système collecte des données via différents capteurs connectés à un ESP32 et permet le contrôle et la visualisation via une interface web.

---

## ⚡ Fonctionnalités
- Lecture en temps réel de la température, humidité et autres capteurs agricoles.
- Visualisation des données sur un **dashboard web** développé avec **Flask**.
- Contrôle et pilotage des équipements (pompes, capteurs, actionneurs) via MQTT.
- Historique et stockage des mesures dans **SQLite** pour analyse ultérieure.
- Notifications ou alertes si les valeurs dépassent des seuils définis.

---

## 🛠 Matériel utilisé
- ESP32 ou ESP8266
- Capteurs : DHT11 / DHT22 (température et humidité), capteurs de sol, etc.
- Actionneurs : Pompes, LED, relais
- Ordinateur / serveur pour la dashboard Flask

---

## 💻 Logiciel et dépendances
- Python 3.x
- Flask
- SQLite
- Paho MQTT (`pip install paho-mqtt`)
- Matplotlib (pour graphiques) (`pip install matplotlib`)
- Navigateurs modernes pour accéder au dashboard

---

## 📂 Structure du projet
