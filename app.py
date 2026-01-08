from flask import Flask, send_file
import serial

ser = serial.Serial('COM6', 9600, timeout=1)  # CHANGE COM PORT

app = Flask(__name__)

@app.route('/')
def home():
    return send_file('index.html')

@app.route('/cmd/<c>')
def cmd(c):
    if len(c)==1:
        ser.write(c.upper().encode())
        return 'OK'
    return 'INVALID'

if __name__ == '__main__':
    app.run(port=5000)
