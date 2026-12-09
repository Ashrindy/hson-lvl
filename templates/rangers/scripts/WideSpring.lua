function getModelName(objectParameters)
    return "cmn_obj_widespring"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
