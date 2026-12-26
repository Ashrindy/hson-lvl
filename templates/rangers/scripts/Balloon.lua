function getModelName(color)
    if (color == "COLOR_W9") then
        return "cmn_obj_balloon02"
    elseif (color == "COLOR_RED") then
        return "cmn_obj_balloonR"
    elseif (color == "COLOR_BLUE") then
        return "cmn_obj_balloonB"
    elseif (color == "COLOR_YELLOW") then
        return "cmn_obj_balloonY"
    elseif (color == "COLOR_GREEN") then
        return "cmn_obj_balloonG"
    end
end

function initializeObject(object)
    local color = object:getParameters():getParameterString("balloonColor")
    object:addVisual("main", getModelName(color))
end

function onParameterUpdate(object)
    local color = object:getParameters():getParameterString("balloonColor")
    object:setVisualModel("main", getModelName(color))
end

function getDependencies()
    return "stage/CyberObject.pac"
end
