function createMatrices(parameters)
    local matrices = {}
    local size = parameters:getParameterArray("size")
    local interval = parameters:getParameterArray("interval")

    -- Kill switch to not divide by 0
    if (interval[1] == 0 or interval[2] == 0) then
        return matrices
    end

    -- WIP. Still not perfect, even though it's 1:1 to the game's code..
    -- There might be something different in Lua causing a discrepancy, but I can't say for sure.
    local evenRowSize = math.max((size[1] + 0.5) / interval[1], 1.0)
    local oddRowSize = size[1] / interval[1]
    local columnSize = math.max(size[2] / interval[2], 1.0)

    if (columnSize > 0) then
        for column = 0, columnSize - 1 do
            matrices[column + 1] = {}

            local odd = column & 1

            local curRowSize = oddRowSize
            if (odd == 0) then
                curRowSize = evenRowSize
            end

            if (curRowSize > 0) then
                local basePosX = curRowSize * 0.5
                local posY = (((columnSize * 0.5) - column) - 0.5) * interval[2]

                local offset = 0.5
                if (evenRowSize == oddRowSize) then
                    offset = 0.75 - (odd * 0.5)
                end

                basePosX = basePosX - offset

                for row = 0, curRowSize - 1 do
                    local posX = (basePosX - row) * interval[1]

                    matrices[column + 1][row + 1] = Matrix4x4.new(Vector3.new(posX, 0, posY), Vector3.new(0), Vector3.new(1))
                end
            end
        end
    end

    return matrices
end

function initializeObject(object)
    local parameters = object:getParameters()

    local matrices = createMatrices(parameters)
    
    for y = 1, #matrices do
        for x = 1, #matrices[y] do
            local matrix = matrices[y][x]
            object:addVisual(string.format("base%d_%d", x, y), "cmn_obj_thornpanel", matrix)
            object:addVisual(string.format("spike%d_%d", x, y), "cmn_obj_thorn", matrix)
        end
    end
end

function onParameterUpdate(object)
    local parameters = object:getParameters()
    object:clearVisuals()

    local matrices = createMatrices(parameters)
    
    for y = 1, #matrices do
        for x = 1, #matrices[y] do
            local matrix = matrices[y][x]
            object:addVisual(string.format("base%d_%d", x, y), "cmn_obj_thornpanel", matrix)
            object:addVisual(string.format("spike%d_%d", x, y), "cmn_obj_thorn", matrix)
        end
    end
end

function getDependencies()
    return "CommonObject.pac"
end
