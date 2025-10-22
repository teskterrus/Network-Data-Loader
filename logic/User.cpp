#include "User.h"

static const std::string ClassName = "User";
static const std::string FieldId = "id";
static const std::string FieldName = "name";

bool User::parseFromJsonObject(const Json::Value& object) {
    bool result = false;
    if (object.isMember(FieldId)) {
        id = object[FieldId].asInt();
        result = true;
    }
    if (object.isMember(FieldName)) {
        name = object[FieldName].asString();
    }
    return result;
}

std::string User::toString() const {
    //Didn't move some symbols to string constants for better readability
    std::string result = ClassName + "[" + FieldId + "=" + std::to_string(id) + ", ";
    if (!name.empty()) {
        result += FieldName + "=" + name + ", ";
    }
    result += "]";
    return result;
}
