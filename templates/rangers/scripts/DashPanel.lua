function getModelName(objectParameters)
    return "cmn_obj_dashpanel"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(Vector3.new(0), Vector3.new(0, 180, 0), Vector3.new(1))
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
