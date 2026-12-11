#pragma once

#include "../mod.hpp"

struct BuildCheckpointTimelineRet {
    CCNode* m_timeline;
    double m_deltaWithoutFailsTotal;
    double m_deltaWithFailsTotal;
    float m_currentCpTimelineX;
};

BuildCheckpointTimelineRet buildCheckpointTimeline(const std::vector<CheckpointInfo>& history, int total);
std::string timeToString(double time);
std::string getFontFileById(int id);
CCMenuItemSpriteExtra* createCircleButton(std::string_view label, CCObject* target, SEL_MenuHandler callback, float scale=0.6);
int zOrderForLayer(GameObject* obj);
