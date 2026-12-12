#include "../../operation-mode.h"
#include "../../../engine/object-manager.h"

class ObjectEditor : public OperationMode {
public:
    Object* selection{ nullptr };

    ObjectEditor();
};
