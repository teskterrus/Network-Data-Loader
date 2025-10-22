#ifndef NETWORKDATALOADER_JSONLISTPARSER_H
#define NETWORKDATALOADER_JSONLISTPARSER_H
#include <vector>
#include "User.h"
#include "Listeners.h"


class JsonListParser {
public:
    JsonListParser(const std::string& urlToLoad,
        std::unique_ptr<IDeserializableFactory> factory,
        IStateAndDataListener<IDeserializable>* listener = nullptr
    );
    //~DemoUsersProvider();

    State getState() const;
    bool downloadAndParseList();
    const std::vector<std::unique_ptr<IDeserializable>>& getParsedObjects() const;
private:

    void setState(State state);

    std::vector<std::unique_ptr<IDeserializable>> parsedObjects;
    int currentUserPos = 0;
    State state = Idle;
    std::string url;
    IStateAndDataListener<IDeserializable>* listener = nullptr;
    std::unique_ptr<IDeserializableFactory> factory = nullptr;
};


#endif //NETWORKDATALOADER_JSONLISTPARSER_H