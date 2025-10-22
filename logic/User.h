#ifndef NETWORKDATALOADER_USER_H
#define NETWORKDATALOADER_USER_H
#include <string>
#include <json/value.h>

#include "Deserializable.h"

class User : public IDeserializable {
public:

    class UserFactory : public IDeserializableFactory {
    public:
        std::unique_ptr<IDeserializable> createDeserializable(const Json::Value &object) override {
            std::unique_ptr<IDeserializable> result = std::make_unique<User>();
            if (result->parseFromJsonObject(object)) {
                return std::move(result);
            }
            return {nullptr};
        }
    };

    bool parseFromJsonObject(const Json::Value &object) override;
    std::string toString() const override;

    int id = -1;
    std::string name;
    std::string email;
    std::string phone;
    std::string username;
    std::string website;
private:

};

#endif //NETWORKDATALOADER_USER_H