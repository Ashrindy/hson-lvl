#include "../../operation-mode.h"
#include "../../behaviors/selection-behavior.h"
#include "../../../engine/object-manager.h"

hl::hson::parameter createParameterByType(const char* type);
inline hl::hson::parameter createParameterByType(const std::string& type) { return createParameterByType(type.c_str()); }

class ObjectEditor : public OperationMode, public SelectionBehavior {
public:
    Object* selection{ nullptr };
    // Temporary fix for smooth rotating.
    glm::vec3 selectedEulerAngleRotation{ 0 };

    ObjectEditor();
    virtual void initBehaviors(Desktop* desktop) override;

    // Selection Behavior
    void select(Object* newSelection);
    void updateSelectedRotation();
    virtual void updateSelection(const std::vector<glm::mat4>& newMatrices) override;
    virtual std::vector<glm::mat4> getMatrices() override;
    virtual bool hasSelection() override;
};
