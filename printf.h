#ifndef COMMON_PRINTF_H
#define COMMON_PRINTF_H

int printf(const char *fmt, ...);
void hex_dump(const void *data, unsigned long size);

#endif
