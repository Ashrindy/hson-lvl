function initializeObject(object)
    object:addVisual("main", object:getParameters():getParameterString("name"))
end

function onParameterUpdate(object)
    object:setVisualModel("main", object:getParameters():getParameterString("name"))
end
