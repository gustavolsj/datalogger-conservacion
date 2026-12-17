# Guía de configuración del datalogger

Bienvenido al proyecto dataloggers_abiertos, este correo es para compartirte el documento de Google Sheets donde se almacenaran las medciones de tu nuevo datalogger, así como la a URL de Apps Script donde podras ver los datos en tiempo real de forma más sencilla , por favor conservalo y tenlo a la mano junto con los datos de tu red wifi para que puedas realizar los siguientes pasos.

URL de Apps Script:

## Configuración inicial

1. Conecta el datalogger con un cargado usb y un cable o con una bateria. Al no tener una configuración guardada, creará una red Wi-Fi de configuración.
2. Desde tu teléfono o computadora, conéctate a:
   - **Red:** `datalogger`
   - **Contraseña:** `datalogger_abierto`
3. Abre el navegador y entra a **http://datalogger.local**.
4. Completa el formulario con el nombre y la contraseña de la red Wi-Fi que usas habitualmente y la URL de tu aplicación web de Apps Script.
5. Pulsa **Guardar y reiniciar**.

El equipo se reiniciará e intentará conectarse a tu red para enviar las mediciones. Después entrará en reposo y volverá a medir aproximadamente cada cinco minutos.

## Restablecer la configuración

Para cambiar la red Wi-Fi o la URL de Apps Script:

1. Con el equipo dormido, mantén presionado el **botón derecho** para despertarlo. También puedes mantenerlo presionado mientras el equipo arranca.
2. Cuando aparezca el mensaje de borrado, continúa presionándolo durante **5 segundos** y luego suéltalo.
3. El datalogger borrará la configuración guardada y abrirá nuevamente la red `datalogger`. Sigue los pasos de configuración inicial.

Si el portal de configuración ya está abierto, reinicia el equipo y mantén presionado el botón durante el arranque.

**Importante:** restablecer el datalogger borra la configuración del dispositivo, pero no elimina los datos que ya estén en Google Sheets.

Más información en la pagina **https://github.com/gustavolsj/datalogger-conservacion/tree/master/ESP32_SHT31_TDisplay_Sheets_sleep**
