function initializeObject(object)
    local params = object:getParameters()
    local stageType = params:getParameterString("StageType")
    if (stageType == "FORWARDVIEW") then
        local width = params:getParameterFloat("Width")
        object:addVisual("main0", "cmn_obj_pointmarkerL", Matrix4x4.new(Vector3.new(width, 0, 0), Vector3.new(0, 180, 0), Vector3.new(1)))
        object:addVisual("main1", "cmn_obj_pointmarkerL", Matrix4x4.new(Vector3.new(-width, 0, 0), Vector3.new(0), Vector3.new(1)))
        object:addVisual("laser", "cmn_obj_pointlaser", Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(width * 2, 1, 1)))
    elseif (stageType == "SIDEVIEW_REV" or stageType == "SIDEVIEW") then
        object:addVisual("main", "cmn_obj_pointmarkerSV")
    end
end

function onParameterUpdate(object)
    local params = object:getParameters()
    local stageType = params:getParameterString("StageType")
    if (stageType == "FORWARDVIEW") then
        local width = params:getParameterFloat("Width")
        if (object:hasVisual("main")) then
            object:removeVisual("main")
            object:addVisual("main0", "cmn_obj_pointmarkerL", Matrix4x4.new(Vector3.new(width, 0, 0), Vector3.new(0, 180, 0), Vector3.new(1)))
            object:addVisual("main1", "cmn_obj_pointmarkerL", Matrix4x4.new(Vector3.new(-width, 0, 0), Vector3.new(0), Vector3.new(1)))
            object:addVisual("laser", "cmn_obj_pointlaser", Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(width*2, 1, 1)))
        else
            object:setVisualMatrix("main0", Matrix4x4.new(Vector3.new(width, 0, 0), Vector3.new(0, 180, 0), Vector3.new(1)))
            object:setVisualMatrix("main1", Matrix4x4.new(Vector3.new(-width, 0, 0), Vector3.new(0), Vector3.new(1)))
            object:setVisualMatrix("laser", Matrix4x4.new(Vector3.new(0), Vector3.new(0), Vector3.new(width * 2, 1, 1)))
        end
    elseif (stageType == "SIDEVIEW_REV" or stageType == "SIDEVIEW") then
        if (object:hasVisual("main0")) then
            object:clearVisuals()
            object:addVisual("main", "cmn_obj_pointmarkerSV")
        end
    end
end

function getDependencies()
    return "stage/CyberObject.pac"
end
