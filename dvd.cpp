#include "mediafactory.h"

namespace {
const bool REGISTERED_DVD = []() {
  MediaFactory::instance().registerMedia('D');
  return true;
}();
} // namespace