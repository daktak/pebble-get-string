#include <pebble.h>
#include <pebble-get-string.h>
#include <pebble-events/pebble-events.h>

#define GS_RESULT_MAX_LEN 256

static GetStringHandler s_handler;
static int s_next_id = 1;
static char s_result[GS_RESULT_MAX_LEN];

static void inbox_received_handler(DictionaryIterator *iter, void *context) {
  Tuple *result_t = dict_find(iter, MESSAGE_KEY_GS_RESULT);
  if (!result_t) {
    return;
  }

  int id = 0;
  Tuple *id_t = dict_find(iter, MESSAGE_KEY_GS_ID);
  if (id_t) {
    id = id_t->value->int32;
  }

  strncpy(s_result, result_t->value->cstring, sizeof(s_result) - 1);
  s_result[sizeof(s_result) - 1] = '\0';

  if (s_handler) {
    s_handler(s_result, GetStringStatusAvailable, id);
  }
}

void get_string_init(void) {
  events_app_message_request_inbox_size(256);
  events_app_message_request_outbox_size(256);
  events_app_message_register_inbox_received(inbox_received_handler, NULL);
}

void get_string_deinit(void) {
  s_handler = NULL;
}

void get_string_set_handler(GetStringHandler handler) {
  s_handler = handler;
}

int get_string_fetch(const char *url) {
  int id = s_next_id++;

  DictionaryIterator *iter;
  if (app_message_outbox_begin(&iter) != APP_MSG_OK) {
    return -1;
  }
  dict_write_cstring(iter, MESSAGE_KEY_GS_FETCH_URL, url);
  dict_write_int32(iter, MESSAGE_KEY_GS_ID, id);
  if (app_message_outbox_send() != APP_MSG_OK) {
    return -1;
  }
  return id;
}
