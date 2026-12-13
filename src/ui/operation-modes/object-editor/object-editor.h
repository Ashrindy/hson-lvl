#include "../../operation-mode.h"
#include "../../../engine/object-manager.h"

hl::hson::parameter createParameterByType(const char* type);
inline hl::hson::parameter createParameterByType(const std::string& type) { return createParameterByType(type.c_str()); }

class ObjectEditor : public OperationMode {
public:
    Object* selection{ nullptr };
    // Temporary fix for smooth rotating.
    glm::vec3 selectedEulerAngleRotation{ 0 };

    ObjectEditor();
    void select(Object* newSelection);
};
