function getModelName(visual)
    if (visual == "DashRing") then
        return "cmn_obj_dashring"
    elseif (visual == "RainbowRing") then
        return "cmn_obj_rainbowring"
    end

    return "cmn_obj_dashring" -- Fallback
end

function initializeObject(object)
    local visual = object:getParameters():getParameterString("visual")
    object:addVisual("main", getModelName(visual))
end

function onParameterUpdate(object)
    local visual = object:getParameters():getParameterString("visual")
    object:setVisualModel("main", getModelName(visual))
end

function getDependencies()
    return "stage/CyberObject.pac"
end
