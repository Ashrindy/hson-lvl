#include "object-editor.h"
#include "object-hierarchy.h"
#include "object-inspector.h"

ObjectEditor::ObjectEditor() {
    addPanel<ObjectHierarchy>();
    addPanel<ObjectInspector>();
}
