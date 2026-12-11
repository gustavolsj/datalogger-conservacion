# 🚀 Guía paso a paso para usar tu placa TTGO T‑Display v1 con el software Arduino IDE

---

[GUIA PARA WINDOWS](#guia-para-windows)

[GUIA PARA MACOS](#guia-para-macos)

# GUIA PARA WINDOWS

## 🖥️ Paso 1: Identificar la versión de tu sistema operativo

Este paso es **para determinar qué versión de Arduino IDE necesitas instalar**

![versión windows](../imagenes/guia_win/1_win.jpg)

- **Windows**:
  - Presiona `Win + R`, escribe `winver` y confirma la versión.
  - Si es **Windows 10/11**, instala **Arduino IDE moderno (2.x)**.
  - Si es **Windows 7/8**, instala **Arduino IDE Legacy (1.8.x)**.

---

## 📥 Paso 2: Descargar e instalar Arduino IDE

![Descargar IDE](../imagenes/guia_mac/2_mac.png)

1. Visita la página oficial: [Arduino IDE Download](https://www.arduino.cc/en/software/)
2. Descarga la versión adecuada según tu sistema operativo (moderno o legacy).
3. Ejecuta el archivo `.exe` y sigue el asistente.

---

## ⚙️ Paso 3: Instalar gestor de tarjetas ESP32

![URL Gestor tarjetas](../imagenes/guia_win/5.1_win.jpg)

1. Abre el progrma Arduino IDE y ve al menú → _Archivo → Preferencias_.
2. En “Additional Boards Manager URLs” pega la URL oficial actual:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Haz clic en **OK**.
   ![Instalar Gestor tarjetas](../imagenes/guia_win/5.4_win.jpg)
4. Ve a _Herramientas → Placa → Gestor de tarjetas_.
5. Busca **ESP32 by Espressif Systems** y da clic en **Instalar**.

---

## 📚 Paso 4: Instalar librerías necesarias

En _Programa → Incluir librería → Administrar librerías_ busca e instala:

![SHT31](../imagenes/guia_win/6.1_win.jpg)

- **Adafruit SHT31**

![LovyanGFX](../imagenes/guia_win/6.2_win.jpg)

- **LovyanGFX**

---

## 💡 Paso 5: Seleccionar placa, puerto y subir un codigo de prueba

![placa y puerto](../imagenes/guia_win/7.1_win.jpg)

1. Conecta la placa a tu computadora, asegurate de usar un **cable USB‑C de datos**.

2. En el Arduino IDE ve al Menú Archivo y abre el archivo ubicado en → Ejemplos → LovyanGFX → HowToUse 1_simple_use.

3. En el menu desplegable ubicado a la derecha de los botones verdes ve a la opción para selecciona la placa y el puerto, elige la placa: ESP32 TTGO T‑Display.

4. Selecciona el puerto correcto, debe decir algo similar a COM6.

![subir código](../imagenes/guia_win/7.2_win.jpg)

5. Haz clic en Subir y espera a que terminen porque puede tardar varios minutos.

Si todo sale bien la pantalla de la placa mostrará texto y gráficos básicos, confirmando que la librería funciona y que la placa está configurada correctamente. 🎉

Si en el punto #4 no aparece el puerto de la placa TTGO T‑Display es porque necesita un **driver USB–Serial** para que la computadora la reconozca, ve al paso siguiente.

---

## 🔗 Paso 6: Verificar el puerto COM del dispositivo

![Puerto COM](../imagenes/guia_win/3..4_win.jpg)

1. Presiona la tecla Windows y escribe Device Manager, ubica la sección de Puertos COM & LPT

2. Verifica que ahí el sistema muestre una entrada con el número COM cuando conectas la placa ESP32 TTGO T‑Display.

3. Si no es así sigue con el paso siguiente

---

## 🔌 Paso 7: Instalar drivers para la placa TTGO T‑Display V1

La TTGO T‑Display necesita un **driver USB–Serial** para que la computadora la reconozca.

![Puerto COM](../imagenes/guia_win/4.1_win.jpg)

1. **Descarga Driver**
   - Ve a la sección Downloads y descarga el archivo que dice CP210x VCP Windows [CP210x VCP Drivers – Silicon Labs](https://www.silabs.com/documents/public/software/CP210x_VCP_Windows.zip)

2. **Instala el Driver**
   - Descomprime la carpeta y ejecuta el archivo .exe que corresponda a tu sistema operativo, sigue las indicaciones de instalacón.

3. **Reinicia tu computadora** para que el sistema reconozca la placa.

---

# GUIA PARA MACOS

## 🖥️ Paso 1: Identificar la versión de tu sistema operativo

Este paso es **para determinar qué versión de Arduino IDE necesitas instalar**.

![versión MACOS](../imagenes/guia_mac/1_mac.png)

- Haz clic en Command ⌘ → _Acerca de este Mac_ → revisa la versión.
- Si es **10.15 Catalina o más nuevo**, instala **Arduino IDE moderno (2.x)**.
- Si es **10.14 Mojave o anterior**, instala **Arduino IDE Legacy (1.8.x)**.

---

## 📥 Paso 2: Descargar e instalar Arduino IDE

![Descargar IDE](../imagenes/guia_mac/2_mac.png)

1. Abre la página oficial: [Arduino IDE Download](https://www.arduino.cc/en/software/)
2. Descarga la versión adecuada según tu sistema operativo (moderno o legacy).
3. Abre el archivo `.dmg` y arrastra Arduino IDE a _Aplicaciones_.

---

## ⚙️ Paso 3: Instalar gestor de tarjetas ESP32

![gestor tarjetas](../imagenes/guia_mac/3_mac.png)

1. Abre el programa Arduino IDE y ve al menú → _Archivo → Preferencias_.
2. En “Additional Boards Manager URLs” pega la URL oficial actual:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Haz clic en **OK**.

   ![gestor tarjetas](../imagenes/guia_mac/3.1_mac.png)

4. Ve al menú _Herramientas → Placa → Gestor de tarjetas_.
5. Busca **ESP32 by Espressif Systems** → clic en **Instalar**.

---

## 📚 Paso 4: Instalar librerías necesarias

Abre el Arduino IDE y ve al menú _Programa → Incluir librería → Administrar librerías_ ahí busca e instala:

![sht31](../imagenes/guia_mac/6_mac.png)

- **Adafruit SHT31**

  ![lovyanGFX](../imagenes/guia_mac/6.1_mac.png)

- **LovyanGFX**

---

## 💡 Paso 5: Subir un codigo de prueba

1. Conecta la placa a tu computadora, asegurate de usar un **cable USB‑C de datos**.

2. Abre el Arduino IDE Y ve abre el codigo ubicado en el menú Archivo → Ejemplos → LovyanGFX → HowToUse 1_simple_use.

![seleccionar placa y puerto](../imagenes/guia_mac/4_mac.png)

3. Selecciona la placa: ESP32 TTGO T‑Display.

4. Selecciona el puerto debe aparecer algo como `/dev/cu.usbserial-...` o `/dev/cu.wchusbserial-...`.

![lovyanGFX](../imagenes/guia_mac/7.5_mac.png)

5. Haz clic en Subir y espera a que terminen porque puede tardar varios minutos.

Si todo sale bien la pantalla de la placa mostrará texto y gráficos básicos, confirmando que la librería funciona y que la placa está configurada correctamente. 🎉

Si en la sección #4 no aparece el puerto continua ve al paso siguiente.

## 🔗 Paso 6: Verificar el puerto

1. Haz clic en Command _⌘ → + Barra de Espacio_ y escribe _Terminal_.
2. Para ver la lista actual de dispositivos seriales escribe el siguiente comando y presiona enter: `ls /dev/cu.*`
3. El nombre que aparezca por ejemplo: /dev/cu.usbserial-141240 Serial Port (USB), es el puerto de tu ESP32.
4. Si no aparece nada es porque la placa TTGO T‑Display es porque necesita un **driver USB–Serial** para que la computadora la reconozca ve al paso siguiente.

---

## 🔌 Paso 7: Instalar drivers serial para la placa TTGO T‑Display V1

![descargar driver serial](../imagenes/guia_win/4.1_win.jpg)

1. Abre la paágina de descarga de los [CP210x VCP Drivers – Silicon Labs](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers)

2. **Descarga el driver** - Selecciona la opción que dice CP210x VCP MAC OSX Driver

![instalar driver serial](../imagenes/guia_mac/5.3_mac.png)

3. **Instala y reinicia tu computadora** para que el sistema reconozca la placa.
4. Vuelve al paso 5.

---

## ⚠️ Detalles importantes

- Usa siempre un **cable USB‑C de datos**.
- Si el IDE moderno (2.x) es muy lento en tu PC, instala el **IDE Legacy (1.8.x)**.
- En macOS recientes, puede que tengas que dar permisos de seguridad para el driver.
- Si la placa no aparece en puertos, reinstala el driver y reinicia.
