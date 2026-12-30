var background = {
  "port": null,
  "message": {},
  "receive": function (id, callback) {
    if (id) {
      background.message[id] = callback;
    }
  },
  "send": function (id, data) {
    if (id) {
      chrome.runtime.sendMessage({
        "method": id,
        "data": data,
        "path": "popup-to-background"
      }, function () {
        return chrome.runtime.lastError;
      });
    }
  },
  "connect": function (port) {
    chrome.runtime.onMessage.addListener(background.listener); 
    /*  */
    if (port) {
      background.port = port;
      background.port.onMessage.addListener(background.listener);
      background.port.onDisconnect.addListener(function () {
        background.port = null;
      });
    }
  },
  "post": function (id, data) {
    if (id) {
      if (background.port) {
        background.port.postMessage({
          "method": id,
          "data": data,
          "path": "popup-to-background",
          "port": background.port.name
        });
      }
    }
  },
  "listener": function (e) {
    if (e) {
      for (let id in background.message) {
        if (background.message[id]) {
          if ((typeof background.message[id]) === "function") {
            if (e.path === "background-to-popup") {
              if (e.method === id) {
                background.message[id](e.data);
              }
            }
          }
        }
      }
    }
  }
};

var config = {
  "mode": "dark",
  "load": function () {
    const reset = document.getElementById("reset");
    const color = document.getElementById("color");
    const toggle = document.getElementById("toggle");
    const support = document.getElementById("support");
    const donation = document.getElementById("donation");
    /*  */
    reset.addEventListener("click", config.listener.reset);
    color.addEventListener("input", config.listener.color);
    toggle.addEventListener("click", config.listener.toggle);
    support.addEventListener("click", function () {background.send("support")});
    donation.addEventListener("click", function () {background.send("donation")});
    /*  */
    background.send("load");
    window.removeEventListener("load", config.load, false);
  },
  "update": function (e) {    
    const color = document.getElementById("color");
    const toggle = document.getElementById("toggle");
    /*  */
    if (e) {
      if ("mode" in e) config.mode = e.mode;
      if ("fill" in e) config.color.fill = e.fill;
      if ("color" in e) config.color.background = e.color;
    }
    /*  */
    if (color) color.value = config.color.background;
    if (toggle) toggle.setAttribute("mode", config.mode);
    /*  */
    document.body.setAttribute("mode", config.mode);
    document.documentElement.setAttribute("mode", config.mode);
    document.documentElement.style.setProperty("--fill-color", config.color.fill);
    document.documentElement.style.setProperty("--background-color", config.color.background);
  },
  "listener": {
    "reset": function () {
      const action = window.confirm("Are you sure you want to reset the addon to factory settings?");
      if (action) {
        background.send("reset");
      }
    },
    "color": function (e) {
      config.color.background = e.target.value;
      config.color.fill = config.mode === "dark" ? config.color.dynamic(config.color.background) : "rgb(0 0 0 / 75%)";
      /*  */
      config.update();
      background.send("store", {
        "fill": config.color.fill,
        "color": config.color.background
      });
    },
    "toggle": function () {
      config.mode = config.mode === "dark" ? "light" : "dark";
      config.color.fill = config.mode === "dark" ? config.color.dynamic(config.color.background) : "rgb(0 0 0 / 75%)";
      /*  */
      config.update();
      background.send("store", {
        "mode": config.mode,
        "fill": config.color.fill
      });
    }
  },
  "color": {
    "background": "#292929",
    "fill": "rgb(255 255 255 / 75%)",
    "dynamic": function (hex) {
      hex = hex.replace('#', '');
      /*  */
      if (hex.length === 3) {
        hex = hex.split('').map(c => c + c).join('');
      }
      /*  */
      const r = parseInt(hex.substring(0, 2), 16);
      const g = parseInt(hex.substring(2, 4), 16);
      const b = parseInt(hex.substring(4, 6), 16);
      /*  */
      const luminance = function (c) {
        c /= 255;
        return c <= 0.03928 ? c / 12.92 : Math.pow((c + 0.055) / 1.055, 2.4);
      };
      /*  */
      const min = 0;
      const max = 225;
      const contrast = {};
      const L = 0.2126 * luminance(r) + 0.7152 * luminance(g) + 0.0722 * luminance(b);
      /*  */
      contrast.distance = 0.3;
      contrast.black = (L + 0.05) / 0.05;
      contrast.white = 1.05 / (L + 0.05);
      contrast.total = contrast.white + contrast.black;
      /*  */
      let blend = contrast.white / contrast.total;
      if (blend > 0.5) {
        blend = Math.min(1, Math.max(0.5 + contrast.distance, blend));
      } else {
        blend = Math.max(0, Math.min(0.5 - contrast.distance, blend));
      }
      /*  */
      const metric = Math.round(min + (max - min) * blend);
      return `rgb(${metric} ${metric} ${metric} / 75%)`;
    }
  }
};

background.receive("storage", config.update);
background.connect(chrome.runtime.connect({"name": "popup"}));

window.addEventListener("load", config.load, false);
