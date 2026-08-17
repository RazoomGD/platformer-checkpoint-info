#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

static int g_order = 1;
static const char* const CHECKPOINT_USER_OBJ_ID = "checkpoint"_spr;

struct CheckpointInfo {

    CheckpointInfo(double time, int attempt, bool isEnd=false)
        : m_firstSavedAt(time),
          m_lastSavedAt(time),
          m_lastLoadedAt(time),
          m_saveCount(1),
          m_loadCount(1),
          m_order(g_order++),
          m_isEnd(isEnd),
		  m_attempt(attempt) {};

    void nextSave(double time) {
        m_saveCount++;
        m_lastSavedAt = time;
    }

    int getUniqueId() {
        return m_order;
    }

    void nextLoad(double time) {
        m_loadCount++;
        m_lastLoadedAt = time;
    }

    double m_firstSavedAt{};
    double m_lastSavedAt{};
    double m_lastLoadedAt{};
    int m_saveCount{};
    int m_loadCount{};
    int m_order{};
	int m_attempt{};
    bool m_isEnd{};
};

struct BuildCheckpointTimelineRet {
    CCNode* m_timeline;
    double m_deltaWithoutFailsTotal;
    double m_deltaWithFailsTotal;
    float m_currentCpTimelineX;
};

struct ModSettings {
    enum class CheckpointLabelType {
        Nothing = 0, Index = 1, Time = 2, TimeAndIndex = 3
    };

    enum class TimelineLabelType {
        Nothing = 0, ClearTime = 1, TotalTime = 2, Attempts = 3
    };

    static CheckpointLabelType getLabelType() {
        auto str = Mod::get()->getSettingValue<std::string>("label-type");
        return CheckpointLabelType(std::clamp(std::atoi(str.data()), 0, 3));
    }
    
    static TimelineLabelType getUpperRowType() {
        auto str = Mod::get()->getSettingValue<std::string>("info-upper-row-type");
        return TimelineLabelType(std::clamp(std::atoi(str.data()), 0, 3));
    }
    
    static TimelineLabelType getLowerRowType() {
        auto str = Mod::get()->getSettingValue<std::string>("info-lower-row-type");
        return TimelineLabelType(std::clamp(std::atoi(str.data()), 0, 3));
    }
};

