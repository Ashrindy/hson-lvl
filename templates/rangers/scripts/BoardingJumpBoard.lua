function getModelName(parameters)
    local size = parameters:getParameterString("size")
    local useTrick = parameters:getParameterString("useTrick")
    local isChange = parameters:getParameterBool("isChange")

    if (useTrick ~= "NONE" and not isChange) then
        if (size == "SIZE_S") then
            return "cmn_obj_boardingjumpboard_S"
        elseif (size == "SIZE_M") then
            return "cmn_obj_boardingjumpboard_M"
        elseif (size == "SIZE_L") then
            return "cmn_obj_boardingjumpboard_L"
        end
    else
        if (size == "SIZE_S") then
            return "w9_obj_boardingjumpboard_s"
        elseif (size == "SIZE_M") then
            return "w9_obj_boardingjumpboard_m"
        elseif (size == "SIZE_L") then
            return "w9_obj_boardingjumpboard_l"
        end
    end

    return "cmn_obj_boardingjumpboard_M" -- Fallback
end

function initializeObject(object)
    object:addVisual("main", getModelName(object:getParameters()), Matrix4x4.new(Vector3.new(0), Vector3.new(0, 180, 0), Vector3.new(1)))
end

function onParameterUpdate(object)
    object:setVisualModel("main", getModelName(object:getParameters()))
end

function getDependencies()
    return "stage/CyberObject.pac"
end
