#include "app.h"

int main(int argc, char** argv) {
    Application* app = new Application{};
    app->init();
    app->loop();
    app->shutdown();
    delete app;
    
    return 0;
}
