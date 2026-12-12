function initializeObject(object)
    local length = object:getParameters():getParameterFloat("length")
    object:addVisual("stand", "cmn_obj_upreel_stand", Matrix4x4.new(Vector3.new(0, 0, 0.5), Vector3.new(0, 180, 0), Vector3.new(1)))
    object:addVisual("handle", "cmn_obj_upreel_handle", Matrix4x4.new(Vector3.new(0, -1.1 - length, 0.5), Vector3.new(0), Vector3.new(1)))
end

function onParameterUpdate(object)
    local length = object:getParameters():getParameterFloat("length")
    object:setVisualMatrix("handle", Matrix4x4.new(Vector3.new(0, -1.1 - length, 0.5), Vector3.new(0), Vector3.new(1)))
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
