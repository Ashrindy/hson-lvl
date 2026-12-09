function getModelName(objectParameters)
    return "cmn_obj_thorn"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end

function getDependencies()
    return "CommonObject.pac"
end
