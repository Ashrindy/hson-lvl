function initializeObject(object)
    local visual = object:getParameters():getParameterString("visual")
    if (visual ~= "Num") then
        object:addVisual("main", "cmn_obj_hintring")
    end
end

function onParameterUpdate(object)
    local visual = object:getParameters():getParameterString("visual")
    if (visual ~= "Num" and not object:hasVisual("main")) then
        object:addVisual("main", "cmn_obj_hintring")
    elseif (visual == "Num" and object:hasVisual("main")) then
        object:removeVisual("main")
    end
end

function getDependencies()
    return "stage\\CyberObject.pac"
end
