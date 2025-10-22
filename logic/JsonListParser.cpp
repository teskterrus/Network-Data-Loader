#include "JsonListParser.h"

#include <iostream>
#include <json/value.h>

#include "User.h"
#include "../network/CurlDataLoader.h"

JsonListParser::JsonListParser(const std::string& urlToLoad,
        std::unique_ptr<IDeserializableFactory> factory_ext,
        IStateAndDataListener<IDeserializable>* listener_ext
    ) {
    url = urlToLoad;
    listener = listener_ext;
    factory = std::move(factory_ext);
    state = Idle;
}

State JsonListParser::getState() const {
    return state;
}

bool JsonListParser::downloadAndParseList() {
    if (getState() == Downloading) {
        return true;
    }
    setState(Downloading);
    parsedObjects.clear();
    try {
        Json::Value jsonArray;
        auto dataLoaded = CurlDataLoader::loadJsonFromUrl(url, jsonArray);
        if (dataLoaded) {
            // std::cout << "Successfully parsed JSON data" << std::endl;
            // std::cout << "\nJSON data received:" << std::endl;
            // std::cout << jsonArray.toStyledString() << std::endl;
            if (factory && jsonArray.isArray()) {
                for (const auto& obj : jsonArray) {
                    //Nested try/catch with empty catch to skip corrupted items and parse as much correct items as possible
                    try {
                        std::unique_ptr<IDeserializable> returnedData = factory->createDeserializable(obj);
                        if (returnedData) {
                            if (state != Providing) setState(Providing);
                            if (listener) listener->onNewData(returnedData.get());
                            parsedObjects.push_back(std::move(returnedData));
                        }
                    } catch (...) {}
                }
                if (!parsedObjects.empty()) {
                    setState(Providing);
                }
            } else {
                setState(Error);
            }
        } else {
            setState(Error);
        }
    } catch (...) {
        setState(Error);
    }
    return getState() != Error;
}

const std::vector<std::unique_ptr<IDeserializable>> & JsonListParser::getParsedObjects() const {
    return parsedObjects;
}
void JsonListParser::setState(State newState) {
    if (listener && state != newState) listener->onStateChange(newState);
    state = newState;
}
