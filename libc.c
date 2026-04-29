#include "libc.h"

void *memcpy(void *dst, const void *src, size_t n)
{
	uint8_t *d = dst;
	const uint8_t *s = src;

	while (n--)
		*d++ = *s++;

	return dst;
}

void *memset(void *dst, int c, size_t n)
{
	uint8_t *d = dst;

	while (n--)
		*d++ = (uint8_t)c;

	return dst;
}

int memcmp(const void *lhs, const void *rhs, size_t n)
{
	const uint8_t *l = lhs;
	const uint8_t *r = rhs;

	while (n--) {
		if (*l != *r)
			return (int)*l - (int)*r;
		l++;
		r++;
	}

	return 0;
}

int printf(const char *fmt, ...)
{
	(void)fmt;
	return 0;
}

void hex_dump(const void *data, unsigned long size)
{
	(void)data;
	(void)size;
}

void fatal(const char *err)
{
	(void)err;
	for (;;)
		__asm__ volatile("wfe");
}
