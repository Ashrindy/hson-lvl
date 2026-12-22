function initializeBase(object, name)
    local scale = object:getParameters():getParameterFloat("scale")
    object:addVisual("main", name, Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(scale)))
end

function updateBase(object)
    local scale = object:getParameters():getParameterFloat("scale")
    object:setVisualMatrix("main", Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(scale)))
end
