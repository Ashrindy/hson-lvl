function initializeObject(object)
    local params = object:getParameters()
    local gismo = Gismo.new(params:getParameterString("name"))
    local scale = params:getParameterFloat("scale")
    object:addVisual("main", gismo:getModelName(), Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(scale)))
end

function onParameterUpdate(object)
    local params = object:getParameters()
    local gismo = Gismo.new(params:getParameterString("name"))
    local scale = params:getParameterFloat("scale")
    object:setVisualModel("main", gismo:getModelName())
    object:setVisualMatrix("main", Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(scale)))
end
