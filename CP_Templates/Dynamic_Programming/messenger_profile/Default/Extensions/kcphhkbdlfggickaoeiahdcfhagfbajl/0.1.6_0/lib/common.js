var core = {
  "start": function () {
    core.load();
  },
  "install": function () {
    core.load();
  },
  "load": function () {
    /*  */
  },
  "action": {
    "storage": function (changes, namespace) {
      /*  */
    },
    "popup": {
      "reset": function () {
        config.addon.reset(core.action.popup.load);
      },
      "store": function (e) {
        if ("mode" in e) config.addon.mode = e.mode;
        if ("fill" in e) config.addon.fill = e.fill;
        if ("color" in e) config.addon.color = e.color;
      },
      "load": function () {
        app.popup.send("storage", {
          "mode": config.addon.mode,
          "fill": config.addon.fill,
          "color": config.addon.color
        });
      }
    }
  }
};

app.popup.receive("load", core.action.popup.load);
app.popup.receive("store", core.action.popup.store);
app.popup.receive("reset", core.action.popup.reset);
app.popup.receive("support", function () {app.tab.open(app.homepage())});
app.popup.receive("donation", function () {app.tab.open(app.homepage() + "?reason=support")});

app.on.startup(core.start);
app.on.installed(core.install);
app.on.storage(core.action.storage);
