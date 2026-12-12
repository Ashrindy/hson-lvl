#pragma once
#include <imgui.h>

class Panel {
public:
	struct Properties {
		const char* name;
		ImVec2 position;
		ImVec2 size;
		ImVec2 pivot;
		bool closeable{ false };
	};

	bool open{ true };
	unsigned int id{ 0 };
	void* owner{ nullptr };

	virtual Properties getProperties() { return {}; }
	virtual void addCallback() {}
	virtual void renderPanel() {}
	void render();
	template<typename T>
	inline T* getOwner() const {
		return (T*)owner;
	}
};
