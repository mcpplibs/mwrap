# pocketfft

[pocketfft](https://github.com/mreineck/pocketfft) (its C++ version, the `cpp` branch at 2b80f5e8, versioned 2026.12.01
by its commit date), built in: FFTs of complex and real data, DCTs and DSTs of the four types, Hartley transforms, of any
length (Bluestein's algorithm for large primes) in any number of dimensions and over any strides, one header (BSD-3-Clause)
whose classes do the work in `pocketfft::detail`. `compat.pocketfft` is the header; these units make it a module, with
two patches. Upstream record: [upstreams/pocketfft](../../upstreams/pocketfft/upstream.toml).

| Feature | Modules |
|---|---|
| `pocketfft` | `import mcpplibs.mwrap.pocketfft;`: `pocketfft_hdronly.h`'s namespace `pocketfft`, re-exporting `mcpplibs.mwrap.pocketfft.macros` |

The macros are in `mcpplibs::mwrap::pocketfft::macros`: `POCKETFFT_CACHE_SIZE`. The others are the header's own code
or build switches, skipped with their reasons in [surface.toml](surface.toml).

```cpp
import mcpplibs.mwrap.pocketfft;

std::vector<double> signal(4096);
std::vector<std::complex<double>> spectrum(signal.size() / 2 + 1);
pocketfft::r2c<double>({signal.size()}, {sizeof(double)}, {sizeof(std::complex<double>)}, /*axis*/ 0,
                       pocketfft::FORWARD, signal.data(), spectrum.data(), /*factor*/ 1.0);
pocketfft::c2r<double>({signal.size()}, {sizeof(std::complex<double>)}, {sizeof(double)}, 0,
                       pocketfft::BACKWARD, spectrum.data(), signal.data(), 1.0 / signal.size());
```

## What to know

- **The same bits on every platform.** Upstream computes its twiddle factors with libm's `sin` and `cos`, whose last
  place differs between C libraries; [patches/0001](patches/0001-portable-twiddles.patch) computes them from a fixed
  series instead (within two units in the last place; the accuracy of the transforms is upstream's: on the tests' lengths
  the worst relative error is 5.26e-16 against upstream's 5.23e-16), and the step angle pi/(4n) from pi/4 as a sum of
  two doubles instead of in `long double`, whose precision is 64 bits on x86 Linux and 53 elsewhere. The tests' reference
  sums are double-double, the same on every platform. The transforms of `float` and `double` are
  instantiated once, in this library's unit, built with `-ffp-contract=off`; the interface declares them `extern`, so an
  importer's own flags (`-ffp-contract=fast`, `-march=native`) do not change them. The tests hash every result and expect
  one constant everywhere. `long double` keeps libm and is instantiated where it is used.
- **Strides are in bytes**, the factor multiplies the result (pass `1.0 / n` for a normalised inverse), and `ortho` of
  the DCTs and DSTs weighs the first and last terms only: the factor `1 / sqrt(2n)` is still the caller's.
- **Threads.** The last argument is a thread count (1 by default); the bits are the same with any count.
- **Errors are exceptions** (`std::invalid_argument` for strides or axes that do not fit the shape).
- [patches/0002](patches/0002-inline-directions.patch) makes `FORWARD` and `BACKWARD` `inline constexpr`, so that a
  module can export them.

Tests: [tests/](tests) (`python3 tools/test_module.py pocketfft`): complex transforms of 22 lengths with every kind of
factor against a DFT summed in long double, both ways and in float; real transforms both ways, the DCTs and DSTs of the
four types, two dimensions as one twice; the same bits twice, with four threads and as a constant hash; the patched
sines and cosines against long double; the macros, a header mix, and a compat header test. Export audit:
[surface.toml](surface.toml). Template: [templates/pocketfft](../../templates/pocketfft).
