#include "../../operation-mode.h"
#include "../../behaviors/selection-behavior.h"
#include "../../behaviors/search-behavior.h"
#include "../../../engine/object-manager.h"

hl::hson::parameter createParameterByType(const char* type);
inline hl::hson::parameter createParameterByType(const std::string& type) { return createParameterByType(type.c_str()); }

class ObjectEditor : public OperationMode, public SelectionBehavior, public SearchBehavior {
public:
    ObjectEditor();
    virtual void initBehaviors(Desktop* desktop) override;

    // Selection Behavior
    Object* selection{ nullptr };
    glm::vec3 selectedEulerAngleRotation{ 0 }; // Temporary fix for smooth rotating.

    void select(Object* newSelection);
    void updateSelectedRotation();
    virtual void updateSelection(const std::vector<glm::mat4>& newMatrices) override;
    virtual std::vector<glm::mat4> getMatrices() override;
    virtual bool hasSelection() override;
};
