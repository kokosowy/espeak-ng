/* Compatibility shim for <wchar.h>
 *
 * Copyright (C) 2017 Reece H. Dunn
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see: <http://www.gnu.org/licenses/>.
 */

#ifdef _MSC_VER
#if _MSC_VER >= 1900 // Visual C++ 14 (Visual Studio 2015) and above...
#include <../ucrt/wchar.h>
#else
#include <../include/wchar.h>
#endif
#else
#pragma GCC system_header // Silence "warning: #include_next is a GCC extension"
#include_next <wchar.h>
#endif

#ifndef WCHAR_H_COMPAT_SHIM
#define WCHAR_H_COMPAT_SHIM

#include <ucd/ucd.h>

#if defined(__AROS__) || defined(__MORPHOS__)
#include <stdlib.h>
// numbers are ASCII; what follows them is not looked at
static inline double compat_wcstod(const wchar_t *text, wchar_t **end)
{
	char buf[64];
	char *tail;
	int n = 0;
	while (n < (int)sizeof(buf)-1 && text[n] > 0 && text[n] < 128) {
		buf[n] = (char)text[n];
		n++;
	}
	buf[n] = 0;
	double value = strtod(buf, &tail);
	if (end != NULL)
		*end = (wchar_t *)text + (tail - buf);
	return value;
}
#define wcstod compat_wcstod
#endif

#endif
