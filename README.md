![frametime.h](docs/banner.svg)

[![CI](https://github.com/srktnc/frametime.h/actions/workflows/ci.yml/badge.svg)](https://github.com/srktnc/frametime.h/actions/workflows/ci.yml) · [Download v0.1.0](https://github.com/srktnc/frametime.h/releases/tag/v0.1.0) · [MIT](LICENSE) · [Contributing](CONTRIBUTING.md)

# frametime.h

Measure frame times, percentiles and missed budgets with a fixed 256-frame window.

## Package installation

With [Homebrew](https://github.com/srktnc/homebrew-packages#homebrew), review the [formula](https://github.com/srktnc/homebrew-packages/blob/main/Formula/frametime.rb) before trusting it.

```sh
brew tap srktnc/packages
brew trust --formula srktnc/packages/frametime
brew install srktnc/packages/frametime
```

Use the include directory at `$(brew --prefix srktnc/packages/frametime)/include`.

## Quick start

Copy `frametime.h` into your include directory. Define the implementation in exactly one C99 or C++ translation unit. No heap or external dependencies.

```c
#define FRAMETIME_IMPLEMENTATION
#include "frametime.h"
#include <stdio.h>

int main(void) {
    ft_context stats = {0};
    ft_push_ms(&stats, 10);
    ft_push_ms(&stats, 30);
    printf("%.0f FPS, P99 %.0f ms\n", ft_fps(&stats), ft_percentile(&stats, 99));
}
```

The result is **50 FPS, P99 30 ms**. FPS is 1000 divided by mean frame time. Percentiles use nearest rank in milliseconds, so a larger P99 indicates slower frames.

## Measuring a game loop

Call `ft_push_ms` once per frame with elapsed milliseconds. It returns 0 for nonpositive or nonfinite values and samples over 24 hours. The oldest sample drops out after 256 frames. Use `ft_reset` after a loading screen.

| Query | Meaning | Cost |
| --- | --- | --- |
| ft_mean_ms | Arithmetic mean | O(n) |
| ft_fps | Throughput over the window | O(n) |
| ft_percentile | 0 through 100, including min and max | O(n²) worst case |
| ft_over_budget | Count strictly above a millisecond threshold | O(n) |

Empty queries and invalid percentiles return 0. Sampling takes O(1). Percentile queries sort a 256-double stack copy, so query at HUD refresh frequency. Synchronize shared access externally.

Run `cc -std=c99 -I. examples/hud.c -o hud && ./hud` on macOS or Linux.


## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

See the [examples](examples/) and [release notes](CHANGELOG.md).
