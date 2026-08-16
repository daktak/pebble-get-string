# pebble-get-string

Pebble library to fetch a string from a URL and return its value to the watch.

The watch requests a URL; the companion phone app (pkjs) performs the HTTP
`GET` and sends the response body back. The value is delivered to the watch via
a C callback.

Copied and adapted from the string-fetch feature of
https://github.com/daktak/MinimalAnalog

## Usage

`pebble package install pebble-get-string`

### C

```c
#include <pebble-get-string/pebble-get-string.h>

static void my_handler(const char *value, GetStringStatus status, int message_id) {
  if (status == GetStringStatusAvailable) {
    // value is the body of the fetched URL
    APP_LOG(APP_LOG_LEVEL_INFO, "got: %s", value);
  }
}

static void init(void) {
  get_string_init();
  get_string_set_handler(my_handler);
  get_string_fetch("https://example.com/value");
}

static void deinit(void) {
  get_string_deinit();
}
```

### JS (in your host `pkjs`)

```js
var GetString = require("pebble-get-string");
var getString = new GetString();

Pebble.addEventListener("appmessage", function (e) {
  getString.appMessageHandler(e);
});
```

## Message keys

The package declares the following message keys, which are merged into your app
automatically:

- `GS_FETCH_URL` — the URL the watch asks the phone to fetch.
- `GS_RESULT` — the body text returned by the phone.
- `GS_ID` — an optional correlation id echoed back with the result.
