# app.py
from flask import Flask, render_template, jsonify
import mqtt_client
from database import get_all_readings

app = Flask(__name__)

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/data')
def get_data():
    all_readings = get_all_readings(20)
    timestamps = [r[1] for r in all_readings]
    soil_values = [r[0] for r in all_readings]

    # Calculer l'état de la pompe basé sur la dernière valeur
    pump_on = False
    if soil_values:
        last_value = soil_values[-1]
        pump_on = last_value < 30  # Pompe activée uniquement si < 30%

    return jsonify({
        "timestamps": timestamps,
        "soil_values": soil_values,
        "pump_on": pump_on
    })

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=5000)