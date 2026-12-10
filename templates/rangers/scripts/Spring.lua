function initializeObject(object)
    local springType = object:getParameters():getParameterString("visual")
    local modelName = "cmn_obj_spring"

    if (springType == "Sky") then
        modelName = "cmn_obj_springair_top"
        object:addVisual("bottom", "cmn_obj_springair_bottom")
    end

    object:addVisual("top", modelName)
end

function getDependencies()
    return "CommonObject.pac"
end
