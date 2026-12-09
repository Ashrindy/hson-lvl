function getModelName(objectParameters)
    local sizes = {
        SIZE_A = 1,
        SIZE_B = 2,
        SIZE_C = 3,
        SIZE_D = 4,
        SIZE_E = 5,
        SIZE_F = 6,
        SIZE_G = 7,
        SIZE_H = 8,
        SIZE_I = 9,
        SIZE_J = 10
    }

    local sizeType = objectParameters:getParameterString("sizeType")
    local size = sizes[sizeType] or 0

    return string.format("w6_obj_floor%02dA", size)
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end

function getDependencies()
    return "stage\\w6_common.pac"
end
