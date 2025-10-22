
#include "CurlDataLoader.h"

#include <iostream>
#include <memory>
#include <curl/curl.h>
#include <json/json.h>

std::size_t CurlDataLoader::curlCallback(
        const char* in,
        std::size_t size,
        std::size_t num,
        std::string* out)
{
    const std::size_t totalBytes(size * num);
    out->append(in, totalBytes);
    return totalBytes;
}

CurlDataLoader::CurlDataLoader() = default;

bool CurlDataLoader::loadJsonFromUrl(const std::string &url, Json::Value& jsonData) {
    boolean resultSuccess = false;
    long httpCode = 0;
    std::string httpData;
    std::tie(httpCode, httpData) = performGetRequest(url);

    if (httpCode == 200) {
        //std::cout << "\nGot successful response from " << url << std::endl;
        // Response looks good. parse the results
        Json::Reader jsonReader;
        if (jsonReader.parse(httpData, jsonData))
        {
            resultSuccess = true;
        }
    }
    return resultSuccess;
}

std::tuple<long, std::string> CurlDataLoader::performGetRequest(const std::string &url) {
    CURL* curl = curl_easy_init();

    // Set remote URL.
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    // Don't bother trying IPv6, which would increase DNS resolution time.
    curl_easy_setopt(curl, CURLOPT_IPRESOLVE, CURL_IPRESOLVE_V4);
    // Don't wait forever, set time out
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, DefaultNetworkTimeoutSeconds);
    // Follow HTTP redirects if necessary.
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    // Hook up data handling function.
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curlCallback);

    // Hook up data container (will be passed as the last parameter to the
    // callback handling function).  Can be any pointer type, since it will
    // internally be passed as a void pointer.
    std::string response;
    long responseCode = 0;
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    //long httpCode(0);
    // Run our HTTP GET command, capture the HTTP response code, and clean up.
    curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);
    curl_easy_cleanup(curl);

    return std::make_tuple(responseCode, response);// RVO or move, no large copy since C++11
}
