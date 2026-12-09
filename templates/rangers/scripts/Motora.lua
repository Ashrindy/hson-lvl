function getModelName(objectParameters)
    return "enm_motora"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end

function getDependencies()
    return "enemy\\motora.pac"
end
