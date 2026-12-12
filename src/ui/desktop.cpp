#include "desktop.h"

void Desktop::init() {

}

void Desktop::render() {
    if (currentOpMode)
        currentOpMode->render();

    for (auto& panel : panels)
        panel->render();
}
