function getModelName(sizeType, stageName)
    local sizes = {
        SIZE_A = 1,
        SIZE_B = 2,
        SIZE_C = 3,
        SIZE_D = 4,
        SIZE_E = 5,
        SIZE_F = 6,
        SIZE_G = 7,
        SIZE_H = 8,
        SIZE_I = 9,
        SIZE_J = 10
    }
    local size = sizes[sizeType] or 0
    return string.format("%s_obj_floor%02dA", stageName:sub(1, 2), size)
end

function initializeObject(object)
    local sizeType = object:getParameters():getParameterString("sizeType")
    local stageName = object:getStageData():getName()
    object:addVisual("main", getModelName(sizeType, stageName))
end

function onParameterUpdate(object)
    local sizeType = object:getParameters():getParameterString("sizeType")
    local stageName = object:getStageData():getName()
    object:setVisualModel("main", getModelName(sizeType, stageName))
end
