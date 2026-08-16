/*jslint sub: true*/

function GetString() {
  this.onResult = null;
}

GetString.prototype.appMessageHandler = function (e) {
  var payload = e.payload;
  var url = payload["GS_FETCH_URL"];
  if (typeof url === "undefined") {
    return; // not a request for us
  }
  var id = typeof payload["GS_ID"] !== "undefined" ? payload["GS_ID"] : 0;

  var xhr = new XMLHttpRequest();
  xhr.open("GET", url);
  xhr.onload = function () {
    Pebble.sendAppMessage(
      { GS_RESULT: xhr.responseText, GS_ID: id },
      function () {},
      function () {},
    );
  };
  xhr.send();
};

module.exports = GetString;
