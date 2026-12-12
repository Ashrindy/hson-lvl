function getModelName(size)
    if (size == "SIZE_S") then
        return "cmn_obj_jumppanel30S"
    elseif (size == "SIZE_M") then
        return "cmn_obj_jumppanel30M"
    elseif (size == "SIZE_L") then
        return "cmn_obj_jumppanel30L"
    end

    return "cmn_obj_jumppanel30M" -- Fallback
end

function initializeObject(object)
    local size = object:getParameters():getParameterString("size")
    object:addVisual("main", getModelName(size), Matrix4x4.new(Vector3.new(0), Vector3.new(0, 180, 0), Vector3.new(1)))
end

function onParameterUpdate(object)
    local size = object:getParameters():getParameterString("size")
    object:setVisualModel("main", getModelName(size))
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
