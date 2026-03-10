#include "mediafactory.h"

MediaFactory &MediaFactory::instance() {
  static MediaFactory factory;
  return factory;
}

void MediaFactory::registerMedia(char code) { registry.insert(code); }

bool MediaFactory::isRegistered(char code) const {
  return registry.find(code) != registry.end();
}