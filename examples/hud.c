#define FRAMETIME_IMPLEMENTATION
#include "frametime.h"
#include <stdio.h>
int main(void) {
  ft_context frames = {0};
  for (int i = 0; i < 100; i++)
    ft_push_ms(&frames, i % 25 == 0 ? 32 : 8);
  printf("%.1f FPS | P99 %.1f ms | %zu frames over 16.67 ms\n", ft_fps(&frames),
         ft_percentile(&frames, 99), ft_over_budget(&frames, 16.67));
  return 0;
}
