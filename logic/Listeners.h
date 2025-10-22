#ifndef NETWORKDATALOADER_LISTENERS_H
#define NETWORKDATALOADER_LISTENERS_H
enum State {
    Idle = 0,
    Downloading,
    Providing,
    Finished,
    Error,
};

template <typename T>
class IStateAndDataListener {
public:
    virtual void onStateChange(State newState) = 0;  // pure virtual listener
    virtual void onNewData(const T* object) = 0;  // pure virtual listener
    virtual ~IStateAndDataListener() = default;             // virtual destructor
};
#endif //NETWORKDATALOADER_LISTENERS_H