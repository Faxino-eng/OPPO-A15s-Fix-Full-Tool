# Project Structure

```
OPPO-A15s-Fix-Full-Tool/
├── README.md
├── Makefile
├── linker.ld
├── plat_smc_id_table.h
├── FBase_smc.h
├── mt6765_drivers.h
│
├── src/
│   ├── entry.S
│   ├── switcher.S
│   ├── FBase_smc.c
│   ├── mt6765_mmc_bridge.c
│   └── mt6765_platform.c
│
├── common/
│   ├── libc.h
│   ├── printf.h
│   └── libc.c
│
├── drivers/
│   ├── types.h
│   ├── errno.h
│   ├── errno-base.h
│   ├── core.h
│   ├── read.h
│   ├── sync_write.h
│   ├── mmc.h
│   ├── mmc.c
│   ├── mt_sd.h
│   ├── sd.h
│   ├── sd.c
│   ├── sdio.h
│   ├── sleepy.h
│   ├── sleepy.c
│   └── mt6765_drivers.c
│
├── crypto/
│   ├── hmac-sha256.h
│   └── hmac-sha256.c
│
└── build/
    ├── tee-monitor.elf
    ├── tee-monitor.bin
    ├── tee-monitor.map
    ├── entry.o
    ├── switcher.o
    ├── FBase_smc.o
    ├── mt6765_platform.o
    ├── mt6765_mmc_bridge.o
    ├── mt6765_drivers.o
    ├── common/
    │   └── libc.o
    ├── drivers/
    │   ├── sd.o
    │   ├── mmc.o
    │   └── sleepy.o
    └── crypto/
        └── hmac-sha256.o
```

## Directory Guide

- **src/** - Assembly and main C source files
- **common/** - Common utility functions (libc, printf)
- **drivers/** - Device drivers (MMC, SD, SDIO)
- **crypto/** - Cryptographic functions (HMAC-SHA256)
- **build/** - Compiled object files and final binaries (output directory)
