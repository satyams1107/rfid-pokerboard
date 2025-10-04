from flask import Flask, request, jsonify

app = Flask(__name__)

@app.route('/rfid', methods=['POST'])
def receive_rfid():
    data = request.get_json()
    if not data:
        return jsonify({"error": "No JSON data received"}), 400

    sensor = data.get("sensor")
    value = data.get("value")

    print(f"Received from {sensor}: RFID = {value}")

    # Respond back to ESP32
    return jsonify({"status": "ok", "received_value": value}), 200

if __name__ == '__main__':
    # host='0.0.0.0' means accessible on your local network
    app.run(host='0.0.0.0', port=5000)
