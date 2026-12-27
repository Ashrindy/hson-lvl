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

function getColor(carType, type)
    local colors = {}
    
    if (carType == "MINIVAN") then
        colors = {
            Vector4.new(0.8,     0.8,     0.8,     1.0),
            Vector4.new(0.00024, 0.00048, 0.00048, 1.0),
            Vector4.new(0.13935, 0.13935, 0.13935, 1.0),
            Vector4.new(0.0,     0.06552, 0.10344, 1.0),
            Vector4.new(0.04183, 0.0,     0.00167, 1.0),
            Vector4.new(0.28648, 0.244,   0.16848, 1.0),
            Vector4.new(0.02544, 0.03799, 0.06176, 1.0)
        }
    elseif (carType == "HATCHBACK") then
        colors = {
            Vector4.new(0.8,     0.8,     0.8,     1.0),
            Vector4.new(0.00528, 0.00528, 0.00528, 1.0),
            Vector4.new(0.10936, 0.10743, 0.13359, 1.0),
            Vector4.new(0.01607, 0.03499, 0.22959, 1.0),
            Vector4.new(0.25760, 0.01803, 0.01886, 1.0),
            Vector4.new(0.30680, 0.25832, 0.18048, 1.0),
            Vector4.new(0.30680, 0.06424, 0.03007, 1.0),
            Vector4.new(0.31040, 0.21934, 0.02172, 1.0)
        }
    elseif (carType == "VAN") then
        colors = {
            Vector4.new(0.8,     0.8,     0.8,     1.0),
            Vector4.new(0.00559, 0.01155, 0.01155, 1.0),
            Vector4.new(0.33003, 0.33003, 0.33860, 1.0),
            Vector4.new(0.11856, 0.27592, 0.43200, 1.0),
            Vector4.new(0.8,     0.35991, 0.0,     1.0),
            Vector4.new(0.40343, 0.32751, 0.20567, 1.0)
        }
    end

    return colors[type + 1] or colors[#colors]
end

function initializeObject(object)
    local params = object:getParameters()
    local type = params:getParameterString("carType")
    local color = params:getParameterUInt("color")
    object:addVisual("main", getModelName(type), Matrix4x4.new(1), getColor(type, color))
end

function onParameterUpdate(object)
    local params = object:getParameters()
    local type = params:getParameterString("carType")
    local color = params:getParameterUInt("color")
    object:setVisualModel("main", getModelName(type))
    object:setVisualColor("main", getColor(type, color))
end

function getDependencies()
    return "stage/CyberObject.pac"
end
