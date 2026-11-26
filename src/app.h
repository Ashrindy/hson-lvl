#pragma once

class Application {
public:
    bool isRunning{ true };

    void init();
    void loop();
    ~Application();
};
