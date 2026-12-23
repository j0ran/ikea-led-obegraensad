#pragma once

#include "PluginManager.h"

// Static image plugin: shows one persistent image slot on setup() and holds it.
// Slot 0 belongs to the Draw plugin; instances are registered for slots
// 1..IMAGE_SLOTS-1 in main.cpp.
class ImagePlugin : public Plugin
{
private:
  uint8_t slot;
  char name[16];

public:
  explicit ImagePlugin(uint8_t slot);
  void setup() override;
  const char *getName() const override;
};
