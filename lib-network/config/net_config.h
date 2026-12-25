/**
 * @file net_config.h
 *
 */
/* Copyright (C) 2021-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_NETWORK_CONFIG_NET_CONFIG_H_
#define LIB_NETWORK_CONFIG_NET_CONFIG_H_

// Valid hostnames (as per RFC 1123) must consist only of ASCII letters (a-z, A-Z), digits (0-9), and hyphens (-). 
// Labels must be 1-63 characters, with a maximum total length of 253 characters. 
// They cannot start or end with a hyphen, and should not be all-numeric. 

#if defined(__linux__) || defined (__APPLE__)
# define UDP_MAX_PORTS_ALLOWED			32
# define IGMP_MAX_JOINS_ALLOWED			(4 + (8 * 4)) /* 8 outputs x 4 Universes */
# define TCP_MAX_TCBS_ALLOWED			32
# define TCP_MAX_PORTS_ALLOWED			2
#else
# define TCP_MAX_PORTS_ALLOWED			1
#ifdef H3
#ifndef HOST_NAME_PREFIX
#   define HOST_NAME_PREFIX				"allwinner-"
#endif // HOST_NAME_PREFIX
#  define UDP_MAX_PORTS_ALLOWED			16
#  define IGMP_MAX_JOINS_ALLOWED		(4 + (8 * 4)) /* 8 outputs x 4 Universes */
#  define TCP_MAX_TCBS_ALLOWED			16
# elif defined (GD32)
/*
 * Supports checking IPv4 header checksum and TCP, UDP, or ICMP checksum encapsulated in IPv4 or IPv6 datagram.
 */
#  define CHECKSUM_BY_HARDWARE
#ifndef HOST_NAME_PREFIX
#   define HOST_NAME_PREFIX				"gigadevice-"
#endif // HOST_NAME_PREFIX
#ifndef UDP_MAX_PORTS_ALLOWED
#   define UDP_MAX_PORTS_ALLOWED		8
#endif // UDP_MAX_PORTS_ALLOWED
#ifndef IGMP_MAX_JOINS_ALLOWED
#   define IGMP_MAX_JOINS_ALLOWED		(4 + (8 * 4)) /* 8 outputs x 4 Universes */
#endif // IGMP_MAX_JOINS_ALLOWED
#ifndef TCP_MAX_TCBS_ALLOWED
#   define TCP_MAX_TCBS_ALLOWED			6
#endif // TCP_MAX_TCBS_ALLOWED
# else
#  error
#endif // H3
#endif // defined(__linux__) || defined (__APPLE__)

#ifndef UDP_MAX_PORTS_ALLOWED
# error
#endif // UDP_MAX_PORTS_ALLOWED

#ifndef IGMP_MAX_JOINS_ALLOWED
# error
#endif // IGMP_MAX_JOINS_ALLOWED

#ifndef TCP_MAX_PORTS_ALLOWED
# error
#endif // TCP_MAX_PORTS_ALLOWED

#ifndef TCP_MAX_TCBS_ALLOWED
# error
#endif // TCP_MAX_TCBS_ALLOWED

#endif // LIB_NETWORK_CONFIG_NET_CONFIG_H_
