#pragma once
#include <pebble.h>

typedef enum {
  GetStringStatusPending = 0,
  GetStringStatusAvailable,
  GetStringStatusFailed,
  GetStringStatusBluetoothDisconnected,
} GetStringStatus;

typedef void (*GetStringHandler)(const char *value, GetStringStatus status, int message_id);

void get_string_init(void);
void get_string_deinit(void);
void get_string_set_handler(GetStringHandler handler);
int get_string_fetch(const char *url);
