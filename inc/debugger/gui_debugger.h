#pragma once
#include <../inc/SDL3/SDL.h>
#include <../inc/imgui/imgui.h>
#include "../../inc/context.h"

int  initGUIDebugger(std::shared_ptr<psx::Context>& psx_context);
bool showGUIDebugger(std::shared_ptr<psx::Context>& psx_context);