#pragma once
#include <curl/curl.h>

// Allow only HTTPS for the request and for any redirect it follows.
// Without this, CURLOPT_FOLLOWLOCATION would follow a redirect to plain HTTP
// (sending the HERE API key in clear text) or to other protocols.
inline void RestrictCurlToHttps(CURL* c) {
#if LIBCURL_VERSION_NUM >= 0x075500   // 7.85.0: string-based options
    curl_easy_setopt(c, CURLOPT_PROTOCOLS_STR, "https");
    curl_easy_setopt(c, CURLOPT_REDIR_PROTOCOLS_STR, "https");
#else
    curl_easy_setopt(c, CURLOPT_PROTOCOLS, (long)CURLPROTO_HTTPS);
    curl_easy_setopt(c, CURLOPT_REDIR_PROTOCOLS, (long)CURLPROTO_HTTPS);
#endif
    curl_easy_setopt(c, CURLOPT_MAXREDIRS, 5L);
}
