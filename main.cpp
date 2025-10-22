#include <iostream>
#include <thread>

#include "network/CurlDataLoader.h"
#include "ui/UsersViewModel.h"

using namespace std;

int main(int argc, char* argv[] ) {

    unique_ptr<UsersViewModel> view_model = make_unique<UsersViewModel>("https://jsonplaceholder.typicode.com/users");
    view_model->loadUsersOnThread();

    //Wait for 50 user objects or till user's stream will finish
    for (int i = 0; i < 50; i++) {
        //Simulate some active user interaction with sleep, and not blocking main thread for unpredictable time waiting
        //for updates from statuses queue
        this_thread::sleep_for(chrono::milliseconds(520));

        auto state = view_model->getScreenState();
        cout << i << ":" << state.screenContent << endl;
        if (state.doExit) break;
    }
    //Second request to test restart logic with lesser delay
    view_model->loadUsersOnThread();

    //Wait for 50 user objects or till user's stream will finish
    for (int i = 0; i < 50; i++) {
        this_thread::sleep_for(chrono::milliseconds(60));
        auto state = view_model->getScreenState();
        cout << i << ":" << state.screenContent << endl;
        if (state.doExit) break;
    }


    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}