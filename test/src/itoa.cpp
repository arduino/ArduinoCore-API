/*
 * Copyright (c) 2020 Arduino.  All rights reserved.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

/**************************************************************************************
 * INCLUDE
 **************************************************************************************/

#include <api/itoa.h>
#include <string.h>
/**************************************************************************************
 * FUNCTION IMPLEMENTATION
 **************************************************************************************/
/* Reverse the string s in place (K&R, "The C Programming Language", 2nd ed.). */
static void reverse(char * s)
{
 size_t i = 0;
 size_t j = strlen(s);
 if (j == 0) {
   return;
 }
 j--;
 while (i < j) {
   char const c = s[i];
   s[i] = s[j];
   s[j] = c;
   i++;
   j--;
 }
}
/* Convert an unsigned value to a NUL-terminated string in the given radix
 * (2..36) and write it into str. The caller must provide a buffer large
 * enough for the result. Digits above 9 use lower-case letters, matching
 * avr-libc itoa. */
static char * ultoa_impl(unsigned long value, char * str, int radix)
{
  static char const digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
  char * p = str;
  if (radix < 2 || radix > 36) {
    str[0] = '\0';
    return str;
  }
  do {
    *p++ = digits[value % (unsigned long)radix];
    value /= (unsigned long)radix;
  } while (value > 0);
  *p = '\0';
  reverse(str);
  return str;
}
char * itoa(int value, char * str, int radix)
{
  char * out = str;
  if (value < 0 && radix == 10) {
    /* Only base 10 gets a '-' sign (avr-libc behaviour). Negate in
     * unsigned arithmetic so INT_MIN doesn't overflow. */
    *str++ = '-';
    ultoa_impl((unsigned long)(-(value + 1)) + 1UL, str, radix);
  } else {
    ultoa_impl((unsigned long)value, str, radix);
  }
  return out;
}
char * ltoa(long value, char * str, int radix)
{
  char * out = str;
  if (value < 0 && radix == 10) {
    /* Only base 10 gets a '-' sign (avr-libc behaviour). Negate in
     * unsigned arithmetic so LONG_MIN doesn't overflow. */
    *str++ = '-';
    ultoa_impl((unsigned long)(-(value + 1)) + 1UL, str, radix);
  } else {
    ultoa_impl((unsigned long)value, str, radix);
  }
  return out;
}
char * utoa(unsigned value, char *str, int radix)
{
  return ultoa_impl((unsigned long)value, str, radix);
}
char * ultoa(unsigned long value, char * str, int radix)
{
  return ultoa_impl(value, str, radix);
}
