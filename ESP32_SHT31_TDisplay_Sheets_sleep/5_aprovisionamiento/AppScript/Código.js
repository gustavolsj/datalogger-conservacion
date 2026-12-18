function doPost(e) {
  var hoja = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  var datos = JSON.parse(e.postData.contents);
  
  // Encuentra la última fila ocupada en la columna A
  var ultimaFilaA = hoja.getRange("A" + hoja.getMaxRows()).getNextDataCell(SpreadsheetApp.Direction.UP).getRow();
  
  // Si la columna A está totalmente vacía, empieza en la fila 1 (o 2 si tienes encabezados)
  var nuevaFila = ultimaFilaA + 1;
  
  // Inserta los datos únicamente en las columnas A, B, C y D
  hoja.getRange(nuevaFila, 1, 1, 4).setValues([[new Date(), datos.temperature, datos.humidity, datos.battery]]);
  
  return ContentService.createTextOutput("Datos recibidos correctamente");
}

function borrarFilas() {
  // Obtiene la hoja activa
  var hoja = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  
  // Borra las filas desde la 32 hasta la 1032
  hoja.deleteRows(32, 1032);
}