function initializeObject(object)
    object:addVisual("main", "cmn_obj_dashpanel", Matrix4x4.new(Vector3.new(0), Vector3.new(0, 180, 0), Vector3.new(1)))
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
