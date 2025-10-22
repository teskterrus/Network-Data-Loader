#ifndef NETWORKDATALOADER_USERSVIEWMODEL_H
#define NETWORKDATALOADER_USERSVIEWMODEL_H
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "../logic/Listeners.h"


class IDeserializable;
class User;
class JsonListParser;

class UsersViewModel : public IStateAndDataListener<IDeserializable> {
public:
    struct UsersScreenState {
        UsersScreenState(const std::string* optionalScreenContent = nullptr, bool exit = false) {
            doExit = exit;
            if (optionalScreenContent != nullptr) {
                screenContent = *optionalScreenContent;
            }
        }
        bool doExit = false;
        std::string screenContent;
    };

    UsersViewModel(const std::string& url);
    ~UsersViewModel() override;

    void loadUsersOnThread();
    void cancelLoading();

    UsersScreenState getScreenState();

    void onStateChange(State newState) override;
    void onNewData(const IDeserializable *object) override;
private:
    void loadUsers();

    std::mutex bgLoadMutex;
    std::thread workerThread;

    std::string jsonUrl;
    std::unique_ptr<JsonListParser> dataProvider;
    std::deque<UsersScreenState> statusUpdates;
    bool isLoading = false;
    bool canceled = false;

};


#endif //NETWORKDATALOADER_USERSVIEWMODEL_H