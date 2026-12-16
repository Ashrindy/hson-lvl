function initializeObject(object)
    local gismo = Gismo.new(object:getParameters():getParameterString("name"))
    object:addVisual("main", gismo:getModelName())
end

function onParameterUpdate(object)
    local gismo = Gismo.new(object:getParameters():getParameterString("name"))
    object:setVisualModel("main", gismo:getModelName())
end
