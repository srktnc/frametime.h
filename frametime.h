// frametime.h 0.1.0 | MIT | Define FRAMETIME_IMPLEMENTATION in one translation
// unit.
#ifndef SRKTNC_FRAMETIME_H
#define SRKTNC_FRAMETIME_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { FT_CAPACITY = 256 };
typedef struct ft_context {
  double ms[FT_CAPACITY];
  size_t count, next;
} ft_context;

// Initialize with {0} or ft_reset. All operations require a valid context.
void ft_reset(ft_context *ctx);
// Returns 0 if the duration is nonpositive, nonfinite, or over one day.
int ft_push_ms(ft_context *ctx, double ms);
// Queries return zero for an empty window.
double ft_mean_ms(const ft_context *ctx);
double ft_fps(const ft_context *ctx);
// Nearest rank on [0,100]. Invalid percentiles return zero.
double ft_percentile(const ft_context *ctx, double percent);
// Count frames strictly above a nonnegative finite budget.
size_t ft_over_budget(const ft_context *ctx, double budget_ms);

#ifdef FRAMETIME_IMPLEMENTATION
#include <float.h>
void ft_reset(ft_context *ctx) { ctx->count = ctx->next = 0; }
int ft_push_ms(ft_context *ctx, double ms) {
  if (!(ms > 0 && ms <= 86400000.0))
    return 0;
  ctx->ms[ctx->next] = ms;
  ctx->next = (ctx->next + 1) % FT_CAPACITY;
  if (ctx->count < FT_CAPACITY)
    ++ctx->count;
  return 1;
}
double ft_mean_ms(const ft_context *ctx) {
  double total = 0;
  for (size_t i = 0; i < ctx->count; ++i)
    total += ctx->ms[i];
  return ctx->count ? total / ctx->count : 0;
}
double ft_fps(const ft_context *ctx) {
  double mean = ft_mean_ms(ctx);
  return mean ? 1000.0 / mean : 0;
}
double ft_percentile(const ft_context *ctx, double percent) {
  if (!ctx->count || !(percent >= 0 && percent <= 100))
    return 0;
  // Sort a bounded stack copy. Keep the sampling path constant time.
  double sorted[FT_CAPACITY];
  for (size_t i = 0; i < ctx->count; ++i) {
    size_t j = i;
    while (j && sorted[j - 1] > ctx->ms[i]) {
      sorted[j] = sorted[j - 1];
      --j;
    }
    sorted[j] = ctx->ms[i];
  }
  size_t rank = 1;
  while (rank < ctx->count && 100.0 * rank < percent * ctx->count)
    ++rank;
  return sorted[rank - 1];
}
size_t ft_over_budget(const ft_context *ctx, double budget_ms) {
  if (!(budget_ms >= 0 && budget_ms <= DBL_MAX))
    return 0;
  size_t count = 0;
  for (size_t i = 0; i < ctx->count; ++i)
    count += ctx->ms[i] > budget_ms;
  return count;
}
#endif
#ifdef __cplusplus
}
#endif
#endif
