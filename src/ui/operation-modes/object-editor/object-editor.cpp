#include "../../../app.h"
#include "../../desktop.h"
#include "object-editor.h"
#include "object-hierarchy.h"
#include "object-inspector.h"

hl::hson::parameter createParameterByType(const char* type) {
	hl::hson::parameter param{};
	auto* app = Application::instance;
	auto& tem = app->templateManager.selectedTemplate->hsonTemplate;

	if      (hl::reflect::is_bool_type(type))       param = hl::hson::parameter{ hl::hson::parameter_type::boolean };
	else if (hl::reflect::is_int_type(type))        param = hl::hson::parameter{ hl::hson::parameter_type::signed_integer };
	else if (hl::reflect::is_uint_type(type))       param = hl::hson::parameter{ hl::hson::parameter_type::unsigned_integer };
	else if (hl::reflect::is_floating_type(type))   param = hl::hson::parameter{ hl::hson::parameter_type::floating };
	else if (hl::reflect::is_string_type(type))     param = hl::hson::parameter{ hl::hson::parameter_type::string };
	else if (hl::reflect::is_array_type(type))      param = hl::hson::parameter{ hl::hson::parameter_type::array };
	else if (hl::reflect::is_object_reference_type(type)) {
		param = hl::hson::parameter{ hl::hson::parameter_type::string };
		param.value_string() = hl::guid{ nullptr }.as_string();
	}
	else if (hl::reflect::is_vec2_type(type)) {
		param = hl::hson::parameter{ hl::hson::parameter_type::array };
		for (unsigned int x = 0; x < 2; x++)
			param.value_array().push_back(hl::hson::parameter{ hl::hson::parameter_type::floating });
	}
	else if (hl::reflect::is_vec3_type(type)) {
		param = hl::hson::parameter{ hl::hson::parameter_type::array };
		for (unsigned int x = 0; x < 3; x++)
			param.value_array().push_back(hl::hson::parameter{ hl::hson::parameter_type::floating });
	}
	else if (hl::reflect::is_vec4_type(type) || hl::reflect::is_quat_type(type)) {
		param = hl::hson::parameter{ hl::hson::parameter_type::array };
		for (unsigned int x = 0; x < 4; x++)
			param.value_array().push_back(hl::hson::parameter{ hl::hson::parameter_type::floating });

		if (hl::reflect::is_quat_type(type))
			param.value_array()[3].value_floating() = 1;
	}
	else if (hl::reflect::is_color8_type(type)) {
		param = hl::hson::parameter{ hl::hson::parameter_type::array };
		for (unsigned int x = 0; x < 4; x++)
			param.value_array().push_back(hl::hson::parameter{ hl::hson::parameter_type::unsigned_integer });
	}
	else if (tem.enums.contains(type)) {
		auto& enu = tem.enums[type];

		param = hl::hson::parameter{ hl::hson::parameter_type::string };
		param.value_string() = enu.get_name_of_value(0);
	}
	else if (tem.structs.contains(type)) {
		auto& stru = tem.structs[type];

		param = hl::hson::parameter{ hl::hson::parameter_type::object };
		for (auto fld : tem.structs[stru.parent].fields)
			param.value_object().insert(fld.name, createParameterByType(fld.type()));
		for (auto fld : stru.fields)
			param.value_object().insert(fld.name, createParameterByType(fld.type()));
	}

	return param;
}

ObjectEditor::ObjectEditor() {
    addPanel<ObjectHierarchy>();
    addPanel<ObjectInspector>();
}

void ObjectEditor::initBehaviors(Desktop* desktop) {
	desktop->selectionBehavior = this;
}

void ObjectEditor::select(Object* newSelection) {
	selection = newSelection;
	updateSelectedRotation();
}

void ObjectEditor::updateSelectedRotation() {
	auto hlRot = selection->getHsonObject().rotation.value_or(hl::quat{ 0, 0, 0, 1 });
    selectedEulerAngleRotation = { glm::degrees(glm::eulerAngles(glm::quat{ hlRot.w, hlRot.x, hlRot.y, hlRot.z })) };
}

void ObjectEditor::updateSelection(const std::vector<glm::mat4>& newMatrices) {
	selection->setWorldMatrix(newMatrices[0]);
	updateSelectedRotation();
}

std::vector<glm::mat4> ObjectEditor::getMatrices() {
	return { selection->getWorldMatrix() };
}

bool ObjectEditor::hasSelection() {
	return selection != nullptr;
}

