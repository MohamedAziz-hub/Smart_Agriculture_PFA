# mqtt_client.py
import paho.mqtt.client as mqtt
import threading
from database import save_to_database

MQTT_BROKER = "192.168.139.186"
MQTT_PORT = 1883
MQTT_TOPIC_SOIL_MOISTURE = "sensor/soil_moisture"

def on_message(client, userdata, msg):
    if msg.topic == MQTT_TOPIC_SOIL_MOISTURE:
        try:
            value = float(msg.payload.decode())
            print(f"Valeur reçue via MQTT : {value}%")
            save_to_database(value)
        except ValueError:
            print("Erreur : Donnée non numérique reçue")

def start_mqtt():
    client = mqtt.Client()
    client.on_message = on_message
    try:
        client.connect(MQTT_BROKER, MQTT_PORT, 60)
        client.subscribe(MQTT_TOPIC_SOIL_MOISTURE)
        print(f"Connecté au broker MQTT à {MQTT_BROKER}, en attente de messages...")
        client.loop_forever()
    except Exception as e:
        print(f"Impossible de se connecter au broker MQTT : {e}")

# Démarrage du client MQTT dans un thread séparé
mqtt_thread = threading.Thread(target=start_mqtt, daemon=True)
mqtt_thread.start()