function initializeObject(object)
    local matrix = Matrix4x4.new(Vector3.new(0, 2, 0), Vector3.new(0, 180, 0), Vector3.new(1))
    for i = 1, 4 do
        object:addVisual(string.format("main%d", i), string.format("cmncyb_obj_portalgate%d", i), matrix)
    end
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
