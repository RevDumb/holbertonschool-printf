#include <stdarg.h>
#include <unistd.h>

/**
 * put_char - write one character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */
int put_char(char c)
{
	return (write(1, &c, 1));
}

/**
 * put_str - write a string to stdout
 * @s: string to write; NULL prints "(null)"
 *
 * Return: number of characters written, or -1 on error
 */
int put_str(char *s)
{
	int len = 0;

	if (s == NULL)
		s = "(null)";
	while (s[len])
		len++;
	return (write(1, s, len));
}

/**
 * put_int - write an int to stdout
 * @i: the integer to printt
 *
 * Return: number of characters printed
 */
int put_int(int i)
{
	int count = 0;

	if (i < 0)
	{
		write(1, "-", 1);
		count++;
		if (i == -2147483648)
		{
			count += put_int(214748364);
			write(1, "8", 1);
			count++;
			return (count);
		}
	i = -i;
	}
	if (i >= 10)
	{
		count += put_int(i / 10);
		write(1, &"0123456789"[i % 10], 1);
		count++;
		return (count);
	}
}


/**
 * _printf - produce output according to a format
 * @format: character string with zero or more directives
 *
 * Handles the conversion specifiers c, s and %.
 * Any other specifier is printed as is, '%' included.
 *
 * Return: number of characters printed, or -1 on error
 * (NULL format, a lone '%' at the end, or a failed write)
 */
int _printf(const char *format, ...)
{
	va_list args;
	int count = 0, n = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (; *format; format++)
	{
		if (*format != '%') /* check if its specifier */
			n = put_char(*format); /* print as is */
		else
		{
			format++;
			if (*format == '\0') /* check for null terminator */
			{
				va_end(args);
				return (-1);
			}
			if (*format == 'c') /* check if its char */
			{
                /* read the next argument and print it */
                n = put_char((char)va_arg(args, int)); 
            }
			else if (*format == 's') /* check if its string */
            {
                /* read the next argument and print it */
                n = put_str(va_arg(args, char *)); 
            }
			else if (*format == 'i') /* check if its int */
	    {
		/* read the next argument and print it */
		n = put_int(va_arg(args, int));
	    }
			else if (*format == '%') /* print one '%' */
            {
                /* print as is */
                n = put_char('%'); 
            }
			else
			{
                /* print the unknown adjacent */
                n = put_char('%');
                if (n != -1)
                {
                    if (put_char(*format) == -1)
                        n = -1;
                    else
                        n = 2;
                }
            }
		}
		if (n == -1)
		{
			va_end(args);
			return (-1);
		}
		count += n;
	}
	va_end(args);
	return (count);
}
