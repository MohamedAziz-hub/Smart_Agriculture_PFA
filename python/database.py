# database.py
import sqlite3
import queue
import threading

db_queue = queue.Queue()
DB_FILE = "iot_data.db"

def process_db_queue():
    conn = sqlite3.connect(DB_FILE, check_same_thread=False)
    cursor = conn.cursor()

    cursor.execute('''
        CREATE TABLE IF NOT EXISTS sensor_data (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            soil_moisture REAL,
            timestamp TEXT
        )
    ''')
    conn.commit()

    while True:
        item = db_queue.get()
        if item is None:
            break

        query = item["query"]
        params = item["params"]

        try:
            cursor.execute(query, params)
            conn.commit()
        except Exception as e:
            print(f"Erreur SQL : {e}")
        finally:
            db_queue.task_done()

    conn.close()

def save_to_database(soil_value):
    from datetime import datetime
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    query = '''INSERT INTO sensor_data (soil_moisture, timestamp) VALUES (?, ?)'''
    db_queue.put({"query": query, "params": (soil_value, timestamp)})

# Démarrage du worker pour la base
db_worker_thread = threading.Thread(target=process_db_queue, daemon=True)
db_worker_thread.start()

def get_all_readings(limit=20):
    conn = sqlite3.connect(DB_FILE)
    cursor = conn.cursor()
    cursor.execute("SELECT soil_moisture, timestamp FROM sensor_data ORDER BY id DESC LIMIT ?", (limit,))
    results = cursor.fetchall()
    conn.close()
    return results[::-1]  # Dans l'ordre chronologique