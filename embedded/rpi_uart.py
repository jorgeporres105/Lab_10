import time
import numpy as np
import serial
from tensorflow import keras

PORT = "/dev/ttyACM0"
BAUDRATE = 115200

ser = serial.Serial(PORT, BAUDRATE, timeout=1)
time.sleep(2)

(_, _), (x_test_raw, _) = keras.datasets.mnist.load_data()
model_cnn = keras.models.load_model("mnist_model.keras")

for idx in [1, 12, 200]:
    img = (x_test_raw[idx].reshape(1, 28, 28, 1)) / 255.0
    digit = int(np.argmax(model_cnn.predict(img, verbose=0)))
    ser.write(f"{digit}\n".encode())
    print("Enviado:", digit)
    time.sleep(2)

ser.close()
