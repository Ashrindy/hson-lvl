function getModelName(sizeType)
    if (sizeType == "SMALL") then
        return "cmnisl_obj_airwall01_A"
    elseif (sizeType == "MIDDLE") then
        return "cmnisl_obj_airwall01_B"
    elseif (sizeType == "LARGE") then
        return "cmnisl_obj_airwall01_C"
    end
end

function initializeObject(object)
    local sizeType = object:getParameters():getParameterString("size")
    object:addVisual("main", getModelName(sizeType))
end

function onParameterUpdate(object)
    local sizeType = object:getParameters():getParameterString("size")
    object:setVisualModel("main", getModelName(sizeType))
end

function getDependencies()
    return "stage/IslandObject.pac"
end
