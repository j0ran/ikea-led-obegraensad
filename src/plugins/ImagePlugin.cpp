#include "plugins/ImagePlugin.h"

ImagePlugin::ImagePlugin(uint8_t slot) : slot(slot)
{
  snprintf(name, sizeof(name), "Image %u", slot);
}

void ImagePlugin::setup()
{
#ifdef ESP32
  vTaskDelay(pdMS_TO_TICKS(50));
#else
  delay(50);
#endif
  Screen.clear();
  Screen.loadImageFromSlot(slot);
#ifdef ENABLE_SERVER
  sendInfo();
#endif
}

const char *ImagePlugin::getName() const
{
  return name;
}
