#pragma once

#include "../mod.hpp"

BuildCheckpointTimelineRet buildCheckpointTimeline(const std::vector<CheckpointInfo>& history, int total);
std::string timeToString(double time);
std::string getFontFileById(int id);
CCMenuItemSpriteExtra* createCircleButton(std::string_view label, CCObject* target, SEL_MenuHandler callback, float scale=0.6);
