#include "plugins/DrawPlugin.h"

void DrawPlugin::setup()
{
#ifdef ESP32
  vTaskDelay(pdMS_TO_TICKS(50));
#else
  delay(50);
#endif
  Screen.clear();
  Screen.loadFromStorage();
#ifdef ENABLE_SERVER
  sendInfo();
#endif
}

void DrawPlugin::websocketHook(JsonDocument &request)
{
  const char *event = request["event"];

  if (currentStatus == NONE)
  {
    if (!strcmp(event, "led"))
    {
      uint8_t status = request["status"];
      // status carries the grey value (0 = off, 1..255 = brightness)
      Screen.setPixelAtIndex(request["index"], status ? 1 : 0, status);
    }
    else if (!strcmp(event, "clear"))
    {
      Screen.clear();
    }
    else if (!strcmp(event, "screen"))
    {
      uint8_t buffer[ROWS * COLS];
      for (int i = 0; i < ROWS * COLS; i++)
      {
        buffer[i] = request["data"][i];
      }
      Screen.setRenderBuffer(buffer);
    }
    else if (!strcmp(event, "persist"))
    {
      Screen.persist();
    }
    else if (!strcmp(event, "load"))
    {
      Screen.loadFromStorage();

#ifdef ENABLE_SERVER
      sendInfo();
#endif
    }
    else if (!strcmp(event, "save-slot"))
    {
      Screen.saveImageToSlot(request["slot"]);
    }
    else if (!strcmp(event, "load-slot"))
    {
      Screen.loadImageFromSlot(request["slot"]);

#ifdef ENABLE_SERVER
      sendInfo();
#endif
    }
  }
}

const char *DrawPlugin::getName() const
{
  return "Draw";
}
