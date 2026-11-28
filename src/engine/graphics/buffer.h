#pragma once

struct Buffer {
	void* data{ nullptr };
	size_t size{ 0 };

	inline Buffer() = default;
	inline Buffer(size_t size) : size{ size } {}

	inline void setData(void* data) {
		this->data = data;
	}
	template<typename T>
	inline void setData(T* data) {
		this->data = data;
		size = sizeof(T);
	}
};
