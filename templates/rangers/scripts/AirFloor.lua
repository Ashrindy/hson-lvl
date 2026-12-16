function getModelName(sizeType)
    if (sizeType == "SMALL") then
        return "isl_obj_airfloorA"
    elseif (sizeType == "MIDDLE") then
        return "isl_obj_airfloorB"
    elseif (sizeType == "LARGE") then
        return "isl_obj_airfloorC"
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
