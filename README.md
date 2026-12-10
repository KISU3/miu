# miu

The `miu` repository contains a small Linux C application used to verify process management by Velmatics `launchd`.

The executable is named `miu`. It writes exactly `miu` followed by a newline to standard output every 100 milliseconds. The interval is scheduled against `CLOCK_MONOTONIC` using absolute-time sleeps, preventing accumulated drift from the time spent printing.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/miu
```

The process runs continuously until it receives a terminating signal or standard output fails.
