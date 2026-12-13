function createVolume(object, volumeParameters, name)
    local width = volumeParameters:getParameterFloat("CollisionWidth")
    local height = volumeParameters:getParameterFloat("CollisionHeight")
    local depth = volumeParameters:getParameterFloat("CollisionDepth")
    local offset = volumeParameters:getParameterArray("CollisionOffset")
    object:addPrimitiveCube(name, 
        Vector3.new(width, height, depth), 
        Vector4.new(1, 0, 0, 0.5), 
        Matrix4x4.new(Vector3.new(offset[1], offset[2], offset[3]), Vector3.new(0), Vector3.new(1))
    )
end

function updateVolume(object, volumeParameters, name)
    
end
