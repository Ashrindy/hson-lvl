#pragma once
#include "panel.h"

class Desktop {
public:
    std::vector<Panel*> panels{};

    void init();
    void render();

    template<typename T>
	bool panelExists() {
		return getPanel<T>();
	}
	template<typename T>
	bool panelExists(unsigned int id) {
		return getPanel<T>(id);
	}
	template<typename T>
	void addPanel() {
		if (panelExists<T>()) return;
		panels.push_back(new T{});
	}
	template<typename T>
	void addPanel(unsigned int id) {
		if (panelExists<T>(id)) return;
		auto* panel = new T{};
		panel->id = id;
		panels.push_back(panel);
	}
	template<typename T>
	T* getPanel() {
		for (auto* panel : panels)
			if (T* tPanel = dynamic_cast<T*>(panel))
				return tPanel;
		return nullptr;
	}
	template<typename T>
	T* getPanel(unsigned int id) {
		for (auto* panel : panels)
			if (T* tPanel = dynamic_cast<T*>(panel))
				if (panel->id == id)
					return tPanel;
		return nullptr;
	}
};
