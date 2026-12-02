# Laboratory 10: Embedded Artificial Intelligence

Repositorio con las soluciones completas del **Laboratorio 10: Embedded Artificial Intelligence** (rama **`JPorres`**).  
Todos los ejercicios de redes neuronales, clustering y visión artificial (**Ejercicios 1 al 8**) fueron desarrollados en **Google Colab** conectado directamente a este repositorio de GitHub y pueden ejecutarse allí sin configuraciones locales complejas. El **Ejercicio 9** integra la inferencia del modelo entrenado en una **Raspberry Pi 4** con actuación física en una **Texas Instruments Tiva C Series EK-TM4C1294XL** programada con **TivaWare**.

---

## 1. Estructura del repositorio

```text
.
├── notebooks/
│   ├── part1_ann.ipynb          # Ejercicios 1, 2 y 3 (ANN y manejo de Excel)
│   ├── part2_clustering.ipynb   # Ejercicios 5 y 6 (K-Means, método del codo, NaN y PCA)
│   └── part3_cnn_mnist.ipynb    # Ejercicios 7 y 8 (CNN con MNIST e inferencia)
├── embedded/
│   ├── rpi_uart.py              # Script Python en Raspberry Pi 4 (predicción + envío UART)
│   └── prueba.c                 # Firmware C con TivaWare en EK-TM4C1294XL (recepción UART + LED/Motor)
├── Clustering.csv               # Dataset utilizado en el Ejercicio 6
├── requirements.txt             # Librerías de Python requeridas
├── .gitignore                   # Exclusión de archivos temporales y compilados
└── README.md                    # Documentación completa del laboratorio
```

---

## 2. Librerías y herramientas necesarias

### A. Entorno Python (Google Colab, PC y Raspberry Pi 4)
En **Google Colab**, la mayoría de librerías ya vienen preinstaladas. Si se ejecuta en una PC local o en la **Raspberry Pi 4**, instalar las dependencias con:

```bash
pip install -r requirements.txt
```

Detalle de librerías utilizadas:
* `numpy`: operaciones matemáticas y manipulación de arreglos/tensores.
* `pandas`: lectura, limpieza y manipulación de tablas de datos (`.csv` y `.xlsx`).
* `openpyxl`: motor utilizado por `pandas` para generar y leer archivos de Excel (`.xlsx`) en el Ejercicio 3.
* `scikit-learn`: implementación de `KMeans`, estandarización de características (`StandardScaler`) y reducción de dimensionalidad (`PCA`).
* `matplotlib`: generación de gráficas (curva del método del codo en el Ejercicio 6).
* `tensorflow` (incluye `keras`): construcción, entrenamiento, guardado y carga de modelos ANN y CNN (Ejercicios 1, 2, 7, 8 y 9).
* `pyserial` (`import serial`): comunicación serial UART desde la Raspberry Pi 4 hacia la Tiva C en el Ejercicio 9.

### B. Entorno Embebido (EK-TM4C1294XL)
* **TivaWare for C Series** (cabeceras y librerías `inc/hw_memmap.h`, `driverlib/gpio.h`, `driverlib/sysctl.h`, `driverlib/uart.h` y `driverlib.lib`).
* Compilador **ARM GCC** (`arm-none-eabi-gcc`) y herramienta de flasheo **`lm4flash`** (o Code Composer Studio) para compilar y cargar `embedded/prueba.c` en la placa.

---

## 3. Cómo ejecutar los ejercicios en Google Colab (Ejercicios 1 al 8)

1. Abrir **Google Colab** en el navegador: [https://colab.research.google.com](https://colab.research.google.com).
2. Ir al menú **File > Open notebook** (Archivo > Abrir cuaderno).
3. Seleccionar la pestaña **GitHub**, autorizar el acceso si lo solicita, buscar este repositorio y elegir la rama **`JPorres`**.
4. Abrir cualquiera de los cuadernos dentro de `notebooks/`:
   * `notebooks/part1_ann.ipynb`
   * `notebooks/part2_clustering.ipynb`
   * `notebooks/part3_cnn_mnist.ipynb`
5. Ejecutar todo el cuaderno de arriba hacia abajo haciendo clic en **Runtime > Restart and run all** (Entorno de ejecución > Reiniciar y ejecutar todo).
6. *(Opcional)* Si se modifican celdas en Colab y se desean guardar los cambios en GitHub, ir a **File > Save a copy in GitHub** y seleccionar la rama **`JPorres`**.

---

## 4. Guía detallada por ejercicio (Ejercicios 1 al 8)

### Parte 1: Artificial Neural Networks (`notebooks/part1_ann.ipynb`)
* **Ejercicio 1 — Regresión lineal ($Y = 3X + 2$):**
  * **Qué hace:** entrena una red neuronal secuencial (`keras.Sequential`) con una capa densa (`layers.Dense(1)`) usando pares $(X, Y)$ generados a partir de $Y = 3X + 2$ con optimizador `Adam` y pérdida `mean_squared_error`, y predice los valores para $x = 5$ (esperado `17`) y $x = 3.3$ (esperado `11.9`).
  * **Ejecución:** correr la primera celda de código de `part1_ann.ipynb` en Colab.
* **Ejercicio 2 — Modificación de arquitectura y activaciones:**
  * **Qué hace:** amplía el modelo anterior agregando capas ocultas con funciones de activación no lineales (`relu`) para comparar convergencia y precisión frente a la red de una sola neurona.
  * **Ejecución:** correr la segunda celda de código de `part1_ann.ipynb` en Colab.
* **Ejercicio 3 — Excel con `pandas` y programación funcional:**
  * **Qué hace:** crea un `DataFrame` con las columnas exactas `Student Name`, `Student Age`, `No. of Lab completed.` y `Average score`, lo exporta al archivo `students.xlsx`, vuelve a leerlo con `pd.read_excel()` e imprime cada registro utilizando `map(print, ...)` en estilo funcional.
  * **Ejecución:** correr la tercera celda de código de `part1_ann.ipynb` en Colab (el archivo `students.xlsx` se genera automáticamente en el entorno temporal de ejecución).

### Parte 2: Clustering (`notebooks/part2_clustering.ipynb`)
* **Ejercicio 5 — Segmentación de clientes (*Vet shop cards*) con K-Means:**
  * **Qué hace:** agrupa los 15 registros de gasto promedio (`cost`) y compras promedio con tarjeta de crédito (`card_purchases`) aplicando estandarización previa con `StandardScaler()` y `KMeans(n_clusters=3)` para identificar los mejores candidatos a adquirir una tarjeta de la veterinaria.
  * **Ejecución:** correr la primera celda de código de `part2_clustering.ipynb` en Colab.
* **Ejercicio 6 — Método del codo, limpieza de `NaN` y PCA:**
  * **Qué hace:** carga `Clustering.csv` (descargándolo desde la URL *Raw* del repositorio en GitHub o leyéndolo localmente), selecciona las columnas `X` y `Y`, elimina valores nulos con `.dropna()`, grafica la inercia (WCSS) para $K = 1 \dots 7$ mediante el **Método del Codo**, aplica `KMeans(n_clusters=3)` y calcula la varianza explicada mediante **PCA** (`PCA(n_components=2)`).
  * **Ejecución:** verificar que la URL *Raw* de `Clustering.csv` apunte a este repositorio/rama `JPorres` (o que `Clustering.csv` esté en la carpeta de trabajo) y ejecutar la celda en Colab.

### Parte 3: Clasificación Multiclase con CNN (`notebooks/part3_cnn_mnist.ipynb`)
* **Ejercicio 7 — Entrenamiento de CNN con MNIST:**
  * **Qué hace:** descarga automáticamente el dataset `mnist` desde `keras.datasets`, redimensiona las 60,000 imágenes de entrenamiento y 10,000 de prueba a formato 4D `(N, 28, 28, 1)`, normaliza los píxeles dividiendo entre `255.0`, convierte las etiquetas a codificación *one-hot* con `to_categorical(..., 10)`, entrena una red convolucional (`Conv2D` + `MaxPooling2D` + `Flatten` + `Dense` con `softmax`) y guarda el modelo entrenado como `mnist_model.keras`.
  * **Ejecución:** correr la celda del Ejercicio 7 en `part3_cnn_mnist.ipynb` (toma ~15–30 segundos en Colab).
* **Ejercicio 8 — Prueba de inferencia sobre imágenes específicas del test set:**
  * **Qué hace:** carga `mnist_model.keras` (o lo entrena automáticamente si no existe en disco) y evalúa las muestras `x_test[1]` (esperado `2`), `x_test[12]` (esperado `9`) y `x_test[200]` (esperado `3`), mostrando en consola el dígito predicho por la red.
  * **Ejecución:** correr la celda del Ejercicio 8 en `part3_cnn_mnist.ipynb` después del Ejercicio 7.

---

## 5. Ejercicio 9: Integración Raspberry Pi 4 + EK-TM4C1294XL (LED y Motor)

En este ejercicio, la **Raspberry Pi 4** ejecuta la inferencia de la red neuronal convolucional entrenada en el Ejercicio 7/8 y envía el dígito predicho (`0`–`9`) por comunicación serial UART hacia la **EK-TM4C1294XL**, la cual enciende/apaga un **LED** y activa/desactiva la señal de control de un **motor** según el dígito recibido.

### A. Diagrama de flujo del sistema
```text
[Raspberry Pi 4: embedded/rpi_uart.py]
   1. Carga mnist_model.keras
   2. Predice dígitos de x_test[1], x_test[12], x_test[200]
   3. Envía dígito ('0'-'9') + '\n' a 115200 baudios por /dev/ttyACM0
                     │
                     ▼  (Cable USB / ICDI - Virtual COM UART0)
[Tiva C EK-TM4C1294XL: embedded/prueba.c]
   4. Lee carácter por UART0 (PA0 / PA1 internos del ICDI)
   5. Evalúa paridad del dígito:
      ├── Si es PAR (ej. 2)   ──► PN0 = HIGH (LED ON)  | PM0 = HIGH (Motor ON)
      └── Si es IMPAR (ej. 9,3) ► PN0 = LOW  (LED OFF) | PM0 = LOW  (Motor OFF)
```

### B. Conexiones físicas exactas (según `embedded/prueba.c` y `embedded/rpi_uart.py`)

1. **Comunicación UART entre Raspberry Pi 4 y EK-TM4C1294XL (Cable USB / ICDI):**
   * **Conexión física:** conectar un extremo del **cable USB** (cable de programación/debug) al puerto **DEBUG / ICDI** de la **EK-TM4C1294XL** y el otro extremo a cualquiera de los puertos **USB** de la **Raspberry Pi 4**.
   * **Aclaración importante:** **NO** se utilizan los pines GPIO externos TX/RX (`PB0`/`PB1` o `GPIO14`/`GPIO15` de la Raspberry Pi). La comunicación serial viaja directamente a través del puente **ICDI (In-Circuit Debug Interface)** integrado en la placa Tiva, que internamente está conectado a **`UART0` (`PA0` = U0RX, `PA1` = U0TX)** y aparece en la Raspberry Pi como el puerto serie virtual **`/dev/ttyACM0`**.
   * **Jumper de alimentación en la Tiva C:** colocar el selector de energía (`JP1`) en posición **ICDI** para alimentar la placa desde el mismo cable USB.
   * **Parámetros seriales:** `115200` baudios, 8 bits de datos, sin paridad, 1 bit de parada (`8N1`).

2. **Conexión del LED (`PN0`):**
   * **Puerto y Pin en código:** `GPIO_PORTN_BASE`, `GPIO_PIN_0` (**`PN0`**).
   * **Conexión física:** corresponde al **LED de usuario D2** integrado directamente en la placa **EK-TM4C1294XL** (no requiere cableado externo adicional, aunque también puede medirse o replicarse desde el pin `PN0` del header).

3. **Conexión del Motor (`PM0`):**
   * **Puerto y Pin en código:** `GPIO_PORTM_BASE`, `GPIO_PIN_0` (**`PM0`**).
   * **Conexión física:**
     * Conectar el pin **`PM0`** de la **EK-TM4C1294XL** a la **entrada de señal/control** del driver o etapa de potencia del motor (por ejemplo, entrada `IN1` de un puente H L298N/TB6612FNG, compuerta de un MOSFET con resistencia, o módulo relé/transistor).
     * Conectar un pin **`GND`** de la **EK-TM4C1294XL** al **`GND`** común del driver/fuente del motor.
     * Alimentar el motor desde su fuente externa de potencia correspondiente al driver (**nunca** conectar un motor DC directamente al pin `PM0` del microcontrolador, ya que el pin GPIO entrega 3.3 V y corriente limitada).

### C. Resumen de mapeo de pines en `embedded/prueba.c`

| Periférico / Función | Módulo en Tiva C | Puerto GPIO | Pin | Conexión física |
| :--- | :--- | :--- | :--- | :--- |
| **UART Rx / Tx (ICDI)** | `UART0` (`UART0_BASE`) | `GPIO_PORTA_BASE` | `PA0` (Rx), `PA1` (Tx) | Cable USB desde puerto Debug/ICDI hacia USB de Raspberry Pi 4 (`/dev/ttyACM0`) |
| **LED indicador** | GPIO Salida Digital | `GPIO_PORTN_BASE` | `PN0` (`GPIO_PIN_0`) | LED integrado D2 en la placa EK-TM4C1294XL |
| **Control de Motor** | GPIO Salida Digital | `GPIO_PORTM_BASE` | `PM0` (`GPIO_PIN_0`) | Entrada de control del driver de motor + `GND` común |

### D. Pasos para compilar, flashear y ejecutar el Ejercicio 9

1. **Clonar o actualizar el repositorio en la Raspberry Pi 4 (rama `JPorres`):**
   ```bash
   git clone -b JPorres https://github.com/TU_USUARIO/TU_REPO.git
   cd TU_REPO
   ```
   *(Si ya estaba clonado, ejecutar `git pull origin JPorres`).*

2. **Compilar y cargar `embedded/prueba.c` en la EK-TM4C1294XL:**
   * Compilar `embedded/prueba.c` enlazando las librerías de **TivaWare** (`driverlib.lib`) con el archivo de inicio `startup_gcc.c` y el *linker script* del `TM4C1294NCPDT`.
   * Flashear el binario resultante (`.bin`) en la placa conectada por USB/ICDI usando `lm4flash`:
     ```bash
     sudo lm4flash prueba.bin
     ```

3. **Verificar el puerto serial en la Raspberry Pi 4:**
   * Conectar la Tiva C al puerto USB de la Raspberry Pi 4 y comprobar que el sistema la detecta:
     ```bash
     ls /dev/ttyACM*
     ```
     Debe mostrarse `/dev/ttyACM0` (si aparece otro número, actualizar la variable `PORT` en `embedded/rpi_uart.py`).

4. **Preparar el modelo entrenado y ejecutar `embedded/rpi_uart.py`:**
   * Asegurarse de que el archivo `mnist_model.keras` (generado en `notebooks/part3_cnn_mnist.ipynb`) se encuentre en la carpeta desde donde se ejecuta el script.
   * Instalar dependencias si aún no se hizo (`pip install tensorflow numpy pyserial`) y ejecutar:
     ```bash
     python3 embedded/rpi_uart.py
     ```
   * **Resultado esperado:** la Raspberry Pi enviará secuencialmente cada 2 segundos los dígitos **`2`** (`x_test[1]`), **`9`** (`x_test[12]`) y **`3`** (`x_test[200]`):
     * Al recibir **`2`** (par): se enciende el **LED (`PN0`)** y se activa el **motor (`PM0`)**.
     * Al recibir **`9`** (impar): se apaga el **LED (`PN0`)** y se detiene el **motor (`PM0`)**.
     * Al recibir **`3`** (impar): se mantiene apagado el **LED (`PN0`)** y detenido el **motor (`PM0`)**.