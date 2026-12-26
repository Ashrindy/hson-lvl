function getModelName(type)
    if (type == "MINIVAN") then
        return "w9_obj_car_a"
    elseif (type == "HATCHBACK") then
        return "w9_obj_car_b"
    elseif (type == "VAN") then
        return "w9_obj_car_c"
    end

    return "w9_obj_car_a" -- Fallback
end

function initializeObject(object)
    local type = object:getParameters():getParameterString("carType")
    object:addVisual("main", getModelName(type))
end

function onParameterUpdate(object)
    local type = object:getParameters():getParameterString("carType")
    object:setVisualModel("main", getModelName(type))
end

function getDependencies()
    return "stage/CyberObject.pac"
end
