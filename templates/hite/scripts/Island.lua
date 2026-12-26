function getModelName(parameters)
    local objType = parameters:getParameterString("objType")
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

function getWorldMatrix(parameters)
    local scale = parameters:getParameterFloat("scale")
    return Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(scale))
end

function initializeObject(object)
    local parameters = object:getParameters()
    object:addVisual("main", getModelName(parameters), getWorldMatrix(parameters))
end

function onParameterUpdate(object)
    local parameters = object:getParameters()
    object:setVisualModel("main", getModelName(parameters))
    object:setVisualMatrix("main", getWorldMatrix(parameters))
end

function getDependencies()
    return "object/obj_stage_title.pac"
end
