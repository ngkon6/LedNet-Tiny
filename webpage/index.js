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
