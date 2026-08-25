#include "webpage.h"

String generateHTML(bool darkMode = false) {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>LedNet Tiny DI - ESP32 based DMX generator</title>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<link rel="stylesheet" href="index.css" type="text/css">
</head>
<body>
<div id="grid-container">
<div id="grid-header">
<h1>LedNet Tiny DI <span>by ngkon</span></h1>
</div>
<div id="grid-faders" class="tile">
<h2>Loading...</h2>
</div>
<div id="grid-wifi" class="tile">
<label for="wifi-ssid">SSID:</label>
<input type="text" id="wifi-ssid" value="--wifi-ssid--">
<label for="wifi-pw">Password:</label>
<input type="password" id="wifi-pw" value="--wifi-pw--">
<button id="wifi-connect">Connect</button>
<button id="wifi-clear" class="danger">Erase</button>
</div>
<div id="grid-utils" class="tile">
<label for="led-color">LED color:</label>
<input type="color" id="led-color" value="--led-color--">
<button id="channel-reset" class="danger">Reset channels to 0</button>
</div>
<div id="grid-footer">
<footer>--version-- | LedNet Tiny DI on
<a href="https://github.com/ngkon6/LedNet-Tiny-DI">GitHub</a>
| Proudly made by <a href="https://ngkon.nl">ngkon</a>
</footer>
</div>
</div>
<script src="index.js"></script>
</body>
</html>
  )rawliteral";

  html.replace("--theme--", darkMode ? "dark" : "");
  return html;
}

String generateCSS() {
  return R"rawliteral(
:root {
--bg-color: #3D3E3C;
--tile-color: #426639;
--fg-color: #fff;
--fg-color-shaded: #aaa;
--fg-color-danger: #faa;
--bg-hover-overlay: rgba(255, 255, 255, 0.2);
--bg-hover-danger-overlay: rgba(255, 170, 170, 0.2);
--gap: 24px;
}
html {
font-family: "CMG Sans", system-ui;
}
body {
background-color: var(--bg-color);
color: var(--fg-color);
width: calc(100vw - var(--gap) * 2);
height: calc(100vh - var(--gap) * 2);
margin: var(--gap);
}
#grid-container {
width: 100%;
height: 100%;
display: grid;
gap: var(--gap);
grid-template-areas:
"header header"
"faders faders"
"wifi utils"
"footer footer";
grid-template-rows: 0fr auto 0fr 0fr;
grid-template-columns: 2fr 1fr;
& > * {
border-radius: 6px;
}
}
.tile {
background-color: var(--tile-color);
}
#grid-header {
grid-area: header;
h1 {
margin: 0;
text-transform: uppercase;
font-weight: 1000;
font-style: italic;
font-size: 3em;
span {
color: var(--fg-color-shaded);
font-size: 0.6em;
}
}
}
#grid-faders {
grid-area: faders;
display: flex;
flex-wrap: wrap;
align-items: center;
h2 { /* loading... */
width: 100%;
text-align: center;
}
.channel {
width: 27.5px;
height: min-content;
display: flex;
flex-direction: column;
align-items: center;
padding: 4px;
input[type="range"] {
writing-mode: vertical-rl;
direction: rtl;
}
}
}
#grid-wifi {
grid-area: wifi;
}
#grid-utils {
grid-area: utils;
}
#grid-wifi, #grid-utils {
display: flex;
justify-content: center;
align-items: center;
gap: 6px;
padding: 6px 0;
input, button {
height: 30px;
font-family: inherit;
color: inherit;
background-color: transparent;
border: 1px solid var(--fg-color);
padding: 0 4px;
button&.danger {
border-color: var(--fg-color-danger);
color: var(--fg-color-danger);
&:hover { background-color: var(--bg-hover-danger-overlay); }
}
button&:hover {
cursor: pointer;
background-color: var(--bg-hover-overlay);
}
}
}
#grid-footer {
grid-area: footer;
footer {
text-align: center;
margin-bottom: var(--gap);
}
a, a:visited {
color: var(--fg-color);
text-decoration: underline;
}
a:hover {
text-decoration: none;
}
}
  )rawliteral";
}

String generateJS() {
  return R"rawliteral(
const http = (path, body = "", method = "POST", onfinished = () => {}) => {
fetch(`${location.origin}${path}`, {
method, body, headers: {
"Content-Type": "application/x-www-form-urlencoded"
}
}).then(onfinished);
};
document.getElementById("led-color").addEventListener("change", e => {
const hex = parseInt(e.target.value.slice(1), 16);
const r = ((hex & 0xFF0000) >> 16) / 255;
const g = ((hex & 0xFF00) >> 8) / 255;
const b = (hex & 0xFF) / 255;
http("/light", new URLSearchParams({r, g, b}).toString());
});
document.getElementById("wifi-connect").addEventListener("click", () => {
const ssid = document.getElementById("wifi-ssid").value;
const pw = document.getElementById("wifi-pw").value;
http("/connect", new URLSearchParams({ssid, pw}).toString(), "POST", () => {
alert("Credentials saved successfully. Reconnect to power to apply!");
});
});
document.getElementById("wifi-clear").addEventListener("click", () => {
http("/connect/clear", "", "DELETE", () => {
alert("Credentials cleared successfully. Reconnect the power to apply!");
});
});
document.getElementById("channel-reset").addEventListener("click", () => {
if (confirm("Are you sure you want to reset all channels to 0? This cannot be undone!"))
http("/channel/reset", "", "DELETE", () => location.reload());
});
fetch(`${location.origin}/list`).then(res => {
res.json().then(json => {
document.getElementById("grid-faders").innerHTML = ""; // clear 'loading' text
// apply channel faders
for (let i=0; i<json.length; i++) {
document.getElementById("grid-faders").innerHTML += `
<div class="channel" data-ch="${i + 1}">
<b>${i + 1}</b>
<input type="range" id="dmx-${i}" min="0" max="255" value="${json[i]}">
<span>${json[i]}</span>
</div>`;
}
// then make them responsive
for (const i of document.querySelectorAll(".channel")) {
i.querySelector("input").addEventListener("input", e => {
i.querySelector("span").textContent = e.target.value;
i.querySelector("span").style.color = "var(--fg-color-shaded)";
});
i.querySelector("input").addEventListener("change", e => {
const c = i.dataset.ch;
const v = e.target.value;
http("/channel", new URLSearchParams({c, v}).toString(), "POST", () => {
i.querySelector("span").style.color = "";
});
});
}
});
});
  )rawliteral";
}

