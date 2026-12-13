function initializeObject(object)
    object:addVisual("main", "cmn_obj_ring", Matrix4x4.new(Vector3.new(0, 1, 0), Vector3.new(0), Vector3.new(1)))
    object:addPrimitiveCube("test", Vector3.new(1), Vector4.new(1, 0.5, 0, 0.5))
end

function getDependencies()
    return "CommonObject.pac"
end
