# Lua API

## Classes

### Vector3

A wrapper for `glm::vec3`.

#### Functions

- `Vector3(float all)` - constructor
- `Vector3(float x, float y, float z)` - constructor

### Vector4

A wrapper for `glm::vec4`.

#### Functions

- `Vector4(float all)` - constructor
- `Vector4(float x, float y, float z)` - constructor
- `Vector4(float x, float y, float z, float w)` - constructor

### Matrix4x4

A wrapper for `glm::mat4x4`.

#### Functions

- `Matrix4x4(float all)` - constructor
- `Matrix4x4(Vector3 position, Vector3 rotation, Vector3 scale)` - constructor

### StageData

A wrapper for `Stage`.

#### Functions

- `getName()` - gets name of the currently loaded stage from the template. Returns string.
- `getAttributes()` - gets attributes of the currently loaded stage from the template. Returns array of strings.

### ObjectParameters

A wrapper for `hl::radix_tree<hl::hson::parameter>`.

#### Functions

- `getParameterBool(string name)` - get the value of a bool parameter based on name.
- `getParameterFloat(string name)` - get the value of a float parameter based on name.
- `getParameterInt(string name)` - get the value of a int parameter based on name.
- `getParameterUInt(string name)` - get the value of a uint parameter based on name.
- `getParameterString(string name)` - get the value of a string parameter based on name.
- `getParameterArray(string name)` - get the value of an array parameter based on name.
- `getParameterObject(string name)` - get the value of an object parameter based on name. Returns [ObjectParameters](#objectparameters).

### Object

A wrapper for `Object`.

#### Functions

- `getStageData()` - gets the stage that the object comes from. Returns a [StageData](#stagedata).
- `getName()` - gets the name of the object. Returns a string.
- `getPosition()` - gets the position of the object. Returns a [Vector3](#vector3).
- `getRotation()` - gets the rotation of the object. Returns a [Vector3](#vector3).
- `getParameters()` - gets the parameters of the object. Returns [ObjectParameters](#ObjectParameters).
- `addVisual(string visualName, string modelName, Matrix4x4 offset, Vector4 color)` - adds a visual model to the object. Offset and color are optional.
- `removeVisual(string visualName)` - removes a visual from the object.
- `setVisualMatrix(string visualName, Matrix4x4 offset)` - sets a visuals offset.
- `setVisualColor(string visualName, Vector4 color)` - sets a visuals color.
- `setVisualModel(string visualName, string modelName)` - sets a visuals model.
- `clearVisuals()` - removes all visuals from the object.
- `hasVisual(string visualName)` - returns true if the object has a visual of the inputted name.
- `addPrimitiveCube(string visualName, Vector3 size, Vector4 color, Matrix4x4 offset)` - adds a visual cube primitive to the object. Offset is optional.
- `setPrimitiveCubeInfo(string visualName, Vector3 size)` - sets a primitive cube's info.
- `addPrimitiveSphere(string visualName, float radius, Vector4 color, Matrix4x4 offset)` - adds a visual sphere primitive to the object. Offset is optional.
- `setPrimitiveSphereInfo(string visualName, float radius)` - sets a primitive sphere's info.
- `addPrimitiveCylinder(string visualName, float radius, float height, Vector4 color, Matrix4x4 offset)` - adds a visual cylinder primitive to the object. Offset is optional.
- `setPrimitiveCylinderInfo(string visualName, float radius float height,)` - sets a primitive cylinder's info.
- `getPrimitiveType(string visualName)` - gets the type of a primitive. Returns integer ([HSONLVLPrimitiveType](#hsonlvlprimitivetype)).
- `getPrimitiveColor(string visualName)` - gets the color of a primitive. Returns [Vector4](#Vector4).
- `setPrimitiveMatrix(string visualName, Matrix4x4 offset)` - sets a primitive's offset.
- `hasPrimitive(string visualName)` - returns true if the object has a primitive of the inputted name.

### Gismo

A wrapper for `Gismo`. Used for loading gismo related data in HE2 games.

#### Functions

- `Gismo(string filename)` - constructor
- `getModelName()` - returns the model name of the gismo.

## Enums

### HSONLVLPrimitiveType

A wrapper for `Primitive::Type`.

#### Values

- `CUBE`
- `SPHERE`
- `CYLINDER`

## Interface

The editor calls certain functions for its template functionality. The functions are called based on the name of the lua files, they have to match the object type name they represent, such as:

```lua
-- JumpBoard.lua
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
```

The functions that are supported are:

- `initializeObject(Object obj)` - called, when the editor is loading an object.
- `onParameterUpdate(Object obj)` - called, when the editor changes a parameter (i.e. through the Object Inspector panel).
- `getDependencies()` - called before loading object model, to load the necessary directories. Returns one or more strings, containing paths relative to the game folder. Please use forward slashes for compatibility with all systems.
