/**
 * @file apps_config.h
 *
 */
/* Copyright (C) 2021-2024 by Arjan van Vught mailto:info@gd32-dmx.org
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef LIB_NETWORK_CONFIG_APPS_CONFIG_H_
#define LIB_NETWORK_CONFIG_APPS_CONFIG_H_

#if defined(__linux__) || defined (__APPLE__)
# define MDNS_SERVICE_RECORDS_MAX	8
#else
#ifdef H3
#  define MDNS_SERVICE_RECORDS_MAX	8
# elif defined (GD32)
#ifndef MDNS_SERVICE_RECORDS_MAX
#   define MDNS_SERVICE_RECORDS_MAX	2
#endif // MDNS_SERVICE_RECORDS_MAX
# else
#  error
#endif // H3
#endif // defined(__linux__) || defined (__APPLE__)

#ifndef MDNS_SERVICE_RECORDS_MAX
# error
#endif // MDNS_SERVICE_RECORDS_MAX

#endif // LIB_NETWORK_CONFIG_APPS_CONFIG_H_
