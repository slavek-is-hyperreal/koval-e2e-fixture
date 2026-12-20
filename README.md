# koval-e2e-fixture

A tiny C project that the [KOVAL](https://github.com/slavek-is-hyperreal/KOVAL) build server builds
to check itself end to end, on a real server and in its real sandbox.

- `src/kernel.c` uses AVX2 intrinsics with no fallback. On a CPU without AVX2 (Ivy Bridge, for
  example) the program runs only if SWARog lowered them; it compares the result with scalar code.
- `koval.toml` asks for the time-travel test: the program runs at the real time, around 19 January
  2038 and in 2106.

| Branch | Expected result |
|---|---|
| `main` | the build succeeds, SWARog applied, time-travel verdict `pass` |
| `y2038-bug` | the build fails with `KV-B0007`: the program keeps the time in 32 bits |
