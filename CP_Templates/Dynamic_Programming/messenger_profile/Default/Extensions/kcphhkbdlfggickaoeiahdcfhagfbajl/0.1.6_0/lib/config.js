var config = {};

config.welcome = {
  set lastupdate (val) {app.storage.write("lastupdate", val)},
  get lastupdate () {return app.storage.read("lastupdate") !== undefined ? app.storage.read("lastupdate") : 0}
};

config.addon = {
  "reset": function (callback) {
    app.storage.clear(callback);
  },
  //
  set mode (val) {app.storage.write("mode", val)},
  set fill (val) {app.storage.write("fill", val)},
  set color (val) {app.storage.write("color", val)},
  //
  get mode () {return app.storage.read("mode") !== undefined ? app.storage.read("mode") : "dark"},
  get color () {return app.storage.read("color") !== undefined ? app.storage.read("color") : "#292929"},
  get fill () {return app.storage.read("fill") !== undefined ? app.storage.read("fill") : "rgb(255 255 255 / 75%)"}
};
