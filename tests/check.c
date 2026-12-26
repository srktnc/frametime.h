#define FRAMETIME_IMPLEMENTATION
#include "frametime.h"
#include <math.h>
#include <stdio.h>
#define CHECK(x)                                                               \
  do {                                                                         \
    if (!(x)) {                                                                \
      fprintf(stderr, "Failed: %s\n", #x);                                     \
      return 1;                                                                \
    }                                                                          \
  } while (0)
int main(void) {
  ft_context w;
  ft_reset(&w);
  CHECK(!ft_fps(&w) && !ft_percentile(&w, 50));
  CHECK(!ft_push_ms(&w, NAN) && !ft_push_ms(&w, INFINITY) &&
        !ft_push_ms(&w, -1) && !ft_push_ms(&w, 0));
  CHECK(ft_push_ms(&w, 30) && ft_push_ms(&w, 10));
  CHECK(ft_fps(&w) == 50 && ft_percentile(&w, 50) == 10 &&
        ft_percentile(&w, 50.1) == 30);
  CHECK(!ft_percentile(&w, NAN) && !ft_percentile(&w, 101));
  CHECK(ft_over_budget(&w, 10) == 1);
  ft_reset(&w);
  for (int i = 1; i <= 300; i++)
    ft_push_ms(&w, i);
  CHECK(w.count == 256 && ft_percentile(&w, 0) == 45 &&
        ft_percentile(&w, 100) == 300);
  CHECK(ft_percentile(&w, 99) == 298 && ft_mean_ms(&w) == 172.5);
  return 0;
}
