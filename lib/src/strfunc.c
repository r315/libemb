
#include <stdarg.h>
#include "strfunc.h"

/**
 * @brief Find next character in a string
 *
 * Note: change to const char* creates multiple errors
 * */
char *skipSpaces(char *str){
	while((*str == ' ' || *str == '\t') && *str != '\0')
		str++;
	return str;
}

/**
 * @brief Replaces spaces in a string with string terminator, aka string split
 *
 * \param str : pointer to input string
 * \param argv : pointer to output string array
 * \return : number of strings
 * */
uint32_t strToArray(char *str, char **argv, int max_arg)
{
    uint32_t argc = 0;

    if(!str || !argv || !max_arg){
        return 0;
    }

	str = skipSpaces(str);

	if(*str == '\0')
		return 0;

	argv[argc++] = str;

    while(*str != '\0'){
        if(*str == ' '){
			*str = '\0';
			str = skipSpaces(str + 1);
			if(*str != '\0'){
				argv[argc++] = str;
                if(argc == (uint32_t)(max_arg - 1)){
                    break;
                }
            }
        }else{
			str++;
		}
    }

	argv[argc] = NULL;

	return argc;
}
/**
 * @brief Unsafe String length
 * last time this was changed, was due
 * to compiler optimization.
 * somehow with -Os compiler create an infinite loop
 * not sure if was due to function name, so name was changed,
 * applications should be updated
 * */
int xstrlen(const char *str) {
	int count = 0;

    if (str){
        while (str[count] != '\0') {
            count++;
        }
    }

	return count;
}

/**
 * @brief Find a string in string array and return index
 *
 * \param str : pointer to string to be found
 * \param strarr : array of pointers to string
 * \return : index, -1 if not found
 * */
int32_t strFind(const char *str, char *strarr[], uint16_t arrsize){
    for(uint32_t i = 0; i < arrsize; i++){
        if(xstrcmp(str, strarr[i]) == 0){
            return i;
        }
    }
    return -1;
}
/**
 * Searches for the first occurrence of the character c
 * in the string pointed to by the argument str.
 *
 * \param str   - input string
 * \param c     - character to be found
 * \return      - pointer to found char if found, pointer to string terminator if not
 * */
char *chrinstr(const char *str, char c) {
	if (str == NULL) return 0;
	while (*str) {
		if (*str == c)
			break;
		str += 1;
	}
	return (char*)str;
}

/**
 * Return pointer to next separated word by ' ' in the given string
 *
 * \param line  - pointer to string
 * \return      - pointer to first character of next word, pointer to string terminator
 * */
char *nextWord(char *line) {
	line = chrinstr(line, ' ');
	if (*line != '\0')
		line++;
	return line;
}

/**
 * Try to parse an hex string to integer from parameter line
 * and move to line pointer to next parameter
 *
 * \param  line pointer to string pointer
 * \param  value pointer to output value
 * \return 1 if success and increments line pointer, 0 on failure no parameters are affected
 * */
uint8_t nextHex(char **line, uint32_t *value) {
	if (ha2u(*line, value)) {
		*line = nextWord(*line);
		return 1;
	}
	return 0;
}

/**
 * Try to get an integer number from a given string
  *
 * \param  line - pointer to string pointer
 * \param  value - pointer to output value
 * \return 1 - if success and move to next substring, 0 - on failure no parameters are affected
 * */
uint8_t nextInt(char **line, int32_t *value) {
	if (ia2i(*line, value)) {
		*line = nextWord(*line);
		return 1;
	}
	return 0;
}

/**
 * Try to parse a double number from a given string
  *
 * \param  line - pointer to string pointer
 * \param  value - pointer to output value
 * \return 1:if success and move to next substring, 0:on failure no parameters are affected
 * */
uint8_t nextDouble(char **line, double *value) {
	if (da2d(*line, value)) {
		*line = nextWord(*line);
		return 1;
	}
	return 0;
}


/**
 * Get first char of sprint pointed by line, and advance that pointer to next char
 * by skiping space character
 * \param line		pointer string pointer
 * \return		first char of current word
 *
 * */
char nextChar(char **line) {
	char c;
	c = *line[0];
	*line = nextWord(*line);
	return c;
}

/**
 * @brief Compare if first word in a string is equal to the given word.
 *
 * @param str:    pointer to word pointer to be compared
 * @param word:   pointer to comparing word
 *
 * @return      - 1 if match and move str pointer to next word,
 *                0 not equal and no parameter changed
 * */
uint8_t isNextWord(char **str, const char *word) {
	char *str1 = *str;

	while (*word != '\0') {
		if (*str1 != *word)
			return 0;
		str1++;
		word++;
	}
	*str = nextWord(*str);
	return 1;
}


/**
 * @brief get first occuring substring from a token split of a given string
 *
 * @param str:		reference to input string, on return the reference will pointer
 * 					for then remaining string.
 * @param token:	token to split the string
 * @param len:		length of the given string
 * @param saveptr:	pointer for saving the remaining string
 *
 * returns: 		pointer for found sub string or null if not splitted
 **/
char *strsub(char *str, const char token, uint8_t len, char **saveptr) {
	char *ptr, i = 0;

	if (str == NULL) {
		return NULL;
	}

	// save pointer for return
	ptr = str;

	// search token, if finds it
	// replace it with string terminator character
	while (*ptr && i < len) {
		if (*ptr == token) {
			*ptr = '\0';
			break;
		}
		ptr += 1;
		i++;
	}

	// got to the end of the string and token was not found return null
	// or string is empty
	if (i == len || ptr == str) {
		return NULL;
	}

	// if specified, return pointer to remaining string
	if (saveptr != NULL) {
		*saveptr = ptr + 1;
	}

	// return pointer to substring
	return str;
}

/**
 * @brief Compares two if strings are equal until str1 end
 *
 * @param str1: first string
 * @param str2: second string
 *
 * @return 0 if equal, difference of first non equal char
 * */
char xstrcmp(const char *str1, const char *str2) {
	while (*str1 == *str2) {
		if (*str1 == '\0')
			return 0;
		str1++;
		str2++;
	}
	return (*str1 - *str2);
}

/**
 * @brief
 * @param dst
 * @param src
 * @param maxLen
 */
void xstrcpy(char *dst, const char *src, uint8_t maxLen) {
	while(maxLen--){
		*dst++ = *src;
		if(*src == '\0'){
			break;
		}
		src++;
	}
}

/**
 * Try to parse a string representing a integer to integer value
 *
 * \param  str - pointer to input string
 * \param  value - pointer to output value
 * \return number of converted digits
 * */
uint8_t ia2i(const char *str, int32_t *value) {
	int val = 0;
	char c;
	uint8_t s = 0;

	if(str == NULL){
		return 0;
	}

    c = *str;

    if(c == '\0'){
        return 0;
    }

	if (c == '-') {
		s = (1 << 7); // Set signal flag
		str++;
		c = *str;
	}

	do{
		if (c > '/' && c < ':') {
			c -= '0';
			val = val * 10 + c;
			s++;
		}
		else {
			return 0;
		}
		c = *(++str);
	}while (c != ' ' && c != '\n' && c != '\r' && c != '\0');

	// check signal flag
	*value = (s & (1 << 7)) ? -val : val;

	return s & 0x7F;
}

/**
 * Try to parse a string representing a hex number to integer value
 *
 * \param  str	pointer to input string
 * \param  value  pointer to output value
 * \return 1 if success, 0 if failed
 * */
uint8_t ha2u(const char *str, uint32_t *value) {
	uint32_t val = 0;
	char c;

	if(str == NULL){
		return 0;
	}

    c = *str;

    if(c == '\0'){
        return 0;
    }

	do {
		val <<= 4;
		if (c > '`' && c < 'g') {
			c -= 'W';
		}
		else if ((c > '@' && c < 'G')) {
			c -= '7';
		}
		else if (c > '/' && c < ':') {
			c -= '0';
		}
		else {
			return 0;
		}

		val |= c;
		c = *(++str);

	} while (c != '\0' && c != ' ' && c != '\n' && c != '\r');

	*value = val;
	return 1;
}

/**
 * Try to parse a string representing a double to double value
 *
 * \param  str - pointer to input string
 * \param  value - pointer to output value
 * \return 1:success, 0:failed
 * */
uint8_t da2d(const char *str, double *value) {
	uint8_t s = 0;
	double val = 0;
	char c;
	int decimal = 1;

	if(str == NULL){
		return 0;
	}

    c = *str;

    if(c == '\0'){
        return 0;
    }

	if (c == '-') {
		s = (1 << 7); // Set signal flag
		str++;
		c = *str;
	}

	do {
		if (c > '/' && c < ':') {
			c -= '0';
			val = val * 10 + c;
			if (s & (1 << 6))
				decimal *= 10;
			s++;
		}else if(c == '.'){
			s |= (1 << 6);	// Set decimal point flag
		}else {
			return 0;
		}
		c = *(++str);
	} while (c != ' ' && c != '\n' && c != '\r' && c != '\0');

	val = val / decimal;

	// check signal flag
	*value = (s & (1 << 7)) ? -val : val;

	return s & 0x3F;
}


/**
 * @brief Convert 32-bit integer number to string
 *
 * ndig = 0    |123456
 *             |-123456
 *
 * ndig =5 val=123      |  123|
 *         val=-123     | -123|
 *
 * ndig =5 val=123456   |12345|
 *         val=-123456  |-1234|
 *
 * ndig =-5 val=123     |00123|
 *          val=-123    |-0123|
 *
 * ndig =-5 val=123456  |12345|
 *          val=-123456 |-1234|
 *
 * \param dst 	:	pointer to destination buffer
 * \param val	:	value to be converted
 * \param radix	:	base of conversion (10/16) if positive
 *                  convert as unsigned
 * \param ndig 	:	Minimum number of digits, still limited
 *                  to local buffer with size I2IA_MAX_DIG
 *                  ndig > 0 pad with ' ', right aligned
 *                  ndig < 0 pad with '0', right aligned
 *                  ndig = 0 no padding, Left aligned
 *
 * \return 		:	number of digits written to dst
 * */
#define I2IA_MAX_DIG    10
uint32_t i2ia(char *dst, int32_t val, int base, int ndig){
	char buf[I2IA_MAX_DIG + 1];  // '-' + 10 Maximum number of digits used by int32
	uint8_t i, c, sgn = 0, pad;
    // convert as signed?
    if(base < 0){
	    base = -base;
	    if (val < 0) {
            val = -val;
            sgn = '-';
        }
	}
    // convert from right to left
	i = sizeof(buf);
    // do conversion
	do {
		c = (uint8_t)((uint32_t)val % base);
		if (c >= 10) c += 7;
		c += '0';
		buf[--i] = c;
		val = (uint32_t)val / base;
	} while (val);
    // get current length
    uint8_t len = sizeof(buf) - i;
    // Check for padding
    if(ndig){
        // limit number of digits to buffer size
	    if (ndig > I2IA_MAX_DIG) {
		    ndig = I2IA_MAX_DIG;
	    }
        // Select padding
        if (ndig < 0) {
            ndig = -ndig;
            pad = '0';
            // decrease padding by one, when sign is present
	        if (sgn){ len++; }
        }else{
            pad = ' ';
            // apply sign before padding
	        if (sgn){
                len++;
                buf[--i] = sgn;
                sgn = 0;
            }
        }
        // apply padding
    	while (len < ndig) {
	    	buf[--i] = pad;
            len++;
    	}
    }
    // apply sign after left most digit or zero padding
	if (sgn) buf[--i] = sgn;
    // Copy only ndig, if specified
    if(ndig){
        len = ndig;
    }else{
        len = sizeof(buf) - i;
        ndig = len;
    }
    // copy to output buffer
	while(ndig--){
		*dst++ = buf[i++];
	}
	// terminate output string
	*dst = '\0';
    // return number of converted digits
	return len;
}

/**
 * @brief Convert double number to string
 *
 * https://en.wikipedia.org/wiki/Single-precision_floating-point_format
 * https://wirejungle.wordpress.com/2011/08/06/displaying-floating-point-numbers
 *
 * \param dst 		: pointer to destination buffer
 * \param f			: value to be converted
 * \param places	: number of decimal places
 * \return 			: number of digits written to dst
 * */
uint32_t d2da(char *dst, double f, uint8_t places){
	int32_t int_part, frac_part;
	uint8_t prec;
	char *s = dst;

	int_part = (long)(f);

	if (places > FLOAT_MAX_PRECISION)
		places = FLOAT_MAX_PRECISION;

	frac_part = 0;
	prec = 0;

	while ((prec++) < places) {
		f *= 10;
		frac_part = (frac_part * 10) + (long)f - ((long)f / 10) * 10;  //((long)f%10);
	}

	dst += i2ia(dst, int_part, -10, 0);
	*dst++ = '.';
	dst += i2ia(dst, abs(frac_part), 10, -places);

	return (dst - s);
}

/**
 * @brief String formater
 *
 * Supported format specifiers:
 * %c, %s, %d, %u, %x, %f, %ld, %lx, %lu, %#d %#u, %#b, %.#f
 *
 * */
uint32_t strformater(char *dst, int len, const char* fmt, va_list arp)
{
	int r, w, zp, dp;
    char c, *p, *start = dst;
    char *end = dst + (len > 0 ? len - 1 : 0); // leave space for '\0'

    if (len <= 0) {
        return 0;  // nothing can be written
    }

    while ((c = *fmt++) != '\0') {
        if (dst >= end) break;  // buffer full

        // output character if not format specifier start character
        if (c != '%') { *dst++ = (char)c; continue; }
        c = *fmt++;
        // %%
        if(c == '%'){ *dst++ = (char)c; continue; }
        // handle specifier
        dp = w = r = zp = 0;
        // handle %0# or %.#
        if (c == '.') { dp = 1; c = *fmt++; }
        if (c == '0') { zp = 1; c = *fmt++; }
        // width of number
        while ((c >= '0') && (c <= '9')) {
            w = w * 10 + (c - '0');
            c = *fmt++;
        }
        // skip l specifier, see below why
        if (c == 'l') {
            c = *fmt++;
        }
        // break on unexpected string end
        if (c == '\0') break;
        // normal string
        if (c == 's') {
            p = va_arg(arp, char*);
            while (*p && dst < end) {
                *dst++ = *p++;
            }
            continue;
        }
        // normal character
        if (c == 'c') {
            if (dst < end) {
                *dst++ = (char)va_arg(arp, int);
            }
            continue;
        }

        if (c == 'u') r = 10;
        if (c == 'd') r = -10;
        if (c == 'X' || c == 'x') r = 16;
        if (c == 'b') r = 2;
        if (c == 'f') {
            if (!dp) w = FLOAT_MAX_PRECISION;
            if (dst < end) {
                int space = end - dst;
                int written = d2da(dst, va_arg(arp, double), w);
                if (written >= space) written = space;
                dst += written;
            }
            continue;
        }

        // break on unsupported specifier
        if (!r) break;
        if (zp) w = -w;

        if (dst < end) {
            int space = end - dst;
            int written;
            /* ignoring l specifier since int and long
                have same size for 32bit arm gcc.

                sizeof(short) = 2
                sizeof(int) = 4
                sizeof(long) = 4
                sizeof(long long) = 8
            */
            written = (r > 0) ?
                i2ia(dst, (unsigned int)va_arg(arp, int), r, w) :
                i2ia(dst, (int)va_arg(arp, int), r, w);
            /*
            if (l) {
                written = i2ia(dst, (long)va_arg(arp, long), r, w);
            } else {
                if (r > 0)
                    written = i2ia(dst, (unsigned long)va_arg(arp, int), r, w);
                else
                    written = i2ia(dst, (long)va_arg(arp, int), r, w);
            }
            */
            if (written >= space) written = space;
            dst += written;
        }
    }

    *dst = '\0';  // always terminate
    return (uint32_t)(dst - start);
}

int strsnprintf(char *out, int len, const char* fmt, ...)
{
	va_list arp;
	va_start(arp, fmt);
	len = strformater(out, len, fmt, arp);
	va_end(arp);
	return len;
}
//-----------------------------------------------------------
//
//-----------------------------------------------------------
void *memcpy(void * destination, const void * source, size_t num) {
	for (size_t i = 0; i < num; i++) {
		*((uint8_t*)destination + i) = *((uint8_t*)source);
		source = (uint8_t*)source + 1;
	}
	return destination;
}

void *memmove(void * dst, const void * src, size_t len) {
    uint8_t *pdst, *psrc;

    if(dst < src){
        pdst = (uint8_t*)dst;
        psrc = (uint8_t*)src;
        while(len--){
            *pdst++ = *psrc++;
        }
    }else{
        pdst = (uint8_t*)dst + len;
        psrc = (uint8_t*)src + len;
        while(len--){
            *pdst-- = *psrc--;
        }
    }
    return dst;
}

void *memset(void * ptr, int value, size_t count) {
    for (size_t i = 0; i < count; i++) {
	    *((volatile uint8_t*)ptr + i) = (uint8_t)value;
    }
	return ptr;
}

void memset16(uint16_t *dst, uint16_t c, uint32_t n){
    while(n--){ *dst++ = c;  }
}

void memcpy16(uint16_t *dst, uint16_t *src, uint32_t n){
    while(n--){ *dst++ = *src++;  }
}

void memset32(uint32_t *dst, uint32_t c, uint32_t n){
    while(n--){ *dst++ = c;  }
}

void memcpy32(uint32_t *dst, uint32_t *src, uint32_t n){
    while(n--){ *dst++ = *src++;  }
}

#if 1 //STRFUNC_TEST

uint32_t test(char*buf, int len, int (*write)(const char*, int), const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    uint32_t n = strformater(buf, len, fmt, ap);
    va_end(ap);

    return write(buf, n);
}

void strformater_test(int (*write)(const char*, int))
{
    char buf[128];

    test(buf, sizeof(buf), write, "char        : %c\n", 'A');         // A
    test(buf, sizeof(buf), write, "string      : %s\n", "hello");     // hello
    test(buf, 18, write, "%s\n", "Write to small buffer");            // Write to small bu
    write("\n", 1);
    test(buf, sizeof(buf), write, "percent     : %%\n");              // %
    test(buf, sizeof(buf), write, "int         : %d\n", -12345678);   // -12345678
    test(buf, sizeof(buf), write, "uint        : %u\n", 456u);        // 456
    test(buf, sizeof(buf), write, "hex         : %x\n", 0xabc);       // ABC
    test(buf, sizeof(buf), write, "bin         : %b\n", 0b101101);    // 101101
    test(buf, sizeof(buf), write, "long        : %ld\n", -123456789L);// -123456789
    test(buf, sizeof(buf), write, "ulong       : %lu\n",-123456789L); // 4171510507
    test(buf, sizeof(buf), write, "float       : %f\n", 3.141592653); // 3.141592
    test(buf, sizeof(buf), write, "float trunc : %.3f\n",3.141592653);// 3.141
    test(buf, sizeof(buf), write, "right align : %5d\n", 123);        // |  123|
    test(buf, sizeof(buf), write, "            : %5d\n", -123);       // | -123|
    test(buf, sizeof(buf), write, "            : %5d\n", 12345);      // |12345|
    test(buf, sizeof(buf), write, "            : %5d\n", -123);       // |-1234|
    test(buf, sizeof(buf), write, "            : %05d\n", 123);       // |00123|
    test(buf, sizeof(buf), write, "            : %05d\n", -123);      // |-0123|
    test(buf, sizeof(buf), write, "right trunc : %5d\n", 123456);     // |12345|
    test(buf, sizeof(buf), write, "            : %5d\n", -123456);    // |-1234|

    // buffer limit test

    write("\n", 1);
}

#endif