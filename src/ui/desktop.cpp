#include "desktop.h"

void Desktop::init() {

}

void Desktop::render() {
    for (auto* panel : panels)
        panel->render();
}
