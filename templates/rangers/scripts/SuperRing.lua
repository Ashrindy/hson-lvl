function getModelName(objectParameters)
    return "cmn_obj_superring"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(Vector3.new(0, 1, 0), Vector3.new(0), Vector3.new(1))
end

function getDependencies()
    return "CommonObject.pac"
end
