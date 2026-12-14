function initializeObject(object)
    local volumeHandler = require("volume-handler")
    createVolume(object, object:getParameters():getParameterObject("volume"), "main", Vector4.new(0, 0.5, 1, 0.5))
end

function onParameterUpdate(object)
    local volumeHandler = require("volume-handler")
    updateVolume(object, object:getParameters():getParameterObject("volume"), "main")
end
