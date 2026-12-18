function verificarUltimaActualizacion() {
  var ss = SpreadsheetApp.getActiveSpreadsheet();
  var hoja = ss.getSheetByName("Hoja 1"); 
  
  // SOLUCIÓN: Buscar la última fila con datos ESPECÍFICAMENTE en la columna A
  var ultimaFila = hoja.getRange("A" + hoja.getMaxRows()).getNextDataCell(SpreadsheetApp.Direction.UP).getRow();
  
  if (ultimaFila < 2) return;
  
  var valorCelda = hoja.getRange(ultimaFila, 1).getValue();
  var fechaUltimaCelda;

  // Manejo del formato de fecha
  if (valorCelda instanceof Date) {
    fechaUltimaCelda = valorCelda;
  } else {
    // Si viene como texto en formato "DD/MM/YYYY HH:mm:ss"
    var partes = valorCelda.toString().split(" ");
    if(partes.length === 2 && partes[0].indexOf("/") !== -1) {
      var fechaPartes = partes[0].split("/");
      var horaPartes = partes[1].split(":");
      // new Date(año, mes (0-11), día, hora, minuto, segundo)
      fechaUltimaCelda = new Date(fechaPartes[2], fechaPartes[1] - 1, fechaPartes[0], horaPartes[0], horaPartes[1], horaPartes[2] || 0);
    } else {
      fechaUltimaCelda = new Date(valorCelda);
    }
  }

  if (isNaN(fechaUltimaCelda.getTime())) {
    console.error("Error: La celda A" + ultimaFila + " está vacía o no es una fecha. Valor: " + valorCelda);
    return;
  }

  var ahora = new Date();
  var diferenciaMilisegundos = ahora.getTime() - fechaUltimaCelda.getTime();
  var diferenciaMinutos = diferenciaMilisegundos / (1000 * 60);

  if (diferenciaMinutos > 65) {
    var destinatario = "GUSTAVOLSJ@gmail.com";
    var asunto = "ALERTA: Sensor inactivo - " + hoja.getName();
    var fechaFormateada = Utilities.formatDate(fechaUltimaCelda, "GMT-06:00", "dd/MM/yyyy HH:mm:ss");
    
    var mensaje = "Hola Gustavo,\n\n" +
                  "Se ha detectado que el registro no se actualiza desde hace " + Math.floor(diferenciaMinutos) + " minutos.\n\n" +
                  "Último registro detectado: " + fechaFormateada + "\n" +
                  "Ubicación: Columna A, Fila " + ultimaFila + ".\n\n" +
                  "Por favor, revisa la conexión del dispositivo.";

    MailApp.sendEmail(destinatario, asunto, mensaje);
    console.log("Correo enviado. Fila analizada: A" + ultimaFila + ". Retraso: " + Math.floor(diferenciaMinutos) + " min.");
  } else {
    console.log("Sistema OK. Fila analizada: A" + ultimaFila + ". Retraso: " + diferenciaMinutos.toFixed(2) + " min.");
  }
}