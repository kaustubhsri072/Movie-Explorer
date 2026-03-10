#ifndef MEDIAFACTORY_H
#define MEDIAFACTORY_H

#include <unordered_set>

class MediaFactory {
public:
  static MediaFactory &instance();

  void registerMedia(char code);
  bool isRegistered(char code) const;

private:
  MediaFactory() {}
  std::unordered_set<char> registry;
};

#endif