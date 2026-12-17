# Guía de Configuración: Datalogger de Conservación (ESP32 + SHT31 + Google Sheets)

Esta guía describe paso a paso cómo configurar la hoja de cálculo en Google Sheets, el script de alertas por correo en Google Apps Script y la carga del código en la placa ESP32 desde Arduino IDE.

---

## Parte 1: Configurar Google Sheets y Apps Script

### 1. Hacer una copia de la plantilla de Google Sheets

1. Abre el enlace al documento de Google Sheets compartido en la **diapositiva 3** de la presentación.
2. En el menú superior, ve a **Archivo → Hacer una copia**.
3. Asigna un nombre a tu documento (por ejemplo, `copia prueba`), elige la carpeta **Mi unidad** y confirma. Verás el aviso de que el archivo incluye un script de Apps Script adjunto.
4. Se abrirá una nueva pestaña con tu copia; ya puedes cerrar el documento original.

![Hacer una copia de la plantilla de Google Sheets](../imagenes/guia_tdisplay/01_hacer_copia_sheets.png)

<!-- Captura sugerida del video: ~00:50 - 01:25 -->

---

### 2. Configurar el correo de alerta en Apps Script

1. En tu copia de Google Sheets, ve al menú **Extensiones → Apps Script**.
2. En la barra lateral izquierda (**Archivos**), verás cuatro archivos. Haz clic en **`alerta desconexión`**.
3. Ve a la **línea 39** y sustituye la dirección de correo que viene por defecto por el correo donde deseas recibir las alertas de sensor inactivo (entre comillas).

![Editar correo de alerta en Apps Script](../imagenes/guia_tdisplay/02_editar_correo_alerta.png)

<!-- Captura sugerida del video: ~02:55 - 03:35 -->

---

### 3. Implementar la aplicación web y obtener la URL

1. Haz clic en el botón azul **Implementar** (esquina superior derecha) y selecciona **Nueva implementación**.
2. Configura los siguientes campos:
   - **Descripción:** Un título descriptivo y la fecha (ej. `Versión 1 - 14 de diciembre de 2026`).
   - **Ejecutar como:** `Yo` (tu cuenta de Google actual).
   - **Quién tiene acceso:** `Cualquier usuario`.
3. Haz clic en **Implementar**.
4. Cuando el sistema lo solicite, autoriza el acceso seleccionando **todos los permisos** necesarios para el funcionamiento de las alertas y haz clic en **Continuar**.
5. Una vez completada la implementación, copia la **URL de la aplicación web** haciendo clic en el botón **Copiar**. Guárdala, ya que la necesitarás en el código de Arduino.
6. Presiona el botón azul en la esquina inferior derecha (**Hecho**) para cerrar la ventana.

![Configuración de nueva implementación en Apps Script](../imagenes/guia_tdisplay/03_nueva_implementacion.png)

<!-- Captura sugerida del video: ~04:20 - 05:05 -->

![Copiar URL de la aplicación web](../imagenes/guia_tdisplay/04_copiar_url_webapp.png)

<!-- Captura sugerida del video: ~05:45 - 06:00 -->

---

### 4. Probar la ejecución de la alerta

1. De vuelta en el editor (con el archivo de alertas seleccionado), haz clic en **Ejecutar** para forzar una prueba manual.
2. Verifica que en la consola inferior aparezca el mensaje indicando que se ha enviado un correo.
3. Revisa tu bandeja de entrada: deberías recibir un correo con el asunto/mensaje **Alerta: Sensor inactivo**, indicando los minutos transcurridos desde el último registro (el script considera inactividad si supera 1 hora y 5 minutos).

![Prueba de correo de alerta recibido](../imagenes/guia_tdisplay/05_correo_alerta_prueba.jpg)

<!-- Captura sugerida del video: ~07:30 - 07:45 -->

---

### 5. Programar la revisión automática (Activador)

Para que el sistema revise periódicamente si el datalogger dejó de enviar datos:

1. En el menú lateral izquierdo de Apps Script, haz clic en el icono del reloj (**Activadores**).
2. Haz clic en **Añadir activador** (botón inferior derecho).
3. Configura las siguientes opciones:
   - **Elige qué función ejecutar:** `verificarUltimaActualizacion`
   - **Elige qué despliegue debe ejecutarse:** Tu implementación (ej. `Versión 1`)
   - **Selecciona la fuente del evento:** `Según tiempo`
   - **Selecciona el tipo de activador basado en tiempo:** `Temporizador por horas`
   - **Selecciona el intervalo de horas:** `Cada hora`
   - **Configuración de notificaciones de error:** Recomendado **`Cada día`** (para evitar recibir correos excesivos si el dispositivo está apagado).
4. Haz clic en **Guardar**.

![Configuración del activador basado en tiempo](../imagenes/guia_tdisplay/06_configurar_activador.png)

<!-- Captura sugerida del video: ~08:30 - 10:15 -->

---

### 6. Ejecutar `Código.gs` (verificación inicial)

1. Regresa al **Editor** (segundo icono de la barra izquierda).
2. Selecciona el primer archivo: **`Código.gs`**.
3. Haz clic en **Ejecutar**.
   > **Nota:** Es completamente normal que aparezca un mensaje de error en este paso; ocurre porque el datalogger todavía no está enviando datos.
4. Cierra Apps Script y vuelve a tu hoja de cálculo de Google Sheets. Si bajas hasta el final de la columna A (fecha y hora), podrás ver cuál es el último registro existente antes de conectar tu placa.

---

## Parte 2: Descargar el código de GitHub

1. Ve a la **diapositiva 23** de la presentación y abre el enlace al repositorio de GitHub del proyecto (`datalogger-conservacion`).
2. Haz clic en el botón verde **`<> Code`** y selecciona **Download ZIP**.
3. Una vez descargado, ve a tu carpeta de **Descargas**, haz clic derecho sobre el archivo `.zip` y extrae su contenido (por ejemplo, en `datalogger-conservacion-master`).
4. Navega dentro de las carpetas hasta llegar al archivo 04_completo:

```text
datalogger-conservacion-master/
└── datalogger-conservacion-master/
    └── ESP32_SHT31_TDisplay_Sheets_Sleep/
        └── [carpeta del código #4]
```

## Parte 3: Configurar y subir el código en Arduino IDE

### 1. Editar las credenciales y la URL

En el código que se abrió en Arduino IDE, modifica estos tres datos (conservando siempre las comillas `" "`):

1. **URL del script:** Borra la URL de ejemplo y pega la URL de la aplicación web que copiaste en el paso 3 de la Parte 1.
2. **Contraseña de Wi-Fi:** Escribe la contraseña de tu red.
3. **Nombre de red (SSID):** Escribe el nombre exacto de tu red Wi-Fi.

![Editar URL de Apps Script y credenciales Wi-Fi](../imagenes/guia_tdisplay/08_editar_credenciales_arduino.png)

<!-- Captura sugerida del video: ~16:00 - 16:35 -->

---

### 2. Seleccionar la placa y el puerto

1. Conecta tu placa ESP32 a la computadora mediante el cable USB.
2. En la barra superior de Arduino IDE, abre el menú desplegable **Select Board** y elige la última opción (**Select other board and port...**).
3. En la columna izquierda (**Boards**), busca y selecciona exactamente **`ESP32 Dev Module`** _(evita variantes como C3, C5 o C6)_.
4. En la columna derecha (**Ports**), selecciona el puerto correspondiente a tu placa (en el ejemplo del video es `COM6`, pero en tu equipo puede variar).
5. Haz clic en **OK**.

![Seleccionar ESP32 Dev Module y puerto COM](../imagenes/guia_tdisplay/09_seleccionar_placa_puerto.png)

<!-- Captura sugerida del video: ~17:25 - 18:05 -->

---

### 3. Cargar el código a la placa

1. Haz clic en el botón **Upload** (icono de flecha apuntando hacia la derecha en la esquina superior izquierda).
2. Espera a que termine la compilación y carga. Sabrás que finalizó correctamente cuando la consola inferior indique **`100%`**.

---

## Parte 4: Verificar el funcionamiento

### 1. Revisar el Monitor Serie

1. Abre el **Monitor Serie** haciendo clic en el icono de la **lupa** (esquina superior derecha de Arduino IDE).
2. Asegúrate de que la velocidad en baudios esté configurada en **`115200`**.
3. Reinicia (o apaga y enciende) la placa para ver la secuencia de arranque. Deberás observar:
   - Lecturas de **temperatura, humedad y batería**.
   - Intento de conexión a tu red Wi-Fi y la dirección IP asignada.
   - Respuesta de Google Sheets con el código **`302`** (indica que los datos se enviaron correctamente).
   - Mensaje de entrada en **modo de ahorro de energía (deep sleep)**.

![Monitor serie mostrando lecturas y código 302](../imagenes/guia_tdisplay/10_monitor_serie_302.png)

<!-- Captura sugerida del video: ~20:15 - 20:45 -->

---

### 2. Confirmar en Google Sheets

1. Vuelve a tu hoja de cálculo en Google Sheets.
2. Desplázate hasta el final de la tabla: verás que ahora aparecen las **nuevas mediciones** con la fecha y hora actuales.

![Nuevos registros en Google Sheets](../imagenes/guia_tdisplay/11_nuevos_registros_sheets.png)

<!-- Captura sugerida del video: ~21:15 - 21:35 -->
