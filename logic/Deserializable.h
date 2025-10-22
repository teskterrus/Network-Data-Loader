#ifndef NETWORKDATALOADER_DESERIALIZABLE_H
#define NETWORKDATALOADER_DESERIALIZABLE_H
#include <json/value.h>

class IDeserializable {
public:
    virtual bool parseFromJsonObject(const Json::Value &object) = 0;

    virtual std::string toString() const  = 0;
    virtual ~IDeserializable() = default;
};

class IDeserializableFactory {
public:
    virtual std::unique_ptr<IDeserializable> createDeserializable(const Json::Value &object) = 0;
    virtual ~IDeserializableFactory() = default;
};
#endif //NETWORKDATALOADER_DESERIALIZABLE_H