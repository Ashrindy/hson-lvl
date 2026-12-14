function getVolumeMatrix(volumeParameters)
    local offset = volumeParameters:getParameterArray("CollisionOffset")
    local basePoint = volumeParameters:getParameterString("basePoint")
    local width = volumeParameters:getParameterFloat("CollisionWidth")
    local height = volumeParameters:getParameterFloat("CollisionHeight")
    local depth = volumeParameters:getParameterFloat("CollisionDepth")
    local shape = volumeParameters:getParameterString("ShapeType")
    local pos = { offset[1], offset[2], offset[3] }

    if (shape == "SHAPE_SPHERE") then
        height = width
        depth = width
    elseif (shape == "SHAPE_CYLINDER") then
        depth = width
    end

    if (basePoint == "BASE_Z_PLANE") then
        pos[3] = pos[3] + (depth / 2)
    elseif (basePoint == "BASE_Y_PLANE") then
        pos[2] = pos[2] + (height / 2)
    elseif (basePoint == "BASE_X_PLANE") then
        pos[1] = pos[1] + (width / 2)
    end

    return Matrix4x4.new(Vector3.new(pos[1], pos[2], -pos[3]), Vector3.new(0), Vector3.new(1))
end

function createVolume(object, volumeParameters, name, color)
    local width = volumeParameters:getParameterFloat("CollisionWidth")
    local height = volumeParameters:getParameterFloat("CollisionHeight")
    local depth = volumeParameters:getParameterFloat("CollisionDepth")
    local shape = volumeParameters:getParameterString("ShapeType")
    local matrix = getVolumeMatrix(volumeParameters)

    if (shape == "SHAPE_BOX") then
        object:addPrimitiveCube(name, 
            Vector3.new(width, height, depth), 
            color, 
            matrix
        )
    elseif (shape == "SHAPE_SPHERE") then
        object:addPrimitiveSphere(name, 
            width, 
            color, 
            matrix
        )
    elseif (shape == "SHAPE_CYLINDER") then
        object:addPrimitiveCylinder(name, 
            width, 
            height,
            color, 
            matrix
        )
    end
end

function updateVolume(object, volumeParameters, name, color)
    if (color == nil) then
        color = object:getPrimitiveColor(name)
    end

    object:setPrimitiveMatrix(name, getVolumeMatrix(volumeParameters))
    local width = volumeParameters:getParameterFloat("CollisionWidth")
    local height = volumeParameters:getParameterFloat("CollisionHeight")
    local depth = volumeParameters:getParameterFloat("CollisionDepth")
    local shape = volumeParameters:getParameterString("ShapeType")
    local matrix = getVolumeMatrix(volumeParameters)
    local changedShape = false

    if (shape == "SHAPE_BOX") then
        if (object:getPrimitiveType(name) ~= HSONLVLPrimitiveType.CUBE) then
            object:removePrimitive(name)
            object:addPrimitiveCube(name, 
                Vector3.new(width, height, depth), 
                color, 
                matrix
            )
            changedShape = true
        else
            object:setPrimitiveCubeInfo(name, Vector3.new(width, height, depth))
        end
    elseif (shape == "SHAPE_SPHERE") then
        if (object:getPrimitiveType(name) ~= HSONLVLPrimitiveType.SPHERE) then
            object:removePrimitive(name)
            object:addPrimitiveSphere(name, 
                width, 
                color, 
                matrix
            )
            changedShape = true
        else
            object:setPrimitiveSphereInfo(name, width)
        end
    elseif (shape == "SHAPE_CYLINDER") then
        if (object:getPrimitiveType(name) ~= HSONLVLPrimitiveType.CYLINDER) then
            object:removePrimitive(name)
            object:addPrimitiveCylinder(name, 
                width, 
                height,
                color, 
                matrix
            )
            changedShape = true
        else
            object:setPrimitiveCylinderInfo(name, width, height)
        end
    end

    if (not changedShape) then
        object:setPrimitiveMatrix(name, matrix)
    end
end
