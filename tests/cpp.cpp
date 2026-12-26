#define FRAMETIME_IMPLEMENTATION
#include "frametime.h"
int main() {
  ft_context frames{};
  return ft_push_ms(&frames, 10) && ft_fps(&frames) == 100 ? 0 : 1;
}
