#pragma once
#include "panel.h"

class Desktop;

class OperationMode {
public:
    std::vector<std::unique_ptr<Panel>> panels{};

	virtual void initBehaviors(Desktop* desktop) = 0;
	
    inline void render() {
        for (auto& panel : panels)
            panel->render();
    }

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
        auto panel = std::make_unique<T>();
        panel->owner = this;
		panels.push_back(std::move(panel));
	}
	template<typename T>
	void addPanel(unsigned int id) {
		if (panelExists<T>(id)) return;
		auto panel = std::make_unique<T>();
		panel->id = id;
		panel->owner = this;
		panels.push_back(std::move(panel));
	}
	template<typename T>
	T* getPanel() {
		for (auto& panel : panels)
			if (T* tPanel = dynamic_cast<T*>(panel.get()))
				return tPanel;
		return nullptr;
	}
	template<typename T>
	T* getPanel(unsigned int id) {
		for (auto& panel : panels)
			if (T* tPanel = dynamic_cast<T*>(panel.get()))
				if (panel->id == id)
					return tPanel;
		return nullptr;
	}
};
