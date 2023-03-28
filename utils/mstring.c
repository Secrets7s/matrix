#include "mstring.h"

int mx_strlen (const char* const s)
{
    int i;
    for (i = 0; s[i]; i++) ;
    return i;
}

int mx_strcmp (const char *p1, const char *p2)
{
	const unsigned char *s1 = (const unsigned char *) p1;
    const unsigned char *s2 = (const unsigned char *) p2;
    unsigned char c1, c2;

    do {
        c1 = (unsigned char) *s1++;
        c2 = (unsigned char) *s2++;
        if(c1 == '\0')
            return c1 - c2;
    } while (c1 == c2);

    return c1 - c2;
}

void mx_memset (mx_uint8_pt addr, mx_uint8_t value, mx_usize_t size)
{
    while (size-- != 0)
    {
        *addr++ = value;
    }
}
