# Lua API

## Classes

### Vector3

A wrapper for `glm::vec3`.

#### Functions

- `Vector3(float all)` - constructor
- `Vector3(float x, float y, float z)` - constructor

### Matrix4x4

A wrapper for `glm::mat4x4`.

#### Functions

- `Matrix4x4(float all)` - constructor
- `Matrix4x4(Vector3 position, Vector3 rotation, Vector3 scale)` - constructor

### ObjectParameters

A wrapper for `hl::radix_tree<hl::hson::parameter>`.

#### Functions

- `getParameterFloat(string name)` - get the value of a float parameter based on name
- `getParameterInt(string name)` - get the value of a int parameter based on name
- `getParameterUInt(string name)` - get the value of a uint parameter based on name
- `getParameterString(string name)` - get the value of a string parameter based on name

### Object

A wrapper for `Object`.

#### Functions

- `getParameters()` - get the parameters of the object (returns the custom [ObjectParameters](#ObjectParameters) class)

## Interface

The editor calls certain functions for its template functionality. The functions are called based on the name of the lua files, they have to match the object type name they represent, such as:

```lua
-- DashPanel.lua
function getModelName(objectParameters)
    local size = objectParameters:getParameterString("size")

    if (size == "SIZE_S") then
        return "cmn_obj_jumppanel30S"
    elseif (size == "SIZE_M") then
        return "cmn_obj_jumppanel30M"
    elseif (size == "SIZE_L") then
        return "cmn_obj_jumppanel30L"
    end

    return "cmn_obj_jumppanel30M" -- Fallback
end
```

It's done this way, to make it easier to store variables, for i.e. animations. The functions that are supported are:

- `getModelName(ObjectParameters obj)` - called, when the editor is loading the object type, for getting the model name. Returns a string.
- `getModelOffset(ObjectParameters obj)` - called, when the editor is loading the object type, for getting the model position, rotation and scale offset. Returns [Matrix4x4](#Matrix4x4).
- `getDependencies()` - called before loading object model, to load the necessary directories. Returns one or more strings, containing paths relative to the game folder.
