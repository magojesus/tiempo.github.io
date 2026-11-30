// Página de la app (Mind Search / Notas) por WiFi y su manifest.
// Va en un archivo aparte para que el Arduino IDE no se confunda con el HTML.
#pragma once
#include <Arduino.h>

const char PAGINA[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="es"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#ffffff">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="default">
<meta name="apple-mobile-web-app-title" content="Mind Search">
<meta name="robots" content="noindex">
<link rel="apple-touch-icon" sizes="180x180" href="/apple-touch-icon.png">
<link rel="icon" type="image/png" href="/icono.png">
<link rel="manifest" href="/manifest.json">
<title>Mind Search</title>
<style>
 *{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
 html,body{margin:0;height:100%;background:#fff;color:#1c1c1e;font-family:-apple-system,"Segoe UI",Roboto,Arial,sans-serif}
 #barra{position:fixed;top:0;left:0;right:0;height:54px;margin-top:env(safe-area-inset-top);display:flex;align-items:center;justify-content:space-between;background:#fff;border-bottom:1px solid #eee;z-index:2}
 #atras{color:#e0a800;font-size:17px;padding:0 14px}
 #titulo{font-weight:600;font-size:17px;padding:10px 20px;user-select:none;-webkit-user-select:none}
 #listo{color:#e0a800;font-size:17px;font-weight:600;padding:14px 16px;cursor:pointer;user-select:none;-webkit-user-select:none}
 #listo:active{opacity:.4}
 #punto{display:inline-block;width:5px;height:5px;border-radius:50%;background:transparent;margin-left:4px;vertical-align:middle}
 #hoja{position:absolute;top:calc(54px + env(safe-area-inset-top));left:0;right:0;bottom:0;padding:14px 18px;overflow:auto}
 #fecha{color:#8e8e93;font-size:13px;text-align:center;margin:2px 0 12px}
 #nota{width:100%;min-height:75vh;border:0;outline:0;resize:none;font-size:18px;line-height:1.5;font-family:inherit;color:#1c1c1e;background:transparent}
 #guardado{position:fixed;bottom:18px;left:0;right:0;text-align:center;color:#8e8e93;font-size:13px;opacity:0;transition:opacity .3s;pointer-events:none}
 #guardado.ver{opacity:1}
 #ajustes{display:none;position:fixed;inset:0;background:rgba(0,0,0,.35);z-index:5;align-items:flex-end}
 #panel{background:#f2f2f7;width:100%;border-radius:16px 16px 0 0;padding:16px 16px 28px;max-height:90vh;overflow-y:auto}
 #panel h3{margin:14px 0 8px;font-size:16px}
 #panel h3:first-child{margin-top:4px}
 .fila{display:flex;gap:8px;margin:8px 0}
 .fila button{flex:1}
 #panel button{font-size:15px;padding:12px;border:0;border-radius:10px;background:#fff;color:#1c1c1e}
 #panel button.on{background:#e0a800;color:#fff}
 #panel button.grande{width:100%;margin-top:6px;background:#1c1c1e;color:#fff}
 #panel label{font-size:14px;color:#555}
 .estado{font-size:14px;margin:6px 0;background:#fff;border-radius:10px;padding:10px}
 .ok{color:#1a8f3a} .mal{color:#c62828}
 input[type=password]{flex:1;font-size:15px;padding:10px;border:0;border-radius:10px}
 #cerrar{width:100%;margin-top:14px;background:#1c1c1e!important;color:#fff!important}
 .grilla{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:8px 0}
 .ayudita{font-size:13px;color:#666;background:#fff;border-radius:10px;padding:10px;margin:6px 0;line-height:1.4}
 input.num{flex:1;font-size:15px;padding:10px;border:0;border-radius:10px}
 #btnAyuda{width:100%;background:#e0a800!important;color:#fff!important;font-weight:600}
 #ayuda{display:none;position:fixed;inset:0;background:#fff;z-index:9;overflow-y:auto;-webkit-overflow-scrolling:touch}
 #ayudaIn{padding:calc(env(safe-area-inset-top) + 10px) 18px 40px;font-size:15px;line-height:1.5;color:#1c1c1e}
 #ayudaTop{position:sticky;top:0;background:#fff;display:flex;justify-content:space-between;align-items:center;padding:10px 0;border-bottom:1px solid #eee;font-size:17px}
 #ayudaTop span{color:#e0a800;font-weight:600;cursor:pointer}
 #ayuda details{background:#f2f2f7;border-radius:12px;margin:12px 0;padding:4px 14px}
 #ayuda summary{font-weight:700;font-size:16px;padding:10px 0;cursor:pointer}
 #ayuda h4{margin:18px 0 4px;font-size:16px}
 #ayuda p{margin:6px 0}
 #ayuda ol,#ayuda ul{padding-left:20px;margin:6px 0}
 #ayuda li{margin:5px 0}
 #ayuda .intro{color:#444;margin:14px 0}
 #ayuda .tip{background:#fff7d6;border-radius:8px;padding:8px 10px;font-size:14px}
 #ayudaOk{width:100%;font-size:16px;padding:14px;border:0;border-radius:12px;background:#1c1c1e;color:#fff;margin-top:10px}
</style></head><body>
<div id="barra">
 <div id="atras">&#x2039; Carpetas</div>
 <div id="titulo">Notas<span id="punto"></span></div>
 <div id="listo">OK</div>
</div>
<div id="hoja">
 <div id="fecha"></div>
 <textarea id="nota" placeholder="Escribí una nota..." autocapitalize="sentences" autocomplete="off" spellcheck="false"></textarea>
</div>
<div id="guardado">Guardado &#10003;</div>

<div id="ajustes"><div id="panel">
 <button class="grande" id="btnAyuda" onclick="abrirAyuda()">📖 Instrucciones</button>
 <h3>Dispositivo</h3>
 <div class="estado" id="estP">...</div>

 <h3>Efecto</h3>
 <div class="grilla">
  <button id="m_web" onclick="modo('web')">🔎 Google</button>
  <button id="m_img" onclick="modo('img')">🖼️ Fotos</button>
  <button id="m_cum" onclick="modo('cum')">🎂 Cumpleaños</button>
  <button id="m_yt" onclick="modo('yt')">🎵 YouTube</button>
  <button id="m_map" onclick="modo('map')">🗺️ Mapa</button>
  <button id="m_msg" onclick="modo('msg')">💬 Mensaje</button>
  <button id="m_calc" onclick="modo('calc')">🧮 Calculadora</button>
  <button id="m_tele" onclick="modo('tele')">✨ Telequinesis</button>
  <button id="m_cam" onclick="modo('cam')">📸 Foto fantasma</button>
  <button id="m_txt" onclick="modo('txt')">✏️ Solo texto</button>
 </div>
 <div class="ayudita" id="ayModo"></div>
 <div id="bloqCalc">
  <label>Número final (el que tiene que dar la cuenta)</label>
  <div class="fila"><input id="obj" class="num" type="text" inputmode="numeric" placeholder="Ej: 25112026"></div>
 </div>
 <div id="bloqTele">
  <label>Cuánto sube o baja el volumen: <b id="psv"></b> pasos</label>
  <input id="pasos" type="range" min="1" max="15" step="1" style="width:100%">
  <div class="grilla">
   <button onclick="tecla('VU',PASOS)">🔊 Subir</button>
   <button onclick="tecla('VD',PASOS)">🔉 Bajar</button>
   <button onclick="tecla('PP',1)">⏯️ Pausa / Play</button>
   <button onclick="tecla('MU',1)">🔇 Silencio</button>
   <button onclick="tecla('PV',1)">⏮️ Anterior</button>
   <button onclick="tecla('NX',1)">⏭️ Siguiente</button>
  </div>
  <button class="grande" onclick="tecla('FO',1)">📸 Sacar foto</button>
 </div>
 <label>Celular del espectador</label>
 <div class="fila">
  <button id="c_and" onclick="cel(false)">Android</button>
  <button id="c_iph" onclick="cel(true)">iPhone</button>
 </div>
 <div id="bloqNav">
 <label>Método para el buscador (Android): probá cuál anda en su celu</label>
 <div class="fila">
  <button id="b_1" onclick="barra(1)">Método 1</button>
  <button id="b_2" onclick="barra(2)">Método 2</button>
  <button id="b_3" onclick="barra(3)">Método 3</button>
 </div>
 <label>Abrir el navegador solo (Android)</label>
 <div class="fila">
  <button id="n_on" onclick="nav(true)">Sí</button>
  <button id="n_off" onclick="nav(false)">No (ya está abierto)</button>
 </div>
 <label>Tiempo de carga: <b id="cv"></b> s</label>
 <input id="carga" type="range" min="1" max="8" step="0.5" style="width:100%">
 </div>
 <div class="fila">
  <button id="a_on" onclick="aviso(true)">Avisar "Guardado"</button>
  <button id="a_off" onclick="aviso(false)">No avisar</button>
 </div>
 <div class="fila"><button onclick="probar()">Probar el efecto</button></div>
 <div id="res" style="font-size:13px;color:#555;margin:6px 0 0"></div>

 <h3>Botón del dispositivo</h3>
 <div class="estado" id="estArm">Botón sin cargar</div>
 <div class="ayudita">Dejá cargado un efecto y disparalo cuando quieras apretando el <b>botón del dispositivo</b>, sin tocar tu celular. Mientras tanto podés seguir usando la app normal. Se carga con el <b>efecto elegido arriba</b>.</div>
 <div class="fila"><input id="armIn" class="num" type="text" placeholder="Qué dispara: palabra u orden (ej: subir 5)"></div>
 <div class="fila"><button onclick="cargarDesdeAjustes()">Cargar en el botón</button><button onclick="descargarBoton()">Vaciar</button></div>

 <h3>Lapicera</h3>
 <div class="estado" id="estL">...</div>
 <div class="fila">
  <button id="l_on" onclick="lap('on=1')">Activada</button>
  <button id="l_off" onclick="lap('on=0')">Apagada</button>
 </div>
 <div class="estado">
  Última palabra: <b id="ulw">—</b>
  <div style="font-size:13px;color:#666;margin-top:4px">Otras opciones (tocá una para mandarla):</div>
  <div id="ulo" class="fila" style="flex-wrap:wrap"></div>
 </div>
 <label>Pausa para dar la palabra por terminada: <b id="pv"></b> s</label>
 <input id="pausa" type="range" min="1" max="6" step="0.5" style="width:100%">
 <div class="fila">
  <input id="lpw" type="password" placeholder="Clave de la lapicera (si tiene)">
  <button onclick="lap('pw='+encodeURIComponent($('lpw').value));avisoAbajo('Clave guardada',1500)">Guardar</button>
 </div>
 <button class="grande" onclick="lap('olvidar=1')">Olvidar lapicera (vincular otra)</button>
 <label>WiFi con internet (para entender la letra): el hotspot de tu celu o el del lugar</label>
 <div class="estado" id="inet">...</div>
 <div class="fila"><input id="wss" type="text" placeholder="Nombre del WiFi" autocapitalize="none" style="flex:1;font-size:15px;padding:10px;border:0;border-radius:10px"></div>
 <div class="fila">
  <input id="wsp" type="password" placeholder="Clave">
  <button onclick="wifi()">Guardar</button>
 </div>

 <h3>Espectador</h3>
 <button class="grande" onclick="nuevo()">Nuevo espectador (borrar vinculado)</button>
 <button id="cerrar" onclick="cerrarAj()">Cerrar</button>
</div></div>

<div id="ayuda"><div id="ayudaIn">
 <div id="ayudaTop"><b>Instrucciones · Mind Search</b><span onclick="cerrarAyuda()">Cerrar ✕</span></div>

 <p class="intro">Mind Search hace aparecer en el celular del espectador lo que vos elegís: una búsqueda, una foto, una canción, un lugar, un mensaje o un número. Vos solo escribís en esta app, que parece una nota común.</p>

 <details open><summary>1 · Primera vez: preparar todo</summary>
  <ol>
   <li><b>Prendé el dispositivo</b> Mind Search con su llavecita.</li>
   <li>En <b>tu</b> celular conectate al WiFi <b>TP-Link_6758</b> (clave <b>12345678</b>) y abrí <b>192.168.4.1</b>. Sirve cualquier navegador, en Android o iPhone.<br><small>Para tenerla como app: "Agregar a pantalla de inicio".</small></li>
   <li>Tocá <b>3 veces seguidas</b> la palabra <b>"Notas"</b> de arriba. Se abren los <b>ajustes secretos</b> y tiene que decir <span class="ok">Dispositivo conectado ✔</span>.</li>
   <li>En el <b>celular del espectador</b>: <b>Ajustes › Bluetooth</b> › tocar <b>"Mind Search"</b> › <b>Vincular</b>. No pide código.</li>
   <li>Volvé a los ajustes secretos: tiene que decir <span class="ok">Espectador conectado ✔</span>.</li>
   <li>Elegí en <b>"Celular del espectador"</b> si es <b>Android</b> o <b>iPhone</b>, y elegí el <b>efecto</b>.</li>
   <li>Tocá <b>Cerrar</b>. Ya estás en la nota: todo listo.</li>
  </ol>
  <p class="tip">Señal secreta: cuando todo está conectado, al lado de la palabra "Notas" aparece un puntito gris casi invisible. Si no está, algo se desconectó.</p>
 </details>

 <details><summary>2 · Cómo mandar algo</summary>
  <ul>
   <li>Escribí la palabra en la nota y tocá <b>Enter</b> (salto de línea) en tu celular, <b>o</b> tocá <b>OK</b> arriba a la derecha (manda la línea donde está el cursor).</li>
   <li>Cuando ya apareció en el celu del espectador, abajo aparece <b>"Guardado ✓"</b> y tu celu vibra (Android). Así sabés que podés hacer la revelación sin mirar.</li>
   <li>Si sale <b>"Sin conexión"</b> o <b>"No se pudo sincronizar"</b>, abrí los ajustes secretos y mirá qué está desconectado.</li>
   <li>Escribí sin tildes ni signos: "Paris", "Leonel Messi", "Torre Eiffel".</li>
  </ul>
 </details>

 <details><summary>3 · Los efectos, uno por uno</summary>

  <h4>🔎 Google</h4>
  <p><b>Qué pasa:</b> en el celu del espectador se busca en Google lo que pensó, solo, y en el buscador queda únicamente esa palabra, como si la hubiera buscado él.</p>
  <p><b>Preparación:</b> Android: Chrome abierto (o activá "Abrir el navegador solo"). iPhone: Safari abierto en cualquier página.</p>
  <p><b>Rutina:</b> el espectador piensa algo (un país, un animal, un famoso). Le pedís que te lo susurre, que lo escriba con la lapicera, o lo adivinás vos. Escribís la palabra en tu nota y él ve en su celu la búsqueda hecha.</p>

  <h4>🖼️ Fotos</h4>
  <p><b>Qué pasa:</b> igual que Google, pero se abren directamente las <b>imágenes</b> de lo que pensó. En tu nota solo se ve la palabra: nadie sabe que pediste fotos.</p>
  <p><b>Ideal para:</b> lugares, animales, comidas, autos, personas famosas.</p>

  <h4>🎂 Cumpleaños famoso</h4>
  <p><b>Qué pasa:</b> en su celu aparecen los <b>famosos que nacieron el mismo día</b> que el espectador.</p>
  <p><b>Rutina:</b> le preguntás (o hacés que escriba con la lapicera) su fecha de cumpleaños. En tu nota escribís el día y el mes así: <b>14 de marzo</b>. Su celu muestra "famosos nacidos el 14 de marzo".</p>
  <p class="tip">Cierre lindo: "Mirá con quién compartís el día… ¿sabías que tu destino estaba escrito?"</p>

  <h4>🎵 YouTube</h4>
  <p><b>Qué pasa:</b> la canción que el espectador pensó aparece buscada en su YouTube, lista para sonar.</p>
  <p><b>Preparación:</b> pedile que abra <b>YouTube</b> y que toque la <b>lupa</b> 🔍 (que quede el cursor titilando en el buscador).</p>
  <p><b>Qué escribís:</b> el nombre de la canción, y si querés el artista: <b>de musica ligera soda stereo</b>. Aparece buscada y él toca el primer video.</p>

  <h4>🗺️ Mapa</h4>
  <p><b>Qué pasa:</b> el lugar que soñó conocer aparece en su <b>Google Maps</b>.</p>
  <p><b>Preparación:</b> que abra <b>Google Maps</b> y toque el buscador de arriba ("Buscá aquí"), con el cursor titilando.</p>
  <p><b>Qué escribís:</b> el lugar: <b>Torre Eiffel</b>, <b>Machu Picchu</b>, <b>Bariloche</b>. El mapa vuela hasta ahí.</p>

  <h4>💬 Mensaje</h4>
  <p><b>Qué pasa:</b> en su WhatsApp (o cualquier chat) se escribe solo un mensaje con lo que pensó, y se envía desde su propio celular.</p>
  <p><b>Preparación:</b> que abra un chat (por ejemplo el tuyo) y toque la cajita de escribir, con el cursor titilando. Hacelo siempre <b>con su permiso</b> y a un chat que él elija o al tuyo.</p>
  <p><b>Qué escribís:</b> el mensaje: <b>Pensaste en tu abuela Rosa</b>.</p>
  <p class="tip">Si en algún celular el mensaje queda escrito pero no se envía, pedile al espectador que toque enviar: el efecto es igual de fuerte.</p>

  <h4>🧮 Calculadora</h4>
  <p><b>Qué pasa:</b> varias personas suman números al azar en la calculadora del espectador y el total da un número que vos predijiste (la fecha de hoy, la hora, un número que estaba escrito en un sobre…).</p>
  <p><b>Preparación:</b> en los ajustes secretos poné el <b>"Número final"</b> que querés que salga. El espectador abre la <b>Calculadora</b> de su celu.</p>
  <p><b>Rutina:</b></p>
  <ol>
   <li>Distintas personas dicen números y el espectador los va sumando (+).</li>
   <li>Cuando terminan, que toque <b>=</b> . Mirá de reojo el total que quedó en la pantalla.</li>
   <li>Escribí ese total en tu nota y tocá Enter. Su celu suma solo el número que falta y el resultado es tu número final.</li>
  </ol>
  <p class="tip">Si no ponés "Número final", lo que escribas se manda tal cual: podés escribir por ejemplo <b>+137=</b>.</p>

  <h4>✨ Telequinesis</h4>
  <p><b>Qué pasa:</b> el espectador sostiene su celu y, mientras se concentra, el <b>volumen sube o baja solo</b>, la música se <b>pausa</b> o arranca, o queda en <b>silencio</b>.</p>
  <p><b>Preparación:</b> que ponga una canción o un video en su celu (YouTube, Spotify, lo que sea).</p>
  <p><b>Qué escribís en la nota</b> (una orden por línea, y Enter):</p>
  <ul>
   <li><b>subir</b> → sube el volumen de a poco (podés poner cuánto: <b>subir 5</b>)</li>
   <li><b>bajar</b> → lo baja de a poco (<b>bajar 10</b>)</li>
   <li><b>pausa</b> → pausa o vuelve a reproducir</li>
   <li><b>silencio</b> → lo silencia (y otra vez lo vuelve a activar)</li>
   <li><b>siguiente</b> / <b>anterior</b> → cambia de canción</li>
  </ul>
  <p class="tip">En la nota parece una lista común. Podés probar todo con los botones de los ajustes secretos.</p>

  <h4>📸 Foto fantasma</h4>
  <p><b>Qué pasa:</b> el espectador abre su cámara y la <b>foto se saca sola</b>, sin que nadie toque el celular.</p>
  <p><b>Preparación:</b> que abra la <b>Cámara</b> (normal o selfie) y la sostenga.</p>
  <p><b>Qué hacés:</b> cuando quieras, tocá <b>Enter</b> u <b>OK</b> en tu nota (o escribí <b>foto</b>). Se saca una foto. Para sacar varias seguidas escribí <b>foto 3</b>.</p>
  <p class="tip">Contá "1… 2… 3…" en voz alta y mandá en el 3. O hacé que la foto se saque justo cuando el espectador "piensa" en sacarla.</p>

  <h4>✏️ Solo texto</h4>
  <p><b>Qué pasa:</b> la palabra aparece escrita donde esté el cursor del espectador (en sus Notas, en un buscador, donde sea), sin buscar ni enviar nada.</p>
 </details>

 <details><summary>4 · Botón del dispositivo (disparar sin el celu)</summary>
  <p>Podés dejar un efecto <b>cargado</b> en el dispositivo y dispararlo apretando su <b>botón</b>, en el momento exacto que quieras, con tu celular guardado. Mientras tanto podés seguir usando la app para otros efectos: lo cargado no se borra.</p>
  <p><b>Cómo cargarlo (dos formas):</b></p>
  <ol>
   <li><b>Desde los ajustes secretos:</b> elegí el efecto (por ejemplo Telequinesis), escribí en "Qué dispara" la orden o palabra (<b>subir 5</b>, <b>pausa</b>, <b>Paris</b>…) y tocá <b>"Cargar en el botón"</b>.</li>
   <li><b>Desde la nota, a escondidas:</b> escribí la línea empezando con un asterisco, por ejemplo <b>*subir 5</b> o <b>*foto</b>, y Enter. No se manda: queda cargada en el botón (con el efecto que esté elegido). Vibra cortito para avisarte.</li>
  </ol>
  <p><b>Para dispararlo:</b> apretá el botón del dispositivo. Cada vez que lo apretás se repite (ideal para Telequinesis: un toque sube, otro toque sube más).</p>
  <p><b>Ejemplos:</b></p>
  <ul>
   <li>Telequinesis + <b>*subir 5</b>: el espectador se concentra y vos, con la mano en el bolsillo, apretás el botón.</li>
   <li>Foto fantasma + <b>*foto</b>: "a la cuenta de 3…" y en el 3 apretás.</li>
   <li>Google o Fotos + <b>*Paris</b>: dejás la predicción cargada antes del show y la revelás con un toque.</li>
  </ul>
  <p>Para borrarlo: "Vaciar" en los ajustes secretos. En los ajustes ves qué quedó cargado.</p>
 </details>

 <details><summary>5 · Lapicera</summary>
  <ul>
   <li>Funciona solo con las lapiceras <b>Ultra Pen</b> y <b>Ultra Sharpie Neo</b> de Magicstuff.</li>
   <li>En los ajustes secretos poné la lapicera en <b>Activada</b> y prendela: se conecta sola al dispositivo. Tiene que decir <span class="ok">Lista ✔</span>.</li>
   <li>Para entender la letra, el dispositivo necesita internet: en <b>"WiFi con internet"</b> cargá el hotspot de tu celular (o el WiFi del lugar). Se conecta solo cuando hace falta.</li>
   <li>El espectador escribe en el papel. Cuando deja de escribir unos segundos, la palabra se reconoce y se manda sola con el efecto elegido. Vos no tocás nada.</li>
   <li>Funciona con: Google, Fotos, Cumpleaños, YouTube, Mapa, Mensaje y Solo texto.</li>
   <li>Si entendió mal, en "Otras opciones" tocá la palabra correcta y se manda esa.</li>
   <li>Para usar otra lapicera: "Olvidar lapicera".</li>
  </ul>
 </details>

 <details><summary>6 · Entre un espectador y otro</summary>
  <ul>
   <li>Al terminar con un espectador, en los ajustes secretos tocá <b>"Nuevo espectador"</b>. Su celular queda desconectado y el dispositivo queda libre para vincular otro.</li>
   <li>El nuevo espectador hace lo mismo: <b>Ajustes › Bluetooth › Mind Search › Vincular</b>.</li>
  </ul>
 </details>

 <details><summary>7 · Si algo no anda</summary>
  <ul>
   <li><b>"Dispositivo no conectado":</b> fijate que esté prendido y que tu celu siga conectado al WiFi <b>TP-Link_6758</b>. Si el celu se pasa solo a otra red, desactivá "cambiar a datos móviles" o "WiFi inteligente".</li>
   <li><b>"Espectador NO conectado":</b> en su celu, Ajustes › Bluetooth, que "Mind Search" diga <b>Conectado</b>. Si lo había vinculado antes y no conecta: tocá la (i) o el engranaje › <b>Olvidar</b> y vinculalo de nuevo.</li>
   <li><b>Android: no aparece la búsqueda</b> en Google/Fotos/Cumpleaños: en "Método para el buscador" probá <b>Método 1, 2 o 3</b> hasta que ande con su celu (se prueba con el botón "Probar").</li>
   <li><b>iPhone:</b> tiene que estar Safari abierto en una página, y la pantalla desbloqueada.</li>
   <li><b>YouTube / Mapa / Mensaje / Solo texto:</b> el cursor tiene que estar titilando en el lugar donde va a aparecer.</li>
   <li><b>Tarda en cargar la foto:</b> subí el "Tiempo de carga" para que "Guardado ✓" aparezca cuando ya se ve.</li>
   <li><b>Cargar el dispositivo:</b> enchufalo por el lado del ⚡.</li>
  </ul>
 </details>
 <button id="ayudaOk" onclick="cerrarAyuda()">Entendido</button>
</div></div>

<script>
// ===================== ajustes guardados =====================
let M='web',IP=false,CARGA=2.5,AV=true,NAV=true,BAR=1,PAUSA=2.5,PW='',OBJ='',PASOS=8;
const MODOS=['web','img','cum','yt','map','msg','calc','tele','cam','txt'];
const $=id=>document.getElementById(id);
const nota=$('nota');
try{
 M=localStorage.getItem('m')||'web';if(MODOS.indexOf(M)<0)M='web';
 OBJ=localStorage.getItem('obj')||'';PASOS=parseInt(localStorage.getItem('pasos')||'8');
 IP=localStorage.getItem('i')==='1';CARGA=parseFloat(localStorage.getItem('c')||'2.5');
 AV=localStorage.getItem('a')!=='0';NAV=localStorage.getItem('n')!=='0';BAR=parseInt(localStorage.getItem('b')||'1');
 PAUSA=parseFloat(localStorage.getItem('pau')||'2.5');PW=localStorage.getItem('ppw')||'';
 nota.value=localStorage.getItem('nota')||'';
}catch(e){}
let ultimaCant=(nota.value.match(/\n/g)||[]).length;
function guardar(){try{localStorage.setItem('m',M);localStorage.setItem('i',IP?'1':'0');localStorage.setItem('c',CARGA);
 localStorage.setItem('a',AV?'1':'0');localStorage.setItem('n',NAV?'1':'0');localStorage.setItem('b',BAR);
 localStorage.setItem('pau',PAUSA);localStorage.setItem('obj',OBJ);localStorage.setItem('pasos',PASOS);localStorage.setItem('ppw',PW);localStorage.setItem('nota',nota.value)}catch(e){}}
function pintar(){
 MODOS.forEach(x=>$('m_'+x).className=(M==x?'on':''));
 $('ayModo').innerHTML=AYM[M];
 $('bloqCalc').style.display=M==='calc'?'':'none';
 $('bloqTele').style.display=(M==='tele'||M==='cam')?'':'none';
 $('bloqNav').style.display=(M==='web'||M==='img'||M==='cum')?'':'none';
 $('pasos').value=PASOS;$('psv').textContent=PASOS;$('obj').value=OBJ;
 $('c_and').className=IP?'':'on';$('c_iph').className=IP?'on':'';
 $('a_on').className=AV?'on':'';$('a_off').className=AV?'':'on';
 [1,2,3].forEach(x=>$('b_'+x).className=(BAR==x?'on':''));
 $('n_on').className=NAV?'on':'';$('n_off').className=NAV?'':'on';
 $('carga').value=CARGA;$('cv').textContent=CARGA;
 $('pausa').value=PAUSA;$('pv').textContent=PAUSA;
}
function modo(x){M=x;guardar();pintar();aESP()}
function cel(x){IP=x;guardar();pintar();aESP()}
function aviso(x){AV=x;guardar();pintar()}
function nav(x){NAV=x;guardar();pintar();aESP()}
function barra(x){BAR=x;guardar();pintar();aESP()}
$('carga').oninput=e=>{CARGA=parseFloat(e.target.value);guardar();pintar()};
$('carga').onchange=()=>aESP();
$('pasos').oninput=e=>{PASOS=parseInt(e.target.value);guardar();pintar()};
$('obj').oninput=e=>{OBJ=e.target.value.replace(/[^0-9]/g,'');guardar()};
const AYM={
 web:'<b>Google:</b> escribí la palabra y en su celu se busca en Google. Su navegador tiene que estar abierto.',
 img:'<b>Fotos:</b> se abren las imágenes de la palabra. En tu nota solo se ve la palabra.',
 cum:'<b>Cumpleaños:</b> escribí la fecha así: <b>14 de marzo</b>. Aparecen los famosos nacidos ese día.',
 yt:'<b>YouTube:</b> que abra YouTube y toque la lupa. Escribí la canción (y el artista).',
 map:'<b>Mapa:</b> que abra Google Maps y toque el buscador. Escribí el lugar.',
 msg:'<b>Mensaje:</b> que abra un chat y toque la cajita de escribir. Escribí el mensaje: se escribe y se envía solo.',
 calc:'<b>Calculadora:</b> cuando terminen de sumar y toquen =, escribí el total que ves en su pantalla. Su celu completa la cuenta hasta tu número final.',
 tele:'<b>Telequinesis:</b> tip: cargá <b>*subir 5</b> y disparalo con el botón del dispositivo. Escribí en la nota <b>subir</b>, <b>bajar</b>, <b>pausa</b>, <b>silencio</b>, <b>siguiente</b> o <b>anterior</b> (y Enter). Ej: <b>subir 5</b>.',
 cam:'<b>Foto fantasma:</b> que abra la cámara. Tocá Enter u OK en tu nota y la foto se saca sola. <b>foto 3</b> saca tres.',
 txt:'<b>Solo texto:</b> la palabra aparece donde esté su cursor, sin buscar ni enviar.'
};
$('pausa').oninput=e=>{PAUSA=parseFloat(e.target.value);$('pv').textContent=PAUSA};
$('pausa').onchange=e=>lap('pau='+Math.round(parseFloat(e.target.value)*1000));

// ===================== interfaz de "Notas" =====================
const f=new Date();$('fecha').textContent=
 f.toLocaleDateString('es-AR',{day:'numeric',month:'long',year:'numeric'})+', '+f.toLocaleTimeString('es-AR',{hour:'2-digit',minute:'2-digit'});
let toques=0,tt=0;
$('titulo').addEventListener('click',()=>{
 toques++;clearTimeout(tt);tt=setTimeout(()=>toques=0,600);
 if(toques>=3){toques=0;$('ajustes').style.display='flex';pintar();pintarEstados()}
});
function cerrarAj(){$('ajustes').style.display='none'}
function abrirAyuda(){$('ayuda').style.display='block';$('ayuda').scrollTop=0}
function cerrarAyuda(){$('ayuda').style.display='none';try{localStorage.setItem('vistoAyuda','1')}catch(e){}}
function limpiar(s){
 return s.normalize('NFD').replace(/[̀-ͯ]/g,'').replace(/ñ/gi,'n')
  .replace(/[^a-zA-Z0-9 .,'-]/g,'').replace(/\s+/g,' ').trim();
}
function lineaActual(){
 const v=nota.value,c=(document.activeElement===nota)?nota.selectionStart:v.length;
 let ini=v.lastIndexOf('\n',c-1)+1,fin=v.indexOf('\n',c);if(fin<0)fin=v.length;
 let l=v.substring(ini,fin);
 if(!limpiar(l)){const ls=v.split('\n').filter(x=>limpiar(x));l=ls.length?ls[ls.length-1]:''}
 return l;
}
$('listo').addEventListener('pointerdown',e=>{e.preventDefault();const l=lineaActual();if(limpiar(l)||M==='cam'||M==='calc')enviar(l);nota.blur()});
nota.addEventListener('input',()=>{
 guardar();
 const cant=(nota.value.match(/\n/g)||[]).length;
 if(cant>ultimaCant){
  const antes=nota.value.substring(0,nota.selectionStart).split('\n');
  const l=antes.length>=2?antes[antes.length-2]:'';
  if(limpiar(l)||M==='cam'||M==='calc')enviar(l);
 }
 ultimaCant=cant;
});
function avisoAbajo(txt,ms){const g=$('guardado');g.textContent=txt;g.classList.add('ver');setTimeout(()=>g.classList.remove('ver'),ms||2500)}
function vibrar(p){try{if(navigator.vibrate)navigator.vibrate(p)}catch(e){}}

// ===================== DISPOSITIVO (por WiFi) =====================
const enc=new TextEncoder(),dec=new TextDecoder();
let cmdCh=true,est={c:0,f:0,id:0,n:0,e:'',a:0},placaOk=false,fallos=0,pauIni=false;
let esperando=null;
async function mandarComando(txt){
 const r=await fetch('/cmd?c='+encodeURIComponent(txt),{cache:'no-store'});
 if(!r.ok)throw new Error('sin respuesta');
}
function conectarPlaca(){sondear()}
let sondeando=false;
async function sondear(){
 if(sondeando)return;sondeando=true;
 try{
  const r=await fetch('/estado',{cache:'no-store'});const t=await r.text();
  placaOk=true;fallos=0;alEstado(t);
 }catch(e){fallos++;if(fallos>2){placaOk=false;pintarEstados()}}
 sondeando=false;
}
setInterval(sondear,350);
function lap(q){fetch('/lapicera?'+q).then(()=>setTimeout(sondear,600)).catch(()=>{})}
function wifi(){const ss=$('wss').value,pw=$('wsp').value;
 fetch('/wifi?s='+encodeURIComponent(ss)+'&p='+encodeURIComponent(pw)).then(()=>{$('inet').textContent='Conectando a '+ss+'...'}).catch(()=>{})}
// los ajustes que usa la lapicera quedan guardados en el dispositivo
function aESP(){
 const m={yt:'ent',map:'ent',msg:'ent'}[M]||M;
 if(['tele','cam','calc'].indexOf(m)>=0)return;
 fetch('/ajustes?m='+m+'&i='+(IP?1:0)+'&n='+(NAV?1:0)+'&b='+BAR+'&w='+Math.round(CARGA*1000)).catch(()=>{});
}
const MOTIVO={bt:'Espectador NO conectado por Bluetooth',ocupado:'Todavía estaba escribiendo la anterior',vacio:'Palabra vacía'};
// Telequinesis: "subir 5", "bajar", "pausa", "silencio", "siguiente", "anterior", "foto 2"
function ordenTele(l){
 const t=limpiar(l).toLowerCase(),n=parseInt((t.match(/\d+/)||[])[0]||'0');
 if(/^(sil|mut)/.test(t))return['MU',1];
 if(/^(sig|prox|adel)/.test(t))return['NX',1];
 if(/^(ant|atr|vol)/.test(t))return['PV',1];
 if(/^(pau|play|para|segu|rep)/.test(t))return['PP',1];
 if(/^(fot|clic|sac)/.test(t))return['FO',n||1];
 if(/^(baj|men|-)/.test(t))return['VD',n||PASOS];
 if(/^(sub|mas|\+)/.test(t))return['VU',n||PASOS];
 return null;
}
// Calculadora: con "Número final", lo que escribís es el total que ves en su pantalla
function ordenCalc(l){
 const t=l.replace(/[xX]/g,'*').replace(/[^0-9+\-*\/=]/g,'');
 if(OBJ&&/^\d+$/.test(t)){const d=BigInt(OBJ)-BigInt(t);return(d>=0n?'+'+d:'-'+(-d))+'='}
 return t;
}
// Arma el comando para el dispositivo según el efecto elegido (null si no hay nada que mandar)
function construir(w){
 if(M==='cam'){const o=ordenTele(w);return 'K|FO|'+(o&&o[0]==='FO'?o[1]:1)+'|700'}
 if(M==='tele'){const o=ordenTele(w);return o?['K',o[0],o[1],350].join('|'):null}
 let modoPlaca=M;
 if(M==='calc'){w=ordenCalc(w);if(!w)return null}
 else{w=limpiar(w);if(!w)return null;if(M==='yt'||M==='map'||M==='msg')modoPlaca='ent'}
 return ['E',modoPlaca,IP?1:0,NAV?1:0,BAR,Math.round(CARGA*1000),w].join('|');
}
function sinConexion(){
 if(placaOk&&cmdCh)return false;
 $('res').textContent='Dispositivo no conectado';avisoAbajo('Sin conexión',2500);vibrar([60,80,60]);return true;
}
async function mandarYEsperar(cmd,txt){
 if(sinConexion())return;
 $('res').textContent=txt||'Enviando...';
 esperando={n:est.n,id:est.id,t:Date.now()};
 try{await mandarComando(cmd)}
 catch(e){esperando=null;$('res').textContent='No se pudo mandar: '+e.message;avisoAbajo('No se pudo sincronizar',3000);vibrar([60,80,60])}
}
function tecla(acc,veces){return mandarYEsperar(['K',acc,veces,acc==='FO'?700:350].join('|'))}
function probar(){
 const ej={web:'prueba',img:'gato',cum:'14 de marzo',yt:'de musica ligera',map:'Torre Eiffel',msg:'prueba',calc:'',txt:'prueba'};
 if(M==='tele')return tecla('VU',PASOS);
 if(M==='cam')return tecla('FO',1);
 if(M==='calc')return enviar(OBJ?'0':'1+1=');
 enviar(ej[M]);
}
// ---- Botón del dispositivo: dejar algo "cargado" y dispararlo con el botón ----
let ARM_TXT='';try{ARM_TXT=localStorage.getItem('armTxt')||''}catch(e){}
async function cargarBoton(w){
 if(sinConexion())return;
 const c=construir(w);
 if(!c){$('res').textContent='Nada para cargar';avisoAbajo('No se pudo sincronizar',2000);return}
 try{await mandarComando('A|'+c);
  ARM_TXT=NOMBRE_EF[M]+(M==='cam'?'':': '+(M==='calc'?w:limpiar(w)));try{localStorage.setItem('armTxt',ARM_TXT)}catch(e){}
  $('res').textContent='Cargado en el botón: '+ARM_TXT;avisoAbajo('Guardado ✓',1500);vibrar(40);pintarEstados()}
 catch(e){$('res').textContent='No se pudo cargar: '+e.message}
}
async function descargarBoton(){
 if(sinConexion())return;
 try{await mandarComando('A|');ARM_TXT='';try{localStorage.setItem('armTxt','')}catch(e){}pintarEstados()}catch(e){}
}
function cargarDesdeAjustes(){cargarBoton($('armIn').value||(M==='cam'?'foto':''))}
const NOMBRE_EF={web:'Google',img:'Fotos',cum:'Cumpleaños',yt:'YouTube',map:'Mapa',msg:'Mensaje',calc:'Calculadora',tele:'Telequinesis',cam:'Foto fantasma',txt:'Solo texto'};
async function enviar(w){
 $('guardado').classList.remove('ver');
 if(/^\s*\*/.test(w))return cargarBoton(w.replace(/^\s*\*/,''));   // "*palabra" = cargar en el botón
 const c=construir(w);
 if(!c){if(M==='tele'){$('res').textContent='Orden no reconocida';avisoAbajo('No se pudo sincronizar',2000)}return}
 mandarYEsperar(c,'Enviando...');
}
function alEstado(t){
 try{est=JSON.parse(t)}catch(e){return}
 pintarEstados();
 if(!esperando)return;
 if(est.n>esperando.n&&est.id===esperando.id&&est.e){       // la placa rechazó el envío
  esperando=null;$('res').textContent='No se mandó: '+(MOTIVO[est.e]||est.e);
  avisoAbajo('No se pudo sincronizar',3000);vibrar([60,80,60]);return;
 }
 if(est.id>esperando.id){
  if(est.f===3){esperando=null;$('res').textContent='Listo: ya debería estar en pantalla';
   if(AV){avisoAbajo('Guardado ✓',2500);vibrar(60)}}
  else $('res').textContent='Escribiendo en el espectador...';
 }
}
function nuevo(){
 if(!placaOk){alert('Primero conectá el dispositivo');return}
 if(!confirm('¿Cortar el celular del espectador actual y dejar libre para otro?'))return;
 mandarComando('N').catch(()=>{});
}
const PEST=['Apagada','Buscando la lapicera... (prendela)','Conectando...','Preparando...','Lista ✔','Pide clave: escribila abajo'];
function pintarEstados(){
 const p=$('estP');
 if(!placaOk)p.innerHTML='<span class="mal">Dispositivo no conectado</span> (conectá tu celu al WiFi del dispositivo)';
 else p.innerHTML='<span class="ok">Dispositivo conectado ✔</span><br>'+(est.c?'<span class="ok">Espectador conectado ✔</span>':'<span class="mal">Espectador NO conectado</span>');
 $('estArm').innerHTML=(placaOk&&est.a)?('<span class="ok">Cargado ✔</span> '+(ARM_TXT||'')):'Botón sin cargar';
 $('punto').style.background=(placaOk&&est.c)?'#e8e8e8':'transparent';
 const j=est;
 let t=j.pe?PEST[j.p]||'':'Apagada';
 if(j.pe&&j.p===4&&j.pb>=0)t+=' · batería '+j.pb+'%';
 if(j.er)t+=' · '+j.er;
 $('estL').innerHTML=(j.pe&&j.p===4)?'<span class="ok">'+t+'</span>':t;
 $('l_on').className=j.pe?'on':'';$('l_off').className=j.pe?'':'on';
 $('ulw').textContent=j.lw||'—';
 const ul=$('ulo');const ops=(j.lo||'').split('|').filter(x=>x);
 if(ul.dataset.v!==(j.lo||'')){ul.dataset.v=j.lo||'';ul.innerHTML='';
  if(!ops.length)ul.innerHTML='<span style="font-size:13px;color:#999">—</span>';
  ops.forEach(w=>{const b=document.createElement('button');b.textContent=w;b.onclick=()=>lap('mandar='+encodeURIComponent(w));ul.appendChild(b)})}
 if(!pauIni&&j.pau){pauIni=true;PAUSA=j.pau/1000;$('pausa').value=PAUSA;$('pv').textContent=PAUSA}
 $('inet').textContent=j.in?'Internet ✔ ('+j.ss+')':(!j.ss?'Sin WiFi configurado':(j.sb?'Buscando '+j.ss+'...':(j.pe?'Sin internet ahora (se conecta solo cuando escriben). ¿Está prendido '+j.ss+'?':'Se usa solo con la lapicera activada')));
 if(j.ss&&!$('wss').value)$('wss').value=j.ss;
}

pintar();pintarEstados();
try{if(!localStorage.getItem('vistoAyuda'))abrirAyuda()}catch(e){}
setInterval(()=>{if($('ajustes').style.display==='flex')pintarEstados()},1500);
</script></body></html>
)HTML";

const char MANIFEST[] PROGMEM = R"JSON({
 "name":"Mind Search","short_name":"Mind Search","start_url":"/","scope":"/",
 "display":"standalone","background_color":"#ffffff","theme_color":"#ffffff",
 "icons":[{"src":"/icono.png","sizes":"180x180","type":"image/png","purpose":"any"}]
})JSON";
