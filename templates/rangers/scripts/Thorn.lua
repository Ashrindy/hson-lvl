function initializeObject(object)
    local parameters = object:getParameters()
    -- local size = parameters:getParameterArray("size")
    -- local interval = parameters:getParameterArray("interval")

    -- local count = {
    --     size[1] / interval[1],
    --     size[2] / interval[2]
    -- }

    object:addVisual("base", "cmn_obj_thornpanel")
    object:addVisual("spike", "cmn_obj_thorn")
end

function getDependencies()
    return "CommonObject.pac"
end
