function getModelName(objectParameters)
    local springType = objectParameters:getParameterString("visual")

    if (springType == "Sky") then
        return "cmn_obj_springair_top"
    end

    return "cmn_obj_spring"
end

function getModelOffset(objectParameters)
    return Matrix4x4.new(1)
end

function getDependencies()
    return "CommonObject.pac"
end
