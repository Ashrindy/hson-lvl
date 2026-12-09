function getModelName(objectParameters)
    return objectParameters:getParameterString("name") -- Temporary for testing
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end
