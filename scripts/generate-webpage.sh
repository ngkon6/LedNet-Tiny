#!/bin/bash

echo -e "#include \"webpage.h\"\n
String generateHTML(bool darkMode = false) {
  String html = R\"rawliteral(
$(sed -E "s/^\\s+//g;/^$/d" webpage/index.html)
  )rawliteral\";

  html.replace(\"--theme--\", darkMode ? \"dark\" : \"\");
  return html;
}

String generateCSS() {
  return R\"rawliteral(
$(sed -E "s/^\\s+//g;/^$/d" webpage/index.css)
  )rawliteral\";
}

String generateJS() {
  return R\"rawliteral(
$(sed -E "s/^\\s+//g;/^$/d" webpage/index.js)
  )rawliteral\";
}
" > src/webpage.cpp
