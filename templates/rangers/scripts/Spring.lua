function initializeObject(object)
    local springType = object:getParameters():getParameterString("visual")
    local modelName = "cmn_obj_spring"

    if (springType == "Sky") then
        modelName = "cmn_obj_springair_top"
        object:addVisual("bottom", "cmn_obj_springair_bottom")
    end

    object:addVisual("top", modelName)
end

function onParameterUpdate(object) 
    local springType = object:getParameters():getParameterString("visual")

    if (springType == "Normal" and object:hasVisual("bottom")) then
        object:removeVisual("bottom")
        object:setVisualModel("top", "cmn_obj_spring")
    elseif (springType == "Sky" and not object:hasVisual("bottom")) then
        object:addVisual("bottom", "cmn_obj_springair_bottom")
        object:setVisualModel("top", "cmn_obj_springair_top")
    end
end

function getDependencies()
    return "CommonObject.pac"
end
