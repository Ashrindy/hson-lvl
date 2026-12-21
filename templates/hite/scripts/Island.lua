function getModelName(objType)
    if (objType == "ISLANDOBJECT_TYPE_W1") then
        return "obj_w1_island_main01"
    elseif (objType == "ISLANDOBJECT_TYPE_W2") then
        return "obj_w2_island_main01"
    elseif (objType == "ISLANDOBJECT_TYPE_W3") then
        return "obj_w3_island_main01"
    elseif (objType == "ISLANDOBJECT_TYPE_W4") then
        return "obj_w4_island_main01"
    elseif (objType == "ISLANDOBJECT_TYPE_W5") then
        return "obj_w5_island_main01"
    elseif (objType == "ISLANDOBJECT_TYPE_W6") then
        return "obj_w6_island_main01"
    end
end

function initializeObject(object)
    local objType = object:getParameters():getParameterString("objType")
    object:addVisual("main", getModelName(objType))
end

function onParameterUpdate(object)
    local objType = object:getParameters():getParameterString("objType")
    object:setVisualModel("main", getModelName(objType))
end

function getDependencies()
    return "object/obj_stage_title.pac"
end
