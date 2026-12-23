#pragma once

class SelectionBehavior {
public:
    virtual void updateSelection(const std::vector<glm::mat4>& newMatrices) = 0;
    virtual std::vector<glm::mat4> getMatrices() = 0;
    virtual bool hasSelection() = 0;
};
