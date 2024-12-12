#include "mstring.h"

mx_size_t mx_strlen (const char* const s)
{
    mx_size_t i;
    for (i = 0; s[i]; i++) ;
    return i;
}

mx_size_t mx_strcmp (const char *p1, const char *p2)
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

/**
 * trim string
 * @param str: target string, it can be modify
 * @return: trimed string address
 */
char* mx_strtrim (char* str)
{
    mx_size_t i;
    char* ret = str;
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] != ' ')
        {
            ret = &str[i];
            break;
        }
    }
    mx_size_t len = mx_strlen(ret);
    if (len > 0)
    {
        for (i = len - 1; i > -1; i--)
        {
            if (ret[i] != ' ')
            {
                ret[i + 1] = '\0';
                break;
            }
        }
    }
    return ret;
}

/**
 * split string by char
 * @param str: target string, it must be writeable
 * @param c: the spcified char
 * @param arr: an array of split strings, it can be null
 * @note: this function will modify the `str`, so that `str` must be writeable
 * @return: strings array count
 */
mx_size_t mx_strsplitc (char* str, char c, char** arr)
{
    mx_size_t i;
    mx_size_t arrlen = 0;
    mx_bool_t isconti = mx_true;    // is continuous
    mx_size_t strlen = mx_strlen(str);
    /* input string is empty */
    if (strlen == 0)
    {
        arrlen = 0;
    }
    else
    {
        /* only calculate the number of strings after split */
        if (arr == mx_null)
        {
            for (i = 0; i < strlen; i++)
            {
                if (str[i] == c)
                {
                    isconti = mx_true;
                }
                else
                {
                    if (isconti == mx_true)
                    {
                        isconti = mx_false;
                        arrlen ++;
                    }
                }
            }
        }
        else
        {
            for (i = 0; i < strlen; i++)
            {
                if (str[i] == c)
                {
                    str[i] = '\0';
                    isconti = mx_true;
                }
                else
                {
                    if (isconti == mx_true)
                    {
                        isconti = mx_false;
                        arr[arrlen++] = &str[i];
                    }
                }
            }
        }
    }
    return arrlen;
}

mx_bool_t mx_strisempt (char* str)
{
    return (str[0] == '\0');
}

mx_void_pt mx_memcpy (mx_uint8_pt dest, mx_uint8_pt src, mx_usize_t count)
{
    mx_void_pt ret = (mx_void_pt)dest;

    if (dest == src)
    {
        return mx_null;
    }

    while (count--)
    {
        *dest++ = *src++;
    }
    
    return ret;
}

mx_string_pt mx_strcpy (mx_string_pt dst, mx_string_pt src)
{
    mx_string_pt _dst = dst;
    while (*_dst++ = *src++);
    return dst;
}
