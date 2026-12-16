function getModelName(sizeType)
    if (sizeType == "CubeA") then
        return "cmnisl_gismo_aircubeA"
    elseif (sizeType == "CubeB") then
        return "cmnisl_gismo_aircubeB"
    elseif (sizeType == "CubeC") then
        return "cmnisl_gismo_aircubeC"
    elseif (sizeType == "CubeA3x3") then
        return "cmnisl_gismo_aircubeA3x3"
    elseif (sizeType == "CubeA3x3") then
        return "cmnisl_gismo_aircubeA4x4"
    end
    
    return "cmnisl_gismo_aircubeA"
end

function initializeObject(object)
    local sizeType = object:getParameters():getParameterString("type")
    object:addVisual("main", getModelName(sizeType))
end

function onParameterUpdate(object)
    local sizeType = object:getParameters():getParameterString("type")
    object:setVisualModel("main", getModelName(sizeType))
end

function getDependencies()
    return "stage/IslandObject.pac"
end
