#ifndef HEADER_CURL_GENRR_H
#define HEADER_CURL_GENRR_H
/***************************************************************************
 *                                  _   _ ____  _
 *  Project                     ___| | | |  _ \| |
 *                             / __| | | | |_) | |
 *                            | (__| |_| |  _ <| |___
 *                             \___|\___/|_| \_\_____|
 *
 * Copyright (C) Daniel Stenberg, <daniel@haxx.se>, et al.
 *
 * This software is licensed as described in the file COPYING, which
 * you should have received as part of this distribution. The terms
 * are also available at https://curl.se/docs/copyright.html.
 *
 * You may opt to use, copy, modify, merge, publish, distribute and/or sell
 * copies of the Software, and permit persons to whom the Software is
 * furnished to do so, under the terms of the COPYING file.
 *
 * This software is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY
 * KIND, either express or implied.
 *
 * SPDX-License-Identifier: curl
 *
 ***************************************************************************/

#include "curl_setup.h"

#ifdef USE_ARES
#include <ares.h>
#endif

typedef enum {
  CURL_RTYPE_UNKNOWN = INT32_MAX,
  CURL_RTYPE_A = 1,
  CURL_RTYPE_MX = 15,
  CURL_RTYPE_AAAA = 28,
  CURL_RTYPE_TLSA = 52,
  CURL_RTYPE_HTTPS = 443,
} Curl_rtype;

#ifdef USE_GENRR

#define CURL_MAXLEN_host_name 253
#define MAX_HTTPSRR_ALPNS 4

struct Curl_easy;

struct Curl_rrinfo {
  struct Curl_rrset_ref *rrset;
};

struct Curl_rrset {
  Curl_rtype type;
  unsigned int class;
  struct Curl_rr* rr;
};

struct Curl_rr {
  char *wire_fmt_buf;
  size_t wire_fmt_buf_len;
  struct Curl_rr *next;
};

struct Curl_rr_tlsa {
  struct Curl_rr _rr;
  unsigned char usage;
  unsigned char selector;
  unsigned char matchingtype;
  size_t datalen;
  unsigned char *data;
};

struct Curl_rrset_ref {
  struct Curl_rrset rrset;
  struct Curl_rrset_ref *next;
};

#endif /* USE_GENRR */

#endif /* HEADER_CURL_GENRR_H */
