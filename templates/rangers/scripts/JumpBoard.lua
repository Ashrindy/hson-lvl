function initializeObject(object)
    local size = object:getParameters():getParameterString("size")
    local mainModelName = "cmn_obj_jumppanel30M"

    if (size == "SIZE_S") then
        mainModelName = "cmn_obj_jumppanel30S"
    elseif (size == "SIZE_M") then
        mainModelName = "cmn_obj_jumppanel30M"
    elseif (size == "SIZE_L") then
        mainModelName = "cmn_obj_jumppanel30L"
    end

    object:addVisual("main", mainModelName, Matrix4x4.new(Vector3.new(0), Vector3.new(0, 180, 0), Vector3.new(1)))
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
