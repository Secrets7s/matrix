#include <stdarg.h>
#include "console.h"
#include "general.h"
#include "mstring.h"
#include "uart.h"

/* use precision */
#define PRINTF_PRECISION
/* size of print buffer */
#define CONSOLEBUF_SIZE 512
/* printf long long */
// #define PRINTF_LONGLONG

#define ZEROPAD     (1 << 0)    /* pad with zero */
#define SIGN        (1 << 1)    /* unsigned/signed long */
#define PLUS        (1 << 2)    /* show plus */
#define SPACE       (1 << 3)    /* space if plus */
#define LEFT        (1 << 4)    /* left justified */
#define SPECIAL     (1 << 5)    /* 0x */
#define LARGE       (1 << 6)    /* use 'ABCDEF' instead of 'abcdef' */
#define _ISDIGIT(c)  ((unsigned)((c) - '0') < 10)

/* default console callback */
static void def_console (char c)
{
    put_char(c);
}

/* base console */
static console_t cons = {
    .name = "tty",
    .putc = def_console,
    .slist = {.next = &cons.slist}
};

/* target console */
static volatile console_pt pbase = &cons;

static inline int skip_atoi(const char **s)
{
    register int i = 0;
    while (_ISDIGIT(**s))
    {
        i = i * 10 + *((*s)++) - '0';        
    }

    return i;
}

#ifdef PRINTF_LONGLONG
static inline int divide(long long *n, int base)
{
    int res = 0;

    /* optimized for processor which does not support divide instructions. */
    if (base == 10)
    {
        res = (int)(((unsigned long long)*n) % 10U);
        *n = (long long)(((unsigned long long)*n) / 10U);
    }
    else
    {
        res = (int)(((unsigned long long)*n) % 16U);
        *n = (long long)(((unsigned long long)*n) / 16U);
    }

    return res;
}
#else
static inline int divide(long *n, int base)
{
    int res = 0;

    /* optimized for processor which does not support divide instructions. */
    if (base == 10)
    {
        res = (int)(((unsigned long)*n) % 10U);
        *n = (long)(((unsigned long)*n) / 10U);
    }
    else
    {
        res = (int)(((unsigned long)*n) % 16U);
        *n = (long)(((unsigned long)*n) / 16U);
    }

    return res;
}
#endif

#ifdef PRINTF_PRECISION
static char *print_number(char *buf,
                          char *end,
#ifdef PRINTF_LONGLONG
                          long long  num,
#else
                          long  num,
#endif
                          int   base,
                          int   s,
                          int   precision,
                          int   type)
#else
static char *print_number(char *buf,
                          char *end,
#ifdef PRINTF_LONGLONG
                          long long  num,
#else
                          long  num,
#endif
                          int   base,
                          int   s,
                          int   type)
#endif
{
    char c = 0, sign = 0;
#ifdef PRINTF_LONGLONG
    char tmp[32] = {0};
#else
    char tmp[16] = {0};
#endif
    int precision_bak = precision;
    const char *digits = mx_null;
    static const char small_digits[] = "0123456789abcdef";
    static const char large_digits[] = "0123456789ABCDEF";
    register int i = 0;
    register int size = 0;

    size = s;

    digits = (type & LARGE) ? large_digits : small_digits;
    if (type & LEFT)
    {
        type &= ~ZEROPAD;        
    }

    c = (type & ZEROPAD) ? '0' : ' ';

    /* get sign */
    sign = 0;
    if (type & SIGN)
    {
        if (num < 0)
        {
            sign = '-';
            num = -num;
        }
        else if (type & PLUS)
        {
            sign = '+';            
        }
        else if (type & SPACE)
        {
            sign = ' ';            
        }
    }

#ifdef PRINTF_SPECIAL
    if (type & SPECIAL)
    {
        if (base == 16)
        {
            size -= 2;            
        }
        else if (base == 8)
        {
            size--;            
        }
    }
#endif

    i = 0;
    if (num == 0)
    {
        tmp[i++] = '0';        
    }
    else
    {
        while (num != 0)
        {
            tmp[i++] = digits[divide(&num, base)];            
        }
    }

#ifdef PRINTF_PRECISION
    if (i > precision)
    {
        precision = i;        
    }
    size -= precision;
#else
    size -= i;
#endif

    if (!(type & (ZEROPAD | LEFT)))
    {
        if ((sign) && (size > 0))
        {
            size--;            
        }

        while (size-- > 0)
        {
            if (buf < end)
            {
                *buf = ' ';               
            }

            ++ buf;
        }
    }

    if (sign)
    {
        if (buf < end)
        {
            *buf = sign;
        }
        -- size;
        ++ buf;
    }

#ifdef PRINTF_SPECIAL
    if (type & SPECIAL)
    {
        if (base == 8)
        {
            if (buf < end)
            {
                *buf = '0';                
            }

            ++ buf;
        }
        else if (base == 16)
        {
            if (buf < end)
            {
                *buf = '0';                
            }

            ++ buf;
            if (buf < end)
            {
                *buf = type & LARGE ? 'X' : 'x';
            }
            ++ buf;
        }
    }
#endif

    /* no align to the left */
    if (!(type & LEFT))
    {
        while (size-- > 0)
        {
            if (buf < end)
            {
                *buf = c;                
            }

            ++ buf;
        }
    }

#ifdef PRINTF_PRECISION
    while (i < precision--)
    {
        if (buf < end)
        {
            *buf = '0';            
        }

        ++ buf;
    }
#endif

    /* put number in the temporary buffer */
    while (i-- > 0 && (precision_bak != 0))
    {
        if (buf < end)
        {
            *buf = tmp[i];            
        }

        ++ buf;
    }

    while (size-- > 0)
    {
        if (buf < end)
        {
            *buf = ' ';            
        }

        ++ buf;
    }

    return buf;
}

mx_int32_t vsnprintft(char *buf,
                  mx_usize_t size,
                  const char *fmt,
                  va_list args)
{
#ifdef PRINTF_LONGLONG
    unsigned long long num = 0;
#else
    long num = 0;
#endif
    int i = 0, len = 0;
    char *str = mx_null, *end = mx_null, c = 0;
    const char *s = mx_null;

    mx_uint8_t base = 0;            /* the base of number */
    mx_uint8_t flags = 0;           /* flags to print number */
    mx_uint8_t qualifier = 0;       /* 'h', 'l', or 'L' for integer fields */
    mx_int32_t field_width = 0;     /* width of output field */

#ifdef PRINTF_PRECISION
    int precision = 0;      /* min. # of digits for integers and max for a string */
#endif

    str = buf;
    end = buf + size;

    /* Make sure end is always >= buf */
    if (end < buf)
    {
        end  = ((char *) - 1);
        size = end - buf;
    }

    for (; *fmt ; ++fmt)
    {
        if (*fmt != '%')
        {
            if (str < end)
            {
                *str = *fmt;                
            }

            ++ str;
            continue;
        }

        /* process flags */
        flags = 0;

        while (1)
        {
            /* skips the first '%' also */
            ++ fmt;
            if (*fmt == '-') flags |= LEFT;
            else if (*fmt == '+') flags |= PLUS;
            else if (*fmt == ' ') flags |= SPACE;
            else if (*fmt == '#') flags |= SPECIAL;
            else if (*fmt == '0') flags |= ZEROPAD;
            else break;
        }

        /* get field width */
        field_width = -1;
        if (_ISDIGIT(*fmt))
        {
            field_width = skip_atoi(&fmt);            
        }
        else if (*fmt == '*')
        {
            ++ fmt;
            /* it's the next argument */
            field_width = va_arg(args, int);
            if (field_width < 0)
            {
                field_width = -field_width;
                flags |= LEFT;
            }
        }

#ifdef PRINTF_PRECISION
        /* get the precision */
        precision = -1;
        if (*fmt == '.')
        {
            ++ fmt;
            if (_ISDIGIT(*fmt))
            {
                precision = skip_atoi(&fmt);                
            }
            else if (*fmt == '*')
            {
                ++ fmt;
                /* it's the next argument */
                precision = va_arg(args, int);
            }
            if (precision < 0)
            {
                precision = 0;
            }
        }
#endif
        /* get the conversion qualifier */
        qualifier = 0;
#ifdef PRINTF_LONGLONG
        if (*fmt == 'h' || *fmt == 'l' || *fmt == 'L')
#else
        if (*fmt == 'h' || *fmt == 'l')
#endif
        {
            qualifier = *fmt;
            ++ fmt;
#ifdef PRINTF_LONGLONG
            if (qualifier == 'l' && *fmt == 'l')
            {
                qualifier = 'L';
                ++ fmt;
            }
#endif
        }

        /* the default base */
        base = 10;

        switch (*fmt)
        {
        case 'c':
            if (!(flags & LEFT))
            {
                while (--field_width > 0)
                {
                    if (str < end) *str = ' ';
                    ++ str;
                }
            }

            /* get character */
            c = (mx_uint8_t)va_arg(args, int);
            if (str < end)
            {
                *str = c;
            }
            ++ str;

            /* put width */
            while (--field_width > 0)
            {
                if (str < end) *str = ' ';
                ++ str;
            }
            continue;

        case 's':
            s = va_arg(args, char *);
            if (!s)
            {
                s = "(mx_null)";
            }

            len = mx_strlen(s);
#ifdef PRINTF_PRECISION
            if (precision > 0 && len > precision)
            {
                len = precision;
            }
#endif

            if (!(flags & LEFT))
            {
                while (len < field_width--)
                {
                    if (str < end) *str = ' ';
                    ++ str;
                }
            }

            for (i = 0; i < len; ++i)
            {
                if (str < end) *str = *s;
                ++ str;
                ++ s;
            }

            while (len < field_width--)
            {
                if (str < end) *str = ' ';
                ++ str;
            }
            continue;

        case 'p':
            if (field_width == -1)
            {
                field_width = sizeof(void *) << 1;
                flags |= ZEROPAD;
            }
#ifdef PRINTF_PRECISION
            str = print_number(str, end,
                               (long)va_arg(args, void *),
                               16, field_width, precision, flags);
#else
            str = print_number(str, end,
                               (long)va_arg(args, void *),
                               16, field_width, flags);
#endif
            continue;

        case '%':
            if (str < end)
            {
                *str = '%';
            }
            ++ str;
            continue;

        /* integer number formats - set up the flags and "break" */
        case 'o':
            base = 8;
            break;

        case 'X':
            flags |= LARGE;
        case 'x':
            base = 16;
            break;

        case 'd':
        case 'i':
            flags |= SIGN;
        case 'u':
            break;

        default:
            if (str < end)
            {
                *str = '%';
            }
            ++ str;

            if (*fmt)
            {
                if (str < end)
                {
                    *str = *fmt;
                }
                ++ str;
            }
            else
            {
                -- fmt;
            }
            continue;
        }

#ifdef PRINTF_LONGLONG
        if (qualifier == 'L')
        {
            num = va_arg(args, long long);
        }
        else if (qualifier == 'l')
#else
        if (qualifier == 'l')
#endif
        {
            num = va_arg(args, long);
            if (flags & SIGN)
            {
                num = (mx_int32_t)num;
            }
        }
        else if (qualifier == 'h')
        {
            num = (mx_uint16_t)va_arg(args, mx_int32_t);
            if (flags & SIGN)
            {
                num = (mx_int16_t)num;
            }
        }
        else
        {
            num = va_arg(args, long);
            if (flags & SIGN)
            {
                num = (mx_int32_t)num;
            }
        }
#ifdef PRINTF_PRECISION
        str = print_number(str, end, num, base, field_width, precision, flags);
#else
        str = print_number(str, end, num, base, field_width, flags);
#endif
    }

    if (size > 0)
    {
        if (str < end)
        {
            *str = '\0';
        }
        else
        {
            end[-1] = '\0';
        }
    }

    /* the trailing XP_null byte doesn't count towards the total
    * ++str;
    */
    return str - buf;
}

/**
 * add a console port
 * @param pconsole: the pointer of console
 * @param name: the console name
 * @param putc: put char function callback of console
 * @return: void
 */
void console_add (console_pt pconsole, const char* name, console_putc_t putc)
{
    pconsole->name = name;
    pconsole->putc = putc;
    mx_slist_insert_after(&cons.slist, &pconsole->slist);
}

/**
 * add a console port and use it
 * @param pconsole: the pointer of console
 * @param name: the console name
 * @param putc: put char function callback of console
 * @return: void
 */
void console_addau (console_pt pconsole, char* name, console_putc_t putc)
{
    console_add(pconsole, name, putc);
    pbase = pconsole;
}

/**
 * get a console by name
 * @param name: the console name
 * @return: the console pointer
 */
console_pt console_get (char* name)
{
    console_pt ret = mx_null;

    mx_slist_foreach(&cons.slist, l, {
        console_pt con = container(l, console_t, slist);
        if (mx_strcmp(con->name, name) == 0)
        {
            ret = con;
        }
    });
    return ret;
}

/**
 * choose a console
 * @param name: the console name
 * @return: mx_true/mx_false
 */
mx_bool_t console_choose (char* name)
{
    console_pt con;
    con = console_get(name);
    if (con)
    {
        pbase = con;
        return mx_true;
    }
    else
    {
        return mx_false;
    }
}

/**
 * console log
 * @param fmt: string format
 * @param ...: place variable
 * @return: void
 */
void console(const char *fmt, ...)
{
    va_list args;
    mx_uint8_t i;
    mx_usize_t length = 0;
    static char outbuf[CONSOLEBUF_SIZE];
    va_start(args, fmt);
    length = vsnprintft(outbuf, sizeof(outbuf) - 1, fmt, args);
    if (length > CONSOLEBUF_SIZE - 1)
    {
        length = CONSOLEBUF_SIZE - 1;        
    }
    for (i = 0; i < mx_strlen(outbuf); i++)
    {
        pbase->putc(outbuf[i]);
    }
    va_end(args);
}
