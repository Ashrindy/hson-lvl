function initializeObject(object)
    local baseSpawner = require("base-spawner")
    initializeBase(object, "obj_w2_littleplanet")
end

function onParameterUpdate(object)
    local baseSpawner = require("base-spawner")
    updateBase(object)
end

function getDependencies()
    return "object/obj_stage_title.pac"
end
