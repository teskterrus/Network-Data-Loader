#ifndef NETWORKDATALOADER_CURLDATALOADER_H
#define NETWORKDATALOADER_CURLDATALOADER_H
#include <string>
#include <tuple>
#include <json/value.h>

class CurlDataLoader {

public:
    CurlDataLoader();

    static bool loadJsonFromUrl(const std::string &url, Json::Value &jsonData);
    //Returns http code
    static std::tuple<long, std::string> performGetRequest(const std::string &url);
private:
    static constexpr int DefaultNetworkTimeoutSeconds = 15;//
    static std::size_t curlCallback(
            const char* in,
            std::size_t size,
            std::size_t num,
            std::string* out);
};


#endif //NETWORKDATALOADER_CURLDATALOADER_H