#include <string>
#include <vector>
#include <stdio.h>
#include <cstdint>
#include <iostream>
#include <thread>
#include <mutex>
#include <algorithm>
#include <filesystem>
#include <cstring>
#include <unordered_map>
#include <chrono>

#include "log.h"
#include "time-measure.h"

#define MAX_ANGLE 360.0f
#define HALF_ANGLE 180.0f
#define WRAP_ANGLE(ANGLE) std::fmod(std::fmod(ANGLE + HALF_ANGLE, MAX_ANGLE) + MAX_ANGLE, MAX_ANGLE) - HALF_ANGLE

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/quaternion_float.hpp>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
