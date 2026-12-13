function initializeObject(object)
    local volumeHandler = require("volume-handler")
    createVolume(object, object:getParameters():getParameterObject("volume"), "main")
end

function onParameterUpdate(object)
    local volumeHandler = require("volume-handler")
    updateVolume(object, object:getParameters():getParameterObject("volume"), "main")
end
