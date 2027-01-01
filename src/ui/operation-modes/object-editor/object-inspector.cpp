#include "object-inspector.h"
#include "object-editor.h"
#include <misc/cpp/imgui_stdlib.h>
#include "../../../app.h"
#include "../../../io/hedgelib-helpers.h"

bool renderStruct(hl::radix_tree<hl::hson::parameter>& parameters, hl::reflect::struct_definition& structDef);

bool renderParam(const char* name, hl::hson::parameter& param, hl::reflect::field_definition& fieldDef) {
    bool changed{ false };
	auto* app = Application::instance;
	auto& hsonTemplate = app->templateManager.selectedTemplate->hsonTemplate;
	auto& objMgr = app->objectManager;
	const std::string& type = fieldDef.type();

	bool rendered{ false };

	if (fieldDef.is_vec2()) {
		auto& arrayValue = param.value_array();
		glm::vec2 vec2{ (float)arrayValue[0].value_floating(), (float)arrayValue[1].value_floating() };
		if (changed |= ImGui::DragFloat2(name, &vec2.x)) {
			arrayValue[0].value_floating() = vec2.x;
			arrayValue[1].value_floating() = vec2.y;
		}
		rendered |= true;
	}
	else if (fieldDef.is_vec3()) {
		auto& arrayValue = param.value_array();
		glm::vec3 vec3{ (float)arrayValue[0].value_floating(), (float)arrayValue[1].value_floating(), (float)arrayValue[2].value_floating() };
		if (changed |= ImGui::DragFloat3(name, &vec3.x)) {
			arrayValue[0].value_floating() = vec3.x;
			arrayValue[1].value_floating() = vec3.y;
			arrayValue[2].value_floating() = vec3.z;
		}
		rendered |= true;
	}
	else if (fieldDef.is_vec4()) {
		auto& arrayValue = param.value_array();
		glm::vec4 vec4{ (float)arrayValue[0].value_floating(), (float)arrayValue[1].value_floating(), (float)arrayValue[2].value_floating(), (float)arrayValue[3].value_floating() };
		if (changed |= ImGui::DragFloat4(name, &vec4.x)) {
			arrayValue[0].value_floating() = vec4.x;
			arrayValue[1].value_floating() = vec4.y;
			arrayValue[2].value_floating() = vec4.z;
			arrayValue[3].value_floating() = vec4.w;
		}
		rendered |= true;
	}
	else if (fieldDef.is_quat()) {
		auto& arrayValue = param.value_array();
		glm::quat quat{ (float)arrayValue[3].value_floating(), (float)arrayValue[0].value_floating(), (float)arrayValue[1].value_floating(), (float)arrayValue[2].value_floating() };
		if (changed |= ImGui::DragFloat4(name, &quat.x)) {
			arrayValue[0].value_floating() = quat.x;
			arrayValue[1].value_floating() = quat.y;
			arrayValue[2].value_floating() = quat.z;
			arrayValue[3].value_floating() = quat.w;
		}
		rendered |= true;
	}
	else if (fieldDef.is_color8()) {
		auto& arrayValue = param.value_array();
		float colorValues[4]{ arrayValue[0].value_uint() / 255.0f, arrayValue[1].value_uint() / 255.0f, arrayValue[2].value_uint() / 255.0f, arrayValue[3].value_uint() / 255.0f };
		if (changed |= ImGui::ColorEdit4(name, colorValues)) {
			arrayValue[0].value_uint() = colorValues[0] * 255.0f;
			arrayValue[1].value_uint() = colorValues[1] * 255.0f;
			arrayValue[2].value_uint() = colorValues[2] * 255.0f;
			arrayValue[3].value_uint() = colorValues[3] * 255.0f;
		}
		rendered |= true;
	}
	else if (param.type() == hl::hson::parameter_type::string && !fieldDef.is_string()) {
		if (fieldDef.is_object_reference()) {
			auto& currentValue = param.value_string();

			Object* object{ nullptr };
			auto selectedGuid = hl::guid{ currentValue.c_str() };
			if (objMgr.objects.contains(selectedGuid))
				object = objMgr.objects[selectedGuid];

			std::string previewString = "None";
			if (object)
				previewString = object->getDisplayName();

			const char* previewName = previewString.c_str();

			if (ImGui::BeginCombo(name, previewName)) {
				bool noneSelected{ strcmp(previewName, "None") == 0 };
				if (ImGui::Selectable("None", &noneSelected)) {
					param.value_string() = hl::guid{ nullptr }.as_string();
					changed |= true;
				}

				if (noneSelected)
					ImGui::SetItemDefaultFocus();
				
				for (const auto& [guid, obj] : objMgr.objects) {
					auto nameStr = obj->getDisplayName();
					bool selected{ strcmp(previewName, nameStr.c_str()) == 0 };

					if (ImGui::Selectable(nameStr.c_str(), &selected)) {
						param.value_string() = obj->guid.as_string();
						changed |= true;
					}

					if (selected)
						ImGui::SetItemDefaultFocus();
				}

				ImGui::EndCombo();
			}

			rendered |= true;
		}
		else {
			auto& enumDef = hsonTemplate.enums[fieldDef.type()];
			auto& currentValue = param.value_string();

			if (ImGui::BeginCombo(name, currentValue.c_str())) {
				for (auto value : enumDef.values) {
					bool selected{ strcmp(value.first, currentValue.c_str()) == 0 };

					if (ImGui::Selectable(value.first, &selected)) {
						currentValue = value.first;
						changed |= true;
					}
				}

				ImGui::EndCombo();
			}

			rendered |= true;
		}
	}

	if (rendered) return changed;
	
	switch (param.type()) {
	case hl::hson::parameter_type::boolean:
		changed |= ImGui::Checkbox(name, &param.value_bool());
		break;
	case hl::hson::parameter_type::signed_integer: {
		int64_t minValue = fieldDef.min_val_int();
		int64_t maxValue = fieldDef.max_val_int();
		changed |= ImGui::DragScalar(
			name, 
			ImGuiDataType_S64, 
			&param.value_int(), 
			fieldDef.step_val_int(), 
			&minValue, 
			&maxValue, 
			nullptr, 
			ImGuiSliderFlags_AlwaysClamp);
		break;
	}
	case hl::hson::parameter_type::unsigned_integer: {
		uint64_t minValue = fieldDef.min_val_uint();
		uint64_t maxValue = fieldDef.max_val_uint();
		changed |= ImGui::DragScalar(
			name, 
			ImGuiDataType_U64, 
			&param.value_uint(), 
			fieldDef.step_val_uint(), 
			&minValue, 
			&maxValue, 
			nullptr, 
			ImGuiSliderFlags_AlwaysClamp);
		break;
	}
	case hl::hson::parameter_type::floating: {
		double minValue = fieldDef.min_val_floating();
		double maxValue = fieldDef.max_val_floating();
		changed |= ImGui::DragScalar(
			name, 
			ImGuiDataType_Double, 
			&param.value_floating(), 
			fieldDef.step_val_floating(), 
			&minValue, 
			&maxValue, 
			nullptr, 
			ImGuiSliderFlags_AlwaysClamp);
		break;
	}
	case hl::hson::parameter_type::string:
		changed |= ImGui::InputText(name, &param.value_string());
		break;
	case hl::hson::parameter_type::array: {
		ImGui::BeginGroup();

		bool isOpen{ ImGui::TreeNode(name) };

		if (fieldDef.array_count() == 0 && ImGui::BeginPopupContextItem("Parameter array menu")) {
			if (ImGui::MenuItem("Add")) {
				param.value_array().push_back(createParameterByType(fieldDef.subtype()));
				changed |= true;
			}

			if (ImGui::MenuItem("Clear", "", nullptr, param.value_array().size() > 0)) {
				param.value_array().clear();
				changed |= true;
			}

			ImGui::EndPopup();
		}

		if (isOpen) {
			int removeIndex{ -1 };
			size_t m{ 0 };
			for (auto& parameter : param.value_array()) {
				ImGui::PushID(m);
				hl::reflect::field_definition aFieldDef{};
				aFieldDef.set_type(fieldDef.subtype());
				ImGui::BeginGroup();
				char buffer[0x40];
				snprintf(buffer, sizeof(buffer), "%d", m);
				changed |= renderParam(buffer, parameter, aFieldDef);
				ImGui::EndGroup();

				if (fieldDef.array_count() == 0 && ImGui::BeginPopupContextItem("Parameter array item menu")) {
					if (ImGui::MenuItem("Remove"))
						removeIndex = m;

					ImGui::EndPopup();
				}

				ImGui::PopID();
				m++;
			}
			if (removeIndex != -1) {
				changed |= true;
				param.value_array().erase(param.value_array().begin() + removeIndex);
			}
			ImGui::TreePop();
		}
		ImGui::EndGroup();
		break;
	}
	case hl::hson::parameter_type::object:
		if (ImGui::TreeNode(name)) {
			changed |= renderStruct(param.value_object(), hsonTemplate.structs[fieldDef.type()]);
			ImGui::TreePop();
		}
		break;
	}

	/*if (fieldDef.descriptions.size() > 0 && ImGui::BeginItemTooltip()) {
		for (auto desc : fieldDef.descriptions) {
			ImGui::Text("%s: %s", desc.first, desc.second);
		}

		ImGui::EndTooltip();
	}*/

	return changed;
}

bool renderStruct(hl::radix_tree<hl::hson::parameter>& parameters, hl::reflect::struct_definition& structDef) {
    bool changed{ false };
	auto& hsonTemplate = Application::instance->templateManager.selectedTemplate->hsonTemplate;

	if (structDef.parent != "") {
		auto& parent = hsonTemplate.structs[structDef.parent];
		changed |= renderStruct(parameters, parent);
	}
	
	for (auto parameter : parameters) {
		for (auto& field : structDef.fields)
			if (field.name == parameter.first) {
				changed |= renderParam(parameter.first, parameter.second, field);
				break;
			}
	}
	return changed;
}

void ObjectInspector::renderPanel() {
    auto* owner = getOwner<ObjectEditor>();

    if (!owner->selection) {
        ImGui::Text("No object selected.");
        return;
    }

    auto* app = Application::instance;
    auto* templ = app->templateManager.selectedTemplate;
    auto& hsonTemplate = templ->hsonTemplate;
    auto* obj = owner->selection;
    auto& hsonObj = obj->getHsonObject();

    ImGui::InputText("Name", &hsonObj.name.value());
    auto pos{ hsonObj.position.value_or(hl::vec3{ 0, 0, 0 }) };
    if (ImGui::DragFloat3("Position", &pos.x)) {
        obj->setPosition(CONV_HL_MATH(glm::vec3, pos));
    }

	auto& rot = owner->selectedEulerAngleRotation;
    if (ImGui::DragFloat3("Rotation", &rot.x)) {
		rot.x = WRAP_ANGLE(rot.x);
		rot.y = WRAP_ANGLE(rot.y);
		rot.z = WRAP_ANGLE(rot.z);
        obj->setRotation(rot);
    }

    ImGui::SeparatorText("Parameters");
    if (renderStruct(hsonObj.parameters, hsonTemplate.structs[hsonTemplate[hsonObj.type].structType])) {
        if (templ->containsObjectType(hsonObj.type)) {
            app->enqueueAction([&hsonObj, obj, templ]() {
                templ->parameterUpdateCallback(hsonObj.type, obj);
            });
        }
    }
}
