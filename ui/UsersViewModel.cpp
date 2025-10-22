#include "UsersViewModel.h"

#include <thread>

#include "../logic/JsonListParser.h"

static const std::string StartString = "Hello! This is network JSON loading demo app";
static const std::string DownloadingString = "Started data download from:";
static const std::string ProvidingString = "Successfully downloaded and parsed JSON, starting to send users";
static const std::string ErrorString = "Failed to get Users";
static const std::string FinishedString = "Finished sending Users";
static const std::string GotUserString = "New User:";

UsersViewModel::UsersViewModel(const std::string &url)
    : dataProvider(std::make_unique<JsonListParser>(url,
        std::make_unique<User::UserFactory>(User::UserFactory()),
        this)), jsonUrl(url)
{
    statusUpdates.emplace_back(&StartString);
}

UsersViewModel::~UsersViewModel() {
    canceled = true;
    //As our thread is single shot - just wait for it to complete
    if (workerThread.joinable()) {
        workerThread.join();
    }
}

void UsersViewModel::loadUsersOnThread() {
    std::lock_guard<std::mutex> lock(bgLoadMutex);
    if (!isLoading) {
        if (workerThread.joinable()) {
            //Handle restart with joining finished thread and updating status
            workerThread.join();
            statusUpdates.clear();
            statusUpdates.emplace_back(&StartString);
        }
        isLoading = true;
        canceled = false;
        workerThread = std::thread(&UsersViewModel::loadUsers, this);
    }
}

void UsersViewModel::cancelLoading() {
    std::lock_guard<std::mutex> lock(bgLoadMutex);
    canceled = true;
}

void UsersViewModel::loadUsers() {
    dataProvider->downloadAndParseList();
    onStateChange(Finished);
}

//Provides all the states history, or the last state
UsersViewModel::UsersScreenState UsersViewModel::getScreenState() {
    std::lock_guard<std::mutex> lock(bgLoadMutex);
    UsersScreenState result = statusUpdates.front();
    if (statusUpdates.size() > 1) {
        statusUpdates.pop_front();
    }
    return result;
}

void UsersViewModel::onStateChange(State newState) {
    std::lock_guard<std::mutex> lock(bgLoadMutex);
    switch (newState) {
        // case Idle:
        //     std::cout << "State: Idle\n";
        //     break;
        case Downloading: {
                std::string statusAndUrl = DownloadingString + jsonUrl;
                statusUpdates.emplace_back(&statusAndUrl);
            }
            break;
        case Providing:
            statusUpdates.emplace_back(&ProvidingString);
            break;
        case Error:
            statusUpdates.emplace_back(&ErrorString);
            isLoading = false;
            break;
        case Finished:
            statusUpdates.emplace_back(&FinishedString, true);
            isLoading = false;
            break;
        default:
            break;
    }
    //bgLoadMutex.unlock();
}

void UsersViewModel::onNewData(const IDeserializable *object) {
    if (object != nullptr) {
        std::unique_lock<std::mutex> lock(bgLoadMutex);
        std::string userStr = GotUserString + object->toString();
        statusUpdates.emplace_back(&userStr);
        lock.unlock();
        if (!canceled) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
}
