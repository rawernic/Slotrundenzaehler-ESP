#include "html_content.h"

//////////////////////////////////////////////////////////////////////////////////////////
// Favicon (SVG - Rundenzaehler Logo)
//////////////////////////////////////////////////////////////////////////////////////////

const char FAVICON_SVG[] PROGMEM = R"(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
  <circle cx="50" cy="50" r="50" fill="#000000"/>
  <circle cx="50" cy="50" r="45" fill="none" stroke="#ff0000" stroke-width="7"/>
  <text x="50" y="70" font-family="Arial, sans-serif" font-size="60" font-weight="bold" fill="#ff0000" text-anchor="middle">R</text>
</svg>
)";

/////////////////////////////////////////////////////////////////////////////////////////
// Swagger API Dokumentation
//////////////////////////////////////////////////////////////////////////////////////////

const char* SWAGGER_JSON = "{\"swagger\":\"2.0\",\"info\":{\"description\":\"This is a sample server Petstore server.\",\"version\":\"1.0.0\",\"title\":\"IoT application\"},\"host\":\"192.168.178.63\",\"tags\":[{\"name\":\"Temperature\",\"description\":\"Getting temperature measurements\"}],\"paths\":{\"/temperature\":{\"get\":{\"tags\":[\"Temperature\"],\"summary\":\"Endpoint for getting temperature measurements\",\"description\":\"\",\"operationId\":\"getTemperature\",\"responses\":{\"200\":{\"description\":\"A list of temperature measurements\",\"schema\":{\"$ref\":\"#/definitions/temperatureMeasurement\"}}}}}},\"definitions\":{\"temperatureMeasurement\":{\"type\":\"object\",\"properties\":{\"value\":{\"type\":\"string\"},\"timestamp\":{\"type\":\"string\"}}}}}";

const char* SWAGGER_UI = "<!DOCTYPE html><html><head> <meta charset=\"UTF-8\"> <meta http-equiv=\"x-ua-compatible\" content=\"IE=edge\"> <title>Swagger UI</title> <link href='https://cdnjs.cloudflare.com/ajax/libs/meyer-reset/2.0/reset.min.css' media='screen' rel='stylesheet' type='text/css'/> <link href='https://cdnjs.cloudflare.com/ajax/libs/swagger-ui/2.2.10/css/screen.css' media='screen' rel='stylesheet' type='text/css'/> <script>if (typeof Object.assign !='function'){(function (){Object.assign=function (target){'use strict'; if (target===undefined || target===null){throw new TypeError('Cannot convert undefined or null to object');}var output=Object(target); for (var index=1; index < arguments.length; index++){var source=arguments[index]; if (source !==undefined && source !==null){for (var nextKey in source){if (Object.prototype.hasOwnProperty.call(source, nextKey)){output[nextKey]=source[nextKey];}}}}return output;};})();}</script> <script src='https://cdnjs.cloudflare.com/ajax/libs/jquery/1.8.0/jquery-1.8.0.min.js' type='text/javascript'></script> <script>(function(b){b.fn.slideto=function(a){a=b.extend({slide_duration:\"slow\",highlight_duration:3E3,highlight:true,highlight_color:\"#FFFF99\"},a);return this.each(function(){obj=b(this);b(\"body\").animate({scrollTop:obj.offset().top},a.slide_duration,function(){a.highlight&&b.ui.version&&obj.effect(\"highlight\",{color:a.highlight_color},a.highlight_duration)})})}})(jQuery); </script> <script>jQuery.fn.wiggle=function(o){var d={speed:50,wiggles:3,travel:5,callback:null};var o=jQuery.extend(d,o);return this.each(function(){var cache=this;var wrap=jQuery(this).wrap(' <div class=\"wiggle-wrap\"></div>').css(\"position\",\"relative\");var calls=0;for(i=1;i<=o.wiggles;i++){jQuery(this).animate({left:\"-=\"+o.travel},o.speed).animate({left:\"+=\"+o.travel*2},o.speed*2).animate({left:\"-=\"+o.travel},o.speed,function(){calls++;if(jQuery(cache).parent().hasClass('wiggle-wrap')){jQuery(cache).parent().replaceWith(cache);}if(calls==o.wiggles&&jQuery.isFunction(o.callback)){o.callback();}});}});}; </script> <script src='https://cdnjs.cloudflare.com/ajax/libs/jquery.ba-bbq/1.2.1/jquery.ba-bbq.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/handlebars.js/4.0.5/handlebars.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/lodash-compat/3.10.1/lodash.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/backbone.js/1.1.2/backbone-min.js' type='text/javascript'></script> <script>Backbone.View=(function(View){return View.extend({constructor: function(options){this.options=options ||{}; View.apply(this, arguments);}});})(Backbone.View); </script> <script src='https://cdnjs.cloudflare.com/ajax/libs/swagger-ui/2.2.10/swagger-ui.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/highlight.js/9.10.0/highlight.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/highlight.js/9.10.0/languages/json.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/json-editor/0.7.28/jsoneditor.min.js' type='text/javascript'></script> <script src='https://cdnjs.cloudflare.com/ajax/libs/marked/0.3.6/marked.min.js' type='text/javascript'></script> <script type=\"text/javascript\">$(function (){url=\"http://192.168.178.63/swagger.json\"; hljs.configure({highlightSizeThreshold: 5000}); window.swaggerUi=new SwaggerUi({url: url, dom_id: \"swagger-ui-container\", supportedSubmitMethods: ['get', 'post', 'put', 'delete', 'patch'], validatorUrl: null, onComplete: function(swaggerApi, swaggerUi){}, onFailure: function(data){log(\"Unable to Load SwaggerUI\");}, docExpansion: \"none\", jsonEditor: false, defaultModelRendering: 'schema', showRequestHeaders: false, showOperationIds: false}); window.swaggerUi.load(); function log(){if ('console' in window){console.log.apply(console, arguments);}}}); </script></head> <body class=\"swagger-section\"><div id='header'><div class=\"swagger-ui-wrap\"> <a id=\"logo\" href=\"http://swagger.io\"><img class=\"logo__img\" alt=\"swagger\" height=\"30\" width=\"30\" src=\"https://cdnjs.cloudflare.com/ajax/libs/swagger-ui/2.2.10/images/logo_small.png\"/><span class=\"logo__title\">swagger</span></a><form id='api_selector'></form></div></div><div id=\"message-bar\" class=\"swagger-ui-wrap\" data-sw-translate>&nbsp;</div><div id=\"swagger-ui-container\" class=\"swagger-ui-wrap\"></div></body></html>";

//////////////////////////////////////////////////////////////////////////////////////////
// Hauptseite HTML
//////////////////////////////////////////////////////////////////////////////////////////

const char MAIN_PAGE[] PROGMEM = R"=="==(
<!DOCTYPE html>
<html>
<HEAD>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no, viewport-fit=cover">
    <title>Rundenzaehler</title>

    <!-- iOS/iPad Vollbild/Standalone Modus -->
    <meta name="apple-mobile-web-app-capable" content="yes">
    <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
    <meta name="apple-mobile-web-app-title" content="Rundenzähler">

    <!-- Chrome/Android Vollbild -->
    <meta name="mobile-web-app-capable" content="yes">
    <meta name="theme-color" content="#000000">

    <!-- PWA Manifest -->
    <link rel="manifest" href="data:application/json;base64,eyJuYW1lIjoiUnVuZGVuesOkaGxlciIsInNob3J0X25hbWUiOiJSdW5kZW56w6RobGVyIiwic3RhcnRfdXJsIjoiLyIsImRpc3BsYXkiOiJmdWxsc2NyZWVuIiwiYmFja2dyb3VuZF9jb2xvciI6IiMwMDAwMDAiLCJ0aGVtZV9jb2xvciI6IiNmZjAwMDAiLCJpY29ucyI6W3sic3JjIjoiL2Zhdmljb24uc3ZnIiwic2l6ZXMiOiJhbnkiLCJ0eXBlIjoiaW1hZ2Uvc3ZnK3htbCJ9XX0=">

    <!-- Icons -->
    <link rel="icon" href="/favicon.svg" type="image/svg+xml">
    <link rel="apple-touch-icon" href="/favicon.svg">

    <link href="https://fonts.googleapis.com/icon?family=Material+Icons" rel="stylesheet">
    <link rel="stylesheet"
          href="https://fonts.googleapis.com/css2?family=Material+Symbols+Outlined:opsz,wght,FILL,GRAD@20..48,100..700,0..1,-50..200" />
</HEAD>

<STYLE>

/* Vollbild-Modus Optimierungen für iOS/iPad */
html {
    width: 100%;
    height: 100%;
    overflow: auto;
    -webkit-overflow-scrolling: touch;
}

body {
    background-color: #000000;
    margin: 0px 0px;
    padding: 0px 0px;
    /* Safe Area für Notch/Ränder im Vollbildmodus */
    padding-top: env(safe-area-inset-top);
    padding-bottom: env(safe-area-inset-bottom);
    padding-left: env(safe-area-inset-left);
    padding-right: env(safe-area-inset-right);
    min-height: 100vh;
    min-height: -webkit-fill-available;
}

/* Graustufen-Hintergrundbild mit dunkler Überlagerung für gute Lesbarkeit.
   Eigenes fixiertes Element statt background-attachment: fixed (funktioniert auf iOS nicht) */
body::before {
    content: "";
    position: fixed;
    top: 0; left: 0; right: 0; bottom: 0;
    z-index: -1;
    background-image: linear-gradient(rgba(0,0,0,0.55), rgba(0,0,0,0.55)), url("/bg.jpg?v=2");
    background-size: cover;
    background-position: center center;
    background-repeat: no-repeat;
}

.bildnachweis {
    position: fixed;
    right: 6px;
    bottom: calc(4px + env(safe-area-inset-bottom));
    font-family: Arial, Helvetica, sans-serif;
    font-size: 11px;
    color: rgba(255,255,255,0.4);
    pointer-events: none;
}

.html{
    width = 100%;
    margin: 0px 0px;
}

.card{
     min-width: 500px;
     min-height: 400px;
     background: rgba(0,0,0,0.5);
     border: 3px solid #ff0000;
     box-sizing: border-box;
     font-family: Arial, Helvetica, sans-serif;
     font-size: 40px;
     color: #FFF;
     box-shadow: 0px 2px 18px -4px rgba(0,0,0,0.75);
     padding: 10px 12px;
     margin: 3px 3px;
  border-radius: 12px;
}

.headcard{
    width = 100%;
     background: rgba(0,0,0,0.5);
     border: 3px solid #ff0000;
     box-sizing: border-box;
     font-family: Arial, Helvetica, sans-serif;
     color: #ff0000;
     box-shadow: 0px 2px 18px -4px rgba(0,0,0,0.75);
     padding: 0px 12px;
     margin: 3px 3px;
  border-radius: 12px;
}

table, tr, td, th {
  vertical-align: middle;
  horizontal-align: middle;
  color: #FFF;
  text-align: left;
  font-family: Arial, Helvetica, sans-serif;
  margin: 0px 0px;
}
table {
  width: 100%
}
td {
  font-size: 35px;
}
th {
  font-size: 50px;
  background: transparent;
}
tr {
  width: 100%
}
.td-left {
  text-align: left;
}
.td-right {
  text-align: right;
}
.td-center {
  text-align: center;
}
.background_bild2 {
  background-image: url("http://192.168.178.69/capture");
  background-clip: padding-box;
  background-origin: padding-box
  box-sizing: border-box;
  background-repeat: no-repeat;
  background-position: center center;
}
input{
  border-radius: 12px;
  font-size: 30px;
  padding: 15px 32px;
  text-align: center;
  text-decoration: none;
  display: inline-block;
     margin: 0px 20px;
}
.button {
  border-radius: 12px;
  font-size: 36px;
  background-color: rgba(0,0,0,0.6);
  border: 2px solid #ff0000;
     box-sizing: border-box;
     font-family: Arial, Helvetica, sans-serif;
     color: #FFF;
     box-shadow: 0px 2px 18px -4px rgba(0,0,0,0.75);
  color: white;
  text-decoration: none;
  display: inline-flex;
    align-items: center;
    justify-content: space-around;
  margin: 10px 8px;
  padding:4px 10px;
}
.material-button {
  vertical-align:middle;
  border: 0px solid transparent;
  background-color: transparent;
  color: white;
  text-align: center;
  text-decoration: none;
}
.nbsp  { font-size: 10px; }
.links  { float: left; width: 50%; }
.float_links  { float: left; }
.rechts { float: right; }
.material-symbols-outlined {
  font-variation-settings:
  'FILL' 0,
  'wght' 600,
  'GRAD' 200,
  'opsz' 48;
  background-color: transparent;
  color: #ff0000;
}

/* The Modal (background) */
.modal {
  display: none;
  position: fixed;
  z-index: 1;
  padding-top: 200px;
  left: 0;
  top: 0;
  width: 100%;
  height: 100%;
  overflow: auto;
  background-color: rgb(0,0,0);
  background-color: rgba(0,0,0,0.4);
}

/* Modal Content */
.modal-content {
  margin: auto;
  padding: 20px;
  border: 3px solid #ff0000;
  width: 60%;
     background: #000000;
  background-color: #000000;
     box-sizing: border-box;
     font-family: Arial, Helvetica, sans-serif;
     font-size: 40px;
     color: #FFF;
     box-shadow: 0px 2px 18px -4px rgba(0,0,0,0.75);
     padding: 10px 15px;
     margin: 8px 8px;
  border-radius: 12px;
}

/* The Close Button */
.close {
  color: #aaaaaa;
  float: right;
  font-size: 28px;
  font-weight: bold;
}

.close:hover,
.close:focus {
  color: #000;
  text-decoration: none;
  cursor: pointer;
}

i.md40px { font-size: 40px; }
i.md50px { font-size: 44px; }
i.md60px { font-size: 60px; }

.lap-history {
  color: #ff0000;
}

.leading-lane {
  background-color: #00aa00 !important;
}
</STYLE>

<BODY>

<CENTER>

<TABLE>
<TR><TD><div class="headcard">

<TABLE>
  <col style="width:40%">
  <col style="width:10%">
  <col style="width:10%">
  <col style="width:40%">
<TR>
<TH><span id="modus"></span></TH>
<TH class="td-center"><button class="material-button" onclick="togglePlayPause()">
            <i class="material-symbols-outlined md60px" id="playPauseIcon" style="color: #00ff00;">play_circle</i>
    </button></TH>
<TH class="td-center"><button class="material-button" onclick="resetLanes()">
            <i class="material-symbols-outlined md60px" id="stopIcon" style="color: #ff0000;">stop_circle</i>
    </button></TH>
<TH class="td-right"><span id="message"></span></TH>
</TR>
</TABLE>
</TD></TR>
</TABLE>

<TABLE>
<TR><TD><div id="background_bild2" class="card background_bild2"/>
<TABLE>
  <col style="width:20%">
  <col style="width:60%">
  <col style="width:20%">
<TR id="lane1_header_row"><TH class="td-left"><span id="lane1_lap_count">0</span></TH>
    <TH class="td-center"><span id="fahrer_1"></span></TH>
    <TH class="td-right"><span id="lane1_last_lap">0.000</span></TH></TR>
<TR><TD class="nbsp">&nbsp</TD></TR>
</TABLE>
<TABLE>
  <col style="width:33%">
  <col style="width:34%">
  <col style="width:33%">
<TR><TD>Gesamt</TD>
    <TD class="td-center"><span id="lane1_total_time">0.000</span></TD>
    <TD class="td-right"><span id="lane1_lap_part_0">0.000</span></TD></TR>
<TR><TD>Best</TD>
    <TD class="td-center"><span id="lane1_fast_lap">0.000</span></TD>
    <TD class="td-right"><span id="lane1_lap_part_1">0.000</span></TD></TR>
<TR><TD>Schnitt</TD>
    <TD class="td-center"><span id="lane1_average_lap">0.000</span></TD>
    <TD class="td-right"><span id="lane1_lap_part_2">0.000</span></TD></TR>
<TR><TD class="nbsp">&nbsp</TD></TR>
</TABLE>
<TABLE>
  <col style="width:33%">
  <col style="width:34%">
  <col style="width:33%">
<TR><TD class="td-center"><span class="lap-history" id="lane1_lap0">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap5">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap10">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane1_lap1">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap6">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap11">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane1_lap2">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap7">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap12">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane1_lap3">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap8">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap13">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane1_lap4">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap9">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane1_lap14">0.000</span></TD></TR>
</TABLE>

</TD><TD><div class="card">

<TABLE>
  <col style="width:20%">
  <col style="width:60%">
  <col style="width:20%">
<TR id="lane2_header_row"><TH class="td-left"><span id="lane2_lap_count">0</span></TH>
    <TH class="td-center"><span id="fahrer_2"></span></TH>
    <TH class="td-right"><span id="lane2_last_lap">0.000</span></TH></TR>
<TR><TD class="nbsp">&nbsp</TD></TR>
</TABLE>
<TABLE>
  <col style="width:33%">
  <col style="width:34%">
  <col style="width:33%">
<TR><TD>Gesamt</TD>
    <TD class="td-center"><span id="lane2_total_time">0.000</span></TD>
    <TD class="td-right"><span id="lane2_lap_part_0">0.000</span></TD></TR>
<TR><TD>Best</TD>
    <TD class="td-center"><span id="lane2_fast_lap">0.000</span></TD>
    <TD class="td-right"><span id="lane2_lap_part_1">0.000</span></TD></TR>
<TR><TD>Schnitt</TD>
    <TD class="td-center"><span id="lane2_average_lap">0.000</span></TD>
    <TD class="td-right"><span id="lane2_lap_part_2">0.000</span></TD></TR>
<TR><TD class="nbsp">&nbsp</TD></TR>
</TABLE>
<TABLE>
  <col style="width:33%">
  <col style="width:34%">
  <col style="width:33%">
<TR><TD class="td-center"><span class="lap-history" id="lane2_lap0">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap5">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap10">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane2_lap1">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap6">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap11">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane2_lap2">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap7">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap12">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane2_lap3">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap8">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap13">0.000</span></TD></TR>
<TR><TD class="td-center"><span class="lap-history" id="lane2_lap4">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap9">0.000</span></TD>
    <TD class="td-center"><span class="lap-history" id="lane2_lap14">0.000</span></TD></TR>
</TABLE>
</TABLE>

<div class="float_links"> <button class="button" id="fahrer1Btn">
  <i class="material-symbols-outlined md50px">face</i>
  <i>&nbsp</i>
Fahrer1</button> </div>
<div class="float_links"> <button class="button" id="minutenBtn">
  <i class="material-symbols-outlined md50px" id="modusIconMinuten">alarm</i>
  <i>&nbsp</i>
5 Minuten</button> </div>
<div class="float_links"> <button class="button" id="rundenBtn">
  <i class="material-symbols-outlined md50px" id="modusIconRunden">update</i>
  <i>&nbsp</i>
20 Runden</button> </div>
<div class="float_links"> <button class="button" onclick="resetLanes()">
  <i class="material-symbols-outlined md50px">speed</i>
  <i>&nbsp</i>
Schnellste Runde</button> </div>
<div class="float_links"> <button class="button" onclick="updateBild2()">
  <i class="material-symbols-outlined md50px" id="modusIconTraining">all_inclusive</i>
  <i>&nbsp</i>
Training</button> </div>
<div class="float_links"> <button class="button" id="fahrer2Btn">
  <i class="material-symbols-outlined md50px">face</i>
  <i>&nbsp</i>
Fahrer2</button> </div>
<div class="float_links"> <button class="button" id="audioStatusBtn" onclick="toggleAudio()" title="Audio aktivieren/deaktivieren">
  <i class="material-symbols-outlined md50px" id="audioIcon" style="color: #ff0000;">volume_off</i>
  <i>&nbsp</i>
Audio</button> </div>
<div class="float_links"> <button class="button" onclick="window.location.href='/wifi/config'" title="WiFi Konfiguration">
  <i class="material-symbols-outlined md50px" id="wifiIcon" style="color: #ff0000;">wifi</i>
  <i>&nbsp</i>
WiFi</button> </div>

<!-- The Modal - Fahrer 1 -->
<div id="myModalFahrer1" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputFahrer1">Fahrer 1:</label>
    <input id=inputFahrer1 type="text" maxlength="15" width=100px ></input>
    <button id="setNameFahrer1Btn" class="button" onclick="setFahrer1">Speichern</button>
  </div>
</div>

<!-- The Modal - Fahrer 2 -->
<div id="myModalFahrer2" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputFahrer2">Fahrer 2:</label>
    <input id=inputFahrer2 type="text" maxlength="15"></input>
    <button id="setNameFahrer2Btn" class="button" onclick="setFahrer2">Speichern</button>
  </div>
</div>

<!-- The Modal - Rundenzahl -->
<div id="myModalRunden" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputRunden">Anzahl Runden:</label>
    <input id=inputRunden type="number" min="1" max="999" value="20"></input>
    <button id="setRundenBtn" class="button" onclick="setRunden">Speichern</button>
  </div>
</div>

<!-- The Modal - Minuten -->
<div id="myModalMinuten" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputMinuten">Anzahl Minuten:</label>
    <input id=inputMinuten type="number" min="1" max="999" value="5"></input>
    <button id="setMinutenBtn" class="button" onclick="setMinuten">Speichern</button>
  </div>
</div>

<div class="bildnachweis">Foto: Tony Harrison, CC BY-SA 2.0, via Wikimedia Commons</div>

</BODY>

<SCRIPT>

var lastRaceFinishedState = false;

// =========================================================================
// iOS/iPad Audio-Unterstützung - AudioContext muss durch User-Touch aktiviert werden
// =========================================================================

var audioContext = null;
var audioInitialized = false;

// AudioContext initialisieren (iOS-kompatibel)
function initAudioContext() {
  if (!audioContext) {
    try {
      audioContext = new (window.AudioContext || window.webkitAudioContext)();
      console.log("AudioContext erstellt");
    } catch(e) {
      console.error("AudioContext nicht unterstützt:", e);
      return false;
    }
  }

  // iOS: AudioContext entsperren durch User-Interaktion
  if (audioContext.state === 'suspended') {
    console.log("AudioContext ist suspended, versuche zu entsperren...");
    audioContext.resume().then(() => {
      console.log("AudioContext entsperrt!");
      audioInitialized = true;
      // Stummer Ton zum Aktivieren
      playSilentSound();
    }).catch(e => {
      console.error("AudioContext entsperren fehlgeschlagen:", e);
    });
  } else {
    audioInitialized = true;
  }

  return true;
}

// Stummer Ton zum Aktivieren des AudioContext (iOS Workaround)
function playSilentSound() {
  if (!audioContext) return;

  try {
    var oscillator = audioContext.createOscillator();
    var gainNode = audioContext.createGain();

    oscillator.connect(gainNode);
    gainNode.connect(audioContext.destination);

    gainNode.gain.value = 0.001; // Fast stumm
    oscillator.frequency.value = 440;

    oscillator.start(audioContext.currentTime);
    oscillator.stop(audioContext.currentTime + 0.01);
  } catch(e) {
    console.log("Silent sound fehlgeschlagen:", e);
  }
}

// Glocken-Sound erzeugen (iOS-kompatibel)
function playBell() {
  // AudioContext initialisieren falls noch nicht geschehen
  if (!audioContext) {
    initAudioContext();
  }

  // iOS: Resume falls suspended
  if (audioContext && audioContext.state === 'suspended') {
    audioContext.resume().then(() => {
      playBellInternal();
    });
  } else {
    playBellInternal();
  }
}

function playBellInternal() {
  try {
    if (!audioContext) {
      console.log("AudioContext nicht verfügbar");
      return;
    }

    // Erste Glocke
    playBellTone(audioContext, 800, 0, 0.3);
    // Zweite Glocke
    playBellTone(audioContext, 1000, 0.3, 0.3);
    // Dritte Glocke
    playBellTone(audioContext, 1200, 0.6, 0.5);

    console.log("🔔 Glocke erklingt - Rennen beendet!");

    // Visuelles Feedback falls Sound nicht hörbar
    showSoundNotification("🔔 Rennen beendet!");
  } catch(e) {
    console.error("Audio-Fehler:", e);
    showSoundNotification("🔔 Rennen beendet!");
  }
}

function playBellTone(context, frequency, startTime, duration) {
  var oscillator = context.createOscillator();
  var gainNode = context.createGain();

  oscillator.connect(gainNode);
  gainNode.connect(context.destination);

  oscillator.frequency.value = frequency;
  oscillator.type = 'sine';

  gainNode.gain.setValueAtTime(0.4, context.currentTime + startTime);
  gainNode.gain.exponentialRampToValueAtTime(0.01, context.currentTime + startTime + duration);

  oscillator.start(context.currentTime + startTime);
  oscillator.stop(context.currentTime + startTime + duration);
}

// Fanfare-Sound für neue schnellste Runde (iOS-kompatibel)
function playFastestLapSound() {
  // AudioContext initialisieren falls noch nicht geschehen
  if (!audioContext) {
    initAudioContext();
  }

  // iOS: Resume falls suspended
  if (audioContext && audioContext.state === 'suspended') {
    audioContext.resume().then(() => {
      playFastestLapSoundInternal();
    });
  } else {
    playFastestLapSoundInternal();
  }
}

function playFastestLapSoundInternal() {
  try {
    if (!audioContext) {
      console.log("AudioContext nicht verfügbar");
      return;
    }

    // Aufsteigende Fanfare mit mehr Tönen
    playFanfareTone(audioContext, 523, 0, 0.15);      // C
    playFanfareTone(audioContext, 659, 0.15, 0.15);   // E
    playFanfareTone(audioContext, 784, 0.3, 0.15);    // G
    playFanfareTone(audioContext, 1047, 0.45, 0.4);   // C (höher) - länger

    console.log("🎺 Neue schnellste Runde!");

    // Visuelles Feedback
    showSoundNotification("🎺 Neue Bestzeit!");
  } catch(e) {
    console.error("Audio-Fehler:", e);
    showSoundNotification("🎺 Neue Bestzeit!");
  }
}

function playFanfareTone(context, frequency, startTime, duration) {
  var oscillator = context.createOscillator();
  var gainNode = context.createGain();

  oscillator.connect(gainNode);
  gainNode.connect(context.destination);

  oscillator.frequency.value = frequency;
  oscillator.type = 'triangle';  // Weicherer Klang

  gainNode.gain.setValueAtTime(0.3, context.currentTime + startTime);
  gainNode.gain.exponentialRampToValueAtTime(0.01, context.currentTime + startTime + duration);

  oscillator.start(context.currentTime + startTime);
  oscillator.stop(context.currentTime + startTime + duration);
}

// Visuelles Feedback wenn Sound nicht hörbar (z.B. iOS stumm)
function showSoundNotification(message) {
  // Nutze bestehendes message Element
  var messageEl = document.getElementById("message");
  if (messageEl) {
    var oldText = messageEl.innerHTML;
    messageEl.innerHTML = message;
    messageEl.style.color = "#00ff00";
    messageEl.style.fontWeight = "bold";

    setTimeout(() => {
      messageEl.innerHTML = oldText;
      messageEl.style.color = "";
      messageEl.style.fontWeight = "";
    }, 2000);
  }
}

// Audio beim ersten Touch aktivieren (iOS Workaround)
document.addEventListener('touchstart', function() {
  if (!audioInitialized) {
    console.log("Touch erkannt - initialisiere Audio...");
    initAudioContext();
    updateAudioStatusIcon();
  }
}, { once: true });

// Audio auch bei erstem Click aktivieren (Desktop/iPad mit Maus)
document.addEventListener('click', function() {
  if (!audioInitialized) {
    console.log("Click erkannt - initialisiere Audio...");
    initAudioContext();
    updateAudioStatusIcon();
  }
}, { once: true });

// Audio-Status-Icon aktualisieren
function updateAudioStatusIcon() {
  var icon = document.getElementById("audioIcon");
  if (!icon) return;

  if (audioContext && audioContext.state === 'running' && audioInitialized) {
    icon.textContent = "volume_up";
    icon.style.color = "#00ff00";
    icon.title = "Audio aktiv";
  } else {
    icon.textContent = "volume_off";
    icon.style.color = "#ff0000";
    icon.title = "Audio inaktiv - Tippen zum Aktivieren";
  }
}

// Audio manuell aktivieren/deaktivieren
function toggleAudio() {
  if (!audioContext) {
    initAudioContext();
  } else if (audioContext.state === 'suspended') {
    audioContext.resume().then(() => {
      console.log("Audio aktiviert!");
      audioInitialized = true;
      updateAudioStatusIcon();
      // Test-Sound abspielen
      playBellTone(audioContext, 800, 0, 0.2);
    });
  } else if (audioContext.state === 'running') {
    audioContext.suspend().then(() => {
      console.log("Audio deaktiviert!");
      updateAudioStatusIcon();
    });
  }

  updateAudioStatusIcon();
}

// =========================================================================
// Lane Header Highlighting - grüne Zeile bei neuer Runde
// =========================================================================

function highlightLaneHeader(rowId) {
  var row = document.getElementById(rowId);
  if (!row) return;

  // Speichere ursprüngliche Farbe
  var cells = row.getElementsByTagName('TH');
  var originalColors = [];

  for (var i = 0; i < cells.length; i++) {
    originalColors[i] = cells[i].style.backgroundColor || '';
    cells[i].style.backgroundColor = '#00ff00';
    cells[i].style.transition = 'background-color 0.3s';
  }

  // Nach 1 Sekunde zurück zur ursprünglichen Farbe
  setTimeout(function() {
    for (var i = 0; i < cells.length; i++) {
      cells[i].style.backgroundColor = originalColors[i];
    }
  }, 1000);
}

// =========================================================================
// Führende Lane grün anzeigen
// =========================================================================

function updateLeadingLane(lane1LapCount, lane2LapCount) {
  var lane1Row = document.getElementById('lane1_header_row');
  var lane2Row = document.getElementById('lane2_header_row');

  if (!lane1Row || !lane2Row) return;

  var lane1Cells = lane1Row.getElementsByTagName('TH');
  var lane2Cells = lane2Row.getElementsByTagName('TH');

  // Entferne zuerst die leading-lane Klasse von beiden
  for (var i = 0; i < lane1Cells.length; i++) {
    lane1Cells[i].classList.remove('leading-lane');
  }
  for (var i = 0; i < lane2Cells.length; i++) {
    lane2Cells[i].classList.remove('leading-lane');
  }

  // Füge die Klasse nur der führenden Lane hinzu
  if (lane1LapCount > lane2LapCount) {
    for (var i = 0; i < lane1Cells.length; i++) {
      lane1Cells[i].classList.add('leading-lane');
    }
  } else if (lane2LapCount > lane1LapCount) {
    for (var i = 0; i < lane2Cells.length; i++) {
      lane2Cells[i].classList.add('leading-lane');
    }
  }
  // Wenn beide gleich sind, bleibt alles normal
}

// Audio-Status beim Laden prüfen
window.addEventListener('load', function() {
  updateAudioStatusIcon();
});

// =========================================================================

// Get the modal
var modalFahrer1 = document.getElementById("myModalFahrer1");
var modalFahrer2 = document.getElementById("myModalFahrer2");
var modalRunden = document.getElementById("myModalRunden");
var modalMinuten = document.getElementById("myModalMinuten");

// Get the button that opens the modal
var btn1 = document.getElementById("fahrer1Btn");
var btn2 = document.getElementById("fahrer2Btn");
var btnRunden = document.getElementById("rundenBtn");
var btnMinuten = document.getElementById("minutenBtn");

btn1.onclick = function() {
  modalFahrer1.style.display = "block";
  document.getElementById("inputFahrer1").focus();
}

btn2.onclick = function() {
  modalFahrer2.style.display = "block";
  document.getElementById("inputFahrer2").focus();
}

btnRunden.onclick = function() {
  modalRunden.style.display = "block";
  document.getElementById("inputRunden").focus();
  document.getElementById("inputRunden").select();
}

btnMinuten.onclick = function() {
  modalMinuten.style.display = "block";
  document.getElementById("inputMinuten").focus();
  document.getElementById("inputMinuten").select();
}

window.onclick = function(event) {
  if (event.target == modalFahrer1) {
    modalFahrer1.style.display = "none";
  }
  if (event.target == modalFahrer2) {
    modalFahrer2.style.display = "none";
  }
  if (event.target == modalRunden) {
    modalRunden.style.display = "none";
  }
  if (event.target == modalMinuten) {
    modalMinuten.style.display = "none";
  }
}

var btnSaveFahrer1 = document.getElementById("setNameFahrer1Btn");
var btnSaveFahrer2 = document.getElementById("setNameFahrer2Btn");
var btnSaveRunden = document.getElementById("setRundenBtn");
var btnSaveMinuten = document.getElementById("setMinutenBtn");

btnSaveFahrer1.onclick = function() {
   document.getElementById("fahrer_1").innerHTML = document.getElementById("inputFahrer1").value;
   setFahrer();
   modalFahrer1.style.display = "none";
}
btnSaveFahrer2.onclick = function() {
   document.getElementById("fahrer_2").innerHTML = document.getElementById("inputFahrer2").value;
   setFahrer();
   modalFahrer2.style.display = "none";
}
btnSaveRunden.onclick = function() {
   toggleZielrunden();
   modalRunden.style.display = "none";
}
btnSaveMinuten.onclick = function() {
   toggleZielminuten();
   modalMinuten.style.display = "none";
}

function setFahrer() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var data = JSON.parse(this.responseText);
      document.getElementById("fahrer_1").innerHTML = data.Fahrer.name1;
      document.getElementById("fahrer_2").innerHTML = data.Fahrer.name2;
    }
  };
  const fahrer_1 = document.getElementById("inputFahrer1").value;
  const fahrer_2 = document.getElementById("inputFahrer2").value;
  xhttp.open("GET", "fahrer?fahrer1="+fahrer_1+"&fahrer2="+fahrer_2, true);
  xhttp.send();
}

function togglePlayPause() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var playPauseIcon = document.getElementById("playPauseIcon");
      if (playPauseIcon) {
        playPauseIcon.innerHTML = this.responseText;
        // Play/Pause bleibt immer grün
        playPauseIcon.style.color = "#00ff00";
      }
    }
  };
  xhttp.open("GET", "playpause", true);
  xhttp.send();
}

function resetLanes() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var playPauseIcon = document.getElementById("playPauseIcon");
      if (playPauseIcon) {
        playPauseIcon.innerHTML = this.responseText;
        // Play/Pause bleibt immer grün
        playPauseIcon.style.color = "#00ff00";
      }
      // Nach Reset ist nicht pausiert, Stop wird rot
      var stopIcon = document.getElementById("stopIcon");
      if (stopIcon) {
        stopIcon.style.color = "#ff0000";
      }
    }
  };
  xhttp.open("GET", "reset", true);
  xhttp.send();
}

function toggleZielrunden() {
  const runden = document.getElementById("inputRunden").value;

  // Validierung
  if (!runden || runden < 1 || runden > 999) {
    alert("Bitte Rundenanzahl zwischen 1 und 999 eingeben!");
    return;
  }

  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      console.log("Rundenziel gesetzt: " + runden);
    } else if (this.readyState == 4 && this.status == 400) {
      alert(this.responseText); // Zeige Fehlermeldung (z.B. "Erst Stop-Button drücken!")
    }
  };
  xhttp.open("GET", "zielrunden?runden=" + runden, true);
  xhttp.send();
}

function toggleZielminuten() {
  const minuten = document.getElementById("inputMinuten").value;

  // Validierung
  if (!minuten || minuten < 1 || minuten > 999) {
    alert("Bitte Minutenanzahl zwischen 1 und 999 eingeben!");
    return;
  }

  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      console.log("Zeitziel gesetzt: " + minuten + " Minuten");
    } else if (this.readyState == 4 && this.status == 400) {
      alert(this.responseText); // Zeige Fehlermeldung
    }
  };
  xhttp.open("GET", "zielminuten?minuten=" + minuten, true);
  xhttp.send();
}

setInterval(function() {
  updateData();
}, 1000);

function updateData() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var data = JSON.parse(this.responseText);

      document.getElementById("modus").innerHTML = data.Lane_1.modus;
      document.getElementById("message").innerHTML = data.Lane_1.message;

      // Modus-Indikatoren in Fußleiste aktualisieren
      updateModusIndicators(data.Lane_1.modus);

      // Play/Pause und Stop Button Status aktualisieren
      updatePlayStopButtons(data.Lane_1.paused);

      // Prüfe ob Rennen gerade beendet wurde
      if (data.Lane_1.raceFinished && !lastRaceFinishedState) {
        playBell();
        lastRaceFinishedState = true;
      } else if (!data.Lane_1.raceFinished) {
        lastRaceFinishedState = false;
      }

      // Prüfe ob neue schnellste Runde gefahren wurde
      if (data.Lane_1.newFastestLap || data.Lane_2.newFastestLap) {
        playFastestLapSound();
      }

      // Prüfe ob neue Runde gemessen wurde - färbe Zeile grün
      if (data.Lane_1.newLapRecorded) {
        highlightLaneHeader('lane1_header_row');
      }
      if (data.Lane_2.newLapRecorded) {
        highlightLaneHeader('lane2_header_row');
      }

      document.getElementById("fahrer_1").innerHTML = data.Lane_1.fahrer;
      document.getElementById("fahrer_2").innerHTML = data.Lane_2.fahrer;

      // Führende Lane grün anzeigen
      updateLeadingLane(data.Lane_1.lap_count, data.Lane_2.lap_count);

      document.getElementById("lane1_lap_count").innerHTML = data.Lane_1.lap_count;
      document.getElementById("lane1_total_time").innerHTML = data.Lane_1.total_time;
      document.getElementById("lane1_fast_lap").innerHTML = data.Lane_1.fast_lap;
      document.getElementById("lane1_last_lap").innerHTML = data.Lane_1.last_lap;
      document.getElementById("lane1_average_lap").innerHTML = data.Lane_1.average_lap;

      // Rückstandsanzeige mit Rundendifferenz
      var lapGap1 = data.Lane_1.lap_gap;
      if (lapGap1 > 1) {
        var lapsText1 = (lapGap1 - 1) == 1 ? "Runde" : "Runden";
        document.getElementById("lane1_lap_part_0").innerHTML = "(" + (lapGap1 - 1) + " " + lapsText1 + ") + " + data.Lane_1.lap_part_0;
      } else {
        document.getElementById("lane1_lap_part_0").innerHTML = data.Lane_1.lap_part_0;
      }
      document.getElementById("lane1_lap_part_1").innerHTML = data.Lane_1.lap_part_1;
      document.getElementById("lane1_lap_part_2").innerHTML = data.Lane_1.lap_part_2;

      for (var i = 0; i < 15; i++) {
        document.getElementById("lane1_lap"+i).innerHTML = data.Lane_1["lap"+i];
      }

      document.getElementById("lane2_lap_count").innerHTML = data.Lane_2.lap_count;
      document.getElementById("lane2_total_time").innerHTML = data.Lane_2.total_time;
      document.getElementById("lane2_fast_lap").innerHTML = data.Lane_2.fast_lap;
      document.getElementById("lane2_last_lap").innerHTML = data.Lane_2.last_lap;
      document.getElementById("lane2_average_lap").innerHTML = data.Lane_2.average_lap;

      // Rückstandsanzeige mit Rundendifferenz
      var lapGap2 = data.Lane_2.lap_gap;
      if (lapGap2 > 1) {
        var lapsText = (lapGap2 - 1) == 1 ? "Runde" : "Runden";
        document.getElementById("lane2_lap_part_0").innerHTML = "(" + (lapGap2 - 1) + " " + lapsText + ") + " + data.Lane_2.lap_part_0;
      } else {
        document.getElementById("lane2_lap_part_0").innerHTML = data.Lane_2.lap_part_0;
      }
      document.getElementById("lane2_lap_part_1").innerHTML = data.Lane_2.lap_part_1;
      document.getElementById("lane2_lap_part_2").innerHTML = data.Lane_2.lap_part_2;

      for (var i = 0; i < 15; i++) {
        document.getElementById("lane2_lap"+i).innerHTML = data.Lane_2["lap"+i];
      }
    }
  };
  xhttp.open("GET", "data", true);
  xhttp.send();
}

function toggleLed() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {}
  };
  xhttp.open("GET", "led", true);
  xhttp.send();
}

function updateBild2() {
  var url = document.getElementById("background_bild2").style["background-image","url"];
  document.getElementById("background_bild2").style["background-image","url"] = "http://192.168.178.69/capture?"+currentTime;
}

document.addEventListener("keypress", function(event) {
  if (event.key === "Enter") {
    event.preventDefault();
    document.getElementById("setNameFahrer1Btn").click();
    document.getElementById("setNameFahrer2Btn").click();
    document.getElementById("setRundenBtn").click();
    document.getElementById("setMinutenBtn").click();
  }
  if (event.key === "Escape") {
    resetLanes();
  }
  if (event.key === " ") {
    togglePlayPause();
  }
});

// =========================================================================
// Play/Pause und Stop Button Status-Überwachung
// =========================================================================

function updatePlayStopButtons(isPaused) {
  var playPauseIcon = document.getElementById("playPauseIcon");
  var stopIcon = document.getElementById("stopIcon");

  // Play/Pause Button ist IMMER grün
  if (playPauseIcon) {
    playPauseIcon.style.color = "#00ff00";
  }

  // Stop Button:
  // - Grün wenn Rennen LÄUFT (paused = false)
  // - Rot wenn Rennen PAUSIERT ist (paused = true)
  if (stopIcon) {
    if (isPaused) {
      stopIcon.style.color = "#ff0000"; // Rot = pausiert/gestoppt
    } else {
      stopIcon.style.color = "#00ff00"; // Grün = läuft
    }
  }
}

// =========================================================================
// Modus-Indikator-Überwachung
// =========================================================================

function updateModusIndicators(modusText) {
  // Alle Modus-Icons zurücksetzen auf rot
  var modusIconMinuten = document.getElementById("modusIconMinuten");
  var modusIconRunden = document.getElementById("modusIconRunden");
  var modusIconTraining = document.getElementById("modusIconTraining");

  if (modusIconMinuten) modusIconMinuten.style.color = "#ff0000";
  if (modusIconRunden) modusIconRunden.style.color = "#ff0000";
  if (modusIconTraining) modusIconTraining.style.color = "#ff0000";

  // Prüfe welcher Modus aktiv ist und färbe entsprechendes Icon grün
  if (!modusText) {
    // Kein Modus-Text → Training als Fallback grün
    if (modusIconTraining) modusIconTraining.style.color = "#00ff00";
    return;
  }

  var modusLower = modusText.toLowerCase();

  // Prüfe auf Zeitformat (mm:ss oder m:ss) - das ist der Zeitrennen-Modus
  var timePattern = /^\d{1,2}:\d{2}/;
  if (timePattern.test(modusText)) {
    // Zeit-Modus (5 Minuten) - erkannt durch Zeitformat wie "05:00" oder "5:00"
    if (modusIconMinuten) {
      modusIconMinuten.style.color = "#00ff00";
    }
  } else if (modusLower.includes("minuten") || modusLower.includes("min")) {
    // Zeit-Modus (alternative Erkennung über Text)
    if (modusIconMinuten) {
      modusIconMinuten.style.color = "#00ff00";
    }
  } else if (modusLower.includes("runden") || modusLower.includes("runde")) {
    // Runden-Modus (20 Runden)
    if (modusIconRunden) {
      modusIconRunden.style.color = "#00ff00";
    }
  } else if (modusLower.includes("training") || modusLower.includes("train")) {
    // Training-Modus (explizit)
    if (modusIconTraining) {
      modusIconTraining.style.color = "#00ff00";
    }
  } else {
    // Kein spezifischer Modus erkannt → Training als Standard/Fallback
    if (modusIconTraining) {
      modusIconTraining.style.color = "#00ff00";
    }
  }
}

// =========================================================================
// WiFi-Status-Überwachung
// =========================================================================

function updateWiFiStatus() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      try {
        var data = JSON.parse(this.responseText);
        var wifiIcon = document.getElementById("wifiIcon");

        if (wifiIcon) {
          if (data.connected) {
            // Verbunden - grün
            wifiIcon.style.color = "#00ff00";
            wifiIcon.title = "WiFi verbunden: " + data.ssid;
          } else {
            // Nicht verbunden - rot
            wifiIcon.style.color = "#ff0000";
            wifiIcon.title = "WiFi nicht verbunden - Klick zum Konfigurieren";
          }
        }
      } catch(e) {
        console.log("WiFi-Status Fehler:", e);
      }
    }
  };
  xhttp.open("GET", "/wifi/status", true);
  xhttp.send();
}

// WiFi-Status beim Laden prüfen
window.addEventListener('load', function() {
  updateWiFiStatus();
});

// WiFi-Status alle 30 Sekunden aktualisieren
setInterval(updateWiFiStatus, 30000);

</SCRIPT>
</html>
)=="==";

//////////////////////////////////////////////////////////////////////////////////////////
// WiFi Konfigurationsseite
//////////////////////////////////////////////////////////////////////////////////////////

const char WIFI_CONFIG_PAGE[] PROGMEM = R"=="==(
<!DOCTYPE html>
<html lang="de">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no, viewport-fit=cover">
    <title>WiFi Konfiguration - Rundenzähler</title>

    <!-- iOS/iPad Vollbild/Standalone Modus -->
    <meta name="apple-mobile-web-app-capable" content="yes">
    <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
    <meta name="apple-mobile-web-app-title" content="WiFi Setup">

    <!-- Chrome/Android Vollbild -->
    <meta name="mobile-web-app-capable" content="yes">
    <meta name="theme-color" content="#667eea">

    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
            padding: 20px;
        }

        .container {
            background: white;
            border-radius: 20px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
            max-width: 500px;
            width: 100%;
            padding: 40px;
        }

        h1 {
            color: #333;
            font-size: 28px;
            margin-bottom: 10px;
            text-align: center;
        }

        .subtitle {
            color: #666;
            text-align: center;
            margin-bottom: 30px;
            font-size: 14px;
        }

        .status {
            padding: 15px;
            border-radius: 10px;
            margin-bottom: 20px;
            font-size: 14px;
            display: none;
        }

        .status.info {
            background: #e3f2fd;
            color: #1976d2;
            border-left: 4px solid #1976d2;
        }

        .status.success {
            background: #e8f5e9;
            color: #388e3c;
            border-left: 4px solid #388e3c;
        }

        .status.error {
            background: #ffebee;
            color: #c62828;
            border-left: 4px solid #c62828;
        }

        .form-group {
            margin-bottom: 25px;
        }

        label {
            display: block;
            color: #555;
            font-size: 14px;
            font-weight: 500;
            margin-bottom: 8px;
        }

        input[type="text"],
        input[type="password"],
        select {
            width: 100%;
            padding: 12px 15px;
            border: 2px solid #e0e0e0;
            border-radius: 10px;
            font-size: 16px;
            transition: all 0.3s;
            background: white;
        }

        input:focus,
        select:focus {
            outline: none;
            border-color: #667eea;
            box-shadow: 0 0 0 3px rgba(102,126,234,0.1);
        }

        .btn {
            width: 100%;
            padding: 14px;
            border: none;
            border-radius: 10px;
            font-size: 16px;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.3s;
            margin-top: 10px;
        }

        .btn-primary {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
        }

        .btn-primary:hover {
            transform: translateY(-2px);
            box-shadow: 0 10px 20px rgba(102,126,234,0.3);
        }

        .btn-secondary {
            background: #f5f5f5;
            color: #666;
        }

        .btn-secondary:hover {
            background: #e0e0e0;
        }

        .btn:disabled {
            opacity: 0.6;
            cursor: not-allowed;
        }

        .network-list {
            max-height: 200px;
            overflow-y: auto;
            border: 2px solid #e0e0e0;
            border-radius: 10px;
            margin-bottom: 20px;
        }

        .network-item {
            padding: 12px 15px;
            border-bottom: 1px solid #f0f0f0;
            cursor: pointer;
            display: flex;
            justify-content: space-between;
            align-items: center;
            transition: background 0.2s;
        }

        .network-item:hover {
            background: #f5f5f5;
        }

        .network-item:last-child {
            border-bottom: none;
        }

        .network-name {
            font-weight: 500;
            color: #333;
        }

        .network-strength {
            color: #666;
            font-size: 12px;
        }

        .signal-icon {
            margin-right: 10px;
        }

        .loader {
            border: 3px solid #f3f3f3;
            border-top: 3px solid #667eea;
            border-radius: 50%;
            width: 30px;
            height: 30px;
            animation: spin 1s linear infinite;
            margin: 20px auto;
        }

        @keyframes spin {
            0% { transform: rotate(0deg); }
            100% { transform: rotate(360deg); }
        }

        .current-wifi {
            background: #f8f9fa;
            padding: 15px;
            border-radius: 10px;
            margin-bottom: 20px;
            font-size: 14px;
        }

        .current-wifi strong {
            color: #667eea;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🏁 WiFi Konfiguration</h1>
        <p class="subtitle">Rundenzähler ESP</p>

        <div id="statusMessage" class="status"></div>

        <div id="currentWifi" class="current-wifi" style="display: none;">
            <strong>Aktuelle Verbindung:</strong> <span id="currentSsid"></span>
        </div>

        <div class="form-group">
            <label>Verfügbare Netzwerke:</label>
            <button class="btn btn-secondary" onclick="scanNetworks()">🔍 Netzwerke scannen</button>
            <div id="networkList" class="network-list" style="display: none;"></div>
        </div>

        <form id="wifiForm" onsubmit="saveWifi(event)">
            <div class="form-group">
                <label for="ssid">WLAN-Name (SSID):</label>
                <input type="text" id="ssid" name="ssid" required placeholder="Netzwerkname eingeben">
            </div>

            <div class="form-group">
                <label for="password">Passwort:</label>
                <input type="password" id="password" name="password" required placeholder="Passwort eingeben">
            </div>

            <button type="submit" class="btn btn-primary" id="saveBtn">💾 Speichern & Verbinden</button>
            <button type="button" class="btn btn-secondary" onclick="goToMain()">↩️ Zur Hauptseite</button>
        </form>
    </div>

    <script>
        function showStatus(message, type) {
            const statusEl = document.getElementById('statusMessage');
            statusEl.textContent = message;
            statusEl.className = 'status ' + type;
            statusEl.style.display = 'block';

            if (type === 'success') {
                setTimeout(() => {
                    statusEl.style.display = 'none';
                }, 5000);
            }
        }

        // Fetch mit Timeout
        function fetchWithTimeout(url, options = {}, timeout = 30000) {
            return Promise.race([
                fetch(url, options),
                new Promise((_, reject) =>
                    setTimeout(() => reject(new Error('Timeout - ESP antwortet nicht')), timeout)
                )
            ]);
        }

        function scanNetworks() {
            showStatus('Scanne nach Netzwerken...', 'info');
            const networkList = document.getElementById('networkList');
            networkList.innerHTML = '<div class="loader"></div>';
            networkList.style.display = 'block';

            let pollAttempts = 0;
            const maxPollAttempts = 20; // Max 10 Sekunden (20 * 500ms)

            // Starte den Scan
            fetchWithTimeout('/wifi/scan', {}, 5000)
                .then(response => response.json())
                .then(data => {
                    if (data.status === 'scanning') {
                        // Scan wurde gestartet, jetzt pollen
                        pollScanResults();
                    } else if (data.status === 'complete') {
                        // Bereits fertig (unwahrscheinlich beim ersten Call)
                        displayNetworks(data);
                    }
                })
                .catch(error => {
                    handleScanError(error);
                });

            function pollScanResults() {
                if (pollAttempts >= maxPollAttempts) {
                    networkList.innerHTML = '<div style="padding: 20px; text-align: center; color: #999;">Scan Timeout</div>';
                    showStatus('⚠️ Scan dauert zu lange. Bitte nochmal versuchen.', 'error');
                    return;
                }

                pollAttempts++;

                setTimeout(() => {
                    fetchWithTimeout('/wifi/scan', {}, 5000)
                        .then(response => response.json())
                        .then(data => {
                            if (data.status === 'complete') {
                                displayNetworks(data);
                            } else if (data.status === 'scanning') {
                                // Weiter pollen
                                pollScanResults();
                            }
                        })
                        .catch(error => {
                            handleScanError(error);
                        });
                }, 500);
            }

            function displayNetworks(data) {
                networkList.innerHTML = '';

                if (data.networks && data.networks.length > 0) {
                    data.networks.forEach(network => {
                        const item = document.createElement('div');
                        item.className = 'network-item';
                        item.onclick = () => selectNetwork(network.ssid);

                        const strength = network.rssi;
                        let signalIcon = '📶';
                        if (strength > -50) signalIcon = '📶📶📶';
                        else if (strength > -70) signalIcon = '📶📶';

                        item.innerHTML = `
                            <span class="network-name">${signalIcon} ${network.ssid}</span>
                            <span class="network-strength">${strength} dBm</span>
                        `;
                        networkList.appendChild(item);
                    });
                    showStatus(`✅ ${data.networks.length} Netzwerk(e) gefunden`, 'success');
                } else {
                    networkList.innerHTML = '<div style="padding: 20px; text-align: center; color: #999;">Keine Netzwerke gefunden</div>';
                    showStatus('⚠️ Keine Netzwerke gefunden - Nochmal versuchen', 'error');
                }
            }

            function handleScanError(error) {
                console.error('Scan-Fehler:', error);
                networkList.innerHTML = '<div style="padding: 20px; text-align: center; color: #999;">Fehler beim Scannen</div>';

                let errorMsg = 'Fehler beim Scannen: ';
                if (error.message.includes('Timeout')) {
                    errorMsg += 'ESP antwortet nicht. Bitte Verbindung prüfen.';
                } else if (error.message.includes('Failed to fetch')) {
                    errorMsg += 'Keine Verbindung zum ESP. Bitte mit "Rundenzaehler-Setup" verbinden!';
                } else {
                    errorMsg += error.message;
                }
                showStatus(errorMsg, 'error');
            }
        }

        function selectNetwork(ssid) {
            document.getElementById('ssid').value = ssid;
            document.getElementById('password').focus();
        }

        function saveWifi(event) {
            event.preventDefault();

            const ssid = document.getElementById('ssid').value;
            const password = document.getElementById('password').value;
            const saveBtn = document.getElementById('saveBtn');

            if (!ssid || !password) {
                showStatus('Bitte SSID und Passwort eingeben', 'error');
                return;
            }

            saveBtn.disabled = true;
            saveBtn.textContent = '⏳ Verbinde...';
            showStatus('Speichere Konfiguration und verbinde mit ' + ssid + '...', 'info');

            fetchWithTimeout('/wifi/save', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded',
                },
                body: `ssid=${encodeURIComponent(ssid)}&password=${encodeURIComponent(password)}`
            }, 15000)
            .then(response => {
                if (!response.ok) {
                    throw new Error('HTTP ' + response.status);
                }
                return response.json();
            })
            .then(data => {
                if (data.success) {
                    showStatus('✅ Erfolgreich verbunden mit ' + data.ssid + '! IP: ' + data.ip + ' - Gerät wird neu gestartet...', 'success');
                    setTimeout(() => {
                        // Versuche zur neuen IP zu wechseln
                        if (data.ip && data.ip !== '0.0.0.0') {
                            window.location.href = 'http://' + data.ip;
                        } else {
                            window.location.href = '/';
                        }
                    }, 3000);
                } else {
                    showStatus('❌ Verbindung fehlgeschlagen: ' + (data.message || 'Unbekannter Fehler') + ' - Bitte Passwort prüfen', 'error');
                    saveBtn.disabled = false;
                    saveBtn.textContent = '💾 Speichern & Verbinden';
                }
            })
            .catch(error => {
                console.error('Speichern-Fehler:', error);
                let errorMsg = 'Fehler: ';
                if (error.message.includes('Timeout')) {
                    errorMsg += 'Verbindung dauert zu lange. ESP versucht möglicherweise noch zu verbinden...';
                } else {
                    errorMsg += error.message;
                }
                showStatus(errorMsg, 'error');
                saveBtn.disabled = false;
                saveBtn.textContent = '💾 Speichern & Verbinden';
            });
        }

        function checkStatus() {
            fetchWithTimeout('/wifi/status', {}, 5000)
                .then(response => response.json())
                .then(data => {
                    if (data.connected) {
                        document.getElementById('currentWifi').style.display = 'block';
                        document.getElementById('currentSsid').textContent = data.ssid + ' (' + data.ip + ')';
                    } else if (data.mode && data.mode.includes('AP')) {
                        showStatus('ℹ️ ESP im Setup-Modus. WLAN konfigurieren um fortzufahren.', 'info');
                    }
                })
                .catch(error => {
                    console.warn('Status-Fehler:', error);
                    // Nicht als Fehler anzeigen, da Status-Check optional ist
                });
        }

        function goToMain() {
            window.location.href = '/';
        }

        // Status beim Laden prüfen
        window.onload = function() {
            checkStatus();
            // Warte kurz, dann automatisch scannen
            setTimeout(() => {
                scanNetworks();
            }, 500);
        };
    </script>
</body>
</html>
)=="==";



