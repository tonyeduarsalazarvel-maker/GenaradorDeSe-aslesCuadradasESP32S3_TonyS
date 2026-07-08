#ifndef PAGINA_H
#define PAGINA_H

#include <Arduino.h>

const char PAGINA_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Generador de Senales</title>
  <style>
    * { box-sizing: border-box; }
    :root {
      --negro:          #0a0a0a;
      --negro-tarjeta:  #161616;
      --rojo-metalico:  #8b2c2c;
      --rojo-metalico-claro: #b33939;
      --azul-electrico: #1f6feb;
      --azul-electrico-claro: #4d94ff;
      --dorado:         #c9a227;
      --dorado-claro:   #e8c547;
      --verde-esmeralda: #1f7a4d;
      --verde-esmeralda-claro: #2bab6c;
      --blanco:         #f5f5f5;
      --gris-tenue:     #8a8a8a;
    }
    body {
      font-family: Arial, sans-serif;
      background-color: var(--negro);
      color: var(--blanco);
      display: flex;
      justify-content: center;
      align-items: flex-start;
      min-height: 100vh;
      margin: 0;
      padding: 30px 16px;
    }
    .contenedor {
      width: 100%;
      max-width: 480px;
      display: flex;
      flex-direction: column;
      gap: 18px;
    }
    .tarjeta {
      background-color: var(--negro-tarjeta);
      padding: 30px;
      border-radius: 16px;
      border: 1px solid #2a2a2a;
      box-shadow: 0 4px 20px rgba(0,0,0,0.6);
      text-align: center;
    }
    h1 {
      font-size: 20px;
      margin: 0 0 8px;
      color: var(--dorado-claro);
      letter-spacing: 2px;
    }
    .frecuencia {
      font-size: 36px;
      font-weight: bold;
      margin: 16px 0;
      color: var(--azul-electrico-claro);
      text-shadow: 0 0 12px rgba(77,148,255,0.4);
    }
    input[type="number"] {
      width: 100%;
      padding: 12px;
      border-radius: 8px;
      border: 1px solid var(--dorado);
      background-color: #0e0e0e;
      color: var(--blanco);
      font-size: 16px;
      margin-bottom: 14px;
      text-align: center;
      -moz-appearance: textfield;
    }
    input[type="number"]::placeholder {
      color: var(--gris-tenue);
    }
    input[type="number"]::-webkit-inner-spin-button,
    input[type="number"]::-webkit-outer-spin-button {
        -webkit-appearance: none;
        margin: 0;
    }
    input[type="submit"] {
      width: 100%;
      padding: 12px;
      border-radius: 8px;
      border: none;
      background-color: var(--dorado);
      color: var(--negro);
      font-size: 16px;
      font-weight: bold;
      cursor: pointer;
      transition: background-color 0.2s;
    }
    input[type="submit"]:hover {
      background-color: var(--dorado-claro);
    }
    .seccion-titulo {
      font-size: 13px;
      text-transform: uppercase;
      letter-spacing: 1px;
      color: var(--gris-tenue);
      margin: 0 0 12px;
      text-align: left;
    }
    canvas {
      width: 100%;
      background-color: #050505;
      border-radius: 10px;
      border: 1px solid #2a2a2a;
      display: block;
    }
    table {
      width: 100%;
      border-collapse: collapse;
      font-size: 14px;
    }
    td {
      padding: 10px 4px;
      border-bottom: 1px solid #2a2a2a;
    }
    td:first-child {
      color: var(--gris-tenue);
    }
    td:last-child {
      text-align: right;
      font-weight: bold;
      color: var(--verde-esmeralda-claro);
    }
    tr:last-child td {
      border-bottom: none;
    }
    .botones-ajuste {
      display: flex;
      gap: 10px;
      margin-top: 10px;
    }
    .btn-ajuste {
      flex: 1;
      padding: 12px;
      border-radius: 8px;
      border: none;
      color: var(--blanco);
      font-size: 16px;
      font-weight: bold;
      cursor: pointer;
      transition: background-color 0.2s;
    }
    #btnMenos {
      background-color: var(--rojo-metalico);
    }
    #btnMenos:hover {
      background-color: var(--rojo-metalico-claro);
    }
    #btnMas {
      background-color: var(--verde-esmeralda);
    }
    #btnMas:hover {
      background-color: var(--verde-esmeralda-claro);
    }
  </style>
</head>
<body>
  <div class="contenedor">

    <div class="tarjeta">
      <h1>GENERADOR DE SEÑALES CUADRADAS</h1>
      <h2>Tony Salazar</h2>
      <div class="frecuencia">%FRECUENCIA% Hz</div>
      <form action="/cambiar">
        <input type="number" name="hz" placeholder="Nueva frecuencia" min="3">
        <input type="submit" value="Cambiar frecuencia">
      </form>

      <div class="botones-ajuste">
        <button type="button" id="btnMenos" class="btn-ajuste">&minus;5 Hz</button>
        <button type="button" id="btnMas" class="btn-ajuste">+5 Hz</button>
      </div>
    </div>

    <div class="tarjeta">
      <p class="seccion-titulo">Forma de onda</p>
      <canvas id="grafica" width="420" height="160"></canvas>
    </div>

    <div class="tarjeta">
      <p class="seccion-titulo">Parametros calculados</p>
      <table>
        <tr><td>Frecuencia</td><td>%FRECUENCIA% Hz</td></tr>
        <tr><td>Periodo</td><td>%PERIODO% s</td></tr>
        <tr><td>Voltaje maximo</td><td>%VMAX% V</td></tr>
        <tr><td>Voltaje minimo</td><td>%VMIN% V</td></tr>
        <tr><td>Voltaje pico a pico</td><td>%VPP% V</td></tr>
      </table>
    </div>

  </div>

  <script>
    const canvas = document.getElementById('grafica');
    const ctx = canvas.getContext('2d');

    const vMax = %VMAX%;
    const vMin = %VMIN%;
    let periodo = %PERIODO%;
    let frecuenciaActual = %FRECUENCIA%;

    function dibujarOnda() {
      const ancho = canvas.width;
      const alto = canvas.height;
      const margen = 20;

      ctx.clearRect(0, 0, ancho, alto);

      const yMax = margen;
      const yMin = alto - margen;

      // Eje de referencia (linea punteada en 0V)
      ctx.strokeStyle = '#3a3a3a';
      ctx.setLineDash([4, 4]);
      ctx.beginPath();
      ctx.moveTo(0, yMin);
      ctx.lineTo(ancho, yMin);
      ctx.stroke();
      ctx.setLineDash([]);

      // Ventana de tiempo fija que el "osciloscopio" muestra: 1 segundo
      const ventanaTiempo = 1.0;
      const pixelesPorSegundo = ancho / ventanaTiempo;

      // Ancho de UN ciclo completo en pixeles, segun el periodo real
      const anchoCiclo = periodo * pixelesPorSegundo;
      const mitadCiclo = anchoCiclo / 2;

      // Cuantos ciclos completos entran en la ventana de tiempo
      const ciclosVisibles = Math.ceil(ancho / anchoCiclo) + 1;

      ctx.strokeStyle = '#4d94ff';
      ctx.lineWidth = 2;
      ctx.beginPath();
      ctx.moveTo(0, yMin);

      for (let i = 0; i < ciclosVisibles; i++) {
        const xInicio = i * anchoCiclo;
        if (xInicio > ancho) break;
        ctx.lineTo(xInicio, yMax);
        ctx.lineTo(xInicio + mitadCiclo, yMax);
        ctx.lineTo(xInicio + mitadCiclo, yMin);
        ctx.lineTo(xInicio + anchoCiclo, yMin);
      }
      ctx.stroke();

      // Etiquetas de voltaje
      ctx.fillStyle = '#c9a227';
      ctx.font = '11px Arial';
      ctx.fillText(vMax.toFixed(2) + 'V', 4, yMax + 10);
      ctx.fillText(vMin.toFixed(2) + 'V', 4, yMin - 6);

      // Etiqueta de la ventana de tiempo
      ctx.fillText(ventanaTiempo.toFixed(2) + ' s', ancho - 50, alto - 4);
    }

    function actualizarPantalla(nuevaFrecuencia) {
      frecuenciaActual = nuevaFrecuencia;

      // Actualizar el numero grande
      document.querySelector('.frecuencia').textContent = frecuenciaActual + ' Hz';

      // Actualizar la fila de frecuencia en la tabla
      document.querySelectorAll('table td')[1].textContent = frecuenciaActual + ' Hz';

      // Recalcular el periodo con el nuevo valor
      periodo = 1.0 / frecuenciaActual;

      // Actualizar la fila de periodo en la tabla (5 decimales)
      document.querySelectorAll('table td')[3].textContent = periodo.toFixed(5) + ' s';

      // Volver a dibujar la grafica con el nuevo periodo
      dibujarOnda();
    }

    document.getElementById('btnMas').addEventListener('click', function() {
      fetch('/incrementar')
        .then(respuesta => respuesta.text())
        .then(nuevoValor => actualizarPantalla(parseInt(nuevoValor)));
    });

    document.getElementById('btnMenos').addEventListener('click', function() {
      fetch('/decrementar')
        .then(respuesta => respuesta.text())
        .then(nuevoValor => actualizarPantalla(parseInt(nuevoValor)));
    });

    dibujarOnda();
  </script>
</body>
</html>
)rawliteral";

#endif